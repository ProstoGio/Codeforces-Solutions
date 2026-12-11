# 1020B. Badge

[Problem](https://codeforces.com/contest/1020/problem/B) · [Accepted submission](https://codeforces.com/contest/1020/submission/400668780) · [C++ source](sol.cpp)

**Technique** · Depth\-first search with visited state reset

## Approach

We model the badge problem as a functional directed graph where each student has out\-degree one. To find which student receives the second hole starting from any student i, we run a depth\-first search simulation from i. During the traversal, we mark each visited node. When we encounter a node that has already been marked as visited in the current search, that node is the repeat visitor and we store it in ans. After finding the answer for student i, we print it, clear the answer container, and completely reset the used array before running the search for the next student.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>n</code> | Stores the total number of students. |
| <code>g</code> | Adjacency list representing the directed graph of student accusations. |
| <code>used</code> | Tracking array marking visited nodes during each DFS traversal. |
| <code>ans</code> | Vector storing the node that is visited a second time during the DFS. |

## Visualization

**Graph for Sample 1**

Directed graph of student accusations

Input:

```
3
2 3 2
```

```mermaid
flowchart LR
    n1["1"]
    n2["2"]
    n3["3"]
    n1 --> n2
    n2 --> n3
    n3 --> n2
```

*Output: 2 2 3. Checked by running `sol.cpp` on this input.*

## Why it works

Since every student points to exactly one other student, following the pointers from any starting node must eventually lead to a previously visited node, forming a simple path ending in a cycle. The first node visited twice is precisely the entry point of this cycle, which corresponds to the student receiving the second hole.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n^2) where n is the number of students. For each of the n starting students, the DFS visits at most n nodes before finding a cycle. |
| Auxiliary space | O(n) auxiliary space for the graph adjacency list, visited tracking array, and recursion stack. |

## Key insights

- Every connected component in this graph contains exactly one cycle with incoming trees.
- Resetting the visited array on every test ensures we find the repeated node specific to the current starting path rather than a previous traversal.

## Common mistakes

- Failing to reset the used array between different starting nodes would cause incorrect path tracking.

## Walkthrough

1. For sample 1 with n = 3 and accusations \{2, 3, 2\}:
1. Starting at a = 1, DFS visits 1 \-&gt; 2 \-&gt; 3. From 3 it goes to 2, which is already visited, so 2 is added to ans and printed.
1. Starting at a = 2, DFS visits 2 \-&gt; 3 \-&gt; 2. Node 2 is revisited, so 2 is printed.
1. Starting at a = 3, DFS visits 3 \-&gt; 2 \-&gt; 3. Node 3 is revisited, so 3 is printed.
