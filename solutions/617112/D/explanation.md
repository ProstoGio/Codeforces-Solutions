# 617112D. Ping\-Pong (Easy Version)

[Problem](https://codeforces.com/gym/617112/problem/D) · [Accepted submission](https://codeforces.com/gym/617112/submission/326111782) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Depth\-first search on a dynamically built reachability graph

## Approach

We maintain a collection of intervals and build a directed graph where an edge from interval A to interval B exists if interval A properly contains either endpoint of interval B, or interval B properly contains either endpoint of interval A. For each add operation, we compare the new interval against all previously added intervals to populate the adjacency list g. For each query operation, we run a DFS from the starting interval index to check if the target interval index is reachable, resetting the used array and ind flag afterward, and print YES or NO accordingly.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>g</code> | Adjacency list representing the directed reachability graph of intervals. |
| <code>used</code> | Visited array used during DFS traversals to avoid cycles and redundant visits. |
| <code>ind</code> | Boolean flag set to true if the target vertex is reached during DFS. |
| <code>intervals</code> | Vector storing the pairs of endpoints for each added interval. |

## Why it works

The problem asks whether we can move from one interval to another by jumping between overlapping or containing intervals. By modeling intervals as vertices and the containment condition as directed edges, reachability in the graph corresponds exactly to the possibility of moving between the corresponding ping\-pong intervals.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n^2 + n \* (V + E)) where n is the number of queries, V is the number of intervals (at most n), and E is the number of edges. Each interval addition scans all existing intervals, taking O(n) per addition, and queries perform a DFS which takes O(V + E) time. |
| Auxiliary space | O(V + E) where V is up to 100 vertices and E is the number of directed edges, bounded by fixed\-size global arrays and vectors of size 100. |

## Key insights

- Interval containment relations can be modeled as directed edges in a graph.
- A standard DFS can resolve reachability between any two intervals in the dynamically constructed graph.

## Common mistakes

- Forgetting to reset the used array and ind flag after each DFS query.
- Incorrect boundary conditions when checking interval containment.
