<div align="center">

# 🏁 Codeforces Solutions

**Clean, well-explained C++ solutions to [Codeforces](https://codeforces.com) problems**

<!-- BADGES:START -->

![problems solved](https://img.shields.io/badge/problems%20solved-5-brightgreen)
![contests](https://img.shields.io/badge/contests-5-orange)
![write-ups](https://img.shields.io/badge/write--ups-5-purple)
![language](https://img.shields.io/badge/language-C%2B%2B-blue)
![platform](https://img.shields.io/badge/platform-Codeforces-1f8acb)

<!-- BADGES:END -->

</div>

---

## 📖 About

This repository is my archive of accepted C++ solutions to **[Codeforces](https://codeforces.com)** problems, organized by contest.

Each problem includes:
- ✅ **Accepted C++ source** (`sol.cpp`)
- 📝 **Write-up** with the technique, approach, complexity, and key insights (`explanation.md`)
- 🔗 **Links** to the original statement and the accepted submission

> Looking for Codeforces solutions in C++? You're in the right place.

---

## 📋 Problem Index

Every solved problem, sorted from easiest to hardest by Codeforces rating.

<!-- PROBLEMS:START -->

| # | Problem | Rating | Topics |
| --- | --- | ---: | --- |
| [902B](solutions/902/B/README.md) | Coloring a Tree | 1200 | dfs and similar, dsu, greedy |
| [1433D](solutions/1433/D/README.md) | Districts Connection | 1200 | constructive algorithms, dfs and similar |
| [862B](solutions/862/B/README.md) | Mahmoud and Ehab and the bipartiteness | 1300 | dfs and similar, graphs, trees |
| [893C](solutions/893/C/README.md) | Rumor | 1300 | dfs and similar, graphs, greedy |
| [1676G](solutions/1676/G/README.md) | White\-Black Balanced Subtrees | 1300 | dfs and similar, dp, graphs, trees |

<!-- PROBLEMS:END -->

---

## 🏁 Browse by Contest

Open a round to see its problems by letter.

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

## 🔍 Browse by Topic

Topics use official Codeforces tags, and a problem can appear under more than one.

<!-- TOPICS:START -->

| Topic | Solved |
| --- | ---: |
| [constructive algorithms](by-topic/constructive-algorithms/README.md) | 1 |
| [dfs and similar](by-topic/dfs-and-similar/README.md) | 5 |
| [dp](by-topic/dp/README.md) | 1 |
| [dsu](by-topic/dsu/README.md) | 1 |
| [graphs](by-topic/graphs/README.md) | 3 |
| [greedy](by-topic/greedy/README.md) | 2 |
| [trees](by-topic/trees/README.md) | 2 |

<!-- TOPICS:END -->

---

## 📂 Repository Structure

```
codeforces-solutions/
├── solutions/
│   └── <contest-id>/
│       ├── README.md           ← contest overview: problems, ratings, topics
│       ├── contest.json        ← contest name
│       └── <letter>/
│           ├── README.md       ← summary: rating, tags, links
│           ├── sol.cpp         ← accepted C++ solution
│           ├── explanation.md  ← technique, approach, complexity, insights
│           └── problem.json    ← Codeforces metadata used for the indexes
├── by-topic/
│   ├── README.md               ← index of all topics
│   └── <tag>/
│       └── README.md           ← problems with that tag
├── scripts/                    ← sync tooling
└── README.md                   ← you are here
```

---

<details>
<summary><b>⚙️ Updating the archive</b></summary>

<br>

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

</details>

---

<div align="center">

*Solutions by [ProstoGio](https://github.com/ProstoGio) — competitive programming, C++, Codeforces*

</div>
