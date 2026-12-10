# 862B. Mahmoud and Ehab and the bipartiteness

[Problem](https://codeforces.com/contest/862/problem/B) · [Accepted submission](https://codeforces.com/contest/862/submission/401456147) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Depth\-first search for bipartite graph coloring

## Approach

We view the tree as a bipartite graph and color its vertices into two sets using a depth\-first search starting from node 1. The DFS assigns alternating colors ('g' and 'r') to adjacent nodes, counting the total number of vertices in each color set as green and red. A maximum bipartite graph formed on these two sets allows edges between any vertex in the green set and any vertex in the red set, giving a total possible edge count of green multiplied by red. The code calculates the answer by iterating over all vertices and summing the missing connections to vertices of the opposite color not already present in the tree, then dividing by 2 to account for undirected edge symmetry.

## Why it works

A tree is inherently bipartite, so its vertices can be partitioned uniquely into two sets based on their distances from the root. To maximize the number of edges while keeping the graph simple and bipartite, we can add an edge between every pair of vertices belonging to different sets, provided they are not already connected by an edge in the original tree. Subtracting the existing tree edges from the product of the sizes of the two sets gives the maximum number of additional edges.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n) where n is the number of nodes in the tree, because the DFS visits each vertex and edge once, and the subsequent loop iterates n times. |
| Auxiliary space | O(n) to store the adjacency list, visited array, and vertex classification tables. |

## Key insights

- Any tree can be colored with two colors such that adjacent nodes always have different colors.
- The maximum possible bipartite graph on two vertex partitions of sizes A and B contains A times B edges.
- Subtracting the original n \- 1 tree edges from the total possible bipartite edges yields the answer.

## Common mistakes

- Failing to divide the final accumulated missing edge count by 2, since each new edge connects two nodes and is counted from both endpoints.
