# 2227A. Koshary

[Problem](https://codeforces.com/contest/2227/problem/A) · [Accepted submission](https://codeforces.com/contest/2227/submission/373232505) · [C++ source](sol.cpp)

**Technique** · Parity check

## Approach

The program processes multiple test cases by reading two integers, x and y, for each test case. It checks whether both numbers are odd using the modulo operator. If both x and y have an odd parity, it outputs 'No'. Otherwise, it outputs 'Yes'.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>t</code> | Stores the remaining number of test cases to process. |
| <code>x</code> | Stores the first input value for the current test case. |
| <code>y</code> | Stores the second input value for the current test case. |

## Why it works

The problem conditions require checking the parities of x and y. When both values are odd, the condition evaluates to true and outputs 'No'; otherwise, at least one number is even or both are even, satisfying the alternative condition to output 'Yes'.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(t) where t is the number of test cases, since each test case performs a constant number of arithmetic and I/O operations. |
| Auxiliary space | O(1) auxiliary space, as only a few scalar variables are used. |

## Key insights

- Checking parity with modulo operation provides an immediate condition check in constant time.
- Only test cases with both inputs being odd yield a 'No' response.
