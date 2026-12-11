# 363B. Fence

[Problem](https://codeforces.com/contest/363/problem/B) · [Accepted submission](https://codeforces.com/contest/363/submission/312059953) · [C++ source](sol.cpp)

**Technique** · Fixed\-length sliding window

## Approach

Sum the first k heights and treat that window as the initial best. Each rightward step adds the incoming height and subtracts the outgoing one. Store the start index whenever a strictly smaller total appears.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [21](sol.cpp#L21) | <code>sum += h[i] - h[i - k];</code> | Replaces the outgoing height with the incoming height in constant time. |

## Why it works

After the update, sum contains exactly the k heights in the current window. The scan visits each possible starting position, so the smallest recorded total belongs to a minimum\-sum window.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n) for n heights. |
| Auxiliary space | O(n) for the stored heights, with O(1) extra window variables. |

## Key insights

- Updating only on a strict decrease keeps the first minimum encountered.
