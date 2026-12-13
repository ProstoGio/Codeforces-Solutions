# 103B. Cthulhu

[Problem](https://codeforces.com/contest/103/problem/B) · [Accepted submission](https://codeforces.com/contest/103/submission/401858985) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Disjoint Set Union

## Approach

We use a Disjoint Set Union data structure to check if the graph is a single connected component containing exactly one cycle. First, we initialize each vertex as a separate set. As we read each edge, we check whether its endpoints already belong to the same set; if they do, we record a redundant edge by setting ind to true and incrementing cnt. We then union the endpoints. After processing all edges, we insert the set leader of every vertex into a C++ set to count the number of connected components. Finally, we output FHTAGN\! if the graph is connected (leaders.size() == 1) and contains exactly one cycle (ind is true and cnt == 1), and NO otherwise.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>p</code> | Stores the parent pointer for each vertex in the DSU structure. |
| <code>siz</code> | Stores the size of each tree to guide union by size. |
| <code>ind</code> | A boolean flag set to true when an edge connects two vertices already in the same set. |
| <code>cnt</code> | Counts the number of redundant edges that form cycles. |
| <code>leaders</code> | A set storing all unique component leaders to verify graph connectivity. |

## Why it works

A connected graph with n vertices and m edges is a single component containing a simple cycle and trees attached to it if and only if n equals m and the graph is connected. A tree has n \- 1 edges. Adding one extra edge to a connected graph creates exactly one simple cycle, making the total number of edges equal to n. The DSU verifies that the graph is fully connected and that there is exactly one redundant edge that triggers a cycle.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n + m alpha(n)) where n is the number of vertices, m is the number of edges, and alpha is the inverse Ackermann function. |
| Auxiliary space | O(n) auxiliary space for the DSU arrays and leader set. |

## Key insights

- A Cthulhu graph graph structure with n vertices and m edges requires exactly n vertices and n edges.
- Checking if leaders.size() == 1 ensures the entire graph is connected.
- Counting redundant edge insertions during DSU processing successfully detects the presence of a single cycle.

## Common mistakes

- Forgetting to check if the graph is fully connected can lead to accepting disconnected components that happen to contain a cycle.
