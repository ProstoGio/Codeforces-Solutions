# 1057A. Bmail Computer Network

[Problem](https://codeforces.com/contest/1057/problem/A) · [Accepted submission](https://codeforces.com/contest/1057/submission/400667989) · [C++ source](sol.cpp)

**Technique** · Depth\-First Search (DFS) on a Tree

## Approach

We read the number of routers n and the parent pointers, building an undirected tree using the adjacency list g. We then run a depth\-first search starting from router n to traverse the tree and record the parent of each visited node in the parent array. Because the network forms a tree, rooting the DFS at n allows us to find the unique path back to router 1. Finally, we trace from router 1 using the parent array until we reach router n, printing each router along the way.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [19-24](sol.cpp#L19-L24) | <code>cin&gt;&gt;n;</code> | Reads the number of routers and builds the tree representation by adding edges between each router i and its parent p. |
| [26](sol.cpp#L26) | <code>dfs(n, n);</code> | Starts a depth\-first search from the destination router n, treating n as its own parent initially. |
| [8-16](sol.cpp#L8-L16) | <code>void dfs(int v, int p){</code> | Recursively explores the tree, marking each visited node and recording its parent in the parent array. |
| [28-33](sol.cpp#L28-L33) | <code>int u = 1;</code> | Traverses backward from router 1 to router n using the recorded parent pointers and prints the path. |

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>n</code> | Stores the total number of routers. |
| <code>g</code> | Adjacency list storing the tree connections between routers. |
| <code>used</code> | Tracks visited nodes during the DFS traversal to prevent cycles. |
| <code>parent</code> | Stores the parent of each node as encountered during the DFS from node n. |

## Why it works

The network of routers is given as a tree where each new router connects to an existing router with a smaller index. By running a DFS starting from router n, we can establish parent pointers directed towards n. Following these pointers from router 1 yields the unique simple path between the two routers in the tree.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n) because the DFS visits each router and edge once, and the subsequent path reconstruction visits each router on the path at most once, where n is the number of routers. |
| Auxiliary space | O(n) for the global vectors g, used, and parent, and the recursion stack of the DFS, which can go up to O(n) depth in the worst\-case linear tree structure. |

## Key insights

- Since the input defines a tree, any traversal from router n will naturally find the unique path to any other router.
- Storing parent pointers during the DFS allows us to easily reconstruct the path in reverse order from 1 to n.
