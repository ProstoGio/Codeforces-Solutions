# 2178A. Yes or Yes

[Problem](https://codeforces.com/contest/2178/problem/A) · [Accepted submission](https://codeforces.com/contest/2178/submission/355340753) · [C++ source](sol.cpp)

**Technique** · String reduction via greedy simulation

## Approach

We read the number of test cases and loop over each string. For each string, we iteratively scan adjacent pairs of characters from left to right. If we encounter 'YN', 'NY', or 'NN', we replace those two characters with a single character ('Y' for 'YN' or 'NY', and 'N' for 'NN') using string erase and insert operations. When a replacement happens, we set a flag and keep the index the same to check newly formed combinations. If no replacement occurs, we increment the index. After the reduction loop finishes, we check if the final string length is exactly one, printing 'Yes' if so and 'No' otherwise.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>t</code> | Stores the number of test cases to process. |
| <code>s</code> | Stores the string being iteratively reduced by replacement rules. |
| <code>i</code> | Keeps track of the current scanning index in the string. |
| <code>ind</code> | Flags whether a string modification occurred so the scan restarts or steps forward correctly. |

## Why it works

The reduction rules simulate a grammar or contraction process on adjacent character pairs. By repeatedly applying these valid reductions until no adjacent pairs match the specified patterns, we reach a canonical form. If the process successfully contracts the entire string down to a length of one character, it satisfies the condition.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(t \* \|s\|^2) in the worst case, where t is the number of test cases and \|s\| is the length of the string, due to repeated character shifts from string erase and insert operations. |
| Auxiliary space | O(\|s\|) auxiliary space to store the string for each test case. |

## Key insights

- String reduction can be simulated directly using standard string manipulation functions.
- Resetting the scan index after a replacement ensures overlapping patterns are correctly contracted.
- The final outcome depends solely on whether the string length successfully reduces to one.

## Common mistakes

- Advancing the index even after a replacement, which would skip checking newly formed overlapping pairs.
