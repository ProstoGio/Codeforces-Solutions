# 760B. Frodo and pillows

[Problem](https://codeforces.com/contest/760/problem/B) · [Accepted submission](https://codeforces.com/contest/760/submission/358055134) · [C++ source](sol.cpp)

**Technique** · Binary search on a feasible peak height

## Approach

Guess how many pillows Frodo receives. On each side, compute the minimum total by decreasing the count by one per position until it reaches one, then filling the rest with ones. Keep the highest guess whose required total fits the budget.

## Why it works

The descending profile is the smallest assignment consistent with Frodo’s count because adjacent counts can differ by at most one and each hobbit must receive a pillow. A larger peak raises or preserves every minimum, so feasibility changes monotonically and supports binary search.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(log m) for a budget of m pillows, with constant\-time arithmetic\-series evaluation per guess. |
| Auxiliary space | O(1). |

## Key insights

- The two sides can have different lengths, so the descending profile must be summed separately for each.
