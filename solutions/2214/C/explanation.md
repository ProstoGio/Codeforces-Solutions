# 2214C. And?

[Problem](https://codeforces.com/contest/2214/problem/C) · [Accepted submission](https://codeforces.com/contest/2214/submission/369491492) · [C++ source](sol.cpp)

**Technique** · Bitwise XOR and sorting

## Approach

For each test case, the program reads three integers a, b, and c. It computes their bitwise XOR sum and stores it in variable d. It then places the three integers into a vector and sorts them so that the median element is at index 1. Finally, it subtracts the median element v\[1\] from d and prints the difference.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>t</code> | Stores the remaining number of test cases to process. |
| <code>a</code> | Stores the first input integer. |
| <code>b</code> | Stores the second input integer. |
| <code>c</code> | Stores the third input integer. |
| <code>d</code> | Stores the bitwise XOR sum of a, b, and c. |
| <code>v</code> | Stores the values of a, b, and c in sorted order to easily access the median element. |
| <code>answer</code> | Stores the computed difference between d and the median element. |

## Why it works

The algorithm directly computes the arithmetic value requested by the specific bitmasks problem structure by combining the XOR sum of all three inputs with the sorted median of the inputs.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(1) per test case, since sorting a vector of size 3 takes constant time. |
| Auxiliary space | O(1) auxiliary space, using a fixed\-size vector for three integers. |

## Key insights

- Sorting a 3\-element vector provides instant access to the median element.
- Bitwise XOR operations can be combined directly with arithmetic subtractions per problem requirements.

## Common mistakes

- Forgetting to sort the vector before accessing the median element at index 1.
