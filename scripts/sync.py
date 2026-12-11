"""Update the local Codeforces solution archive."""

import argparse
from collections import defaultdict
from dataclasses import asdict
from html import escape
import json
import os
from pathlib import Path
import re
import sys
import time
from tempfile import NamedTemporaryFile, TemporaryDirectory

from codeforces import CodeforcesError, Problem, accepted_submissions, contest_names
from generate_explanations import DEFAULT_MODEL, DraftError, Unavailable, generate, markdown, plain

ROOT = Path(__file__).resolve().parents[1]
LIBRARY = ROOT / "solutions"
TOPICS = ROOT / "by-topic"
PAUSE_SECONDS = 6
PROBLEMS_SHOWN = 50   # problem-index rows visible before the "show more" arrow
CONTESTS_SHOWN = 25   # contest-index rows visible before the "show more" arrow
HARDEST_FIRST = True  # problem index and topic pages list the highest ratings first
MARKERS = {name: (f"<!-- {name}:START -->", f"<!-- {name}:END -->")
           for name in ("BADGES", "PROBLEMS", "CONTESTS", "TOPICS")}


def setting(name, config, default=""):
    return os.environ.get(name, config.get(name, default)).strip()


def read_config():
    config = {}
    path = ROOT / ".env"
    if path.exists():
        for number, line in enumerate(path.read_text(encoding="utf-8-sig").splitlines(), 1):
            line = line.strip()
            if not line or line.startswith("#"):
                continue
            name, separator, value = line.partition("=")
            if not separator:
                raise ValueError(f"Expected NAME=value on line {number} of .env.")
            config[name.strip()] = value.strip()
    return config


def require(config, *names):
    values = [setting(name, config) for name in names]
    missing = [name for name, value in zip(names, values) if not value]
    if missing:
        raise ValueError(f"Set {', '.join(missing)} in .env or your environment.")
    return values


def atomic_text(path, text):
    with NamedTemporaryFile(dir=path.parent, prefix=f".{path.name}-", mode="wb", delete=False) as temporary:
        temp = Path(temporary.name)
        try:
            temporary.write(text.encode("utf-8"))
            temporary.close()
            temp.replace(path)
        finally:
            temp.unlink(missing_ok=True)


def problem_folder(problem):
    return LIBRARY / str(problem.contest) / problem.index


def migrate_problems():
    for path in sorted(LIBRARY.glob("*/problem.json")):
        if path.parent.name.startswith("."):
            continue
        problem = Problem(**json.loads(path.read_text(encoding="utf-8")))
        source = path.parent
        destination = problem_folder(problem)
        if source.name != problem.id or destination.exists():
            raise ValueError(f"Could not move {source.name} to its contest folder.")
        destination.parent.mkdir(exist_ok=True)
        source.rename(destination)


def rating_of(problem):
    return problem.rating if problem.rating is not None else "Unrated"


def contest_name(contest):
    metadata = LIBRARY / str(contest) / "contest.json"
    if metadata.is_file():
        return json.loads(metadata.read_text(encoding="utf-8"))["name"]
    return f"Contest {contest}"


def slug(topic):
    return re.sub(r"[^a-z0-9]+", "-", topic.casefold()).strip("-") or "untagged"


def table_row(label, value):
    return f"  <tr><td><b>{label}</b></td><td>{value}</td></tr>"


def update_problem_readme(problem, folder):
    path = folder / "README.md"
    tags = escape(", ".join(problem.tags)) or "—"
    files = ["| File | Description |", "|------|-------------|"]
    if (folder / "explanation.md").is_file():
        files.append("| [`explanation.md`](explanation.md) | Approach & analysis |")
    else:
        files.append("| `explanation.md` | Write-up pending |")
    files.append("| [`sol.cpp`](sol.cpp) | Accepted C++ solution |")

    lines = [
        f"# {problem.id}. {plain(problem.title)}", "",
        "<table>",
        table_row("Platform", '<a href="https://codeforces.com">Codeforces</a>'),
        table_row("Contest", f'<a href="{problem.contest_url}">{escape(contest_name(problem.contest))}</a>'),
        table_row("Problem", f'<a href="{problem.url}">{problem.id}</a>'),
        table_row("Rating", escape(str(rating_of(problem)))),
        table_row("Tags", tags),
        table_row("Submission", f'<a href="{problem.submission_url}">#{problem.submission}</a>'),
        "</table>", "",
        "---", "",
        "## 📄 Files", "",
        *files, "",
        "---", "",
        '<sub>Part of <a href="../../../README.md">Codeforces Solutions</a> — '
        f'<a href="../README.md">{escape(contest_name(problem.contest))}</a></sub>',
    ]
    updated = "\n".join(lines) + "\n"
    if not path.exists() or path.read_text(encoding="utf-8") != updated:
        atomic_text(path, updated)


