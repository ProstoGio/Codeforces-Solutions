# 2167B. Your Name

[Problem](https://codeforces.com/contest/2167/problem/B) · [Accepted submission](https://codeforces.com/contest/2167/submission/346655216) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Character frequency counting and comparison

## Approach

We determine whether string s can be rearranged to form string t by comparing the character frequencies of both strings. For each test case, we initialize two frequency vectors s2 and t2 of size 150. We iterate through both strings to count how many times each ASCII character appears in s and t. Then, we check if the counts match for each character present in t. If any character count differs, we mark ind as 1, print No, and break out of the loop. If the loop completes without any mismatch, we print Yes.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>s2</code> | Frequency vector storing the count of each character in string s. |
| <code>t2</code> | Frequency vector storing the count of each character in string t. |
| <code>ind</code> | Flag variable indicating whether a frequency mismatch has been found (1) or not (0). |

## Why it works

Two strings can be rearranged into each other if and only if they contain the exact same multiset of characters. Counting frequencies using character values as indices correctly verifies whether both strings have identical character counts.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(q \* n) where q is the number of test cases and n is the length of the strings. |
| Auxiliary space | O(A) where A is the fixed alphabet size of 150 for the frequency vectors. |

## Key insights

- Anagram checking only requires comparing character frequencies, ignoring order.
- Using fixed\-size vectors indexed by ASCII values provides an efficient hash\-map alternative for lowercase Latin letters.

## Common mistakes

- Forgetting to reset or reallocate frequency vectors per test case, which could cause stale counts from previous iterations.

## Walkthrough

1. For test case 1 with n = 7, s = "humitsa", t = "mitsuha", the character counts for both strings match completely, so ind remains 0 and "Yes" is printed.
