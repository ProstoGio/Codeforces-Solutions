# 20C. Dijkstra?

[Problem](https://codeforces.com/contest/20/problem/C) · [Accepted submission](https://codeforces.com/contest/20/submission/359074568) · [C++ source](sol.cpp)

**Technique** · Dijkstra with a min\-heap and parent reconstruction

## Approach

Start at vertex 1 with distance zero. Whenever an edge offers a shorter route, update the distance and store the vertex that supplied it. Once the queue empties, follow those parent pointers from n back to 1 and reverse the path.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [24](sol.cpp#L24) | <code>p[u]=v;</code> | Remembers the predecessor for the newly improved distance. |

## Why it works

Nonnegative edge weights make the smallest current tentative distance final when its vertex first reaches the front of the heap. Each successful relaxation stores a real edge on a shortest route to its endpoint. A later stale heap entry can rescan edges using the current distance, which does not invalidate the result.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n + m log(m + 1) + sum of deg(v)^2) as an upper bound for n vertices and m edges. There are O(m) heap entries, and a vertex can be popped more than once and rescan its neighbors. |
| Auxiliary space | O(n + m) for the graph, heap, distance and parent arrays, and output path. The vertex arrays are reserved to the submission's input bound. |

## Key insights

- A stale\-distance check would avoid repeated scans. This submission omits that check, so its bound must account for them.
