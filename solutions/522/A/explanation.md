# 522A. Reposts

[Problem](https://codeforces.com/contest/522/problem/A) · [Accepted submission](https://codeforces.com/contest/522/submission/318841661) · [C++ source](sol.cpp)

**Technique** · Online repost depth tracking with linear lookup

## Approach

Normalize usernames to lowercase. Store Polycarp with depth one, then look up the source of each repost in the names seen so far. Add the reposter with a depth one greater and finish by taking the maximum depth.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [33](sol.cpp#L33) | <code>len.push_back(ind+1);</code> | Extends the source user's stored depth by one. |

## Why it works

The input order places a source before its reposter. Reposting extends the source’s chain by one person, so retained depths are correct by induction over the events.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n²L) for n reposts and maximum username length L, due to linear username searches with up to O(L) per comparison. |
| Auxiliary space | O(nL) for names and depths. |

## Key insights

- Depth one counts Polycarp as part of the chain.
