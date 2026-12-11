# 647134A. Crossmarket

[Problem](https://codeforces.com/gym/647134/problem/A) · [Accepted submission](https://codeforces.com/gym/647134/submission/346828296) · [C++ source](sol.cpp)

**Technique** · Greedy constructive approach

## Approach

We read the test case count t and loop through each test case to obtain the grid dimensions n and m. The code then checks whether n is greater than, less than, or equal to m. Depending on these comparisons, it adds the cost to traverse both dimensions (n + m \- 2) plus an additional cost equal to the smaller of the two dimensions. Finally, it outputs the computed answer ans for each test case.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>t</code> | Stores the number of test cases to process. |
| <code>n</code> | Stores the row dimension of the grid. |
| <code>m</code> | Stores the column dimension of the grid. |
| <code>ans</code> | Accumulates the total cost/operations required for the current test case. |

## Why it works

To reach the opposite corner of an n by m grid, we must travel n\-1 steps in one dimension and m\-1 steps in the other, totaling n+m\-2 basic moves. By always carrying the power cord along the shorter dimension first, we minimize the extra cost required to bring the other dimension's requirement to its target, which is proportional to the smaller dimension.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(t) where t is the number of test cases, since each test case performs a constant number of arithmetic operations. |
| Auxiliary space | O(1) auxiliary space as it only uses a few scalar variables. |

## Key insights

- Traveling along the smaller dimension first minimizes the total cost.
- The baseline movement cost to cover dimensions n and m is always n + m \- 2.

## Common mistakes

- Failing to account for the grid size being 1 by 1 where no movement is needed.
