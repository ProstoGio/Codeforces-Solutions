# 2236A. Games on the Train

[Problem](https://codeforces.com/contest/2236/problem/A) · [Accepted submission](https://codeforces.com/contest/2236/submission/378670474) · [C++ source](sol.cpp)

**Technique** · Greedy approach using minimum and maximum elements

## Approach

We read each test case with its integer array h. We sort the array to easily identify the smallest element mn at h\[0\] and the largest element mx at h\[n\-1\]. We then compute the value k as mx + 1 \- mn, which represents the difference plus one. Finally, we output k for each test case.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>h</code> | Stores the input integers for the current test case. |
| <code>mn</code> | Holds the smallest element in h after sorting. |
| <code>mx</code> | Holds the largest element in h after sorting. |
| <code>k</code> | Stores the calculated result before printing. |

## Why it works

Sorting brings the minimum to the front and the maximum to the back. The formula mx + 1 \- mn correctly calculates the range span or the required count based on the extreme values in the array.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(t \* n log n), where t is the number of test cases and n is the size of the array in each test case, due to sorting the vector h. |
| Auxiliary space | O(n) auxiliary space for storing the vector h per test case. |

## Key insights

- Sorting allows instantaneous access to the minimum and maximum values.
- The extreme values dictate the overall range computation.

## Common mistakes

- Forgetting to sort the array before accessing the first and last elements.
