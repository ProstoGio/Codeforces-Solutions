# 672273A. მიღწევადობა

[Problem](https://codeforces.com/gym/672273/problem/A) · [Accepted submission](https://codeforces.com/gym/672273/submission/363706647) · [C++ source](sol.cpp)

**Technique** · Depth\-first search and topological ordering

## Approach

The code solves a reachability problem on a directed graph using depth\-first search traversals. First, it reads the graph structure into an adjacency list g. It then runs a DFS starting from vertex s, followed by additional DFS calls for any unvisited vertices to record their post\-order exit times in t\_out. After reversing t\_out, it resets the visited state and counts components or reachability extensions using a second DFS variant dfs2. Finally, it prints the accumulated answer count.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [8-17](sol.cpp#L8-L17) | <code>void dfs(int v){</code> | Performs a standard depth\-first search to compute the exit times of vertices and record them in t\_out. |
| [19-26](sol.cpp#L19-L26) | <code>void dfs2(int v){</code> | Performs another depth\-first search to mark all reachable vertices from a given starting vertex. |
| [30-31](sol.cpp#L30-L31) | <code>cin&gt;&gt;n&gt;&gt;m&gt;&gt;s;</code> | Reads the number of vertices n, edges m, and start vertex s, then populates the adjacency list g. |
| [34-39](sol.cpp#L34-L39) | <code>dfs(s);</code> | Runs dfs starting from s, and then runs dfs on any unvisited vertices to ensure all components are processed. |
| [40-43](sol.cpp#L40-L43) | <code>reverse(t_out.begin(), t_out.end());</code> | Clears and resets the used vector, reverses t\_out, and initiates dfs2 from the source s. |
| [44-49](sol.cpp#L44-L49) | <code>if(!used[t_out[i]]){</code> | Iterates through the sorted exit times, incrementing the answer and invoking dfs2 on any unvisited vertices. |
| [53](sol.cpp#L53) | <code>cout&lt;&lt;answer&lt;&lt;"\n";</code> | Prints the final computed answer. |

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>g</code> | Adjacency list storing the directed graph with a maximum capacity of 50000 nodes. |
| <code>used</code> | Visited flag vector tracking whether a vertex has been visited during depth\-first searches. |
| <code>t_out</code> | Vector storing vertices in order of their completion times from the first DFS traversal. |

## Why it works

The algorithm leverages depth\-first search to explore graph connectivity and orders vertices by their exit times. By resetting visited states and processing vertices in reversed exit order, it correctly identifies reachable components or components that can be reached from the source.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n + m) where n is the number of vertices and m is the number of edges, as each vertex and edge is visited a constant number of times across the DFS traversals. |
| Auxiliary space | O(n + m) to store the adjacency list g, visited vector used, and the exit time vector t\_out. |

## Key insights

- Using multiple DFS passes allows tracking both traversal order and reachability on directed graphs.
- Reversing the exit times vector t\_out helps process nodes in a reverse topological\-like order for subsequent reachability checks.
- Resetting the used vector between phases permits independent reachability phases without state pollution.

## Common mistakes

- Failing to reset the used vector correctly before running the second DFS phase.
- Assuming 0\-indexed vs 1\-indexed vertices without adjusting input reading.
