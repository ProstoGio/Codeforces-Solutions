# 978A. Remove Duplicates

[Problem](https://codeforces.com/contest/978/problem/A) · [Accepted submission](https://codeforces.com/contest/978/submission/311802378) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Reverse iteration with duplicate filtering and reversal

## Approach

We read the array size n and the elements into vector a. Since we need to keep only the rightmost occurrence of each element while preserving their relative order, we iterate through the array backwards from the last element to the first. We maintain a result vector b, initially containing the last element of a. For each preceding element, we check if it already exists in b. If it does not, we append it to b. Finally, we reverse b to recover the correct left\-to\-right order and print its size and contents.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>n</code> | Stores the number of elements in the input array. |
| <code>a</code> | Vector storing the input sequence of integers. |
| <code>b</code> | Vector storing the unique elements found from right to left, later reversed. |
| <code>ind</code> | Flag indicating whether the current element a\[i\] is already present in vector b. |

## Why it works

Iterating backwards naturally encounters the rightmost occurrence of any value first. By checking against already added elements in b and ignoring subsequent duplicates, we ensure each unique value is represented exclusively by its last appearance. Reversing the accumulated vector at the end restores the original relative positioning of these rightmost entries.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n^2), where n is the number of elements in the array. The outer loop runs n times, and the inner scan checks up to b.size() elements, which is bounded by n. |
| Auxiliary space | O(n) auxiliary space to store the input vector a and the result vector b. |

## Key insights

- Traversing the array in reverse order allows capturing the rightmost occurrences immediately without complex lookups.
- A simple linear scan over the collected unique elements is sufficient due to small constraints.
- Reversing the collected vector restores the original relative order of elements.

## Common mistakes

- Forgetting to reverse the result vector b, which would leave the elements in right\-to\-left order.
- Iterating forward instead of backward, requiring extra bookkeeping to overwrite previous occurrences.
