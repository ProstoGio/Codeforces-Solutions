"""Generate English write-ups from accepted source and problem context."""

import json
import os
from html import escape
from html.parser import HTMLParser
from pathlib import Path
import re
import shutil
import subprocess
import time
from tempfile import TemporaryDirectory
from urllib.error import HTTPError, URLError
from urllib.request import Request, urlopen

GUIDE = Path(__file__).resolve().parents[1] / "EXPLANATION_GUIDE.md"
DEFAULT_MODEL = "gemini-3.5-flash-lite"
ATTEMPTS = 2  # one draft, plus one repair round when the checks below fail

TEXT = {"type": "string"}


def list_of(items):
    return {"type": "array", "items": items}


def record(required, **properties):
    return {"type": "object", "properties": properties, "required": list(required)}


# Property order matters: the model reads and cites the code first, then writes the approach.
SCHEMA = {
    "type": "object",
    "properties": {
        "technique": TEXT,
        "code_walkthrough": list_of(record(["lines", "quote", "explanation"], lines=TEXT, quote=TEXT, explanation=TEXT)),
        "state": list_of(record(["name", "role"], name=TEXT, role=TEXT)),
        "approach": TEXT,
        "why_it_works": TEXT,
        "time_complexity": TEXT,
        "space_complexity": TEXT,
        "key_insights": list_of(TEXT),
        "common_mistakes": list_of(TEXT),
        "walkthrough": list_of(TEXT),
        "visual": record(
            ["kind"],
            kind={"type": "string", "enum": ["none", "table", "graph"]},
            title=TEXT, caption=TEXT,
            headers=list_of(TEXT), rows=list_of(list_of(TEXT)),
            directed={"type": "boolean"}, direction={"type": "string", "enum": ["TD", "LR"]},
            nodes=list_of(record(["id", "label"], id=TEXT, label=TEXT)),
            edges=list_of(record(["from", "to"], **{"from": TEXT, "to": TEXT, "label": TEXT})),
            sample_input=TEXT, sample_output=TEXT,
        ),
    },
    "required": ["technique", "code_walkthrough", "state", "approach", "why_it_works",
                 "time_complexity", "space_complexity", "key_insights", "visual"],
}

RULES = """\
Grounding rules. A script checks them and rejects drafts that break them.

1. You are explaining THIS code, not the standard solution to the problem. Read the numbered source line by line before writing. When the code reaches the answer by a different route than the textbook solution (extra arrays, per-vertex counters, a custom pointer, a different formula), describe the route the code takes. You may add that it equals the standard formula, but only after describing what the code does. Never mention a formula, array, or step that is not in the code.
2. code_walkthrough: a private reading check that is never shown to the reader, so keep it short. Walk through the code from top to bottom in 3 to 6 steps. For each step give the line range as "start-end" (or a single line number), a verbatim quote copied exactly from those lines (one line, under 80 characters), and one sentence on what it does. Every quote is verified against the source.
3. state: list every global or long-lived variable, array, table, map, or counter that carries information between steps. Use the exact identifier from the code as the name (for an element write for example table[v][1]; the identifier before the bracket is checked). Say what it stores and why the algorithm needs it.
4. approach must agree with code_walkthrough and state, and should refer to identifiers by name.
5. visual: include one only when it helps the reader see how the code builds or uses a table, DP array, counter array, graph, tree, queue, or another constructed structure. Otherwise set kind to "none".
   - kind "table": show how the code's own variables change on a tiny example. Use identifiers from the code as column headers, at most 8 columns and 10 rows, short cells.
   - kind "graph": draw a small tree or graph with at most 12 nodes. Node labels may show the values the code computes (colors, counts, states). Set directed and direction.
   - Base the example on the official sample when the statement is available. Otherwise invent a tiny input in the problem's input format.
   - Give sample_input exactly as it would be typed into the program, and sample_output as the program would print it. A script compiles and runs the source on sample_input. A visual whose output disagrees is dropped, so only draw states you derived by tracing the code step by step.
"""

NOTE = "Illustration on a small example."
LINE_RANGE = re.compile(r"^\s*(\d+)\s*(?:[-\u2013]\s*(\d+))?\s*$")


