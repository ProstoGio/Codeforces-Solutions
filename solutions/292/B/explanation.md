# 292B. Network Topology

[Problem](https://codeforces.com/contest/292/problem/B) · [Accepted submission](https://codeforces.com/contest/292/submission/358416008) · [C++ source](sol.cpp)

**Technique** · Degree counting for graph topology

## Approach

Build the undirected adjacency lists and count how many vertices have each degree. Compare that histogram to the patterns for a bus, ring, and star. If none matches, print unknown topology.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [20](sol.cpp#L20) | <code>cnt[g[i].size()]++;</code> | Records the degree of the current vertex in the histogram. |

## Why it works

For a connected simple graph, two degree\-one vertices with all others of degree two force a path, all degrees two force a cycle, and a vertex adjacent to every other vertex with all other degrees one forces a star. The degree test relies on connectivity.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n + m) for n vertices and m cables, excluding initialization of the fixed\-capacity buffers. |
| Auxiliary space | O(n + m) graph and counters, with vertex capacity reserved to the submission's input bound. |

## Key insights

- Without connectivity, disjoint cycles can have the same degree histogram as a single ring.
