# 500A. New Year Transportation

[Problem](https://codeforces.com/contest/500/problem/A) · [Accepted submission](https://codeforces.com/contest/500/submission/400669640) · [C++ source](sol.cpp)

**Technique** · Depth\-first search (DFS) reachability

## Approach

We model the transportation system as a directed graph where each cell i has a directed edge to cell i + a. We read n and t, then read n \- 1 transition values and build the adjacency list g. We run a depth\-first search starting from cell 1 to traverse all reachable cells, marking them in the used array. Finally, we check if the target cell t is marked as visited in used, printing YES if it is and NO otherwise.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [16-17](sol.cpp#L16-L17) | <code>cin&gt;&gt;n&gt;&gt;t;</code> | Read the number of cells n and the target cell t from standard input. |
| [18-22](sol.cpp#L18-L22) | <code>g[i].push_back(i+a);</code> | Read each portal shift a and add a directed edge from cell i to cell i + a in the adjacency list g. |
| [24](sol.cpp#L24) | <code>dfs(1);</code> | Start a depth\-first search from cell 1 to mark all reachable cells. |
| [7-14](sol.cpp#L7-L14) | <code>void dfs(int v){</code> | Mark the current vertex v as visited and recursively visit all unvisited neighbors. |
| [25-29](sol.cpp#L25-L29) | <code>if(!used[t]){</code> | Check if the target cell t was visited, printing NO if not and YES otherwise. |

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>g</code> | Adjacency list representing the directed graph of portals between cells. |
| <code>used</code> | Boolean visitation array tracking which cells have been reached during the DFS. |

## Visualization

**DFS Reachability on Sample 1**

Graph traversal from cell 1 to target cell 4

Input:

```
8 4
1 2 1 2 1 2 1
```

```mermaid
flowchart LR
    n1["1 (visited)"]
    n2["2 (visited)"]
    n3["3"]
    n4["4 (visited)"]
    n1 --> n2
    n2 --> n4
```

*Output: YES. Checked by running `sol.cpp` on this input.*

## Why it works

The portals only allow moving forward from cell i to cell i + a, forming a directed acyclic graph where each node has out\-degree one. Running DFS from cell 1 correctly visits every cell that can be reached via any sequence of portal transitions. Since reachability is an equivalence relation transitive property in this directed path structure, checking used\[t\] definitively determines if cell t is reachable.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n) |
| Auxiliary space | O(n) |

## Key insights

- The transportation system forms a directed graph with at most one outgoing edge per node, making reachability equivalent to following paths from the start node.
- A standard visited array with DFS is sufficient to find all connected nodes without needing complex cycle detection.
