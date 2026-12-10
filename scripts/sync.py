"""Update the local Codeforces solution archive."""

import argparse
from collections import defaultdict
from dataclasses import asdict
import json
import os
from pathlib import Path
import sys
import time
from tempfile import NamedTemporaryFile, TemporaryDirectory

from codeforces import CodeforcesError, Problem, accepted_submissions, contest_names
from generate_explanations import DEFAULT_MODEL, DraftError, generate, markdown, plain

ROOT = Path(__file__).resolve().parents[1]
LIBRARY = ROOT / "solutions"
START = "<!-- CONTESTS:START -->"
END = "<!-- CONTESTS:END -->"
SUMMARY_START = "<!-- SUMMARY:START -->"
SUMMARY_END = "<!-- SUMMARY:END -->"
WRITEUP_START = "<!-- WRITEUP:START -->"
WRITEUP_END = "<!-- WRITEUP:END -->"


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


def update_problem_readme(problem, folder):
    path = folder / "README.md"
    if path.exists():
        previous = path.read_text(encoding="utf-8")
        before, start, tail = previous.partition(WRITEUP_START)
        _, end, after = tail.partition(WRITEUP_END)
        if not start or not end:
            return
        after = after.replace(
            "[Back to the problem index](../../README.md#problem-index)",
            "[Back to the contest](../README.md)",
        )
    else:
        previous = ""
        rating = problem.rating if problem.rating is not None else "Unrated"
        tags = plain(", ".join(problem.tags)) or "—"
        before = (
            f"# {problem.id}. {plain(problem.title)}\n\n"
            f"[Codeforces problem]({problem.url}) · [Accepted submission]({problem.submission_url})"
            " · [C++ solution](sol.cpp)\n\n"
            f"| Rating | Tags |\n| ---: | --- |\n| {rating} | {tags} |\n\n"
            "## Explanation\n\n"
        )
        start, end = WRITEUP_START, WRITEUP_END
        after = "\n\n[Back to the contest](../README.md)\n"

    status = "[Read the write-up](explanation.md)" if (folder / "explanation.md").is_file() else "Write-up pending."
    updated = f"{before}{start}\n\n{status}\n\n{end}{after}"
    if updated != previous:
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


def write_explanations(problems, key, model, limit):
    pending = [problem for problem in sorted(problems, key=lambda item: item.submission, reverse=True)
               if not (problem_folder(problem) / "explanation.md").exists()]
    count = 0
    for problem in pending[:limit]:
        folder = problem_folder(problem)
        print(f"Drafting {problem.id} · {problem.title}", flush=True)
        draft = generate(problem, (folder / "sol.cpp").read_text(encoding="utf-8"), key, model)
        destination = folder / "explanation.md"
        if not destination.exists():
            atomic_text(destination, markdown(problem, draft))
            count += 1
    print(f"Generated {count} write-up(s).")


def update_topic_index(problems):
    topics = defaultdict(list)
    for problem in problems:
        for tag in dict.fromkeys(problem.tags or ("Untagged",)):
            topics[tag].append(problem)

    lines = [
        "# Problems by topic", "",
        "[Contest index](../README.md#contest-index) · [Folder layout](README.md)", "",
        "Topics use Codeforces tags. Problems can appear under more than one topic.", "",
    ]
    for topic, entries in sorted(topics.items(), key=lambda item: (item[0] == "Untagged", item[0].casefold())):
        lines.extend([f"## {plain(topic)}", "", "| Problem | Rating |", "| --- | ---: |"])
        for problem in entries:
            rating = problem.rating if problem.rating is not None else "Unrated"
            lines.append(f"| [{problem.id}. {plain(problem.title)}]({problem.contest}/{problem.index}/README.md) | {rating} |")
        lines.append("")
    if not topics:
        lines.extend(["Topics will appear after the first import.", ""])

    path = LIBRARY / "by-topic.md"
    content = "\n".join(lines)
    if not path.exists() or path.read_text(encoding="utf-8") != content:
        atomic_text(path, content)


def replace_section(text, start, end, content):
    before, first, tail = text.partition(start)
    _, last, after = tail.partition(end)
    if not first or not last:
        raise ValueError("The root README is missing an index marker.")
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
    metadata = folder / "contest.json"
    name = json.loads(metadata.read_text(encoding="utf-8"))["name"] if metadata.is_file() else f"Contest {contest}"
    lines = [
        f"# {plain(name)}", "",
        f"[Codeforces contest]({problems[0].contest_url}) · [Back to the contest index](../../README.md#contest-index)",
        "", "## Problems", "",
        "| # | Problem | Rating | Topics | C++ | Write-up |",
        "| --- | --- | ---: | --- | --- | --- |",
    ]
    writeups = 0
    for problem in sorted(problems, key=lambda item: item.index):
        folder_for_problem = problem_folder(problem)
        update_problem_readme(problem, folder_for_problem)
        has_writeup = (folder_for_problem / "explanation.md").is_file()
        writeups += has_writeup
        index = problem.index
        rating = problem.rating if problem.rating is not None else "Unrated"
        tags = plain(", ".join(problem.tags)) or "—"
        explanation = f"[Read]({index}/explanation.md)" if has_writeup else "Pending"
        lines.append(
            f"| {index} | [{plain(problem.title)}]({index}/README.md) | {rating} | "
            f"{tags} | [Code]({index}/sol.cpp) | {explanation} |"
        )
    readme = folder / "README.md"
    content = "\n".join(lines) + "\n"
    if not readme.exists() or readme.read_text(encoding="utf-8") != content:
        atomic_text(readme, content)
    return name, writeups


def update_readme(problems):
    problems = sorted(problems, key=lambda item: (item.rating is None, item.rating or 0, item.contest, item.index))
    grouped = defaultdict(list)
    for problem in problems:
        grouped[problem.contest].append(problem)

    readme = ROOT / "README.md"
    previous = readme.read_text(encoding="utf-8")
    table = ["| Contest | Round | Solved | Write-ups |", "| ---: | --- | ---: | ---: |"]
    writeups = 0
    for contest, entries in sorted(grouped.items(), reverse=True):
        name, total = update_contest_readme(contest, entries)
        writeups += total
        table.append(f"| {contest} | [{plain(name)}](solutions/{contest}/README.md) | {len(entries)} | {total} |")
    summary = f"**Contests:** {len(grouped)} · **Problems solved:** {len(problems)} · **Write-ups:** {writeups}"
    index = "\n".join(table) if grouped else "No contests imported yet."
    updated = replace_section(previous, SUMMARY_START, SUMMARY_END, summary)
    updated = replace_section(updated, START, END, index)
    if updated != previous:
        atomic_text(readme, updated)
    update_topic_index(problems)


def arguments():
    parser = argparse.ArgumentParser(description=__doc__)
    modes = parser.add_mutually_exclusive_group()
    modes.add_argument("--import-only", action="store_true", help="Fetch C++ solutions without calling Gemini")
    modes.add_argument("--explain-only", action="store_true", help="Draft write-ups for already imported solutions")
    modes.add_argument("--index-only", action="store_true", help="Refresh the indexes and problem READMEs from local files")
    limits = parser.add_mutually_exclusive_group()
    limits.add_argument("--limit", type=int, default=10, help="Maximum per stage (default: 10)")
    limits.add_argument("--all", action="store_true", help="Process all available problems")
    args = parser.parse_args()
    if not args.all and args.limit < 1:
        parser.error("--limit must be at least 1")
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
                    write_explanations(saved_problems(), gemini_key, gemini_model, limit)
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
