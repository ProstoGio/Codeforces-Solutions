# 445B. DZY Loves Chemistry

[Problem](https://codeforces.com/contest/445/problem/B) · [Accepted submission](https://codeforces.com/contest/445/submission/399275105) · [C++ source](sol.cpp)

**Technique** · Disjoint Set Union

## Approach

We model the chemicals and their reactions as a graph where each connected component represents a group of chemicals that can react with one another. We use a Disjoint Set Union (DSU) data structure to maintain these connected components, initializing each chemical as a separate set and performing unions for every given reaction pair. After processing all reactions, we iterate through all elements to identify the representatives of each connected component. For every component of size k, pouring its chemicals in an optimal order doubles the danger k \- 1 times, contributing a factor of 2^(k \- 1) to the total danger. We accumulate these factors starting from an initial danger of 1 and print the final result.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>p</code> | Stores the parent pointer for each element in the disjoint\-set data structure. |
| <code>siz</code> | Stores the size of the set rooted at each representative element. |
| <code>leaders</code> | Collects all distinct set representatives after processing all reactions. |

## Visualization

**Connected Components for Sample 3**

Chemicals 1, 2, and 3 form a single component of size 3, contributing 2^(3\-1) = 4 to the danger.

Input:

```
3 2
1 2
2 3
```

```mermaid
flowchart LR
    n1["1"]
    n2["2"]
    n3["3"]
    n1 --- n2
    n2 --- n3
```

*Output: 4. Checked by running `sol.cpp` on this input.*

## Why it works

Within any connected component of size k, we can always pour one chemical first safely, and then each of the remaining k \- 1 chemicals will encounter at least one already poured chemical that reacts with it, multiplying the danger by 2. Since components are completely independent, the maximum total danger is the product of the independent maximum dangers of each component.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n + m alpha(n)) where n is the number of chemicals and m is the number of reactions. Initializing the DSU takes O(n), processing m reactions takes O(m alpha(n)) with path compression and union by size, and finding leaders and computing the answer takes O(n). |
| Auxiliary space | O(n) auxiliary space for the DSU parent and size vectors and the leaders vector. |

## Key insights

- Reactions partition the chemicals into independent connected components.
- Within each component of size k, exactly k \- 1 reactions can be triggered if poured in breadth\-first or depth\-first search order.
- The total danger is the product of powers of two corresponding to the size minus one for each connected component.

## Common mistakes

- Using a standard 32\-bit integer for the answer, which can overflow since maximum danger can exceed 2^31 \- 1 for large components; the code correctly uses long long.
- Forgetting to subtract 1 from the component size when computing the exponent for base 2.
