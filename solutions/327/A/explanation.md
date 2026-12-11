# 327A. Flipping Game

[Problem](https://codeforces.com/contest/327/problem/A) · [Accepted submission](https://codeforces.com/contest/327/submission/357411701) · [C++ source](sol.cpp)

**Technique** · Exhaustive enumeration of flipped intervals

## Approach

Enumerate every pair of endpoints for a nonempty subarray. Copy the input, flip all bits inside that interval, and count the resulting ones. Keep the largest count across the trials.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [16](sol.cpp#L16) | <code>vector&lt;int&gt; v=a;</code> | Starts each interval trial from a fresh copy. |

## Why it works

Every allowed flip has exactly one pair of endpoints. The program simulates each candidate independently from the original array, so the largest simulated count is the optimum.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n³) for n bits. Each of O(n²) intervals requires a copy and a linear recount. |
| Auxiliary space | O(n) for the original array and one candidate copy. |

## Key insights

- The loops force one flip, so an all\-ones input loses at least one one.
