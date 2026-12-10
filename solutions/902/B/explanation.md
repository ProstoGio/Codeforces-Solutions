# 902B. Coloring a Tree

[Problem](https://codeforces.com/contest/902/problem/B) · [Accepted submission](https://codeforces.com/contest/902/submission/400953206) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Depth\-first search greedy traversal

## Approach

We iterate through the vertices from the root down to the leaves in index order. For each vertex, we check whether its current color matches its target color. If it does not match, we increment our operation count and perform a depth\-first search starting from this vertex to update the color of its entire subtree to the target color. We then reset our visited array and continue checking the remaining vertices. Finally, we output the total operation count.

## Why it works

Because we process vertices in increasing order of their indices, which respects the topological parent\-child hierarchy in a tree where parents have smaller indices than children, any required color change applied at an ancestor propagates downward. If a child's color does not match its required color after its ancestors have been processed, changing the color of the subtree rooted at that child is both necessary and sufficient to fix it without disturbing already correct ancestors.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n^2) where n is the number of vertices, because in the worst case we may perform a DFS of up to O(n) steps for each of the n vertices. |
| Auxiliary space | O(n) auxiliary space to store the tree adjacency lists, color arrays, parent pointers, and recursion stack. |

## Key insights

- Processing vertices in increasing order of their indices naturally respects the tree hierarchy where parents are numbered before their children.
- Whenever a vertex does not match its target color, recoloring its subtree is mandatory to fix it.
- Resetting the visited array after each subtree recoloring allows independent subtree updates.

## Common mistakes

- Failing to reset the visited array between DFS runs, which would prevent correct traversal of overlapping subtrees.
