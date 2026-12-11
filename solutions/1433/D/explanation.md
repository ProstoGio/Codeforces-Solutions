# 1433D. Districts Connection

[Problem](https://codeforces.com/contest/1433/problem/D) · [Accepted submission](https://codeforces.com/contest/1433/submission/401105712) · [C++ source](sol.cpp)

**Technique** · Constructive graph traversal with DFS

## Approach

We read each test case and collect the district gangs in a set and map. If there is only one unique gang, connecting all districts is impossible, so we print NO. Otherwise, we start a custom DFS from a district of the first gang and greedily traverse to districts of different gangs to form a connected path of alternating gang types. After the DFS visits a subset of districts, any remaining unvisited districts are attached directly to a district of a different gang using the pre\-grouped gang lists. Finally, we reset all global data structures for the subsequent test cases.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>a</code> | Stores the gang ID for each district. |
| <code>used</code> | Tracks whether a district has been visited during the DFS. |
| <code>m</code> | Maps each gang ID to a vector of district indices belonging to that gang. |
| <code>m2</code> | Maps each district index to its corresponding gang ID. |
| <code>gangs</code> | Stores the set of unique gang IDs present in the test case. |
| <code>path</code> | Stores the sequence of visited district indices forming the main path. |
| <code>k</code> | Index offset used to fetch districts from gang vectors during DFS. |

## Why it works

Connecting districts of different gangs prevents any same\-gang revolts. Since there are at least two distinct gangs, we can always form a backbone path alternating between different gangs, and attach any leftover districts to a district from a different gang, ensuring full connectivity.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(N log N) per test case, where N is the number of districts. Inserting into maps and sets takes logarithmic time per district, and the DFS and attachment loops visit each district a constant number of times. |
| Auxiliary space | O(N) auxiliary space for the vectors, maps, and sets storing district assignments and visited states. |

## Key insights

- If all districts belong to a single gang, no valid tree of roads can be constructed.
- A backbone path can be constructed by hopping between different gangs using their indexed lists.
- Any districts left unvisited by the DFS can be easily connected by picking a district from a different gang.
