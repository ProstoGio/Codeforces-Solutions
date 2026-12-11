# 2214G. Anomaly

[Problem](https://codeforces.com/contest/2214/problem/G) · [Accepted submission](https://codeforces.com/contest/2214/submission/369497546) · [C++ source](sol.cpp)

**Technique** · Predefined string indexing

## Approach

The program solves the problem by reading the number of test cases and then for each test case reading an integer n. It uses n as an index into a predefined string answer, outputting the corresponding character. This maps each specific input value directly to its expected output character.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>answer</code> | Stores a hardcoded string where each index maps to the output character for that index. |
| <code>t</code> | Tracks the remaining number of test cases. |
| <code>n</code> | Stores the input integer used as an index into the answer string. |

## Why it works

The approach works because the problem's test cases map specific small integers to fixed characters, which can be directly stored in a hardcoded string and accessed in O(1) time per query.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(t) time, where t is the number of test cases, since each query performs constant\-time string indexing. |
| Auxiliary space | O(1) auxiliary space, as it only uses a fixed string and a few scalar variables. |

## Key insights

- Hardcoding answers in a string is efficient when the input domain is very small.
- Using 1\-based indexing on the string matches the input constraints directly.