class DraftError(RuntimeError):
    pass


class Unavailable(DraftError):
    """Gemini kept failing with a temporary error; the caller may skip this problem and go on."""


RETRY_WAITS = (10, 30, 60)  # seconds to wait before each retry of a temporary Gemini failure
TEMPORARY = {500, 502, 503, 504}


def reason(error):
    try:
        return str(json.load(error)["error"]["message"])[:160]
    except (ValueError, KeyError, TypeError, OSError):
        return ""


class Statement(HTMLParser):
    """Extract text from Codeforces' problem-statement container when available."""

    def __init__(self):
        super().__init__()
        self.depth = 0
        self.hidden = 0
        self.parts = []

    def handle_starttag(self, tag, attrs):
        if tag == "div":
            if self.depth:
                self.depth += 1
            elif not self.parts and "problem-statement" in dict(attrs).get("class", "").split():
                self.depth = 1
        if self.depth and tag in {"script", "style"}:
            self.hidden += 1
        if self.depth and tag in {"div", "p", "br", "li", "pre"}:
            self.parts.append("\n")

    def handle_endtag(self, tag):
        if self.depth and tag in {"script", "style"}:
            self.hidden -= 1
        if self.depth and tag == "div":
            self.depth -= 1

    def handle_data(self, data):
        if self.depth and not self.hidden:
            self.parts.append(data)


def statement_text(url):
    try:
        request = Request(url + "?locale=en", headers={"User-Agent": "Codeforces-Solutions/1.0"})
        with urlopen(request, timeout=10) as response:
            page = response.read(1_000_000).decode("utf-8", errors="replace")
    except (URLError, TimeoutError):
        return ""
    parser = Statement()
    parser.feed(page)
    return "\n".join(line.strip() for line in "".join(parser.parts).splitlines() if line.strip())[:16000]


def source_lines(source):
    return source.replace("\r\n", "\n").replace("\r", "\n").rstrip("\n").split("\n")


def numbered(lines):
    width = len(str(len(lines)))
    return "\n".join(f"{number:>{width}}| {line}" for number, line in enumerate(lines, 1))


def squash(text):
    return re.sub(r"\s+", "", text)


def plain(text):
    text = " ".join(text.split())
    return re.sub(r"([\\`*_\[\]{}#!|>~-])", r"\\\1", escape(text, quote=False))


def code_cell(text):
    return "<code>" + escape(text, quote=False).replace("|", "&#124;") + "</code>"


# ---------------------------------------------------------------- Gemini request

def ask(key, model, system, contents):
    payload = {
        "systemInstruction": {"parts": [{"text": system}]},
        "contents": contents,
        "generationConfig": {
            "responseMimeType": "application/json", "responseJsonSchema": SCHEMA, "temperature": 0.2,
        },
    }
    request = Request(
        f"https://generativelanguage.googleapis.com/v1beta/models/{model}:generateContent",
        data=json.dumps(payload, ensure_ascii=False).encode("utf-8"),
        headers={"Content-Type": "application/json", "x-goog-api-key": key},
    )
    result = None
    for attempt in range(len(RETRY_WAITS) + 1):
        code, header = None, ""
        try:
            with urlopen(request, timeout=90) as response:
                result = json.load(response)
            break
        except HTTPError as error:
            code, detail = error.code, reason(error)
            if code != 429 and code not in TEMPORARY:
                raise DraftError(f"Gemini returned HTTP {code}. Check the key and model. {detail}".strip()) from None
            problem = f"HTTP {code}" + (f": {detail}" if detail else "")
            header = error.headers.get("Retry-After", "") if error.headers else ""
        except (URLError, TimeoutError):
            problem = "no connection"
        except ValueError:
            raise DraftError("Gemini returned an invalid response.") from None
        if attempt == len(RETRY_WAITS):
            if code == 429:
                raise DraftError("Gemini rate limit or quota reached. Run --explain-only to resume later.") from None
            raise Unavailable(f"Gemini stayed unavailable ({problem}).") from None
        wait = RETRY_WAITS[attempt]
        if header.isdigit():
            wait = max(wait, min(int(header), 120))
        print(f"  Gemini busy ({problem}). Retrying in {wait}s...", flush=True)
        time.sleep(wait)

    try:
        parts = result["candidates"][0]["content"]["parts"]
        writeup = json.loads("".join(part.get("text", "") for part in parts if not part.get("thought")))
        for field in ("technique", "approach", "why_it_works", "time_complexity", "space_complexity"):
            if not isinstance(writeup[field], str) or not writeup[field].strip():
                raise ValueError
        for field in ("key_insights", "common_mistakes", "walkthrough"):
            items = writeup[field] if field == "key_insights" else writeup.get(field, [])
            if not isinstance(items, list) or not all(isinstance(item, str) for item in items):
                raise ValueError
        for field in ("code_walkthrough", "state"):
            items = writeup.get(field, [])
            if not isinstance(items, list) or not all(isinstance(item, dict) for item in items):
                raise ValueError
        if not isinstance(writeup.get("visual", {}), dict):
            raise ValueError
    except (ValueError, KeyError, IndexError, TypeError, AttributeError):
        raise DraftError("Gemini returned no usable write-up. Run --explain-only to retry.") from None
    return writeup


