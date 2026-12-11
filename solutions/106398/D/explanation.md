# 106398D. Хомячьи бега

[Problem](https://codeforces.com/gym/106398/problem/D) · [Accepted submission](https://codeforces.com/gym/106398/submission/367495419) · [C++ source](sol.cpp)

**Technique** · Grid traversal and pattern construction

## Approach

The program reads grid dimensions n and m. If m equals 1, it outputs a vertical line of asterisks. Otherwise, it fills an n by m character array with hash symbols. Starting from the top\-left corner (1, 1), it carves a path down to row n by incrementing the row index and adjusting the column index based on a bouncing direction that alternates between the left and right boundaries of the grid. Finally, it prints the resulting grid containing '\#' and '\*' characters.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [3-4](sol.cpp#L3-L4) | <code>int n, m; char c[550][550];</code> | Declares the grid dimensions n and m and the fixed\-size character grid c. |
| [8-11](sol.cpp#L8-L11) | <code>if(m==1){ for(int i=1; i&lt;=n; i++)cout&lt;&lt;"*\n"; return 0; }</code> | Handles the special case when m equals 1 by printing a single column of asterisks. |
| [14-18](sol.cpp#L14-L18) | <code>for(int i=1; i&lt;=n; i++){ for(int j=1; j&lt;=m; j++){ c[i][j]='#'; } }</code> | Initializes the grid c with '\#' characters. |
| [20-21](sol.cpp#L20-L21) | <code>int x=1, y=1; int dir=1;</code> | Sets the starting position at the top\-left corner (1, 1) and movement direction to right. |
| [23-32](sol.cpp#L23-L32) | <code>while(x&lt;=n){ c[x][y]='*'; if(x==n)break; if(y==m)dir=-1; else if(y==1)dir=1; x++; y+=dir; }</code> | Traverses downward row by row, marking cells with '\*' and bouncing horizontally between columns 1 and m. |
| [34-39](sol.cpp#L34-L39) | <code>for(int i=1; i&lt;=n; i++){ for(int j=1; j&lt;=m; j++){ cout&lt;&lt;c[i][j]; } cout&lt;&lt;"\n"; }</code> | Prints the final grid row by row. |

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>n</code> | Stores the number of rows in the grid. |
| <code>m</code> | Stores the number of columns in the grid. |
| <code>c</code> | Two\-dimensional character array representing the grid state. |
| <code>x</code> | Tracks the current row index during the path construction. |
| <code>y</code> | Tracks the current column index during the path construction. |
| <code>dir</code> | Tracks the horizontal movement direction (1 for right, \-1 for left). |

## Why it works

The algorithm systematically visits each row from top to bottom while oscillating horizontally within the column bounds \[1, m\]. This guarantees that exactly one cell per row is marked with an asterisk while forming a continuous diagonal zigzag path from the top row to the bottom row.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n \* m) |
| Auxiliary space | O(n \* m) |

## Key insights

- The column width m equal to 1 requires a dedicated branch since horizontal bouncing is impossible.
- The horizontal movement direction dir reverses whenever y reaches either column 1 or column m.
- The traversal visits every row exactly once, meaning the loop runs at most n times.

## Common mistakes

- Forgetting to handle the m = 1 edge case, which would lead to out\-of\-bounds column accesses or incorrect bouncing behavior.
