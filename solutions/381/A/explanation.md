# 381A. Sereja and Dima

[Problem](https://codeforces.com/contest/381/problem/A) · [Accepted submission](https://codeforces.com/contest/381/submission/232775336) · [C++ source](sol.cpp)

**Technique** · Two\-pointer simulation of the players' moves

## Approach

Keep pointers to the two ends of the remaining row. On each turn, add the larger endpoint to the current player’s score and move that endpoint inward. Turn parity selects whose score gets the card.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [14](sol.cpp#L14) | <code>for(int m=0; m&lt;n; m++){</code> | Runs one turn per card, with parity deciding the player. |

## Why it works

After each move, the untouched cards remain one contiguous interval. The two pointers therefore always expose the legal choices, and selecting the larger endpoint reproduces the stated rules exactly.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n) for n cards. |
| Auxiliary space | O(n) for the stored cards, with O(1) extra scores and pointers. |

## Key insights

- The greedy choice is the players' rule, so this is a simulation of their moves.
