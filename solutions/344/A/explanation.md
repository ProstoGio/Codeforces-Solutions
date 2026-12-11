# 344A. Magnets

[Problem](https://codeforces.com/contest/344/problem/A) · [Accepted submission](https://codeforces.com/contest/344/submission/209194121) · [C++ source](sol.cpp)

**Technique** · Counting runs by adjacent magnet changes

## Approach

Store the magnets in order. Each pair of neighbors with different orientations starts a new group, and the first magnet gives the initial group. This submission attempts to include that initial group via one extra comparison at the end.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [13](sol.cpp#L13) | <code>if(a[i]!=a[i+1])quanity_of_groups++;</code> | Compares adjacent orientations, including one invalid access on the final iteration. |

## Why it works

The run\-counting rule is one plus the number of changes between valid neighbors. The submitted loop reads a\[n\] at its final step because the last valid index is n − 1, so that step is undefined behavior. To implement the stated rule reliably, initialize the count to one and limit comparisons to existing neighbors.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n) for n magnets in the intended linear scan. |
| Auxiliary space | O(n) for the stored magnets. |

## Key insights

- An accepted verdict does not make an out\-of\-bounds read valid C++.
