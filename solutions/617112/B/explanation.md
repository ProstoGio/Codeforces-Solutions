# 617112B. Honest Coach

[Problem](https://codeforces.com/gym/617112/problem/B) · [Accepted submission](https://codeforces.com/gym/617112/submission/325293200) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Brute\-force pairwise difference search

## Approach

We read the number of test cases and for each test case we read the length n and the vector a of n integers. We initialize mn to INT\_MAX to store the minimum difference. We then use two nested loops to iterate over all pairs of indices i and j. If i is not equal to j, we check whether the absolute difference between a\[i\] and a\[j\] is smaller than mn, and if so, update mn. Finally, we print mn for each test case.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>a</code> | Stores the input array of integers for the current test case. |
| <code>mn</code> | Tracks the minimum absolute difference found between any two distinct elements. |

## Why it works

By checking every possible pair of distinct elements in the vector, the code guarantees that the minimum absolute difference between any two elements will be examined and recorded in mn.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(t \* n^2), where t is the number of test cases and n is the size of the array for each test case. |
| Auxiliary space | O(n) auxiliary space per test case to store the vector a. |

## Key insights

- The minimum difference between any two elements in an array can be found by inspecting all pairs.
- Checking all pairs with two nested loops correctly handles unordered inputs without needing prior sorting.

## Common mistakes

- Failing to check i \!= j could result in comparing an element with itself and getting a difference of zero.