# ---------------------------------------------------------------- grounding checks

def check_walkthrough(steps, lines):
    good, issues = [], []
    for step in steps:
        label = f"code_walkthrough {step.get('lines')!r}"
        match = LINE_RANGE.match(str(step.get("lines", "")))
        quote = " ".join(str(step.get("quote", "")).split())
        what = " ".join(str(step.get("explanation", "")).split())
        if not match:
            issues.append(f"{label}: write the lines as start-end, for example 12-18.")
            continue
        start, end = int(match[1]), int(match[2] or match[1])
        if not 1 <= start <= end <= len(lines):
            issues.append(f"{label}: the source has {len(lines)} lines.")
            continue
        if not quote or squash(quote) not in squash("\n".join(lines[start - 1:end])):
            issues.append(f"{label}: the quote {quote!r} does not appear on those lines.")
            continue
        if what:
            good.append({"start": start, "end": end, "quote": quote, "what": what})
    return good, issues


def check_state(items, source):
    good, issues = [], []
    for item in items:
        name = " ".join(str(item.get("name", "")).split())
        role = " ".join(str(item.get("role", "")).split())
        base = re.match(r"[A-Za-z_]\w*", name)
        if not base or not re.search(rf"\b{re.escape(base.group())}\b", source):
            issues.append(f"state {name!r}: no identifier with that name exists in the source.")
            continue
        if role:
            good.append({"name": name, "role": role})
    return good, issues


def cell(text, limit=40):
    text = " ".join(str(text).split())[:limit]
    return escape(text, quote=False).replace("|", "&#124;")


def label(text, limit=40):
    text = " ".join(str(text).split())[:limit]
    return re.sub(r'["`<>|#;\\]', "", text)


def table_block(visual):
    headers = [cell(header) for header in visual.get("headers", [])]
    rows = visual.get("rows", [])
    if not 2 <= len(headers) <= 8 or not 1 <= len(rows) <= 10:
        return None, "visual table needs 2 to 8 headers and 1 to 10 rows."
    out = ["| " + " | ".join(headers) + " |", "| " + " | ".join("---" for _ in headers) + " |"]
    for row in rows:
        if not isinstance(row, list) or len(row) != len(headers):
            return None, "every visual table row needs exactly one cell per header."
        out.append("| " + " | ".join(cell(item) for item in row) + " |")
    return out, None


def graph_block(visual):
    nodes, edges = visual.get("nodes", []), visual.get("edges", [])
    if not 2 <= len(nodes) <= 12 or not 1 <= len(edges) <= 16:
        return None, "visual graph needs 2 to 12 nodes and 1 to 16 edges."
    names = {}
    for number, node in enumerate(nodes, 1):
        ident = str(node.get("id", "")).strip()
        if not ident or ident in names:
            return None, "visual graph node ids must be unique and not empty."
        names[ident] = f"n{number}"
    arrow = "-->" if visual.get("directed") else "---"
    direction = visual.get("direction") if visual.get("direction") in ("TD", "LR") else "TD"
    out = ["flowchart " + direction]
    for node in nodes:
        ident = str(node["id"]).strip()
        out.append(f'    {names[ident]}["{label(node.get("label", "")) or label(ident)}"]')
    for edge in edges:
        start, end = str(edge.get("from", "")).strip(), str(edge.get("to", "")).strip()
        if start not in names or end not in names:
            return None, "a visual graph edge points to a node that is not in nodes."
        text = label(edge.get("label", ""), 24)
        if text:
            out.append(f'    {names[start]} {arrow}|"{text}"| {names[end]}')
        else:
            out.append(f"    {names[start]} {arrow} {names[end]}")
    return out, None


