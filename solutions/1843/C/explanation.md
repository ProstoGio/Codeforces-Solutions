# 1843C. Sum in Binary Tree

[Problem](https://codeforces.com/contest/1843/problem/C) · [Accepted submission](https://codeforces.com/contest/1843/submission/211001102) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Bit\-shift path traversal

## Approach

We read the number of test cases t and loop through each. For every test case, we read a vertex number num and initialize sum to num. We then climb the binary tree from the given node to the root by repeatedly integer dividing the current node index by 2 until it reaches 1. At each step, we add the parent node index i/2 to sum. Finally, we print the accumulated sum.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>t</code> | Stores the remaining number of test cases to process. |
| <code>num</code> | Stores the input vertex label for the current test case. |
| <code>sum</code> | Accumulates the sum of all vertex numbers on the path from the root to num. |
| <code>i</code> | Tracks the current node during the upward traversal from num to the root. |

## Why it works

In a standard 1\-indexed complete binary tree where children of node i are 2\*i and 2\*i+1, the parent of any node x is always x/2. Therefore, tracing the path from a node to the root simply visits the sequence of ancestors obtained by successive integer division by 2. Summing these values gives the exact sum of the path.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(t log n), where t is the number of test cases and n is the vertex number. Each test case takes logarithmic time relative to the value of n because we divide by 2 in each iteration. |
| Auxiliary space | O(1) auxiliary space, as only a few scalar variables are maintained. |

## Key insights

- The parent of any node x in this binary tree representation is given by x / 2.
- Climbing from a node to the root visits all ancestors in logarithmic steps.
- Using 64\-bit integers (long long) prevents overflow up to 10^16.

## Common mistakes

- Using standard 32\-bit integers instead of long long, which would overflow for large node indices up to 10^16.
