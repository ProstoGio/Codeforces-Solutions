# 1950A. Stair, Peak, or Neither?

[Problem](https://codeforces.com/contest/1950/problem/A) · [Accepted submission](https://codeforces.com/contest/1950/submission/253732170) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Conditional branching

## Approach

We read the number of test cases into t. For each test case, we read three integers a, b, and c. We check if they satisfy the strictly increasing condition a &lt; b and b &lt; c, printing STAIR if true. Otherwise, we check if they satisfy the peak condition a &lt; b and b &gt; c, printing PEAK if true. If neither condition holds, we print NONE.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>t</code> | Stores the remaining number of test cases to process. |
| <code>a</code> | Stores the first digit of the current test case. |
| <code>b</code> | Stores the second digit of the current test case. |
| <code>c</code> | Stores the third digit of the current test case. |

## Why it works

The problem asks to mutually exclusively identify whether three numbers form a stair, a peak, or neither. The code checks the exact mathematical definitions provided in the statement in sequential order, ensuring each case is handled correctly.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(t) where t is the number of test cases, since each test case performs a constant number of comparisons and I/O operations. |
| Auxiliary space | O(1) auxiliary space as only a few scalar variables are used. |

## Key insights

- A stair requires strictly increasing order across all three numbers.
- A peak requires the middle number to be strictly greater than both the first and the third numbers.

## Common mistakes

- Using non\-strict inequalities like &lt;= or &gt;= instead of strict inequalities.