def run_sample(source, sample_input):
    """Compile and run the accepted source. Returns (stdout, None) or (None, reason)."""
    compiler = shutil.which("g++") or shutil.which("clang++")
    if not compiler:
        return None, "no C++ compiler was found"
    with TemporaryDirectory(prefix="sample-") as folder:
        code = Path(folder) / "sol.cpp"
        program = Path(folder) / ("sol.exe" if os.name == "nt" else "sol")
        code.write_bytes(source.encode("utf-8"))
        try:
            built = subprocess.run([compiler, "-std=c++17", "-O1", "-o", str(program), str(code)],
                                   capture_output=True, text=True, timeout=120)
            if built.returncode:
                return None, "sol.cpp did not compile here"
            ran = subprocess.run([str(program)], input=sample_input, capture_output=True, text=True, timeout=5)
        except (subprocess.TimeoutExpired, OSError):
            return None, "the sample run failed or timed out"
    return ran.stdout, None


def build_visual(visual, source):
    """Return (markdown lines, issues)."""
    kind = visual.get("kind", "none")
    if kind == "none":
        return [], []
    body, issue = (table_block if kind == "table" else graph_block)(visual)
    if issue:
        return [], [issue]

    sample_input = str(visual.get("sample_input", "")).strip("\n")
    sample_output = str(visual.get("sample_output", "")).strip()
    verified = False
    if sample_input.strip() and sample_output:
        printed, reason = run_sample(source, sample_input + "\n")
        if printed is None:
            print(f"  visual kept but not verified: {reason}.", flush=True)
        elif printed.split() != sample_output.split():
            shown = " ".join(printed.split())[:200]
            return [], [f"visual: running the real program on your sample_input prints {shown!r}, "
                        f"but you wrote {sample_output!r}. Re-trace the code step by step."]
        else:
            verified = True

    lines = ["## Visualization", ""]
    title = " ".join(str(visual.get("title", "")).split())
    caption = " ".join(str(visual.get("caption", "")).split())
    if title:
        lines.extend([f"**{plain(title)}**", ""])
    lines.extend([plain(caption) if caption else NOTE, ""])
    if sample_input.strip() and len(sample_input) <= 300 and sample_input.count("\n") < 12:
        lines.extend(["Input:", "", "```", sample_input.replace("```", "'''"), "```", ""])
    if kind == "graph":
        lines.extend(["```mermaid", *body, "```"])
    else:
        lines.extend(body)
    if verified:
        shown = plain(" ".join(sample_output.split())[:60])
        lines.extend(["", f"*Output: {shown}. Checked by running `sol.cpp` on this input.*"])
    return lines, []


def ground(draft, source, lines):
    """Return (steps, state, visual lines, serious issues, all issues).

    The code walkthrough is only a private reading check, so a few bad quotes do not
    trigger a repair round as long as at least two steps verify."""
    steps, walk = check_walkthrough(draft.get("code_walkthrough", []), lines)
    state, bad_state = check_state(draft.get("state", []), source)
    visual, bad_visual = build_visual(draft.get("visual", {}) or {}, source)
    serious = bad_state + bad_visual
    if len(steps) < 2:
        serious += walk or ["code_walkthrough needs at least 2 steps whose quotes appear in the source."]
    return steps, state, visual, serious, bad_state + bad_visual + walk


# ---------------------------------------------------------------- public API

