# 579A. Raising Bacteria

[Problem](https://codeforces.com/contest/579/problem/A) · [Accepted submission](https://codeforces.com/contest/579/submission/263361001) · [C++ source](sol.cpp)

**Technique** · Population count of the target quantity

## Approach

Read the desired number of bacteria as one integer. Interpret its binary set bits as the required batches of powers of two. The implementation prints the number of those bits using the compiler builtin.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [7](sol.cpp#L7) | <code>cout&lt;&lt;__builtin_popcount(x);</code> | Counts set bits directly instead of simulating days. |

## Why it works

Each inserted bacterium can contribute a power of two after doubling. Any representation with two equal powers can merge them, so the smallest number of contributions is the number of distinct powers in the binary representation.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(1) for the fixed\-width integer used by the program. |
| Auxiliary space | O(1). |

## Key insights

- A quantity such as eight needs one insertion because its binary representation has one set bit.
