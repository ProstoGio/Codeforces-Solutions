# 617112E. King's Path

[Problem](https://codeforces.com/gym/617112/problem/E) · [Accepted submission](https://codeforces.com/gym/617112/submission/326418240) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Breadth\-first search on a grid with coordinate compression using maps

## Approach

We read the starting coordinates, destination coordinates, and a set of allowed row segments. We store these allowed coordinates in a map named mp. Then, we perform a breadth\-first search starting from the source cell. From each cell, we explore all eight neighboring directions a chess king can move. If a neighbor is marked as valid in mp and has not been visited yet, we mark it as used, record its distance by adding one to the current cell's distance, and push it to the queue. If we pop the destination coordinate, we print its distance and terminate immediately. If the queue empties and we never reach the target, we output \-1.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>mp</code> | Stores whether a given coordinate pair is allowed to be visited. |
| <code>used</code> | Keeps track of visited coordinates during the breadth\-first search. |
| <code>d</code> | Stores the shortest distance from the start coordinate to each visited coordinate. |

## Why it works

Breadth\-first search guarantees the shortest path on unweighted graphs. Because each allowed move has a uniform cost of one, exploring level by level finds the minimum number of king moves needed to reach the destination. The map structure lets us sparsely represent an infinite grid where only specific row segments are valid.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(V log V + E log V) where V is the number of valid cells stored in mp and E is the number of transitions checked, with logarithmic factors due to map operations. |
| Auxiliary space | O(V) auxiliary space to store the map, visited, and distance states for the valid cells. |

## Key insights

- Using std::map with std::pair allows handling large coordinate ranges as long as the total number of allowed cells is manageable.
- Checking both the mp availability map and the used visited map prevents redundant queue pushes and infinite loops.
- The search terminates immediately upon hitting the target, avoiding unnecessary expansions.

## Common mistakes

- Failing to include the start and end points in the allowed map if they are not explicitly covered by the row input segments.
