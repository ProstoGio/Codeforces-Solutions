# 977A. Wrong Subtraction

[Problem](https://codeforces.com/contest/977/problem/A) · [Accepted submission](https://codeforces.com/contest/977/submission/209191838) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Simulation

## Approach

We simulate Tanya's subtraction process directly using a loop. We read the initial integer and the number of operations. Inside a loop that runs k times, we check if the last digit of the number is zero using the modulo operator. If it is divisible by 10, we divide it by 10; otherwise, we subtract 1 from it. Finally, we print the resulting number.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>number</code> | Stores the current integer value being modified in each step of the simulation. |
| <code>subtract_quanity</code> | Stores the total number of operations to perform. |

## Visualization

**Simulation Trace for 512 and 4**

Tracing the loop variables for the first example.

Input:

```
512 4
```

| i | number | subtract_quanity |
| --- | --- | --- |
| 0 | 511 | 4 |
| 1 | 510 | 4 |
| 2 | 51 | 4 |
| 3 | 50 | 4 |

*Output: 50. Checked by running `sol.cpp` on this input.*

## Why it works

The algorithm directly follows the rules given in the problem statement. Since k is small (up to 50), simulating each step one by one finishes well within the time limit.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(k), where k is the number of subtractions. Each of the k iterations performs a constant number of arithmetic operations. |
| Auxiliary space | O(1) auxiliary space, as only a few scalar variables are used. |

## Key insights

- Simulation is straightforward when the operation count is very small (k &lt;= 50).
- Checking the last digit can be done efficiently using the modulo operator with 10.

## Common mistakes

- Using an inefficient approach for large k, though here k is guaranteed to be at most 50.

## Walkthrough

1. Initial state: number = 512, subtract\_quanity = 4.
1. Iteration 1 (i = 0): number % 10 = 2 \!= 0, so number becomes 511.
1. Iteration 2 (i = 1): number % 10 = 1 \!= 0, so number becomes 510.
1. Iteration 3 (i = 2): number % 10 = 0, so number becomes 51.
1. Iteration 4 (i = 3): number % 10 = 1 \!= 0, so number becomes 50.
1. Final output: 50.
