# 1003A. Polycarp's Pockets

[Problem](https://codeforces.com/contest/1003/problem/A) · [Accepted submission](https://codeforces.com/contest/1003/submission/209296729) · [C++ source](sol.cpp)

*AI-assisted write-up. Review the reasoning and complexity against the code.*

**Technique** · Frequency counting

## Approach

We read the number of coins n and then loop n times to read each coin value. For each coin, we increment its count in the frequency array b. Since no two coins with the same value can be placed in the same pocket, the minimum number of pockets required is equal to the maximum frequency of any single coin value. After recording all frequencies, we iterate through the possible coin values from 1 to 100 to find the maximum count stored in b. Finally, we print this maximum value.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>b</code> | Stores the frequency of each coin value from 1 to 100. |
| <code>max</code> | Keeps track of the maximum frequency encountered so far. |

## Why it works

By the pigeonhole principle and the rules of the problem, if a coin value appears k times, those k coins must go into k distinct pockets because no two coins with the same value can share a pocket. Thus, we need at least as many pockets as the maximum frequency of any coin value. Conversely, by distributing coins greedily, we can always accommodate all coins using exactly max pockets.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n + V), where n is the number of coins and V is the maximum possible coin value (100). Reading the input takes O(n) time, and scanning the frequency array takes O(V) time. |
| Auxiliary space | O(V) auxiliary space, where V = 100, consumed by the global frequency array b. |

## Key insights

- The problem reduces to finding the frequency of the most common coin value.
- Since coin values are bounded between 1 and 100, a fixed\-size frequency array is sufficient without sorting.
