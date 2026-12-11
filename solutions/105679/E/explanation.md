# 105679E. A Symphony of Lights

[Problem](https://codeforces.com/gym/105679/problem/E) · [Accepted submission](https://codeforces.com/gym/105679/submission/372961174) · [C++ source](sol.cpp)

**Technique** · Constructive array generation

## Approach

We read inputs n, x, and y. We first check whether both upward and downward extensions violate the boundaries 1 and n. If they do, we output No and exit. Otherwise, we choose between two constructive branches depending on whether an upward or downward span fits within the limits 1 to n. Within the chosen branch, we populate a vector a by stepping outward from y, reversing part of the segment, and then appending the remaining elements sequentially. Finally, we print Yes and output the contents of vector a.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [6](sol.cpp#L6) | <code>cin&gt;&gt;n&gt;&gt;x&gt;&gt;y;</code> | Reads the problem parameters n, x, and y from standard input. |
| [7-10](sol.cpp#L7-L10) | <code>if(y+x-1&gt;n &amp;&amp; y-x+1&lt;1){</code> | Checks if the requested bounds are impossible to satisfy in both directions, printing No and terminating if so. |
| [12-31](sol.cpp#L12-L31) | <code>if(y+x-1&lt;=n){</code> | Constructs the sequence in increasing order starting around y when the right\-side limit is within n. |
| [32-52](sol.cpp#L32-L52) | <code>}else if(y-x+1&gt;=1){</code> | Constructs the sequence in decreasing order starting around y when the left\-side limit is within 1. |
| [54-58](sol.cpp#L54-L58) | <code>cout&lt;&lt;"Yes\n";</code> | Prints Yes followed by the generated sequence elements separated by spaces. |

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>n</code> | Stores the upper limit of the generated sequence range. |
| <code>x</code> | Stores the count or span constraint used during sequence construction. |
| <code>y</code> | Stores the central or starting value around which the sequence is built. |
| <code>a</code> | Vector storing the generated sequence of integers before printing. |

## Why it works

The algorithm checks the feasibility boundaries upfront. By partitioning into cases based on whether the range fits within \[1, n\] in the positive or negative direction, it directly builds a permutation or sequence meeting the required constraints without missing elements or violating bounds.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n) |
| Auxiliary space | O(n) |

## Key insights

- Feasibility can be determined by testing boundary overlap against 1 and n.
- Sequence construction relies on carefully ordering elements starting from y and appending remaining tails.

## Common mistakes

- Failing to handle edge cases where neither branch can fully accommodate x steps without going out of bounds.
