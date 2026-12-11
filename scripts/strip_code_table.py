"""One-off cleanup: remove the line-by-line "How the code works" table from existing write-ups.

Run from the repository root:  python3 scripts/strip_code_table.py
It only edits explanation.md files that contain that section and is safe to run twice.
"""

from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
SECTION = re.compile(r"^## How the code works[ \t]*\r?\n.*?(?=^## |\Z)", re.MULTILINE | re.DOTALL)


def main():
    changed = 0
    files = sorted((ROOT / "solutions").glob("*/*/explanation.md"))
    for path in files:
        text = path.read_bytes().decode("utf-8")
        updated = SECTION.sub("", text)
        if updated == text:
            continue
        updated = updated.rstrip("\r\n") + ("\r\n" if "\r\n" in text else "\n")
        path.write_bytes(updated.encode("utf-8"))
        changed += 1
        print(f"cleaned {path.relative_to(ROOT)}")
    print(f"Checked {len(files)} write-up(s), cleaned {changed}.")


if __name__ == "__main__":
    main()
