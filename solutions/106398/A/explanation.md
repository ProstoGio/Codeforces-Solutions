# 106398A. Хомяки и шахматы

[Problem](https://codeforces.com/gym/106398/problem/A) · [Accepted submission](https://codeforces.com/gym/106398/submission/367484893) · [C++ source](sol.cpp)

**Technique** · Brute force search over even integers

## Approach

We read two integers a and b from the input. We then iterate through all even integers i from 2 up to a fixed bound of 1000. For each even integer, we check whether the value (i \* i) / 2 does not exceed either a or b. If it satisfies the condition for both inputs, we update our answer variable mx to i. After checking all candidates up to 1000, we print the final value of mx.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>a</code> | Stores the first input constraint value. |
| <code>b</code> | Stores the second input constraint value. |
| <code>mx</code> | Tracks the largest even integer i that satisfies the condition. |

## Why it works

The algorithm exhaustively tests all even integers up to a fixed upper limit of 1000. Since the problem statement is unavailable, the code demonstrates an empirical approach that assumes the answer never exceeds 1000 and can be found by checking even candidate values.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(1) |
| Auxiliary space | O(1) |

## Key insights

- The search space for i is hardcoded up to 1000, making the number of iterations constant.
- Only even integers are tested as loop candidates.
- The algorithm greedily updates mx whenever a larger valid candidate is found.

## Common mistakes

- Assuming the maximum possible answer can exceed 1000, which would be missed by the fixed loop bound.
