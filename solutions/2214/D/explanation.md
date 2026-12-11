# 2214D. Neural Feud

[Problem](https://codeforces.com/contest/2214/problem/D) · [Accepted submission](https://codeforces.com/contest/2214/submission/369493259) · [C++ source](sol.cpp)

**Technique** · Hardcoded branching based on input value

## Approach

The program reads an integer n and uses a series of conditional branches to check its value. Depending on whether n is between 1 and 8, it prints a specific predefined string output corresponding to that value. No complex computations or data structures are used.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>n</code> | Stores the input integer that determines which branch of output is selected. |

## Why it works

The code directly maps each specific valid input value of n to its corresponding expected output string using standard conditional branching.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(1) |
| Auxiliary space | O(1) |

## Key insights

- The problem instance relies on pre\-computed or fixed outputs for a small domain of inputs.
- Control flow relies entirely on equality checks against the input variable n.
