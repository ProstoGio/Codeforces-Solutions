# 2167C. Isamatdin and His Magic Wand\!

[Problem](https://codeforces.com/contest/2167/problem/C) · [Accepted submission](https://codeforces.com/contest/2167/submission/346655263) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Parity Partitioning and Sorting

## Approach

We read each testcase and separate the elements into two vectors based on their parity: even numbers into l and odd numbers into k. If both even and odd numbers exist in the array, the broken wand allows us to fully rearrange all elements because elements of different parities can act as catalysts to swap any two positions. In that case, we can sort all numbers globally by sorting l and k, and then rebuilding the sequence by picking the smallest available element between l and k in a merge\-like pass over the original array layout. If all elements have the same parity, no swaps can ever be performed, so we simply output the original array unchanged.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>a</code> | Stores the original sequence of toy integers for the current testcase. |
| <code>l</code> | Collects all even integers from the input array. |
| <code>k</code> | Collects all odd integers from the input array. |
| <code>v</code> | Constructs the final lexicographically smallest sequence by merging elements from l and k. |

## Why it works

The operation allows swapping two adjacent or non\-adjacent elements as long as they have different parities. If an array contains at least one even number and at least one odd number, repeated swaps can bubble any element to any position, effectively allowing us to sort the multiset of all elements. Since we want the lexicographically smallest arrangement, we should place the smallest available values as early as possible. Sorting the two parity groups and merging them according to the original count of elements preserves feasibility while greedily placing smaller elements first.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n \\log n) per testcase, where n is the number of toys. Sorting the vectors l and k takes dominating time proportional to O(n \\log n), while the linear scans take O(n) time. |
| Auxiliary space | O(n) auxiliary space per testcase to store the vectors a, l, k, and v. |

## Key insights

- If an array contains both even and odd numbers, any permutation of the elements can be achieved using the allowed swaps.
- If all elements have the same parity, zero swaps are possible and the array remains entirely fixed.
- Lexicographical minimization when all permutations are reachable simply corresponds to sorting the entire array, which is simulated here by merging sorted parity lists.

## Common mistakes

- Failing to check if both parities are present, which would incorrectly sort an array where all elements share the same parity.
