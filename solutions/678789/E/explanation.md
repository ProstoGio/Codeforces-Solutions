# 678789E. ეშმაკური იდეა

[Problem](https://codeforces.com/gym/678789/problem/E) · [Accepted submission](https://codeforces.com/gym/678789/submission/366931847) · [C++ source](sol.cpp)

**Technique** · Greedy subtraction

## Approach

The program reads n and s, then calculates the initial sum Sn of the integers from 1 to n. If Sn is strictly less than s, it immediately outputs 1. Otherwise, it iterates downwards from i = n down to 1, simulating the replacement of large elements with 1 to decrease the total sum. At each step, it checks if reducing the current element to 1 brings the sum exactly to s, in which case it prints the operation count and exits. If not, it updates Sn by subtracting i and adding 1, increments the operation count, and continues.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [5-6](sol.cpp#L5-L6) | <code>cin&gt;&gt;n&gt;&gt;s;</code> | Reads the input variables n and s, and computes the total sum Sn from 1 to n using the arithmetic progression formula. |
| [7-9](sol.cpp#L7-L9) | <code>if(Sn&lt;s){</code> | Checks if the maximum possible sum Sn is already less than s, printing 1 and terminating if so. |
| [12-19](sol.cpp#L12-L19) | <code>for(long long i=n; i&gt;=1; i--){</code> | Iterates from n down to 1, checking if removing the current element i while replacing it with 1 yields a sum equal to or less than s. |
| [21-22](sol.cpp#L21-L22) | <code>Sn=Sn-i+1;</code> | Updates Sn by replacing the contribution of i with 1, and increments the answer counter. |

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
