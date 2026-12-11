# 25D. Roads not only in Berland

[Problem](https://codeforces.com/contest/25/problem/D) · [Accepted submission](https://codeforces.com/contest/25/submission/400618529) · [C++ source](sol.cpp)

**Technique** · Disjoint Set Union

## Approach

We use a Disjoint Set Union data structure to identify redundant edges in the given graph. As we read each of the n \- 1 edges, we call union\_set. If the two endpoints are already in the same set, we record the edge in the roads vector as a redundant road that can be removed. Otherwise, we merge their sets. After processing all edges, we collect the roots of all separate connected components into the leaders vector. To connect all components into a single tree, we need leaders.size() \- 1 new roads. For each operation, we close a redundant road from roads and build a new road connecting adjacent component leaders.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [8-11](sol.cpp#L8-L11) | <code>void make_set(int v){</code> | Initializes each city as its own parent with a set size of one. |
| [13-16](sol.cpp#L13-L16) | <code>int find_set(int v){</code> | Finds the representative of the set containing vertex v using path compression. |
| [18-28](sol.cpp#L18-L28) | <code>void union_set(int aa, int bb){</code> | Unites two sets or records the edge as redundant if they already belong to the same set. |
| [31-39](sol.cpp#L31-L39) | <code>for(int i=0; i&lt;n-1; i++){</code> | Reads all existing roads, processing each through union\_set to find extra edges and connected components. |
| [41-46](sol.cpp#L41-L46) | <code>vector&lt;int&gt; leaders;</code> | Collects the root representative of each connected component. |
| [47-50](sol.cpp#L47-L50) | <code>cout&lt;&lt;leaders.size()-1&lt;&lt;"\n";</code> | Prints the total number of operations needed followed by the specific road closures and new connections. |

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
