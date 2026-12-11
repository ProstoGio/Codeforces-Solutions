# 672273B. ნახტომები

[Problem](https://codeforces.com/gym/672273/problem/B) · [Accepted submission](https://codeforces.com/gym/672273/submission/363515726) · [C++ source](sol.cpp)

**Technique** · Greedy interval partitioning

## Approach

The program reads the range boundaries l and r, along with a list of coordinates stored in vector a. It iterates through the coordinates sequentially, tracking the current position stp starting at l. For each coordinate, it computes the distance between stp and the coordinate, adds dist/2 plus one to answer, and updates stp to the position after the coordinate. After processing all coordinates, it computes the final segment from the adjusted stp to the right boundary r, adds the remaining cost, and prints the total answer.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>l</code> | Stores the starting boundary of the range. |
| <code>r</code> | Stores the ending boundary of the range. |
| <code>n</code> | Stores the number of given points. |
| <code>a</code> | A vector storing the coordinate values. |
| <code>answer</code> | Accumulates the total calculated cost or number of steps. |
| <code>stp</code> | Tracks the current active starting position as we process points. |

## Why it works

The algorithm greedily breaks the total range into smaller intervals defined by the given points. Each segment between or around the points requires a specific number of steps determined by its length, calculated as dist/2 plus one for stepping over or landing on each coordinate, correctly accumulating the total requirement.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n) where n is the number of elements read into vector a, since the loop iterates n times doing constant time work. |
| Auxiliary space | O(n) to store the elements in vector a. |

## Key insights

- The problem can be solved by breaking the range into independent segments separated by the given coordinates.
- Tracking the running position stp allows us to compute distances sequentially without complex interval data structures.

## Common mistakes

- Forgetting to use long long for coordinates and distances, which could lead to integer overflow if values are large.
