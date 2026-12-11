# 706B. Interesting drink

[Problem](https://codeforces.com/contest/706/problem/B) · [Accepted submission](https://codeforces.com/contest/706/submission/398358229) · [C++ source](sol.cpp)

**Technique** · Binary search with sorting

## Approach

We read the prices of the shops into a vector x and the daily budgets into a vector m. We sort x in ascending order. For each day's budget, we use binary search to find the number of elements in x that are less than or equal to the budget. Finally, we print this count for each day.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [5-8](sol.cpp#L5-L8) | <code>cin&gt;&gt;n; vector&lt;int&gt; x(n); for(int i=0; i&lt;n; i++)cin&gt;&gt;x[i];</code> | Reads the number of shops and populates the vector x with the price of each shop. |
| [9-11](sol.cpp#L9-L11) | <code>cin&gt;&gt;q; vector&lt;int&gt; m(q); for(int i=0; i&lt;q; i++)cin&gt;&gt;m[i];</code> | Reads the number of days and populates the vector m with the coin budget for each day. |
| [13](sol.cpp#L13) | <code>sort(x.begin(), x.end());</code> | Sorts the shop prices in ascending order to enable binary search. |
| [18-20](sol.cpp#L18-L20) | <code>for(int i=0; i&lt;q; i++){ int cash=m[i]; int l=0, r=n;</code> | Loops through each query day, setting up the search range for the budget cash. |
| [21-25](sol.cpp#L21-L25) | <code>while(l&lt;r){ int mid=(l+r)/2; if(x[mid]&lt;=cash)l=mid+1; else r=mid; }</code> | Performs an upper bound binary search to find the count of shops with prices less than or equal to cash. |
| [26](sol.cpp#L26) | <code>cout&lt;&lt;l&lt;&lt;"\n";</code> | Prints the resulting number of affordable shops for the current day. |

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>x</code> | Stores the prices of the drink in all n shops and is sorted to allow binary search. |
| <code>m</code> | Stores the available coin budget for each of the q query days. |
| <code>cash</code> | Holds the coin budget for the current day being processed. |

## Visualization

**Binary search on x for cash = 10**

Tracing the binary search bounds l and r for query budget 10 with sorted x = \[3, 6, 8, 10, 11\]

Input:

```
5
3 10 8 6 11
4
1
10
3
11
```

| l | r | mid | x[mid] | condition x[mid] &lt;= cash |
| --- | --- | --- | --- | --- |
| 0 | 5 | 2 | 8 | true (l becomes 3) |
| 3 | 5 | 4 | 11 | false (r becomes 4) |
| 3 | 4 | 3 | 10 | true (l becomes 4) |

*Output: 0 4 1 5. Checked by running `sol.cpp` on this input.*

## Why it works

Sorting the array allows us to use binary search. By searching for the upper bound of the budget, the index l where x\[mid\] &lt;= cash means all elements up to index l\-1 are affordable, so l gives the exact count of affordable shops.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n log n + q log n) where n is the number of shops and q is the number of query days. Sorting takes O(n log n) time, and each of the q queries takes O(log n) time via binary search. |
| Auxiliary space | O(n + q) to store the shop prices in vector x and the query budgets in vector m. |

## Key insights

- Sorting prices beforehand transforms a linear scan per query into a logarithmic search.
- Finding the upper bound via a custom binary search directly yields the count of valid shops.

## Common mistakes

- Failing to sort the array x before running binary search, which would produce incorrect results.

## Walkthrough

1. On day 1 with budget 1, binary search finds 0 shops with prices &lt;= 1, printing 0.
1. On day 2 with budget 10, binary search finds 4 shops with prices &lt;= 10, printing 4.
1. On day 3 with budget 3, binary search finds 1 shop with price &lt;= 3, printing 1.
1. On day 4 with budget 11, binary search finds all 5 shops with prices &lt;= 11, printing 5.
