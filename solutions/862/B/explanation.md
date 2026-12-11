# 862B. Mahmoud and Ehab and the bipartiteness

[Problem](https://codeforces.com/contest/862/problem/B) · [Accepted submission](https://codeforces.com/contest/862/submission/401456147) · [C++ source](sol.cpp)

**Technique** · Depth\-first search for tree bipartitioning

## Approach

We read the tree edges into an adjacency list and partition the vertices into two sets using a depth\-first search starting from node 1. During the traversal, we alternate node colors between 'g' and 'r', incrementing the respective partition size counters green and red, and recording the node degree in table. Once the entire tree is colored, we iterate through each node to calculate how many potential edges can be added between it and all nodes of the opposite partition that are not already adjacent. We sum these counts for all nodes and divide by two to account for bidirectional counting, then print the result.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>g</code> | Adjacency list storing the edges of the input tree. |
| <code>used</code> | Visitation array tracking whether each node has been visited by the DFS. |
| <code>table</code> | Stores node degrees grouped by color partition in columns 1 and 2. |
| <code>green</code> | Counter tracking the total number of nodes assigned to the green set. |
| <code>red</code> | Counter tracking the total number of nodes assigned to the red set. |

## Visualization

**DFS Bipartitioning and Degree Accumulation**

Tree nodes partitioned into green and red sets.

Input:

```
5
1 2
2 3
3 4
4 5
```

```mermaid
flowchart TD
    n1["1 (g)"]
    n2["2 (r)"]
    n3["3 (g)"]
    n4["4 (r)"]
    n5["5 (g)"]
    n1 --- n2
    n2 --- n3
    n3 --- n4
    n4 --- n5
```

*Output: 2. Checked by running `sol.cpp` on this input.*

## Why it works

A tree is a bipartite graph where the two partitions correspond to nodes at even and odd distances from the root. The maximum possible edges in a bipartite graph with partition sizes green and red is green \* red. Since the tree already contains n \- 1 edges, the maximum number of additional edges we can add while preserving bipartiteness is green \* red \- (n \- 1). The algorithm equivalently computes this by summing, for each node, the count of nodes in the opposite partition that are not currently connected to it, and dividing the total by two.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n + m) where n is the number of nodes and m = n \- 1 is the number of edges, because the DFS visits each node and edge once, and the subsequent loop iterates n times. |
| Auxiliary space | O(n) auxiliary space for the adjacency list g, visited array used, degree table table, and recursion call stack. |

## Key insights

- A tree can always be partitioned into two independent sets using a simple alternating color DFS.
- The maximum edges a bipartite graph can have is the product of the sizes of its two vertex sets.
- Counting missing connections per node and halving the sum yields the exact number of new edges we can add.
