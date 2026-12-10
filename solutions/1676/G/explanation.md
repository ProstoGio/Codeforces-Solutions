# 1676G. White\-Black Balanced Subtrees

[Problem](https://codeforces.com/contest/1676/problem/G) · [Accepted submission](https://codeforces.com/contest/1676/submission/401207926) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Depth\-first search on a tree with dynamic programming

## Approach

We solve the problem by traversing the rooted tree with a depth\-first search starting from the root vertex 1. For each vertex, we compute the count of black and white vertices in its subtree using tree dynamic programming. We maintain a pair for each vertex representing the number of black and white nodes in its subtree. When returning from the recursive calls on child nodes, we aggregate their counts into the parent's total and then add one for the vertex's own color. After the traversal, we iterate through all vertices and count how many have an equal number of black and white nodes.

## Why it works

The subtree of any vertex consists of that vertex and the disjoint subtrees of all its children. By performing a post\-order traversal, we correctly compute the black and white counts for all descendants before evaluating a parent. Summing the counts from all children combines the disjoint components of the subtree, and adding the vertex itself accounts for the root of that subtree. Checking equality between these counts correctly identifies a balanced subtree.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n) per test case, where n is the number of vertices, because each vertex and edge is visited a constant number of times during the depth\-first search and the subsequent linear scan. |
| Auxiliary space | O(n) auxiliary space for the adjacency list, recursion stack, and dynamic programming arrays. |

## Key insights

- The total number of black and white nodes in a subtree can be found by summing the corresponding counts of its children and adding 1 for the vertex itself.
- A post\-order traversal allows us to compute child subtree values before evaluating the parent.
- Checking equality of the aggregated black and white counts for every vertex independently counts all balanced subtrees.

## Common mistakes

- Failing to reset global or static adjacency lists and arrays between multiple test cases.
- Using 0\-based versus 1\-based indexing incorrectly when mapping vertex numbers to the color string.
