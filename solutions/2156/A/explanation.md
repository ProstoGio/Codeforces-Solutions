# 2156A. Pizza Time

[Problem](https://codeforces.com/contest/2156/problem/A) · [Accepted submission](https://codeforces.com/contest/2156/submission/346027400) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Greedy simulation

## Approach

The program simulates the pizza\-sharing process greedily day by day for each test case. In each step while the remaining slices m are at least 3, it partitions them by setting m1 = 1 and m2 = 1, giving 1 slice to Hao and 1 slice to Alex, while carrying over the remaining m \- 2 slices. When the remaining slices drop to 2 or fewer, Alex eats all of them and the simulation terminates. Finally, the total slices eaten by Hao, stored in Hao, is printed.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>t</code> | Stores the number of test cases remaining to process. |
| <code>n</code> | Stores the initial number of pizza slices for the current test case. |
| <code>Hao</code> | Accumulates the total number of slices eaten by Hao. |
| <code>Alex</code> | Accumulates the total number of slices eaten by Alex. |
| <code>m</code> | Tracks the current number of remaining pizza slices in each simulation step. |
| <code>m1</code> | Local variable representing the smallest group of slices eaten by Hao. |
| <code>m2</code> | Local variable representing the middle group of slices eaten by Alex. |
| <code>m3</code> | Local variable representing the largest group of slices carried over to the next day. |

## Visualization

**Simulation trace for n = 8**

Step\-by\-step trace of variables during the execution for n = 8.

Input:

```
3
8
4
3
```

| m | m1 | m2 | m3 | Hao | Alex |
| --- | --- | --- | --- | --- | --- |
| 8 | 1 | 1 | 6 | 1 | 1 |
| 6 | 1 | 1 | 4 | 2 | 2 |
| 4 | 1 | 1 | 2 | 3 | 3 |
| 2 | -- | -- | -- | 3 | 5 |

*Output: 3 1 1. Checked by running `sol.cpp` on this input.*

## Why it works

The greedy strategy consistently maximizes Hao's consumption by minimizing the group sizes he and Alex take on each turn (setting m1 = 1 and m2 = 1), thereby maximizing the remainder m3 carried over to subsequent turns. Since the process strictly reduces the remaining slice count by 2 each day when m &gt;= 3, the simulation terminates in a logarithmic number of steps.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(t \* n) in the worst case if n were small, but since m decreases by 2 each iteration, the while loop runs in O(t \* log n) time where t is the number of test cases and n is the initial number of slices. |
| Auxiliary space | O(1) auxiliary space as only a few scalar variables are used. |

## Key insights

- Always assigning the minimum possible slices (1) to Hao and Alex on each turn maximizes the number of remaining slices carried forward.
- The remaining slice count decreases by 2 in each step when m &gt;= 3, leading to very few iterations even for large values of n up to 10^9.
- When m &lt;= 2, all remaining slices are collected by Alex, ending the process.

## Common mistakes

- Failing to handle base cases where n is initially less than 3.
- Using inefficient simulation techniques that do not subtract 2 per step, causing Time Limit Exceeded for large n.

## Walkthrough

1. For n = 8, m starts at 8. In the first step, m &gt;= 3, so m1 = 1, m2 = 1, m3 = 6. Hao becomes 1, Alex becomes 1, and m becomes 6.
1. In the second step, m = 6 &gt;= 3, so m1 = 1, m2 = 1, m3 = 4. Hao becomes 2, Alex becomes 2, and m becomes 4.
1. In the third step, m = 4 &gt;= 3, so m1 = 1, m2 = 1, m3 = 2. Hao becomes 3, Alex becomes 3, and m becomes 2.
1. In the fourth step, m = 2 &lt;= 2, so Alex adds 2 to his total, making Alex 5, and the loop breaks.
1. The program outputs Hao, which is 3.
