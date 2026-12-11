# 1850A. To My Critics

[Problem](https://codeforces.com/contest/1850/problem/A) · [Accepted submission](https://codeforces.com/contest/1850/submission/232408110) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Sorting and linear scan

## Approach

We read the number of test cases n. For each test case, we read three integers into an array a. We sort the array a in ascending order so that the two largest elements are placed at indices 1 and 2. We then check whether the sum of a\[1\] and a\[2\] is greater than or equal to 10. If it is, we record "YES" in the answer array k; otherwise, we record "NO". After processing all test cases, we print the stored answers sequentially.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>n</code> | Stores the number of test cases. |
| <code>k</code> | An array of strings that stores the output 'YES' or 'NO' for each test case. |
| <code>a</code> | An array of three integers holding the digits for the current test case. |

## Why it works

Sorting the three digits ensures that the two largest elements are combined to form the maximum possible sum of any two distinct digits. If this maximum possible sum is less than 10, then no other pair of digits can possibly reach a sum of 10 or more.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(t log 3), where t is the number of test cases. Sorting an array of three elements takes a constant number of operations. |
| Auxiliary space | O(t) auxiliary space to store the answers in the string array k of size n. |

## Key insights

- Sorting three elements takes negligible constant time.
- Checking only the two largest digits is sufficient to determine if any pair sums to at least 10.

## Common mistakes

- Allocating a Variable Length Array (VLA) using string k\[n\] is a non\-standard C++ extension, though accepted by some compilers.
