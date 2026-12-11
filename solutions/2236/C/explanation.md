# 2236C. Omsk Programmers

[Problem](https://codeforces.com/contest/2236/problem/C) · [Accepted submission](https://codeforces.com/contest/2236/submission/378729063) · [C++ source](sol.cpp)

**Technique** · Brute force search over generated paths

## Approach

The code reads three integers a, b, and x for each test case. It then builds two vectors, a1 and b1, by successively dividing a and b by x until they become zero. Each division step corresponds to an operation, so the index in the vector represents the number of division steps taken to reach that value. Finally, it uses a nested loop to check every possible pair of values from a1 and b1, computing the cost as the sum of their indices plus the absolute difference between the values, and outputs the minimum cost found.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>a1</code> | Stores the sequence of values obtained by repeatedly dividing a by x. |
| <code>b1</code> | Stores the sequence of values obtained by repeatedly dividing b by x. |
| <code>answer</code> | Tracks the minimum total cost found across all pairs of elements in a1 and b1. |

## Why it works

Repeated integer division by x reduces any positive integer to zero within a logarithmic number of steps. By generating all possible values that a and b can transform into through division, and checking all pairs, the algorithm guarantees finding the combination of operations that minimizes the sum of operation counts and the absolute difference between the resulting values.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(t \* (log\_x(a) \* log\_x(b))) |
| Auxiliary space | O(log\_x(a) + log\_x(b)) |

## Key insights

- Numbers decrease rapidly under division by x, meaning the generated sequences a1 and b1 are very short.
- The total cost can be modeled as the number of divisions from a plus the number of divisions from b plus the absolute difference of the intermediate values.
- Checking all pairs is efficient enough because the sequence lengths are bounded logarithmically by the input values.

## Common mistakes

- Failing to handle when a or b is initially zero, though the loop condition checks for zero values.
- Integer overflow when computing absolute differences or costs, mitigated here by using standard integer types within typical ranges.
