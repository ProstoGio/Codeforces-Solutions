# 977E. Cyclic Components

[Problem](https://codeforces.com/contest/977/problem/E) · [Accepted submission](https://codeforces.com/contest/977/submission/401890064) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Depth\-first search for connected component degree checking

## Approach

We find all connected components in an undirected graph and count how many of them are simple cycles. A connected component is a simple cycle if and only if every vertex in that component has a degree of exactly two. We iterate through all vertices from 1 to n, and for each unvisited vertex, we run a depth\-first search to traverse its entire connected component. During the DFS, we mark vertices as visited and check if each visited vertex has exactly two neighbors. If any vertex in the component has a degree different from two, we set a global boolean flag isCycle to false. After exploring the full component, if isCycle remains true, we increment our answer counter. We then reset the flag and continue searching for the next unvisited component.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>g</code> | Adjacency list storing the undirected graph edges. |
| <code>used</code> | Visitation array tracking which vertices have been visited during the DFS traversals. |
| <code>isCycle</code> | Boolean flag indicating whether the current connected component satisfies the degree\-two condition for all its vertices. |
| <code>ans</code> | Counter storing the total number of connected components that form valid cycles. |

## Why it works

In an undirected graph, a connected component is a simple cycle if every vertex has degree 2. The DFS visits every vertex in a connected component exactly once, allowing us to verify the degree condition for all vertices in the component. If all vertices in a component have a degree of 2, the component must be a cycle.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n + m) |
| Auxiliary space | O(n + m) |

## Key insights

- A connected component is a cycle if and only if every vertex in the component has a degree of exactly two.
- A single depth\-first search per component is sufficient to both visit all vertices in the component and check their degrees.
