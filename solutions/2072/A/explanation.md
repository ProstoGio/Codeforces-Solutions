# 2072A. New World, New Me, New Array

[Problem](https://codeforces.com/contest/2072/problem/A) · [Accepted submission](https://codeforces.com/contest/2072/submission/308083546) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Greedy math division

## Approach

To find the minimum number of operations to reach the target sum k using elements bounded by \[\-p, p\], we observe that we should greedily assign values of magnitude p (with the same sign as k) to maximize the contribution per operation. We compute the absolute sum k2 = abs(k) and divide it by p using ceiling division to find how many elements of value p are needed. If this required count exceeds the array length n, it is impossible to form the sum, so we output \-1. Otherwise, the ceiling division result is the minimum number of operations.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>t</code> | Stores the number of test cases to process. |
| <code>n</code> | Stores the maximum number of available operations or array elements. |
| <code>k</code> | Stores the target sum for the array. |
| <code>p</code> | Stores the maximum absolute value that can be assigned to any array element. |
| <code>k2</code> | Stores the absolute value of the target sum k. |
| <code>ans</code> | Stores the calculated minimum number of operations required. |

## Why it works

Assigning the maximum possible magnitude p to as many elements as needed gives the fastest way to accumulate sum towards k without exceeding the element bound. Ceiling division accurately counts how many operations of size p are required to cover abs(k), and checking against n ensures we do not need more elements than available.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(1) per test case, resulting in O(t) total time complexity for t test cases. |
| Auxiliary space | O(1) auxiliary space as only a few scalar variables are used. |

## Key insights

- The sign of k only dictates whether we pick positive or negative p, so we can work with the absolute value abs(k).
- Greedily picking the maximum allowed value p minimizes the number of operations.
- If the minimum required operations exceed the array length n, the target sum is unreachable.

## Common mistakes

- Failing to handle integer division rounding correctly when k2 is not a multiple of p.
- Forgetting to check if the required number of operations exceeds n.
