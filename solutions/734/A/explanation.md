# 734A. Anton and Danik

[Problem](https://codeforces.com/contest/734/problem/A) · [Accepted submission](https://codeforces.com/contest/734/submission/209190647) · [C++ source](sol.cpp)

**Technique** · Count one winner and derive the other total

## Approach

Count how many of the recorded games Danik won. The input has only Anton and Danik wins, so Anton’s count is the total number of games minus Danik’s count. Compare the two totals to choose the output.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [11](sol.cpp#L11) | <code>if(DorA[i]=='D')d++;</code> | Increments Danik's count for each D. |

## Why it works

Every game contributes to exactly one player’s count. The larger count decides the winner, and equality produces Friendship.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n) for n game results. |
| Auxiliary space | O(n) for the result string, with O(1) extra counters. |

## Key insights

- Counting one of two mutually exclusive outcomes is sufficient.
