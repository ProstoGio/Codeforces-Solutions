# 2060A. Fibonacciness

[Problem](https://codeforces.com/contest/2060/problem/A) · [Accepted submission](https://codeforces.com/contest/2060/submission/302902850) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Brute force candidate evaluation

## Approach

The problem asks for the maximum number of Fibonacci relations (a\_\{i+2\} = a\_i + a\_\{i+1\} for i from 1 to 3) that can be satisfied by choosing the middle element a\_3. Since there are only three possible relations involving a\_3, a\_3 can only affect the count if it matches one of three specific values derived from the adjacent elements: a\_1 + a\_2, a\_4 \- a\_2 (or c \- b), or a\_5 \- a\_4 (or d \- c). The implementation computes these three candidate values into x, y, and z. For each candidate, it checks how many of the three conditions hold true, storing the counts in x1, y1, and z1. Finally, it prints the maximum of these three counts.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>a, b, c, d</code> | Stores the four given array elements corresponding to a\_1, a\_2, a\_4, and a\_5. |
| <code>x, y, z</code> | Stores the three candidate values for the middle element a\_3. |
| <code>x1, y1, z1</code> | Stores the number of satisfied Fibonacci conditions for each candidate value. |

## Why it works

The middle element a\_3 is involved in at most three Fibonacci conditions: a\_3 = a\_1 + a\_2, a\_4 = a\_2 + a\_3 (which rewrites to a\_3 = a\_4 \- a\_2), and a\_5 = a\_3 + a\_4 (which rewrites to a\_3 = a\_5 \- a\_4). Any optimal choice for a\_3 must satisfy at least one of these relations if it is to contribute to the Fibonacciness, meaning we only need to test these three candidate values to find the global maximum.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(1) per test case, resulting in O(t) overall time complexity where t is the number of test cases. |
| Auxiliary space | O(1) auxiliary space, as only a few scalar variables are used. |

## Key insights

- The middle element a\_3 only needs to be tested against a small fixed number of candidate values derived from the known adjacent elements.
- Checking all candidate values exhaustively covers every possible way to maximize the condition count.

## Common mistakes

- Failing to consider that candidate values for a\_3 can be negative or zero, though the arithmetic handles signed integers natively.

## Walkthrough

1. For the first test case with input 1 1 3 5, a=1, b=1, c=3, d=5.
1. Candidate x = 1 + 1 = 2. Checking conditions for x gives x1 = 3.
1. Candidate y = 3 \- 1 = 2 and candidate z = 5 \- 3 = 2 yield y1 = 3 and z1 = 3.
1. The maximum of \{3, 3, 3\} is 3, which is printed as the output.