def archive(problem, source):
    folder = problem_folder(problem)
    if folder.exists() or folder.is_symlink():
        return False
    folder.parent.mkdir(exist_ok=True)
    with TemporaryDirectory(dir=folder.parent, prefix=".import-") as temporary:
        staged = Path(temporary) / problem.index
        staged.mkdir()
        (staged / "sol.cpp").write_bytes(source.encode("utf-8"))
        (staged / "problem.json").write_text(
            json.dumps(asdict(problem), indent=2, ensure_ascii=False) + "\n", encoding="utf-8", newline="\n",
        )
        update_problem_readme(problem, staged)
        try:
            staged.rename(folder)
        except OSError:
            if folder.exists():
                return False
            raise
    return True


def import_submissions(handle, key, secret, limit):
    imported = 0
    missing = {}
    for problem, source in accepted_submissions(handle, key, secret):
        if problem_folder(problem).exists():
            continue
        if not source or not source.strip():
            missing[problem.id] = problem
            continue
        if archive(problem, source):
            missing.pop(problem.id, None)
            imported += 1
            print(f"Imported {problem.id} · {problem.title}", flush=True)
        if limit is not None and imported >= limit:
            break
    missing = [problem for problem in missing.values() if not problem_folder(problem).exists()]
    print(f"Imported {imported} new solution(s).")
    if missing:
        print(f"Codeforces omitted source for {len(missing)} accepted problem(s) scanned.", file=sys.stderr)
        if not imported:
            raise CodeforcesError("Check that your signed API key belongs to the requested handle.")


def saved_problems():
    problems = []
    for metadata in sorted(LIBRARY.glob("[0-9]*/*/problem.json")):
        if metadata.parent.name.startswith("."):
            continue
        problem = Problem(**json.loads(metadata.read_text(encoding="utf-8")))
        if problem_folder(problem) != metadata.parent or not (metadata.parent / "sol.cpp").is_file():
            raise ValueError(f"Incomplete or misplaced archive entry at {metadata.relative_to(ROOT)}.")
        problems.append(problem)
    return problems


def write_explanations(problems, key, model, limit, redo=None):
    ordered = sorted(problems, key=lambda item: item.submission, reverse=True)
    if redo:
        wanted = {name.casefold() for name in redo}
        pending = [problem for problem in ordered if "all" in wanted or problem.id.casefold() in wanted]
        unknown = wanted - {"all"} - {problem.id.casefold() for problem in pending}
        if unknown:
            raise ValueError(f"No saved problem matches: {', '.join(sorted(unknown))}.")
    else:
        pending = [problem for problem in ordered if not (problem_folder(problem) / "explanation.md").exists()]
        pending = pending[:limit]
    count, skipped, in_a_row = 0, [], 0
    for position, problem in enumerate(pending):
        folder = problem_folder(problem)
        if position:
            time.sleep(PAUSE_SECONDS)  # stay under Gemini's requests-per-minute limit
        print(f"Drafting {problem.id} · {problem.title}", flush=True)
        try:
            draft = generate(problem, (folder / "sol.cpp").read_text(encoding="utf-8"), key, model)
        except Unavailable as error:
            skipped.append(problem.id)
            in_a_row += 1
            print(f"  Skipped for now. {error}", flush=True)
            if in_a_row == 3:
                raise DraftError("Gemini was unavailable for 3 problems in a row. Try again in a few minutes.") from None
            continue
        in_a_row = 0
        destination = folder / "explanation.md"
        if redo or not destination.exists():
            atomic_text(destination, markdown(problem, draft))
            count += 1
    print(f"Generated {count} write-up(s).")
    if skipped:
        print(f"Skipped {len(skipped)} after Gemini errors: {', '.join(skipped)}. Run the same command again to retry.")


