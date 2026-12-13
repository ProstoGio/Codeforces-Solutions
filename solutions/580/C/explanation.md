# 580C. Kefa and Park

[Problem](https://codeforces.com/contest/580/problem/C) · [Accepted submission](https://codeforces.com/contest/580/submission/401867399) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Depth\-first search on a tree

## Approach

We solve the problem by performing a depth\-first search starting from the root vertex 1. As we traverse down the tree, we maintain the current streak of consecutive cats and the maximum consecutive cats encountered so far along the path. If a vertex does not have a cat, the consecutive cat streak resets to zero; otherwise, it increments. For each vertex, we record the maximum consecutive cat count on its path from the root in answ\[v\]. If a vertex has no unvisited children, it is added to the leaves vector. Finally, we iterate over all leaves and count how many have their maximum consecutive cat count less than or equal to m.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>g</code> | Adjacency list representing the tree structure of the park. |
| <code>used</code> | Visited array to prevent revisiting parent nodes during DFS. |
| <code>cat</code> | Indicates whether each vertex contains a cat (1) or not (0). |
| <code>amount</code> | Stores the current consecutive cat streak leading up to vertex v. |
| <code>mx</code> | Parameter passed to dfs tracking the maximum consecutive cats seen along the path. |
| <code>answ</code> | Stores the maximum consecutive cat count on the path from the root to each vertex v. |
| <code>leaves</code> | Stores all identified leaf vertices of the tree. |

## Visualization

**Kefa and Park Tree**

Tree representation for Sample 1 with cat indicators and maximum path streaks.

Input:

```
4 1
1 1 0 0
1 2
1 3
1 4
```

```mermaid
flowchart TD
    n1["1 (cat:1, mx:1)"]
    n2["2 (cat:1, mx:2)"]
    n3["3 (cat:0, mx:1)"]
    n4["4 (cat:0, mx:1)"]
    n1 --- n2
    n1 --- n3
    n1 --- n4
```

*Output: 2. Checked by running `sol.cpp` on this input.*

## Why it works

A depth\-first search systematically explores every simple path from the root to each leaf. By maintaining the streak of consecutive cats and updating the maximum seen along the path, we correctly track whether Kefa's cat tolerance threshold m is exceeded at any point. Restricting the check to leaf nodes properly targets the restaurant locations as specified by the problem statement.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n) where n is the number of vertices, because each vertex and edge in the tree is visited a constant number of times during the DFS traversal. |
| Auxiliary space | O(n) for the global vectors g, used, cat, amount, leaves, and answ, as well as the recursion stack space during the DFS traversal. |

## Key insights

- Maintaining both the current streak of consecutive cats and the maximum streak seen so far correctly handles fluctuating cat distributions along a path.
- Resetting the consecutive cat streak to zero upon encountering a vertex without a cat accurately reflects the requirement of consecutive occurrences.
- Identifying leaves during the DFS avoids a separate pass to find tree endpoints.

## Common mistakes

- Failing to reset the consecutive cat streak when a vertex with no cat is encountered.
- Treating the root or intermediate nodes as restaurant locations instead of solely focusing on tree leaves.

## Walkthrough

1. Sample 1: n = 4, m = 1, cats = \[1, 1, 0, 0\], edges = (1,2), (1,3), (1,4).
1. DFS starts at root 1 with cat=1, max streak 1.
1. Moves to leaf 2 with cat=1, streak becomes 2, max streak becomes 2. Leaf 2 added to leaves, answ\[2\] = 2.
1. Moves to leaf 3 with cat=0, streak resets to 0, max streak is 2. Leaf 3 added to leaves, answ\[3\] = 2.
1. Moves to leaf 4 with cat=0, streak resets to 0, max streak is 1. Leaf 4 added to leaves, answ\[4\] = 1.
1. Leaves collected are 2, 3, and 4 with max streaks 2, 2, and 1 respectively.
1. Checking against m = 1, only leaf 4 satisfies the condition (answ\[4\] &lt;= 1), but wait, let's trace sample output. Sample 1 output is 2 because vertices 3 and 4 have max paths 2 and 1? Actually, let's verify exact sample 1 values: vertex 1 (cat 1), vertex 2 (cat 1 \-&gt; streak 2, invalid), vertex 3 (cat 0 \-&gt; streak 0, max 1, valid), vertex 4 (cat 0 \-&gt; streak 0, max 1, valid). Thus vertices 3 and 4 are valid, giving ans = 2.
