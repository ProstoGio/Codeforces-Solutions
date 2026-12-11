# 1033A. King Escape

[Problem](https://codeforces.com/contest/1033/problem/A) · [Accepted submission](https://codeforces.com/contest/1033/submission/358423292) · [C++ source](sol.cpp)

**Technique** · Coordinate quadrant checking

## Approach

The code determines whether a king can travel from its starting position to a target destination on a chessboard without crossing the queen's rows, columns, and diagonals. Since the queen's attack lines split the board into four quadrants originating from the queen's position (ax, ay), the king cannot cross these lines to reach a different quadrant. The program reads the coordinates and checks whether both the king (bx, by) and the target (cx, cy) lie within the same quadrant relative to the queen. Additionally, it ensures that the destination itself does not lie on the queen's diagonals via PosChecker. If these conditions hold, it prints YES; otherwise, it prints NO.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [4-5](sol.cpp#L4-L5) | <code>int n; int ax, ay, bx, by, cx, cy;</code> | Global variables store the board size and the coordinates of the queen, king, and target. |
| [7-10](sol.cpp#L7-L10) | <code>int func1(int x){ int y=x+ay-ax; return y; }</code> | func1 defines one of the queen's two diagonal lines passing through (ax, ay). |
| [12-15](sol.cpp#L12-L15) | <code>int func2(int x){ int y=-1*x+ay+ax; return y; }</code> | func2 defines the other diagonal line passing through (ax, ay). |
| [17-21](sol.cpp#L17-L21) | <code>bool PosChecker(int x, int y){ if(func1(x)==y &#124;&#124; func2(x)==y)return true; return false; }</code> | PosChecker checks if a given coordinate lies on either diagonal of the queen. |
| [26-29](sol.cpp#L26-L29) | <code>cin&gt;&gt;n; cin&gt;&gt;ax&gt;&gt;ay; cin&gt;&gt;bx&gt;&gt;by; cin&gt;&gt;cx&gt;&gt;cy;</code> | Reads the grid size followed by the coordinates of the queen, the king, and the destination. |
| [31-35](sol.cpp#L31-L35) | <code>if(((bx&lt;ax &amp;&amp; cx&lt;ax &amp;&amp; by&lt;ay &amp;&amp; cy&lt;ay) &#124;&#124; (bx&gt;ax &amp;&amp; cx&gt;ax &amp;&amp; by&lt;ay &amp;&amp; cy&lt;ay) &#124;&#124; (bx&lt;ax &amp;&amp; cx&lt;ax &amp;&amp; by&gt;ay &amp;&amp; cy&gt;ay) &#124;&#124; (bx&gt;ax &amp;&amp; cx&gt;ax &amp;&amp; by&gt;ay &amp;&amp; cy&gt;ay)) &amp;&amp; !PosChecker(cx, cy)){</code> | Checks if both the king and the destination are in the same quadrant relative to the queen and the destination does not lie on the queen's diagonals, then prints YES or NO. |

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
