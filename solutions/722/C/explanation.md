# 722C. Destroying Array

[Problem](https://codeforces.com/contest/722/problem/C) · [Accepted submission](https://codeforces.com/contest/722/submission/354294212) · [C++ source](sol.cpp)

**Technique** · Reverse activation with disjoint\-set unions

## Approach

Process the deletion order backward so each step reactivates one element. Start a component with its value, then merge it with each active neighbor and maintain the greatest component sum. Reverse the stored maxima and print the states after forward deletions.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [45](sol.cpp#L45) | <code>if(b[i]&gt;1 &amp;&amp; c[b[i]-1]!=-1)union_set(b[i]-1, b[i]);</code> | Merges the activated position with its left component when that neighbor is active. |

## Why it works

Active components are exactly the contiguous surviving segments. Activating one position creates a singleton and can only join the neighboring segments. Since the input values are nonnegative, a merge cannot make the best earlier sum too large, so a running maximum suffices.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n log(n + 1)) amortized upper bound for n elements using path compression without union by rank or size. |
| Auxiliary space | O(n) for arrays, saved answers, and worst\-case find recursion. |

## Key insights

- The initial zero represents the state after the last deletion. The fully restored state is omitted from the output.