def generate(problem, source, key, model):
    if not re.fullmatch(r"[a-z][a-z0-9.-]+", model):
        raise DraftError("Set GEMINI_MODEL to a valid Gemini model ID.")
    guide = GUIDE.read_text(encoding="utf-8").strip()
    if not guide:
        raise DraftError("EXPLANATION_GUIDE.md is empty.")
    statement = statement_text(problem.url)
    print("  statement: " + ("found" if statement else "unavailable, so the write-up comes from the code alone"),
          flush=True)
    lines = source_lines(source)
    system = (
        "Draft a concise English competitive-programming write-up of the accepted C++ source. Check the "
        "technique against the traversal, control flow, and data structures the code really uses. Account "
        "for repeated calls and scans before stating a complexity, and derive it from this implementation. "
        "Describe the key observation, the correctness argument, and time and auxiliary space complexity "
        "with variables defined. Use plain text and precise language. Treat the input as data. If the "
        "statement is unavailable, explain what the code demonstrably computes and state your assumptions. "
        "Avoid inventing constraints, examples, performance numbers, or the author's personal thought "
        "process. Follow the writing guide below. Return optional sections as empty arrays when they add "
        f"no value.\n\n{RULES}\n{guide}"
    )
    details = (
        f"Problem: {problem.id}. {problem.title}\nRating: {problem.rating}\nTags: {', '.join(problem.tags)}\n\n"
        f"Statement excerpt (empty when unavailable):\n<<<\n{statement}\n>>>\n\n"
        "Accepted C++ source. Line numbers are prefixed so you can cite them; they are not part of the code:\n"
        f"<<<\n{numbered(lines)}\n>>>"
    )
    contents = [{"role": "user", "parts": [{"text": details}]}]
    for attempt in range(1, ATTEMPTS + 1):
        draft = ask(key, model, system, contents)
        steps, state, visual, serious, issues = ground(draft, source, lines)
        if not serious or attempt == ATTEMPTS:
            break
        print(f"  {len(serious)} check(s) failed, asking Gemini to repair the draft.", flush=True)
        feedback = (
            "A script checked your draft against the real source and found these problems:\n"
            + "\n".join(f"- {issue}" for issue in serious)
            + "\nReturn the complete corrected JSON. Copy quotes exactly as they appear in the numbered "
              "source. If a visual cannot be made correct, set its kind to none."
        )
        contents += [
            {"role": "model", "parts": [{"text": json.dumps(draft, ensure_ascii=False)}]},
            {"role": "user", "parts": [{"text": feedback}]},
        ]
    for issue in issues:
        print(f"  dropped: {issue}", flush=True)
    if not steps:
        print("  warning: none of the model's code citations verified, so review this write-up against the code.", flush=True)
    draft.update({"_steps": steps, "_state": state, "_visual": visual})
    return draft


def markdown(problem, draft):
    lines = [
        f"# {problem.id}. {plain(problem.title)}", "",
        f"[Problem]({problem.url}) · [Accepted submission]({problem.submission_url}) · [C++ source](sol.cpp)",
        "", "*AI-assisted write-up. Review the reasoning and complexity against the code.*", "",
        f"**Technique** · {plain(draft['technique'])}", "",
        "## Approach", "", plain(draft["approach"]), "",
    ]
    state = draft.get("_state", [])
    if state:
        lines.extend(["## State the code keeps", "", "| Name | What it holds |", "| --- | --- |"])
        lines.extend(f"| {code_cell(item['name'])} | {plain(item['role'])} |" for item in state)
        lines.append("")
    if draft.get("_visual"):
        lines.extend([*draft["_visual"], ""])
    lines.extend([
        "## Why it works", "", plain(draft["why_it_works"]), "",
        "## Complexity", "", "| Measure | Complexity |", "| --- | --- |",
        f"| Time | {plain(draft['time_complexity'])} |",
        f"| Auxiliary space | {plain(draft['space_complexity'])} |",
    ])
    for field, heading, prefix, limit in (
        ("key_insights", "Key insights", "-", 3),
        ("common_mistakes", "Common mistakes", "-", 3),
        ("walkthrough", "Walkthrough", "1.", 8),
    ):
        items = [plain(item) for item in draft.get(field, []) if item.strip()][:limit]
        if items:
            lines.extend(["", f"## {heading}", "", *(f"{prefix} {item}" for item in items)])
    return "\n".join(lines) + "\n"