def update_topic_index(problems):
    topics = defaultdict(list)
    for problem in problems:
        for tag in dict.fromkeys(problem.tags or ("Untagged",)):
            topics[tag].append(problem)
    ordered = sorted(topics.items(), key=lambda item: (item[0] == "Untagged", item[0].casefold()))

    TOPICS.mkdir(exist_ok=True)
    index = [
        "# Browse by Topic", "",
        "Problems from [Codeforces Solutions](../README.md) grouped by Codeforces tag. "
        "A problem can appear under more than one topic.", "",
        "| Topic | Solved |", "| --- | ---: |",
    ]
    for topic, entries in ordered:
        index.append(f"| [{plain(topic)}]({slug(topic)}/README.md) | {len(entries)} |")
    if not topics:
        index.append("| — | 0 |")
    index.extend(["", "---", "", "<sub>Part of <a href=\"../README.md\">Codeforces Solutions</a></sub>"])
    write_if_changed(TOPICS / "README.md", "\n".join(index) + "\n")

    for topic, entries in ordered:
        page = [
            f"# {plain(topic)}", "",
            f"Solved problems tagged `{escape(topic)}`, from [Codeforces Solutions](../../README.md).", "",
            "| # | Problem | Rating | Tags |", "| --- | --- | ---: | --- |",
        ]
        for problem in entries:
            tags = plain(", ".join(problem.tags)) or "—"
            page.append(
                f"| [{problem.id}](../../solutions/{problem.contest}/{problem.index}/README.md) "
                f"| {plain(problem.title)} | {rating_of(problem)} | {tags} |"
            )
        page.extend(["", "---", "", "<sub>Part of <a href=\"../README.md\">Browse by Topic</a></sub>"])
        folder = TOPICS / slug(topic)
        folder.mkdir(exist_ok=True)
        write_if_changed(folder / "README.md", "\n".join(page) + "\n")

    legacy = LIBRARY / "by-topic.md"
    if legacy.is_file():
        legacy.unlink()
    return ordered


def write_if_changed(path, content):
    if not path.exists() or path.read_text(encoding="utf-8") != content:
        atomic_text(path, content)


def replace_section(text, name, content):
    start, end = MARKERS[name]
    before, first, tail = text.partition(start)
    _, last, after = tail.partition(end)
    if not first or not last:
        raise ValueError(f"The root README is missing the {name} index marker.")
    return f"{before}{start}\n\n{content}\n\n{end}{after}"


def fetch_contest_titles(problems):
    missing = {problem.contest for problem in problems
               if not (LIBRARY / str(problem.contest) / "contest.json").is_file()}
    for gym in (False, True):
        ids = {contest for contest in missing if (contest >= 100000) == gym}
        if not ids:
            continue
        time.sleep(2.1)
        try:
            names = contest_names(gym)
        except CodeforcesError as error:
            print(f"{error} Using contest IDs for now.", file=sys.stderr)
            continue
        for contest in sorted(ids & names.keys()):
            path = LIBRARY / str(contest) / "contest.json"
            atomic_text(path, json.dumps({"name": names[contest]}, ensure_ascii=False) + "\n")


def update_contest_readme(contest, problems):
    folder = LIBRARY / str(contest)
    name = contest_name(contest)
    rows = []
    writeups = 0
    for problem in sorted(problems, key=lambda item: item.index):
        location = problem_folder(problem)
        update_problem_readme(problem, location)
        has_writeup = (location / "explanation.md").is_file()
        writeups += has_writeup
        index = problem.index
        tags = plain(", ".join(problem.tags)) or "—"
        explanation = f"[Read]({index}/explanation.md)" if has_writeup else "Pending"
        rows.append(
            f"| {index} | [{plain(problem.title)}]({index}/README.md) | {rating_of(problem)} | "
            f"{tags} | [Code]({index}/sol.cpp) | {explanation} |"
        )
    lines = [
        f"# {plain(name)}", "",
        "<table>",
        table_row("Platform", '<a href="https://codeforces.com">Codeforces</a>'),
        table_row("Contest", f'<a href="{problems[0].contest_url}">#{contest}</a>'),
        table_row("Solved", str(len(problems))),
        table_row("Write-ups", str(writeups)),
        "</table>", "",
        "---", "",
        "## 🧩 Problems", "",
        "| # | Problem | Rating | Topics | C++ | Write-up |",
        "| --- | --- | ---: | --- | --- | --- |",
        *rows, "",
        "---", "",
        '<sub>Part of <a href="../../README.md">Codeforces Solutions</a> — '
        '<a href="../../README.md#-browse-by-contest">back to the contest index</a></sub>',
    ]
    write_if_changed(folder / "README.md", "\n".join(lines) + "\n")
    return name, writeups


def badge(label, value, color):
    escaped = label.replace("-", "--").replace(" ", "%20")
    return f"![{label}](https://img.shields.io/badge/{escaped}-{value}-{color})"


def collapsed(head, rows, shown, noun):
    """A table whose first `shown` rows are visible and whose remaining rows sit behind GitHub's arrow."""
    if len(rows) <= shown:
        return "\n".join([*head, *rows])
    rest = len(rows) - shown
    plural = "" if rest == 1 else "s"
    return "\n".join([
        *head, *rows[:shown], "",
        "<details>", f"<summary><b>Show {rest} more {noun}{plural}</b></summary>", "",
        *head, *rows[shown:], "",
        "</details>",
    ])


