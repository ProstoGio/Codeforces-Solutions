# 115A. Party

[Problem](https://codeforces.com/contest/115/problem/A) · [Accepted submission](https://codeforces.com/contest/115/submission/400666690) · [C++ source](sol.cpp)

**Technique** · Depth\-first search for tree height

## Approach

We read the employee manager relationships and represent them as directed edges pointing from each employee to their manager. Since each employee has at most one manager and there are no cycles, the company structure forms a collection of trees rooted at employees with no manager. To find the minimum number of groups, which equals the maximum depth of any tree, we launch a depth\-first search from every employee node upward to their managers. For each start node, we count how many nodes are visited along the path to the root. We keep track of the maximum count obtained over all starting nodes and print this value as the answer.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [20-27](sol.cpp#L20-L27) | <code>cin&gt;&gt;n;</code> | Reads the number of employees and builds the graph by adding a directed edge from each employee to their manager. |
| [29-35](sol.cpp#L29-L35) | <code>for(int i=1; i&lt;=n; i++){</code> | Iterates through each employee as a starting node, running a depth\-first search to find the chain length up to the root. |
| [8-16](sol.cpp#L8-L16) | <code>void dfs(int v){</code> | Recursively visits unvisited managers, marking nodes and incrementing the count for each step along the chain. |
| [31-34](sol.cpp#L31-L34) | <code>mx=max(mx, cnt);</code> | Updates the maximum chain length found so far, then resets the visited array and counter for the next traversal. |
| [45-46](sol.cpp#L45-L46) | <code>cout&lt;&lt;mx;</code> | Prints the maximum group count required, which corresponds to the maximum depth among all employee hierarchies. |

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>g</code> | Adjacency list storing the manager relationships for each employee. |
| <code>used</code> | Visited flag array reset before each DFS traversal. |
| <code>cnt</code> | Counter tracking the length of the current manager chain. |
| <code>mx</code> | Stores the maximum chain length found across all starting nodes. |

## Visualization

**Employee Manager Tree**

Graph representation for the first sample input

Input:

```
5
-1
1
2
1
-1
```

```mermaid
flowchart TD
    n1["1 (-1)"]
    n2["2 (1)"]
    n3["3 (2)"]
    n4["4 (1)"]
    n5["5 (-1)"]
    n2 --> n1
    n3 --> n2
    n4 --> n1
```

*Output: 3. Checked by running `sol.cpp` on this input.*

## Why it works

The problem asks for the minimum number of groups such that no employee is in the same group as their superior. This is equivalent to finding the height of the tallest tree in the forest of manager hierarchies. By starting a traversal from every node and walking up to the root, we correctly measure the depth of each node, and taking the maximum gives the height of the deepest hierarchy.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n^2) |
| Auxiliary space | O(n) |

## Key insights

- The managerial hierarchy forms a forest of trees where edges point from children to parents.
- The minimum number of groups needed is equal to the maximum depth of any node in the forest.
- Running a DFS from every node independently finds the depth of each node in the worst\-case quadratic time.

## Common mistakes

- Failing to clear and resize the used array between DFS calls, leading to incorrect traversal counts.
- Assuming edges point from managers to employees when the input actually provides employee\-to\-manager links.
