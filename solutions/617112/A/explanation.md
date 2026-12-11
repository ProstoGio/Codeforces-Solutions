# 617112A. Computer Game

[Problem](https://codeforces.com/gym/617112/problem/A) · [Accepted submission](https://codeforces.com/gym/617112/submission/325289140) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Linear scan with conditional branching

## Approach

We process each test case by reading the board dimensions and the two strings representing the obstacles in the top and bottom rows. We iterate through each column from left to right. If at any column both rows contain an obstacle character '1', it is impossible to pass through that column, so we output NO and terminate the test case early. If the loop completes without finding any such column, we output YES.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>t</code> | Stores the remaining number of test cases to process. |
| <code>n</code> | Stores the length of the game grid columns. |
| <code>s1</code> | Stores the characters of the first row. |
| <code>s2</code> | Stores the characters of the second row. |
| <code>var</code> | A global dummy variable set to 1 at the end of each test case. |

## Why it works

A path from the top\-left to the bottom\-right can only exist if no column is completely blocked by obstacles in both rows. Since any valid path must traverse each column sequentially, a simultaneous obstacle in both rows at column i creates an impassable vertical wall. Checking every column guarantees that if we find a blocked column, passage is impossible, and if we do not, a valid zig\-zag path always exists.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n) per test case, where n is the length of the grid strings. Summing over all test cases, the total time complexity is O(sum of n). |
| Auxiliary space | O(n) per test case to store the strings s1 and s2 of length n. |

## Key insights

- A path is blocked if and only if there is at least one column where both rows contain '1'.
- Only column\-wise alignment of obstacles matters, as diagonal and horizontal moves allow navigating around single obstacles.
- A linear scan is sufficient to determine reachability without needing graph traversal algorithms.

## Common mistakes

- Forgetting that a single '1' in only one of the rows does not block the path because the other row remains free.