def update_readme(problems):
    sign = -1 if HARDEST_FIRST else 1
    problems = sorted(problems, key=lambda item: (item.rating is None, sign * (item.rating or 0), item.contest, item.index))
    grouped = defaultdict(list)
    for problem in problems:
        grouped[problem.contest].append(problem)

    contest_head = ["| Contest | Round | Solved | Write-ups |", "| ---: | --- | ---: | ---: |"]
    contest_rows = []
    writeups = 0
    for contest, entries in sorted(grouped.items(), reverse=True):
        name, total = update_contest_readme(contest, entries)
        writeups += total
        contest_rows.append(f"| {contest} | [{plain(name)}](solutions/{contest}/README.md) | {len(entries)} | {total} |")

    problem_head = ["| # | Problem | Rating | Topics |", "| --- | --- | ---: | --- |"]
    problem_rows = []
    for problem in problems:
        tags = plain(", ".join(problem.tags)) or "—"
        problem_rows.append(
            f"| [{problem.id}](solutions/{problem.contest}/{problem.index}/README.md) "
            f"| {plain(problem.title)} | {rating_of(problem)} | {tags} |"
        )

    topics = update_topic_index(problems)
    topic_rows = ["| Topic | Solved |", "| --- | ---: |"]
    topic_rows += [f"| [{plain(topic)}](by-topic/{slug(topic)}/README.md) | {len(entries)} |" for topic, entries in topics]

    sections = {
        "BADGES": "\n".join([
            badge("problems solved", len(problems), "brightgreen"),
            badge("contests", len(grouped), "orange"),
            badge("write-ups", writeups, "purple"),
            badge("language", "C%2B%2B", "blue"),
            badge("platform", "Codeforces", "1f8acb"),
        ]),
        "PROBLEMS": collapsed(problem_head, problem_rows, PROBLEMS_SHOWN, "problem") if problems else "No problems imported yet.",
        "CONTESTS": collapsed(contest_head, contest_rows, CONTESTS_SHOWN, "contest") if grouped else "No contests imported yet.",
        "TOPICS": "\n".join(topic_rows) if topics else "Topics will appear after the first import.",
    }
    readme = ROOT / "README.md"
    previous = readme.read_text(encoding="utf-8")
    updated = previous
    for name, content in sections.items():
        updated = replace_section(updated, name, content)
    write_if_changed(readme, updated)


def arguments():
    parser = argparse.ArgumentParser(description=__doc__)
    modes = parser.add_mutually_exclusive_group()
    modes.add_argument("--import-only", action="store_true", help="Fetch C++ solutions without calling Gemini")
    modes.add_argument("--explain-only", action="store_true", help="Draft write-ups for already imported solutions")
    modes.add_argument("--index-only", action="store_true", help="Refresh the indexes and problem READMEs from local files")
    parser.add_argument("--redo", nargs="+", metavar="ID",
                        help="Regenerate the write-ups of these problems (for example 862B 1433D), or 'all'; "
                             "existing explanation.md files are overwritten")
    limits = parser.add_mutually_exclusive_group()
    limits.add_argument("--limit", type=int, default=10, help="Maximum per stage (default: 10)")
    limits.add_argument("--all", action="store_true", help="Process all available problems")
    args = parser.parse_args()
    if not args.all and args.limit < 1:
        parser.error("--limit must be at least 1")
    if args.redo:
        if args.import_only or args.index_only:
            parser.error("--redo cannot be combined with --import-only or --index-only")
        args.explain_only = True
    return args


def main():
    args = arguments()
    limit = None if args.all else args.limit
    try:
        LIBRARY.mkdir(exist_ok=True)
        migrate_problems()
        if not args.index_only:
            config = read_config()
            gemini_key = require(config, "GEMINI_API_KEY")[0] if not args.import_only else None
            gemini_model = setting("GEMINI_MODEL", config, DEFAULT_MODEL)
            codeforces_keys = require(config, "CF_HANDLE", "CF_API_KEY", "CF_API_SECRET") if not args.explain_only else None
            try:
                if codeforces_keys is not None:
                    import_submissions(*codeforces_keys, limit)
                    fetch_contest_titles(saved_problems())
                if gemini_key:
                    write_explanations(saved_problems(), gemini_key, gemini_model, limit, args.redo)
            finally:
                update_readme(saved_problems())
        else:
            update_readme(saved_problems())
    except (CodeforcesError, DraftError, OSError, ValueError, KeyboardInterrupt) as error:
        print(f"Sync stopped. {error}" if str(error) else "Sync interrupted.", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
