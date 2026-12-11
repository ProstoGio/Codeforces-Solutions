# 105679B. Ping Pong Pinball

[Problem](https://codeforces.com/gym/105679/problem/B) · [Accepted submission](https://codeforces.com/gym/105679/submission/372954996) · [C++ source](sol.cpp)

**Technique** · Conditional branching based on arithmetic checks

## Approach

We read five integer inputs and compute two summary metrics: frow, which counts how many inputs are strictly positive, and r, which is calculated as 5 minus the sum of the five inputs. We then evaluate a set of conditional checks involving frow and r. If a specific condition matches, we output 'op' or 'add oil' and terminate immediately. Otherwise, we default to printing 'gg'.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [5-6](sol.cpp#L5-L6) | <code>int c1, c2, c3, c4, c5; // omg c2 &lt;3</code> | Declares and reads five integer inputs representing the state variables. |
| [7-12](sol.cpp#L7-L12) | <code>if(c1&gt;0)frow++;</code> | Counts how many of the five input variables are strictly greater than zero, storing the total in frow. |
| [13](sol.cpp#L13) | <code>r=5-c1-c2-c3-c4-c5;</code> | Computes an additional metric r by subtracting the sum of all five input variables from 5. |
| [14-16](sol.cpp#L14-L16) | <code>if(frow+r==5 &#124;&#124; frow==1){</code> | Checks if the sum of frow and r equals 5 or if frow equals 1, and prints 'op' if true. |
| [17-20](sol.cpp#L17-L20) | <code>}else if(frow+r==4 &#124;&#124; frow==2){</code> | Checks if the sum of frow and r equals 4 or if frow equals 2, and prints 'add oil' if true. |
| [22](sol.cpp#L22) | <code>cout&lt;&lt;"gg";</code> | Defaults to printing 'gg' if all prior conditions fail. |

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
