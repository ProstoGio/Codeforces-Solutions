# 1033A. King Escape

[Problem](https://codeforces.com/contest/1033/problem/A) · [Accepted submission](https://codeforces.com/contest/1033/submission/358423292) · [C++ source](sol.cpp)

**Technique** · Coordinate quadrant checking

## Approach

The code determines whether a king can travel from its starting position to a target destination on a chessboard without crossing the queen's rows, columns, and diagonals. Since the queen's attack lines split the board into four quadrants originating from the queen's position (ax, ay), the king cannot cross these lines to reach a different quadrant. The program reads the coordinates and checks whether both the king (bx, by) and the target (cx, cy) lie within the same quadrant relative to the queen. Additionally, it ensures that the destination itself does not lie on the queen's diagonals via PosChecker. If these conditions hold, it prints YES; otherwise, it prints NO.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>n</code> | Stores the board dimension. |
| <code>ax</code> | Stores the x\-coordinate of the queen. |
| <code>ay</code> | Stores the y\-coordinate of the queen. |
| <code>bx</code> | Stores the x\-coordinate of the king. |
| <code>by</code> | Stores the y\-coordinate of the king. |
| <code>cx</code> | Stores the x\-coordinate of the target destination. |
| <code>cy</code> | Stores the y\-coordinate of the target destination. |

## Why it works

The queen blocks all horizontal, vertical, and diagonal paths passing through her position. These blocking lines partition the board into four independent rectangular regions (quadrants). A king can move freely within any single quadrant without crossing the queen's attack paths, but it can never move from one quadrant to another. Thus, the king can reach the destination if and only if both start and destination are in the same quadrant and the destination is not blocked.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(1) |
| Auxiliary space | O(1) |

## Key insights

- The queen's attack lines divide the board into four independent quadrants.
- The king cannot cross orthogonal or diagonal lines, meaning its reachable component is strictly bounded by the quadrant containing its initial position.
- Checking if both points share the same quadrant relative to the queen's coordinates solves reachability instantly without graph traversal.
