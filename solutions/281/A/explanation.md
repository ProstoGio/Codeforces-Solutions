# 281A. Word Capitalization

[Problem](https://codeforces.com/contest/281/problem/A) · [Accepted submission](https://codeforces.com/contest/281/submission/209194782) · [C++ source](sol.cpp)

**Technique** · In\-place capitalization of the first character

## Approach

Read the nonempty input word. Convert just its first character with toupper. Print the resulting string with the remaining characters preserved.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [8](sol.cpp#L8) | <code>word[0]=char(toupper(word[0]));</code> | Updates only the leading character. |

## Why it works

The operation asks for a change only at position zero. Assigning that character’s uppercase form updates precisely that position, including the case where it is already uppercase.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n) for reading and printing a word of length n. |
| Auxiliary space | O(n) including the stored word, with O(1) additional working space. |

## Key insights

- Capitalizing every character would change letters the problem asks us to preserve.
