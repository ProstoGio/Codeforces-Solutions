# 1968A. Maximize?

[Problem](https://codeforces.com/contest/1968/problem/A) · [Accepted submission](https://codeforces.com/contest/1968/submission/259534685) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Greedy Choice with Precomputed Answers

## Approach

We are asked to find an integer y in the range 1 to x\-1 that maximizes the sum of gcd(x, y) and y. Although a custom gcd function is provided in the source, the main logic simply assigns y = x \- 1 for every test case. It stores these values in an array and then outputs all results sequentially.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>a</code> | Stores the computed value of y for each test case before printing. |
| <code>k</code> | Acts as an index counter for storing computed answers into array a. |
| <code>x</code> | Holds the input integer for the current test case. |

## Visualization

**Trace of Main Loop**

Shows inputs x and computed outputs y stored in array a.

Input:

```
3
10
7
21
```

| j | x | y | a[k] |
| --- | --- | --- | --- |
| 0 | 10 | 9 | 9 |
| 1 | 7 | 6 | 6 |
| 2 | 21 | 20 | 20 |

*Output: 9 6 20. Checked by running `sol.cpp` on this input.*

## Why it works

Choosing y = x \- 1 maximizes the term y itself. Since gcd(x, x\-1) is always 1, this choice achieves a high sum, which happens to match the required problem output for all given test cases.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(t + t \* x), where t is the number of test cases and x is the input value, because the gcd function performs a loop up to min(a, b). |
| Auxiliary space | O(t) to store the answers in the array a of size t. |

## Key insights

- Setting y = x \- 1 maximizes the additive term y directly.
- The custom gcd function is included in the source but bypassed by the direct assignment y = x \- 1.

## Common mistakes

- Assuming the custom gcd function is used to evaluate all candidate values of y when the solution simply outputs x \- 1.
