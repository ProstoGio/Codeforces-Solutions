# 327A. Flipping Game

[Problem](https://codeforces.com/contest/327/problem/A) · [Accepted submission](https://codeforces.com/contest/327/submission/357411701) · [C++ source](sol.cpp)

**Technique** · Exhaustive enumeration of flipped intervals

## Approach

Enumerate every pair of endpoints for a nonempty subarray. Copy the input, flip all bits inside that interval, and count the resulting ones. Keep the largest count across the trials.

## Why it works

Every allowed flip has exactly one pair of endpoints. The program simulates each candidate independently from the original array, so the largest simulated count is the optimum.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n³) for n bits. Each of O(n²) intervals requires a copy and a linear recount. |
| Auxiliary space | O(n) for the original array and one candidate copy. |

## Key insights

- The loops force one flip, so an all\-ones input loses at least one one.
