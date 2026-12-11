# 546A. Soldier and Bananas

[Problem](https://codeforces.com/contest/546/problem/A) · [Accepted submission](https://codeforces.com/contest/546/submission/208471357) · [C++ source](sol.cpp)

**Technique** · Linear accumulation of purchase cost

## Approach

Add the price of each of the w bananas to a running total. The i\-th price is i times k. Once the total is known, print the shortfall if it exceeds the cash on hand, or zero otherwise.

## Why it works

Sufficient cash requires no loan. Otherwise, exactly the difference between total cost and cash covers the purchase.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(w) for w bananas. |
| Auxiliary space | O(1). |

## Key insights

- The running sum is the direct implementation, even though the same total has a closed form.
