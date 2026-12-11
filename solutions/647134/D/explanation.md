# 647134D. Food Buying

[Problem](https://codeforces.com/gym/647134/problem/D) · [Accepted submission](https://codeforces.com/gym/647134/submission/346824912) · [C++ source](sol.cpp)

**Technique** · Greedy simulation

## Approach

We simulate the process of spending money and receiving a cashback of 10% of the spent amount. For each test case, we read the initial amount s. As long as s is greater than zero, we calculate how many blocks of 10 burles we can spend. If s is less than 10, we spend all remaining burles. Otherwise, we spend the maximum multiple of 10, add it to our total sum, and update s with the remainder plus the 10% cashback (which equals rem). We repeat this until s reaches zero and print the total sum.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>t</code> | Stores the number of test cases to process. |
| <code>s</code> | Tracks the current number of burles available. |
| <code>sum</code> | Accumulates the total amount of burles spent so far. |
| <code>rem</code> | Holds the number of 10\-burle blocks that can be spent to receive cashback. |

## Why it works

At each step, spending as many multiples of 10 as possible maximizes the absolute amount of cashback received (since cashback is strictly proportional to the amount spent divided by 10). Because the cashback value is always strictly less than the amount spent, s strictly decreases in each iteration, guaranteeing termination.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(t log\_\{10\} s) time, where t is the number of test cases and s is the initial amount in each test case. In each step of the inner loop, s is divided roughly by 10, making the number of iterations logarithmic with respect to s. |
| Auxiliary space | O(1) auxiliary space, as only a few scalar variables are used. |

## Key insights

- Spending money in large chunks of 10 yields the maximum possible cashback at every step.
- The cashback mechanism allows us to effectively buy more than what our initial budget suggests by continuously recycling 10% of spent amounts.
- The simulation directly models the problem statement without needing any complex mathematical formulas.

## Common mistakes

- Failing to handle the base case when s is less than 10, which would lead to an infinite loop if rem equals 0.
