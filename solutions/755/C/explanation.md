# 755C. PolandBall and Forest

[Problem](https://codeforces.com/contest/755/problem/C) · [Accepted submission](https://codeforces.com/contest/755/submission/399227376) · [C++ source](sol.cpp)

**Technique** · Disjoint Set Union

## Approach

We solve the problem by using a Disjoint Set Union (DSU) data structure to group connected vertices together. First, we read the number of vertices n and initialize each vertex as an independent set using make\_set. Then, for each vertex from 1 to n, we read its most distant relative index and unite the vertex with its relative using union\_set. Since each tree in the forest contains at least one edge or vertex, connecting every node to its given relative merges all nodes belonging to the same tree into a single connected component. Finally, we count how many set roots exist by checking where p\[i\] equals i, and print this total component count as the number of trees.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [31-32](sol.cpp#L31-L32) | <code>cin&gt;&gt;n; for(int i=1; i&lt;=n; i++)make_set(i);</code> | Read the number of vertices and initialize each vertex as its own disjoint set. |
| [34-37](sol.cpp#L34-L37) | <code>for(int i=1; i&lt;=n; i++){ cin&gt;&gt;a[i]; union_set(i, a[i]); }</code> | Read the given relative pointer for each vertex and merge its set with the target vertex set. |
| [39-42](sol.cpp#L39-L42) | <code>int qnt = 0; for(int i=1; i&lt;=n; i++){ if(i==p[i])qnt++; }</code> | Count how many roots exist, which corresponds to the total number of connected components. |
| [44](sol.cpp#L44) | <code>cout&lt;&lt;qnt&lt;&lt;"\n";</code> | Print the final count of connected components, representing the number of trees. |

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>n</code> | Stores the total number of vertices in the forest. |
| <code>p</code> | Stores the parent pointer for each element in the disjoint set forest with path compression. |
| <code>siz</code> | Stores the size of each component for union by size. |
| <code>a</code> | Stores the input mapping for each vertex to its most distant relative. |

## Visualization

**Trace of DSU on Sample 1**

Processing input p = \[2, 1, 5, 3, 3\]

Input:

```
5
2 1 5 3 3
```

| i | a[i] | Action | Root of i | Root of a[i] |
| --- | --- | --- | --- | --- |
| 1 | 2 | union(1, 2) | 1 | 2 |
| 2 | 1 | union(2, 1) | 1 | 1 |
| 3 | 5 | union(3, 5) | 3 | 5 |
| 4 | 3 | union(4, 3) | 3 | 3 |
| 5 | 3 | union(5, 3) | 3 | 3 |

*Output: 2. Checked by running `sol.cpp` on this input.*

## Why it works

In a forest of trees, every vertex has a path to its most distant relative within the same tree. By creating a DSU edge between every node i and its given relative a\[i\], all nodes belonging to the same tree become connected in the same component. The number of trees in a forest equals the number of connected components. Counting the number of set roots (where i == p\[i\]) correctly yields the total number of disjoint components.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n alpha(n)), where n is the number of vertices and alpha is the inverse Ackermann function, because we perform n make\_set operations, n reads, and n union\_set operations with near\-constant time per find\_set due to path compression. |
| Auxiliary space | O(n) auxiliary space, because the global vectors a, p, and siz each allocate space for 10005 integers. |

## Key insights

- The input relation p\[i\] guarantees that node i and its relative a\[i\] reside on the same tree.
- Uniting every node with its given relative collapses each tree into a single DSU component.
- The number of trees equals the number of set roots in the DSU structure.
