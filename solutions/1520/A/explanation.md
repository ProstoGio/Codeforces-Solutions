# 1520A. Do Not Be Distracted\!

[Problem](https://codeforces.com/contest/1520/problem/A) · [Accepted submission](https://codeforces.com/contest/1520/submission/209961329) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Frequency tracking with state transitions

## Approach

We iterate through the given task sequence and track whether each task is currently active or has already been completed. We use the array d of size 26 to store the state of each letter: 0 for untouched, 1 for active, and 2 for finished. When the task changes from s\[k\-1\] to s\[k\], the previous task s\[k\-1\] transitions to finished (state 2). If the new task s\[k\] is already in state 2, it means Polycarp returned to a previously completed task, so we mark ans as NO. After processing each test case, we reset the d array back to zero.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>d</code> | An integer array of size 26 that tracks the state of each uppercase letter: 0 means never seen, 1 means currently active, and 2 means finished. |
| <code>ans</code> | A string holding the output verdict for the current test case, initialized to YES and updated to NO if a violation is found. |

## Visualization

**Trace of d array and ans for string DDBBCCCBBEZ**

Shows how d and ans update as each transition occurs.

Input:

```
5
3
ABA
11
DDBBCCCBBEZ
7
FFGZZZY
1
Z
2
AB
```

| k | s[k] | Action | d state update | ans |
| --- | --- | --- | --- | --- |
| 0 | D | Initialize first task | d['D'-'A'] = 1 | YES |
| 2 | B | Task change: D finished, B starts | d['D']=2, d['B']=1 | YES |
| 4 | C | Task change: B finished, C starts | d['B']=2, d['C']=1 | YES |
| 7 | B | Task change: C finished, B starts | d['B'] is 2 already | NO |

*Output: NO NO YES YES YES. Checked by running `sol.cpp` on this input.*

## Why it works

The problem states that once Polycarp switches away from a task, he cannot return to it. By maintaining the state of each character as either active or finished, any transition to a task that is already marked as finished immediately signals a violation of the rule.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(t \* (n + Sigma)) where t is the number of test cases, n is the length of the string, and Sigma is the alphabet size of 26. Each test case scans the string of length n once and resets an array of size 26. |
| Auxiliary space | O(Sigma + n) where Sigma is 26 for the frequency array d and n is the string length for s. |

## Key insights

- Consecutive identical characters represent working continuously on the same task, so only character changes matter.
- Using an integer state array (0, 1, 2) elegantly distinguishes between never seen, currently in progress, and already finished tasks.

## Common mistakes

- Forgetting to reset the d array between test cases, which would corrupt the state for subsequent test cases.
