# 2227B. Party Monster

[Problem](https://codeforces.com/contest/2227/problem/B) · [Accepted submission](https://codeforces.com/contest/2227/submission/373237357) · [C++ source](sol.cpp)

**Technique** · Character counting

## Approach

The code processes multiple test cases. For each test case, it reads an integer representing the string length and the string itself. It then counts the total occurrences of opening brackets '(' and closing brackets ')'. Finally, it compares the two counts and outputs YES if they are equal and NO otherwise.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [5-11](sol.cpp#L5-L11) | <code>cin&gt;&gt;t;</code> | Reads the number of test cases and loops to process each string length and string. |
| [12-16](sol.cpp#L12-L16) | <code>int cnt1=0, cnt2=0;</code> | Initializes counters for opening and closing brackets and iterates over the string to count each type. |
| [17-21](sol.cpp#L17-L21) | <code>if(cnt1!=cnt2){</code> | Compares the counts of opening and closing brackets, printing NO if they differ and YES if they are equal. |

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
