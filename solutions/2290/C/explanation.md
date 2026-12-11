# 2290C. Books on a Shelf

[Problem](https://codeforces.com/contest/2290/problem/C) · [Accepted submission](https://codeforces.com/contest/2290/submission/398315968) · [C++ source](sol.cpp)

**Technique** · Greedy construction with sorting and two\-pointer placement

## Approach

We first sort all book heights in non\-decreasing order. Then we construct the final shelf arrangement by placing elements alternately at the leftmost available position and rightmost available position, moving inwards. After building this sequence, we scan from the left to count books visible from the left up to the global maximum, and scan from the right for books strictly greater than running maximums to the right of the peak. Finally, we output the total visible count and the resulting arrangement.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [5-12](sol.cpp#L5-L12) | <code>int t; cin&gt;&gt;t;</code> | Read the number of test cases and loop over them, reading the array of book heights. |
| [14-28](sol.cpp#L14-L28) | <code>sort(h.begin(), h.end());</code> | Sort the book heights in ascending order, then alternately place elements from even and odd indices into the ends of a new array h2 moving inward. |
| [30-38](sol.cpp#L30-L38) | <code>int ans=0;</code> | Count how many books are visible from the left by scanning h2 from left to right and tracking the running maximum mx1. |
| [40-46](sol.cpp#L40-L46) | <code>int mx2=0;</code> | Count how many additional books are visible from the right by scanning h2 from the right end down to idx1 and tracking the running maximum mx2. |
| [48-51](sol.cpp#L48-L51) | <code>cout&lt;&lt;ans&lt;&lt;"\n";</code> | Print the total number of visible books and the constructed arrangement of heights. |

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>h</code> | Stores the input book heights sorted in ascending order. |
| <code>h2</code> | Stores the rearranged book heights placed alternately from h into left and right positions. |
| <code>ans</code> | Accumulates the total count of books visible from either the left or the right. |

## Why it works

Placing sorted elements alternately towards both ends naturally creates a peak in the center or middle section surrounded by smaller elements on both sides. This maximizes the number of elements that form strictly increasing prefixes from both the left and right directions.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n log n) per test case due to sorting the heights, where n is the number of books. The subsequent loops and scans take O(n) time. |
| Auxiliary space | O(n) auxiliary space to store the vectors h and h2 for each test case. |

## Key insights

- Sorting the heights allows us to control which elements act as prefixes from the edges.
- Alternating placement from a sorted list into both ends of a new array naturally concentrates larger elements near the center.
- Counting visible books can be split into a left\-to\-right pass up to the maximum element and a right\-to\-left pass for the remainder.

## Common mistakes

- Failing to account for elements equal to previous maximums, which are not strictly greater and thus not visible.

## Walkthrough

1. For the input n = 4 and heights \[4, 1, 3, 2\], sorting gives \[1, 2, 3, 4\].
1. We place elements into h2 alternately: 1 at start, 2 at end, 3 at next start, 4 at next end, resulting in \[1, 3, 4, 2\] or similar depending on index logic.
1. Scanning from the left and right correctly counts the visible books and prints the answer.
