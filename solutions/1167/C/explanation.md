# 1167C. News Distribution

[Problem](https://codeforces.com/contest/1167/problem/C) · [Accepted submission](https://codeforces.com/contest/1167/submission/400415643) · [C++ source](sol.cpp)

**Technique** · Disjoint Set Union (DSU) with union by size and path compression

## Approach

We use a Disjoint Set Union data structure to find the connected components of users belonging to the same friend groups. First, we initialize each user as an individual set of size one using make\_set. For each friend group, we read the members and take the union of the first member with all subsequent members using union\_set. After processing all groups, every user's connected component forms a disjoint set whose size is tracked in siz. Finally, for each user, we find their set representative and output the corresponding size.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>p</code> | Stores the parent pointer for each element in the disjoint\-set forest. |
| <code>siz</code> | Stores the size of the set rooted at each representative element. |

## Why it works

Friend groups define connectivity edges between users. By uniting every pair of consecutive users in a group, all members of that group end up in the same connected component. Path compression and union by size ensure that find\_set operations run in nearly constant time, and component sizes are accurately accumulated at the set representatives.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n + \\sum k\_i \\alpha(n)) where n is the number of users, m is the number of groups, k\_i is the size of the i\-th group, and \\alpha is the inverse Ackermann function. |
| Auxiliary space | O(n) auxiliary space for the parent array p and the size array siz. |

## Key insights

- Users in the same friend group can be chained together using union operations without explicitly adding edges between every pair.
- The total number of users who receive the news starting from user x is exactly the size of the connected component containing x.

## Common mistakes

- Failing to handle groups with zero or one member correctly.
- Not applying path compression or union by size, leading to TLE.
