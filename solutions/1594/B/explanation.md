# 1594B. Special Numbers

[Problem](https://codeforces.com/contest/1594/problem/B) · [Accepted submission](https://codeforces.com/contest/1594/submission/263656487) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Bitmask extraction with modular exponentiation

## Approach

We read the number of test cases t. For each test case, we extract the base n and the target index k. We observe that the k\-th special number corresponds to the binary representation of k, where each set bit at position p contributes n^p to the sum. We iterate through the bits of k using a bitmask ind, starting from 1 and shifting left. If a bit is set, we compute n^p using the helper function power and add it to ans modulo 10^9+7. Finally, we print the accumulated answer for each test case.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>t</code> | Stores the number of test cases to process. |
| <code>n</code> | Stores the base integer for the special numbers sequence. |
| <code>k</code> | Stores the index of the special number to find. |
| <code>ans</code> | Accumulates the final answer modulo 10^9+7. |
| <code>ind</code> | Acts as a bitmask to check each bit position of k. |
| <code>p</code> | Tracks the current power of n corresponding to the bit position. |

## Why it works

The special numbers are formed by sums of distinct powers of n. When sorted in increasing order, the choice of whether to include n^p mirrors the binary representation of the index k. Checking each bit of k and including n^p for set bits directly generates the k\-th special number.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(t log k log p) |
| Auxiliary space | O(1) |

## Key insights

- Special numbers in sorted order correspond directly to the binary representation of their 1\-based index.
- Each set bit in the index k dictates the inclusion of a specific power of n.

## Common mistakes

- Forgetting to apply modulo 10^9+7 at each addition step can lead to integer overflow.
