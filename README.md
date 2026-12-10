<div align="center">

# Codeforces Solutions

**My accepted C++ solutions to [Codeforces](https://codeforces.com/) problems**

<!-- SUMMARY:START -->

**Contests:** 5 · **Problems solved:** 5 · **Write-ups:** 5

<!-- SUMMARY:END -->

[Contest index](#contest-index) · [Browse by topic](solutions/by-topic.md) · [How it updates](#updating-the-archive)

</div>

---

## About

This is my Codeforces practice archive. Open a contest to see the problems I’ve solved in that round. Each problem page has:

- A link to the original statement and accepted submission.
- The accepted C++ source in `sol.cpp`.
- An English write-up with the technique, reasoning, and complexity once drafted.

---

## Contest Index

Open a round to browse its problems by problem letter. The solved and write-up counts reflect this archive.

<!-- CONTESTS:START -->

| Contest | Round | Solved | Write-ups |
| ---: | --- | ---: | ---: |
| 1676 | [Codeforces Round 790 (Div. 4)](solutions/1676/README.md) | 1 | 1 |
| 1433 | [Codeforces Round 677 (Div. 3)](solutions/1433/README.md) | 1 | 1 |
| 902 | [Codeforces Round 453 (Div. 2)](solutions/902/README.md) | 1 | 1 |
| 893 | [Educational Codeforces Round 33 (Rated for Div. 2)](solutions/893/README.md) | 1 | 1 |
| 862 | [Codeforces Round 435 (Div. 2)](solutions/862/README.md) | 1 | 1 |

<!-- CONTESTS:END -->

---

## Updating the archive

The importer uses Python 3.10 or newer and the standard library. Add your handle, Codeforces API key and secret, and Gemini key to the local `.env` file. If you cloned the repo and need the file, copy `.env.example` to `.env`. Git ignores `.env`. Environment variables can supply the same settings.

- [Create a Codeforces API key](https://codeforces.com/settings/api) for the account whose submissions you want to import.
- [Create a Gemini API key](https://aistudio.google.com/apikey) to generate write-ups.

From the repo folder, run a small first batch:

```sh
python3 scripts/sync.py --limit 5
```

On Windows, use `py` in place of `python3`.

| Option | What it does |
| --- | --- |
| `--limit N` | Imports up to N new solutions and drafts up to N pending write-ups. Defaults to 10 per stage. |
| `--all` | Processes the full submission history and all pending write-ups. |
| `--import-only` | Imports submissions using only Codeforces credentials. |
| `--explain-only` | Drafts pending write-ups using only the Gemini key. Use it to resume after an interrupted batch. |
| `--index-only` | Refreshes the problem and topic indexes and fills in missing problem READMEs using local files. |

The script saves the newest available accepted C++ submission for each new problem. Existing entries and edited write-ups are kept. Each [problem folder](solutions/README.md) contains its own `README.md`, the original `sol.cpp`, submission metadata, and an English `explanation.md` once generated.

Edit [EXPLANATION_GUIDE.md](EXPLANATION_GUIDE.md) to adjust Gemini’s writing instructions. The guide adapts the English style from the AiaSoft Solutions guide and supports optional common mistakes and sample walkthroughs. Gemini names the technique used in each solution. The topic index comes from official Codeforces tags. Changes to the guide apply to future drafts.

Gemini receives the guide, the C++ solution, public problem metadata, and the problem statement excerpt when available. The write-ups are marked as AI-assisted drafts so you can review them before publishing. The importer writes to this local checkout.
