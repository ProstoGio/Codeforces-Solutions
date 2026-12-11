# 678789E. ეშმაკური იდეა

[Problem](https://codeforces.com/gym/678789/problem/E) · [Accepted submission](https://codeforces.com/gym/678789/submission/366931847) · [C++ source](sol.cpp)

**Technique** · Greedy subtraction

## Approach

The program reads n and s, then calculates the initial sum Sn of the integers from 1 to n. If Sn is strictly less than s, it immediately outputs 1. Otherwise, it iterates downwards from i = n down to 1, simulating the replacement of large elements with 1 to decrease the total sum. At each step, it checks if reducing the current element to 1 brings the sum exactly to s, in which case it prints the operation count and exits. If not, it updates Sn by subtracting i and adding 1, increments the operation count, and continues.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>n</code> | Stores the upper bound of the integer sequence from 1 to n. |
| <code>s</code> | Stores the target sum we want to reach or match. |
| <code>Sn</code> | Maintains the current sum of the sequence as elements are modified. |
| <code>answer</code> | Counts how many elements have been modified to reach the target sum. |

## Why it works

Iterating from the largest available integers down to 1 allows us to maximally reduce the sum in each step while keeping the count of modified elements minimal, directly testing each potential stopping point.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n) in the worst case, as the loop iterates from n down to 1. |
| Auxiliary space | O(1) auxiliary space, using only a few scalar variables. |

## Key insights

- The total sum of integers from 1 to n provides the upper bound for any configuration.
- Greedily decreasing the largest elements first allows exact target matching when valid.
