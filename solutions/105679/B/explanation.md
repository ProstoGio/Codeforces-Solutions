# 105679B. Ping Pong Pinball

[Problem](https://codeforces.com/gym/105679/problem/B) · [Accepted submission](https://codeforces.com/gym/105679/submission/372954996) · [C++ source](sol.cpp)

**Technique** · Conditional branching based on arithmetic checks

## Approach

We read five integer inputs and compute two summary metrics: frow, which counts how many inputs are strictly positive, and r, which is calculated as 5 minus the sum of the five inputs. We then evaluate a set of conditional checks involving frow and r. If a specific condition matches, we output 'op' or 'add oil' and terminate immediately. Otherwise, we default to printing 'gg'.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>c1, c2, c3, c4, c5</code> | Stores the five input values read from standard input. |
| <code>frow</code> | Counts how many of the input variables are greater than zero. |
| <code>r</code> | Stores the difference between 5 and the sum of all five input variables. |

## Why it works

The implementation directly maps specific arithmetic combinations of the input variables to designated string outputs using mutually exclusive conditional branches, following the rules of the problem.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(1) |
| Auxiliary space | O(1) |

## Key insights

- The problem reduces to simple arithmetic counting and threshold checks on five integers.
- Only a constant number of scalar variables are needed to compute the outcome.
