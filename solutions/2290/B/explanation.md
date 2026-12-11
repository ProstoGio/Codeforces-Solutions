# 2290B. Stubborn Pen

[Problem](https://codeforces.com/contest/2290/problem/B) · [Accepted submission](https://codeforces.com/contest/2290/submission/398282344) · [C++ source](sol.cpp)

**Technique** · Simulation

## Approach

We simulate the automatic behavior of the pen by keeping track of the expected color in ind. Initially, the pen writes in red, but since the pen's color can be manually set before writing the first letter, we set ind to s\[0\] and charge a manual switch if s\[0\] is 'B'. For each subsequent character, if it matches ind, the pen naturally transitions to the opposite color for the next step, so we toggle ind. If it does not match ind, we must perform a manual switch, incrementing cnt. Finally, we output cnt for each test case.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>t</code> | Stores the number of test cases to process. |
| <code>n</code> | Stores the length of the string s for the current test case. |
| <code>s</code> | Stores the input string consisting of 'R' and 'B' characters. |
| <code>ind</code> | Tracks the expected automatic color of the pen as it alternates between 'R' and 'B'. |
| <code>cnt</code> | Counts the total number of manual switches required. |

## Why it works

The pen automatically alternates its color after writing each character. By maintaining the expected automatic color ind starting from the first character, any mismatch between the required character s\[i\] and ind forces a manual switch, and any match correctly updates ind to the next automatic color without requiring a manual switch. This greedy simulation covers all required switches correctly.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n) per test case, where n is the length of the string. Across t test cases, the total time complexity is O(sum of n), which easily runs within the time limit for sum of n &lt;= 10^4. |
| Auxiliary space | O(n) auxiliary space to store the input string s of length n for each test case. |

## Key insights

- The initial pen color can be freely chosen by doing a manual switch before the first character.
- Simulating the pen's automatic color toggles character by character avoids complex math formulas.

## Common mistakes

- Failing to account for the initial manual switch when the first character is 'B'.
