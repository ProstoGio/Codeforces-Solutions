# 2227B. Party Monster

[Problem](https://codeforces.com/contest/2227/problem/B) · [Accepted submission](https://codeforces.com/contest/2227/submission/373237357) · [C++ source](sol.cpp)

**Technique** · Character counting

## Approach

The code processes multiple test cases. For each test case, it reads an integer representing the string length and the string itself. It then counts the total occurrences of opening brackets '(' and closing brackets ')'. Finally, it compares the two counts and outputs YES if they are equal and NO otherwise.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>cnt1</code> | Counts the number of opening brackets '(' in the string s. |
| <code>cnt2</code> | Counts the number of closing brackets ')' in the string s. |

## Why it works

A string can satisfy the problem condition only if the total number of opening brackets equals the total number of closing brackets. Counting both characters directly verifies this necessary condition.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(N) per test case, where N is the length of the string s, since the algorithm loops through the string once. |
| Auxiliary space | O(N) auxiliary space to store the string s. |

## Key insights

- Equal counts of opening and closing brackets are necessary for a valid bracket sequence.
- A simple linear scan suffices to count the bracket frequencies.
