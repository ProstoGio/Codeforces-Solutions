# 2214D. Neural Feud

[Problem](https://codeforces.com/contest/2214/problem/D) · [Accepted submission](https://codeforces.com/contest/2214/submission/369493259) · [C++ source](sol.cpp)

**Technique** · Hardcoded branching based on input value

## Approach

The program reads an integer n and uses a series of conditional branches to check its value. Depending on whether n is between 1 and 8, it prints a specific predefined string output corresponding to that value. No complex computations or data structures are used.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [5-6](sol.cpp#L5-L6) | <code>cin&gt;&gt;n;</code> | Reads the integer n from standard input. |
| [7-8](sol.cpp#L7-L8) | <code>if(n==1){ cout&lt;&lt;"walk";</code> | If n is 1, prints the string "walk". |
| [9-14](sol.cpp#L9-L14) | <code>}else if(n==2){ cout&lt;&lt;"no"; }else if(n==3){ cout&lt;&lt;"no"; }else if(n==4){ cout&lt;&lt;"no";</code> | If n is 2, 3, or 4, prints the string "no". |
| [15-18](sol.cpp#L15-L18) | <code>}else if(n==5){ cout&lt;&lt;"yes"; }else if(n==6){ cout&lt;&lt;"yes";</code> | If n is 5 or 6, prints the string "yes". |
| [19-23](sol.cpp#L19-L23) | <code>}else if(n==7){ cout&lt;&lt;"backwards"; }else if(n==8){ cout&lt;&lt;"7";</code> | If n is 7, prints "backwards", and if n is 8, prints "7". |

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
