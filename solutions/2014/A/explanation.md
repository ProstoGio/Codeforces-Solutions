# 2014A. Robin Helps

[Problem](https://codeforces.com/contest/2014/problem/A) · [Accepted submission](https://codeforces.com/contest/2014/submission/322999393) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Greedy simulation

## Approach

We simulate Robin Hood's interactions with each person sequentially. We maintain Robin's gold balance bal and the count of recipients ans. As we iterate through each person's gold amount in array a, if a person has at least k gold, we add it to bal. If a person has zero gold and bal is greater than zero, we decrement bal, increment ans, and simulate giving them a gold. Finally, we print ans for each testcase.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>bal</code> | Tracks Robin's current gold balance. Increments when taking from wealthy people and decrements when giving to impoverished people. |
| <code>ans</code> | Counts the number of people who successfully receive gold from Robin. |
| <code>a</code> | Stores the gold amount of each person in the current test case. |

## Why it works

The greedy strategy of collecting all available gold whenever a person has at least k gold maximizes Robin's ability to help subsequent people who have zero gold. Since Robin should always help whenever possible and has sufficient balance, processing the sequence in the given order ensures we correctly track the available pool of gold at any step.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n) per test case, where n is the number of people. Across t test cases, the total time complexity is O(t \* n). |
| Auxiliary space | O(n) per test case to store the array of gold amounts. |

## Key insights

- Robin only collects gold from people with at least k gold and only gives to people with zero gold.
- A greedy approach where we simulate the encounters in chronological order is sufficient because future events do not require retroactive changes to past distributions.

## Common mistakes

- Forgetting to check if bal is non\-zero before giving gold to a person with zero gold.
- Not resetting bal and ans for each test case.
