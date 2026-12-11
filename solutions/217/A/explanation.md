# 217A. Ice Skating

[Problem](https://codeforces.com/contest/217/problem/A) · [Accepted submission](https://codeforces.com/contest/217/submission/399274253) · [C++ source](sol.cpp)

**Technique** · Disjoint Set Union (DSU)

## Approach

The problem asks for the minimum number of additional snow drifts needed to connect all existing drifts, where two drifts are connected if they share an x\-coordinate or a y\-coordinate. We model the snow drifts as nodes in a graph and use a Disjoint Set Union (DSU) data structure. For each pair of snow drifts, we check if they share either their x or y coordinate; if they do, we call union\_set to merge their connected components. After processing all pairs, we count the number of connected components by counting how many nodes are their own parents. The minimum number of new drifts required to connect everything is the number of connected components minus one.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [31-32](sol.cpp#L31-L32) | <code>cin&gt;&gt;n; for(int i=1; i&lt;=n; i++)make_set(i);</code> | Reads the number of snow drifts and initializes each drift as its own set in the DSU structures. |
| [33-39](sol.cpp#L33-L39) | <code>v.push_back(coords);</code> | Reads the coordinates of each snow drift and stores them in a vector of pairs. |
| [41-51](sol.cpp#L41-L51) | <code>if(coord1.first==coord2.first &#124;&#124; coord1.second==coord2.second){ union_set(u1, u2); }</code> | Compares every pair of snow drifts and unites their sets if they share either an x or y coordinate. |
| [53-59](sol.cpp#L53-L59) | <code>int qnt=0; for(int i=1; i&lt;=n; i++){ if(p[i]==i)qnt++; // cout&lt;&lt;p[i]&lt;&lt;</code> | Counts the number of connected components by finding how many nodes are their own parent (roots), and outputs that count minus one. |

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>n</code> | Stores the total number of snow drifts. |
| <code>p</code> | Parent array for the Disjoint Set Union structure, tracking set representatives. |
| <code>siz</code> | Size array for DSU union\-by\-size optimization. |
| <code>v</code> | Vector storing the (x, y) coordinates of each snow drift. |

## Why it works

Each connected component in the graph represents a set of snow drifts that can already reach each other through sliding along shared coordinates. To connect k independent components into a single connected component, we need exactly k \- 1 additional edges (or new snow drifts), which is the minimum spanning forest property.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n^2 \* alpha(n)) where n is the number of snow drifts and alpha is the inverse Ackermann function, due to the nested loop checking all pairs of drifts and performing DSU operations. |
| Auxiliary space | O(n) auxiliary space to store the coordinate vector v, and the DSU arrays p and siz of fixed size 150. |

## Key insights

- Snow drifts sharing an x or y coordinate can reach each other, forming a path.
- The minimum number of connections needed to bridge disjoint components is always the number of components minus one.
- A Disjoint Set Union data structure efficiently maintains and merges the connected components as we inspect pairs of drifts.

## Common mistakes

- Forgetting to subtract one from the total number of connected components when printing the final answer.
- Failing to check both the x and y coordinates when determining if two drifts can reach each other.

## Walkthrough

1. Input: 2 2 1 1 2
1. Initially, make\_set is called for both drifts, placing them in separate sets with p\[1\]=1 and p\[2\]=2.
1. The nested loop compares drift 1 (2, 1) and drift 2 (1, 2). Neither their x\-coordinates (2 and 1) nor their y\-coordinates (1 and 2) match, so union\_set is not called.
1. We count the number of root nodes where p\[i\] == i, yielding 2 roots (drift 1 and drift 2).
1. The output is qnt \- 1, which is 2 \- 1 = 1.
