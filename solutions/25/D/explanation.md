# 25D. Roads not only in Berland

[Problem](https://codeforces.com/contest/25/problem/D) · [Accepted submission](https://codeforces.com/contest/25/submission/400618529) · [C++ source](sol.cpp)

**Technique** · Disjoint Set Union

## Approach

We use a Disjoint Set Union data structure to identify redundant edges in the given graph. As we read each of the n \- 1 edges, we call union\_set. If the two endpoints are already in the same set, we record the edge in the roads vector as a redundant road that can be removed. Otherwise, we merge their sets. After processing all edges, we collect the roots of all separate connected components into the leaders vector. To connect all components into a single tree, we need leaders.size() \- 1 new roads. For each operation, we close a redundant road from roads and build a new road connecting adjacent component leaders.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>p</code> | Stores the parent pointer for each element in the disjoint\-set structure. |
| <code>siz</code> | Stores the size of the tree rooted at each component leader. |
| <code>roads</code> | Stores pairs of endpoints for redundant edges found during set unions. |
| <code>leaders</code> | Stores the distinct representatives of all connected components. |

## Why it works

A graph with n vertices and n \- 1 edges forms a valid tree if and only if it is connected and has no cycles. Every time union\_set encounters an edge whose endpoints share the same root, that edge creates a cycle and is safely marked for removal. Each connected component represents a tree, and merging k components requires exactly k \- 1 additional edges, which corresponds precisely to the number of redundant edges found.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n alpha(n)), where n is the number of cities and alpha is the inverse Ackermann function, due to processing n \- 1 edges with DSU operations. |
| Auxiliary space | O(n) auxiliary space to store the parent array p, component sizes siz, redundant edges roads, and component leaders. |

## Key insights

- Redundant edges in a graph of n vertices and n \- 1 edges correspond exactly to the number of extra cycles, which equals the number of extra components minus one.
- Using Disjoint Set Union allows us to simultaneously detect cycle\-forming edges and group vertices into connected components.
- Any redundant road can be repurposed to bridge separate trees without violating the tree property.

## Common mistakes

- Failing to account for path compression or union by size, which could degrade DSU performance.
- Incorrectly indexing leaders when printing the road redirection plan.
