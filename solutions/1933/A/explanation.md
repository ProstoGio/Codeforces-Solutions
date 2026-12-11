# 1933A. Turtle Puzzle: Rearrange and Negate

[Problem](https://codeforces.com/contest/1933/problem/A) · [Accepted submission](https://codeforces.com/contest/1933/submission/249337647) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Greedy absolute value summing

## Approach

We read the test cases and the array elements for each testcase. Since we can freely rearrange elements and negate any contiguous subarray, we can effectively change the sign of any subset of numbers. To maximize the sum, we should make all negative numbers positive. The code first sorts the array to group negative numbers at the beginning. Then it iterates through the sorted array and multiplies any negative element by minus one, stopping when it hits non\-negative elements. Finally, it sums up all the elements in the array and prints the result.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>t</code> | Stores the number of test cases to process. |
| <code>n</code> | Stores the number of elements in the array for the current test case. |
| <code>a</code> | Vector storing the array elements read from input, which are then sorted and modified to their absolute values. |
| <code>sum</code> | Accumulates the total sum of the modified array elements before printing. |

## Visualization

**Trace of array a modification**

Shows how elements in a are processed in test case 1.

Input:

```
1
3
-2 3 -3
```

| i | a[i] (original) | sorted a | after negation |
| --- | --- | --- | --- |
| 0 | -2 | -3 | 3 |
| 1 | 3 | -2 | 2 |
| 2 | -3 | 3 | 3 |

*Output: 8. Checked by running `sol.cpp` on this input.*

## Why it works

Negating a contiguous subarray after rearranging allows us to independently flip the sign of any chosen element or subset of elements. By turning every negative number into its absolute value, we maximize each term's contribution to the total sum.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(t \* n log n), where t is the number of test cases and n is the size of the array. The sorting step dominates the work for each testcase. |
| Auxiliary space | O(n) auxiliary space for storing the array a in each test case. |

## Key insights

- Rearranging the array lets us place any negative numbers anywhere, so we can group them into a contiguous segment.
- Negating a contiguous segment allows us to effectively flip the signs of an arbitrary subset of elements after sorting.
- Maximizing the array sum simply requires taking the absolute value of every element.

## Common mistakes

- Failing to sort the array before attempting to negate negative values, which could prevent them from forming a single contiguous segment if they are interspersed with positives.

## Walkthrough

1. For the first testcase with input n = 3 and a = \[\-2, 3, \-3\]:
1. Sorting a gives \[\-3, \-2, 3\].
1. Iterating through a, \-3 becomes 3 and \-2 becomes 2. The array is now \[3, 2, 3\].
1. Summing the elements gives 3 + 2 + 3 = 8, which is printed as the output.
