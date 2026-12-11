# 1968B. Prefiquence

[Problem](https://codeforces.com/contest/1968/problem/B) · [Accepted submission](https://codeforces.com/contest/1968/submission/259539296) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Two pointers

## Approach

We find the longest prefix of string a that is a subsequence of string b using a greedy two\-pointer approach. We iterate through each character of string a using index i while maintaining a pointer j for string b. For each character a\[i\], we scan forward in string b starting from j until we find a matching character b\[j\]. If a match is found, we increment our match count k, advance j past the matched character, and proceed to the next character of a. If we reach the end of string b without finding a match for a\[i\], we terminate the search early because no further characters of a can be matched in order.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>j</code> | Tracks the current index in string b as we search for characters from string a. |
| <code>k</code> | Counts how many characters from the prefix of a have been matched successfully as a subsequence in b. |
| <code>p</code> | Flag variable for each iteration of the outer loop to check whether a match for a\[i\] was found in b. |

## Visualization

**Trace for a = "10011", b = "1110"**

Step\-by\-step state of i, a\[i\], j, b\[j\], k, and p.

Input:

```
1
5 4
10011
1110
```

| i | a[i] | j | b[j] | k | p |
| --- | --- | --- | --- | --- | --- |
| 0 | 1 | 0 | 1 | 1 | 1 |
| 1 | 0 | 3 | 0 | 2 | 1 |
| 2 | 0 | 4 | — | 2 | 0 |

*Output: 2. Checked by running `sol.cpp` on this input.*

## Why it works

Greedily matching each character of a at the earliest possible position in b leaves the maximum remaining prefix of b available for subsequent characters of a. Since subsequences must preserve relative order, advancing pointer j as soon as a match is found ensures we never consume characters of b prematurely or skip valid matching opportunities.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n + m) per test case, where n is the length of string a and m is the length of string b. The pointer j only moves forward and is incremented at most m times across all iterations of the loop over a. |
| Auxiliary space | O(n + m) to store the input strings a and b. |

## Key insights

- A greedy approach that matches characters as early as possible in the target string always yields the longest valid prefix subsequence.
- The pointer in the target string b never needs to move backwards because relative order must be preserved.
- The outer loop can terminate early as soon as a single character from string a cannot be found in the remaining portion of string b.

## Common mistakes

- Failing to break out of the inner loop once a match is found, which would incorrectly match multiple characters of a to the same or later positions improperly.

## Walkthrough

1. For the first test case with a = "10011" and b = "1110" (n=5, m=4):
1. i=0: a\[0\]='1'. We scan b from index j=0. At b\[0\]='1', it matches a\[0\]. We increment k to 1, set p=1, advance j to 1, and break.
1. i=1: a\[1\]='0'. We scan b starting from j=1. At b\[1\]='1', b\[2\]='1', no match. At b\[3\]='0', it matches a\[1\]. We increment k to 2, set p=1, advance j to 4, and break.
1. i=2: a\[2\]='0'. We scan b starting from j=4. Since j &lt; m (4 &lt; 4) is false, the inner loop does not run. p remains 0, so the outer loop breaks.
1. The final output is k = 2.
