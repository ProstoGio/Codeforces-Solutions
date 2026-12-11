# 1433D. Districts Connection

[Problem](https://codeforces.com/contest/1433/problem/D) · [Accepted submission](https://codeforces.com/contest/1433/submission/401105712) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Constructive graph traversal with DFS

## Approach

We read each test case and collect the district gangs in a set and map. If there is only one unique gang, connecting all districts is impossible, so we print NO. Otherwise, we start a custom DFS from a district of the first gang and greedily traverse to districts of different gangs to form a connected path of alternating gang types. After the DFS visits a subset of districts, any remaining unvisited districts are attached directly to a district of a different gang using the pre\-grouped gang lists. Finally, we reset all global data structures for the subsequent test cases.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [58-67](sol.cpp#L58-L67) | <code>cin&gt;&gt;t;</code> | Reads the number of test cases and processes each test case by reading the district gang assignments, populating maps and sets. |
| [68-72](sol.cpp#L68-L72) | <code>if(gangs.size()==1){</code> | Checks if all districts belong to the same gang, printing NO and resetting state if true. |
| [82-85](sol.cpp#L82-L85) | <code>int g1 = *(gangs.begin());</code> | Picks the first gang and its first district as the starting point for the DFS traversal. |
| [24-55](sol.cpp#L24-L55) | <code>void dfs(int v, int g){</code> | Performs a custom DFS traversal that visits districts belonging to alternating gangs to build a spanning path without connecting same\-gang districts. |
| [87-90](sol.cpp#L87-L90) | <code>cout&lt;&lt;"YES\n";</code> | Prints YES and outputs the edges formed by consecutive nodes in the path. |
| [92-105](sol.cpp#L92-L105) | <code>for(int i=1; i&lt;=n; i++){</code> | Connects any remaining unvisited districts to a district belonging to a different gang. |
| [107](sol.cpp#L107) | <code>reset();</code> | Clears all global data structures and counters for the next test case. |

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
