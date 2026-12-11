# 791A. Bear and Big Brother

[Problem](https://codeforces.com/contest/791/problem/A) · [Accepted submission](https://codeforces.com/contest/791/submission/209300779) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Simulation

## Approach

We simulate the annual weight growth of both bears year by year. We read Limak's initial weight a and Bob's initial weight b, and initialize a counter years to zero. As long as Limak's weight is less than or equal to Bob's weight, we multiply a by 3, multiply b by 2, and increment years by 1. Once Limak's weight strictly exceeds Bob's weight, the loop terminates and we print the total years.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>a</code> | Stores Limak's weight, which is tripled each year. |
| <code>b</code> | Stores Bob's weight, which is doubled each year. |
| <code>years</code> | Counts the number of full years elapsed until Limak's weight strictly exceeds Bob's. |

## Why it works

The problem asks for the minimum number of full years for Limak to become strictly heavier than Bob. Since Limak's growth factor (3) is strictly greater than Bob's growth factor (2) and initial weights are positive, Limak will eventually surpass Bob. Simulating each year directly follows the problem definition and terminates correctly.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(log(b/a)) |
| Auxiliary space | O(1) |

## Key insights

- Since Limak's weight triples while Bob's doubles, the ratio of their weights grows by a factor of 1.5 each year, leading to very few iterations.
- A simple while loop accurately tracks the exact number of years without needing any complex mathematical formulas.

## Common mistakes

- Using a strict inequality in the while condition (a &lt; b) instead of (a &lt;= b) would fail when their weights become equal, since Limak needs to be strictly larger.
