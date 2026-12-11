# 4A. Watermelon

[Problem](https://codeforces.com/contest/4/problem/A) · [Accepted submission](https://codeforces.com/contest/4/submission/208459581) · [C++ source](sol.cpp)

**Technique** · Parity check with a minimum weight

## Approach

Read the total weight and check two conditions. The weight must be even and greater than two. Print YES exactly when both checks pass.

## Why it works

Two positive even weights have an even sum and together weigh at least four. Every even total of at least four can be split by assigning two to one piece and the remainder to the other.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(1). |
| Auxiliary space | O(1). |

## Key insights

- The even total 2 still fails because one piece would have to be empty.
