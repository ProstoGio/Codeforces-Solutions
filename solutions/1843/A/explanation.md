# 1843A. Sasha and Array Coloring

[Problem](https://codeforces.com/contest/1843/problem/A) · [Accepted submission](https://codeforces.com/contest/1843/submission/210862541) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Greedy with sorting and two pointers

## Approach

We sort the array to easily match smallest elements with largest elements. By pairing the current smallest element a\[mn\] with the current largest element a\[mx\], we maximize the contribution of each color group to the total sum. We maintain two pointers, mn at the beginning and mx at the end of the sorted array, and add the difference a\[mx\] \- a\[mn\] to sum. We then increment mn and decrement mx, repeating this process until the pointers cross or meet.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>a</code> | Stores the input array of integers for the current test case. |
| <code>sum</code> | Accumulates the total cost of the coloring across all pairs. |
| <code>mn</code> | Pointer starting at the beginning of the sorted array, moving right. |
| <code>mx</code> | Pointer starting at the end of the sorted array, moving left. |

## Visualization

**Trace of pointers on sorted array \[1, 3, 4, 5, 6\]**

Shows the state of mn, mx, and sum during the loop execution.

Input:

```
1
5
1 5 6 3 4
```

| i | mn | mx | a[mn] | a[mx] | sum |
| --- | --- | --- | --- | --- | --- |
| 0 | 0 | 4 | 1 | 6 | 5 |
| 1 | 1 | 3 | 3 | 5 | 7 |

*Output: 7. Checked by running `sol.cpp` on this input.*

## Why it works

To maximize the sum of differences between the maximum and minimum elements of each group, we should pair the smallest available elements with the largest available elements. Sorting the array ensures that pairing from the outside in yields the maximal possible separation for each color set without overlapping elements.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(t \* n log n) where t is the number of test cases and n is the length of the array. Sorting dominates the time complexity for each test case. |
| Auxiliary space | O(n) auxiliary space for storing the array a of size n in each test case. |

## Key insights

- Sorting the array allows greedy pairing of extreme values to maximize each group's span.
- Two pointers moving from both ends towards the center efficiently process each disjoint pair.

## Common mistakes

- Failing to sort the array before applying the two\-pointer approach would yield suboptimal pairing.

## Walkthrough

1. For test case with n = 5 and a = \[1, 5, 6, 3, 4\]:
1. Array is sorted to a = \[1, 3, 4, 5, 6\].
1. Initially mn = 0 and mx = 4, adding a\[4\] \- a\[0\] = 6 \- 1 = 5 to sum. Then mn = 1, mx = 3.
1. Next, adding a\[3\] \- a\[1\] = 5 \- 3 = 2 to sum. Total sum becomes 7.
1. Pointers meet, loop terminates, and 7 is printed.
