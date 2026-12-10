# 893C. Rumor

[Problem](https://codeforces.com/contest/893/problem/C) · [Accepted submission](https://codeforces.com/contest/893/submission/401108219) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Depth\-first search on connected components

## Approach

We model the characters and friendships as an undirected graph where each character is a vertex with a given bribe cost. To ensure all characters in a connected component receive the rumor, we only need to bribe the single cheapest character within that component. The algorithm iterates through all characters from 1 to n. If a character has not been visited yet, we trigger a depth\-first search to traverse their entire connected component, tracking the minimum bribe cost among all visited nodes. We then add this minimum cost to our total running sum, reset the tracker, and continue until all components are processed.

## Why it works

Friendship edges allow the rumor to propagate for free across any connected component. Bribing the character with the minimum cost in a component is both necessary and sufficient to spread the rumor to all other vertices in that component. Summing the minimum costs of all independent connected components yields the absolute minimum total gold required.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n + m), where n is the number of characters and m is the number of friendships, since each vertex and edge is visited at most once during the depth\-first search. |
| Auxiliary space | O(n + m) to store the adjacency list representation of the graph, the visited status array, and the recursion stack for the depth\-first search. |

## Key insights

- Characters belonging to the same connected component share the rumor freely, so bribing one suffices for the entire component.
- Bribing the character with the absolute minimum cost in each component greedily minimizes the total expense.
- Unconnected characters form trivial components of size one, meaning each isolated character must be bribed individually.

## Common mistakes

- Forgetting to use 64\-bit integers for costs can cause overflow issues since gold amounts and totals can exceed standard integer limits.
