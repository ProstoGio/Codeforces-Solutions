# 105679E. A Symphony of Lights

[Problem](https://codeforces.com/gym/105679/problem/E) · [Accepted submission](https://codeforces.com/gym/105679/submission/372961174) · [C++ source](sol.cpp)

**Technique** · Constructive array generation

## Approach

We read inputs n, x, and y. We first check whether both upward and downward extensions violate the boundaries 1 and n. If they do, we output No and exit. Otherwise, we choose between two constructive branches depending on whether an upward or downward span fits within the limits 1 to n. Within the chosen branch, we populate a vector a by stepping outward from y, reversing part of the segment, and then appending the remaining elements sequentially. Finally, we print Yes and output the contents of vector a.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>n</code> | Stores the upper limit of the generated sequence range. |
| <code>x</code> | Stores the count or span constraint used during sequence construction. |
| <code>y</code> | Stores the central or starting value around which the sequence is built. |
| <code>a</code> | Vector storing the generated sequence of integers before printing. |

## Why it works

The algorithm checks the feasibility boundaries upfront. By partitioning into cases based on whether the range fits within \[1, n\] in the positive or negative direction, it directly builds a permutation or sequence meeting the required constraints without missing elements or violating bounds.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n) |
| Auxiliary space | O(n) |

## Key insights

- Feasibility can be determined by testing boundary overlap against 1 and n.
- Sequence construction relies on carefully ordering elements starting from y and appending remaining tails.

## Common mistakes

- Failing to handle edge cases where neither branch can fully accommodate x steps without going out of bounds.
