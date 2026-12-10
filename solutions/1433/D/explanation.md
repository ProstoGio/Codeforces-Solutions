# 1433D. Districts Connection

[Problem](https://codeforces.com/contest/1433/problem/D) · [Accepted submission](https://codeforces.com/contest/1433/submission/401105712) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Constructive graph building with depth\-first traversal over gangs

## Approach

We first collect all districts belonging to each gang and count the number of distinct gangs present. If there is only one gang, it is impossible to connect the districts without connecting two districts from the same gang, so we output NO. Otherwise, we start a traversal from a district in the first gang and greedily connect districts belonging to different gangs in a path\-like fashion. Any remaining unconnected districts are attached to a district from a different gang, ensuring all conditions are satisfied and all districts remain reachable.

## Why it works

Connecting districts of different gangs avoids triggering a revolt, and linking through a multi\-gang backbone ensures the graph is fully connected. If multiple gangs exist, we can always find at least one district from a different gang to attach to, as long as we do not run out of cross\-gang options.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n log n) per test case, where n is the number of districts, due to map and set insertions. |
| Auxiliary space | O(n) auxiliary space to store the maps, sets, adjacency lists, and recursion stack. |

## Key insights

- If all districts belong to the same gang, no valid road configuration exists.
- Using a backbone path that alternates between different gangs guarantees connectivity without same\-gang edges.
- Remaining disconnected nodes can safely be attached to a representative of any other gang.

## Common mistakes

- Failing to check whether all districts belong to a single gang before attempting construction.
- Forgetting to handle leftover unvisited nodes that do not fall on the primary traversal path.
