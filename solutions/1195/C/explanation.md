# 1195C. Basketball Exercise

[Problem](https://codeforces.com/contest/1195/problem/C) · [Accepted submission](https://codeforces.com/contest/1195/submission/357422421) · [C++ source](sol.cpp)

**Technique** · Dynamic programming with running maximums

## Approach

We solve the basketball exercise by using dynamic programming to track the maximum total height we can achieve by alternately picking players from two rows. We store the input heights in a 2D array g and maintain a dp table where dp\[0\]\[i\] represents the maximum height ending at row 0, column i, and dp\[1\]\[i\] represents the maximum height ending at row 1, column i. Instead of scanning back through all previous column choices, the implementation maintains running maximums mxF and mxS of the valid alternative choices from the opposite row up to the previous index. For each new index, we add the current player's height to the best available prior choice from the other row, and then update our running maximums. Finally, we output the maximum value between mxF and mxS.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [9-14](sol.cpp#L9-L14) | <code>cin&gt;&gt;n;</code> | Reads the number of elements and populates the two rows of height values into g. |
| [16-17](sol.cpp#L16-L17) | <code>dp[0][0]=g[0][0];</code> | Initializes the base cases for the dynamic programming table at the first index. |
| [19-20](sol.cpp#L19-L20) | <code>long long mxF=dp[0][0];</code> | Sets up running maximum variables mxF and mxS to keep track of the best previous alternative choices. |
| [24-30](sol.cpp#L24-L30) | <code>for(long long i=1; i&lt;n; i++){</code> | Iterates through the remaining indices to compute optimal heights and update the running maximums. |
| [32-34](sol.cpp#L32-L34) | <code>long long mx=max(mxF, mxS);</code> | Finds the global maximum between the two final states and prints the result. |

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>g</code> | Stores the input heights for the two rows of players. |
| <code>dp</code> | Stores the maximum total height obtainable ending at each row and index. |
| <code>mxF</code> | Tracks the maximum dp value encountered so far in the first row. |
| <code>mxS</code> | Tracks the maximum dp value encountered so far in the second row. |

## Why it works

To maximize the total height when picking a player from a given row at column i, the optimal prior choice must come from the opposite row at some column strictly before i. By keeping running maximums mxF and mxS of all valid previous choices in each row, we can instantly access the best possible continuation in constant time without a nested loop. This ensures that every step correctly transitions from the best available alternative while maintaining the alternating row constraint.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n) where n is the number of columns, because we loop through the input arrays a constant number of times. |
| Auxiliary space | O(n) auxiliary space to store the g and dp tables of fixed size 2 by 100000. |

## Key insights

- The alternating choice requirement means picking from row 0 at index i requires a prior choice from row 1 at some index strictly less than i.
- Maintaining running maximums eliminates the need for an inner loop, reducing the transition time from quadratic to linear.
- Using 64\-bit integers (long long) prevents potential integer overflow during summation.
