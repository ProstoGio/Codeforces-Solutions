# 2167A. Square?

[Problem](https://codeforces.com/contest/2167/problem/A) · [Accepted submission](https://codeforces.com/contest/2167/submission/346655115) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Direct equality comparison

## Approach

We process each test case by reading four integers representing the stick lengths. A square requires all four sides to be of equal length. We directly check whether a, b, c, and d are all equal. If they are, we output Yes; otherwise, we output No.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>t</code> | Stores the number of test cases remaining to be processed. |
| <code>a, b, c, d</code> | Store the four stick lengths given for each test case. |

## Visualization

**Execution Trace**

Checking equality of four sticks for sample inputs.

Input:

```
7
1 2 3 4
1 1 1 1
2 2 2 2
1 2 1 2
1 1 5 5
5 5 5 5
4 10 5 9
```

| a | b | c | d | a==b &amp;&amp; b==c &amp;&amp; c==d | Output |
| --- | --- | --- | --- | --- | --- |
| 1 | 2 | 3 | 4 | false | No |
| 1 | 1 | 1 | 1 | true | Yes |
| 1 | 2 | 1 | 2 | false | No |
| 5 | 5 | 5 | 5 | true | Yes |

*Output: No Yes Yes No No Yes No. Checked by running `sol.cpp` on this input.*

## Why it works

A square is defined by four sides of equal length. Since we cannot bend or break the sticks, we can form a square if and only if all four given stick lengths are identical.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(t) where t is the number of test cases, since each test case performs a constant number of comparisons and I/O operations. |
| Auxiliary space | O(1) auxiliary space, as only a few scalar integer variables are maintained. |

## Key insights

- Forming a square from four straight sticks requires all four lengths to be equal.
- Since the sticks cannot be broken or rearranged into different shapes, no sorting or advanced geometry is needed.

## Common mistakes

- Assuming that any combination of equal pairs can form a square, ignoring the requirement that all four sides must be equal.

## Walkthrough

1. For test case 1 (1 2 3 4), a=1, b=2, c=3, d=4. Since they are not all equal, it prints No.
1. For test case 2 (1 1 1 1), all lengths are equal to 1, so it prints Yes.
