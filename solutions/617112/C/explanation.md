# 617112C. Polygon

[Problem](https://codeforces.com/gym/617112/problem/C) · [Accepted submission](https://codeforces.com/gym/617112/submission/325295497) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Grid traversal and cell validation

## Approach

We read each test case and load the grid characters into a two\-dimensional array. We then iterate through every cell in the grid, excluding the last row and last column. For each cell containing '1', we check if both its immediate neighbor to the right and its immediate neighbor below are '0'. If such a configuration exists, it means the '1' cannot propagate outwards to the edge, making a valid polygon impossible, so we output NO and break out of the test case loop. If we check all valid subgrids without finding this condition, we output YES.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>a</code> | Stores the characters of the grid for the current test case. |
| <code>t</code> | Tracks the remaining number of test cases to process. |
| <code>n</code> | Stores the dimension of the square grid for the current test case. |

## Why it works

A '1' in a polygon can only remain valid if it has a path of '1's either to the right edge or to the bottom edge. If a '1' is blocked on both its right and bottom immediate neighbors, it is trapped and cannot reach the boundary of the grid, violating the problem conditions.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(t \* n^2) where t is the number of test cases and n is the grid dimension. Each test case reads n^2 characters and performs a nested loop over (n \- 1)^2 cells. |
| Auxiliary space | O(1) auxiliary space, using a fixed\-size 50 by 50 character array. |

## Key insights

- Only '1' cells that are blocked simultaneously on the right and below can invalidate the polygon.
- Cells on the last row and last column do not need to be checked as expansion origins since they already lie on the boundary.
- A simple fixed\-size array suffices given the problem constraints.

## Common mistakes

- Forgetting to subtract 1 from the loop limits, which could lead to out\-of\-bounds accesses when checking i+1 and j+1.
