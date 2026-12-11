# 2050A. Line Breaks

[Problem](https://codeforces.com/contest/2050/problem/A) · [Accepted submission](https://codeforces.com/contest/2050/submission/295901678) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Greedy prefix accumulation

## Approach

We solve the problem by greedily considering words from left to right in the given order. For each test case, we read the number of words n and the capacity m, then store the words in an array s. We maintain cnt, the running sum of word lengths, and ans, the count of words that fit. We loop through each word, adding its length to cnt. If cnt remains less than or equal to m, we increment ans. As soon as cnt exceeds m, we break out of the loop because we can only take a contiguous prefix of words from the beginning. Finally, we print ans for the test case.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>t</code> | Stores the remaining number of test cases. |
| <code>n</code> | Stores the total number of words for the current test case. |
| <code>m</code> | Stores the maximum character capacity of the first strip. |
| <code>cnt</code> | Accumulates the total length of words processed so far in the current test case. |
| <code>ans</code> | Tracks the number of words that successfully fit within the capacity m. |
| <code>s</code> | An array of strings holding the words for the current testcase. |

## Why it works

The problem asks for the maximum prefix of words from the input sequence whose combined length does not exceed m. Since words must be taken in the exact given order without gaps, accumulating lengths sequentially and stopping at the first word that violates the capacity constraint correctly identifies the longest valid prefix.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(t \* (n + sum of lengths of s\[i\])) where t is the number of test cases, n is the number of words per test case, and s\[i\] are the words. Across all test cases, reading the input and scanning the words takes time proportional to the total input size, which is well within the 1\-second limit. |
| Auxiliary space | O(n) auxiliary space per test case to store the string array s of size n. |

## Key insights

- Words must be chosen as a prefix from the start of the list, so we never need to skip words.
- A simple running sum of lengths lets us determine the exact cutoff point in a single pass.
- Stopping early with a break statement avoids unnecessary processing once the capacity is exceeded.

## Common mistakes

- Trying to select an optimal subset of words instead of taking a strict prefix from the beginning.
- Forgetting to reset cnt and ans for each test case.
