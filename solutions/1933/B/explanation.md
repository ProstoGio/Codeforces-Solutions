# 1933B. Turtle Math: Fast Three Task

[Problem](https://codeforces.com/contest/1933/problem/B) · [Accepted submission](https://codeforces.com/contest/1933/submission/248634436) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Greedy search with case analysis

## Approach

We read each test case and compute the initial sum of the elements in array a. If the sum is already divisible by three, we require zero moves. Otherwise, we check if removing any single element makes the sum divisible by three, which takes one move. If no single removal works, we try incrementing elements one by one. In the worst case, one addition can fix the sum remainder modulo three. We print the total moves accumulated upon reaching a valid sum.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>sum</code> | Accumulates the sum of elements in array a to check divisibility by three. |
| <code>moves</code> | Tracks the number of operations performed to make the sum divisible by three. |

## Why it works

The algorithm directly checks all possible outcomes requiring zero, one, or two moves. If zero moves fail, removing any single element covers all possible single deletions. If that also fails, incrementing an element changes the sum's remainder modulo three by one, allowing us to find a valid state within at most two operations.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n^2) per test case in the worst case due to nested loops checking array elements, where n is the number of elements in the array. The sum of n over all test cases does not exceed 2 \* 10^5. |
| Auxiliary space | O(n) auxiliary space to store the array a for each test case. |

## Key insights

- A valid sum divisible by three can always be achieved with at most two moves.
- Removing a single element reduces the sum by that element's value, which can fix the remainder modulo three.
- Incrementing a single element increases the sum by one, shifting its remainder.

## Common mistakes

- Failing to reset or properly scope the array and sum for each test case.
- Assuming more than two moves are ever necessary.
