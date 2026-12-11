# 647134B. Add Odd or Subtract Even

[Problem](https://codeforces.com/gym/647134/problem/B) · [Accepted submission](https://codeforces.com/gym/647134/submission/346819690) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Greedy parity\-based adjustment

## Approach

We are given two integers, a and b, and want to transform a into b using the minimum number of operations. In each operation, we can either add an odd integer or subtract an even integer when a &lt; b, or subtract an even integer or add an odd integer when a &gt; b. We first compute the difference between a and b. If a &gt; b, we check if the difference is even; if so, we can subtract it in a single step. If the difference is odd, we subtract an even number to make the difference even, taking two steps. If a &lt; b, we check if the difference is odd; if so, we add it in a single step. If the difference is even, we add an odd number to make the difference odd, taking two steps. Finally, we print the total number of operations accumulated in ans.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>t</code> | Stores the number of test cases to process. |
| <code>a</code> | Stores the starting value being transformed towards b. |
| <code>b</code> | Stores the target value. |
| <code>ans</code> | Accumulates the number of operations required to transform a into b. |
| <code>diff</code> | Stores the absolute difference between a and b. |

## Why it works

Parity rules dictate how many steps are needed. To reach target b from a using allowed operations (subtracting even numbers or adding odd numbers), the parity of the required change dictates whether it can be done in one move or requires an intermediate move to align parities. Specifically, subtracting an even number keeps parity unchanged, while adding an odd number flips it. Thus, matching the difference parity to the allowed single\-step operations yields the minimum number of steps.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(1) per test case, resulting in O(t) overall time complexity where t is the number of test cases. |
| Auxiliary space | O(1) auxiliary space as only a few scalar variables are maintained. |

## Key insights

- Subtracting an even number preserves the parity of a, whereas adding an odd number flips it.
- A difference with the correct parity can always be bridged in a single operation.
- A difference with the wrong parity requires exactly two operations by first adjusting the parity.
