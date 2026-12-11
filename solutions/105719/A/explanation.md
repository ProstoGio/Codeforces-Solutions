# 105719A. OGD

[Problem](https://codeforces.com/gym/105719/problem/A) · [Accepted submission](https://codeforces.com/gym/105719/submission/358212680) · [C++ source](sol.cpp)

**Technique** · Recursive prefix function with modulo arithmetic

## Approach

The program answers multiple range queries by computing prefix sums using a recursive function s. For each test case, it reads a range \[l, r\], computes the prefix sum up to l \- 1 and r by calling s, and subtracts the two values modulo m. The function s divides n by 2 at each recursive step, achieving logarithmic depth per query. All computations use unsigned long long to avoid overflow before taking the modulo.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [3](sol.cpp#L3) | <code>const unsigned long long m=1000000009ULL;</code> | Defines the modulo constant used for all arithmetic operations. |
| [6-11](sol.cpp#L6-L11) | <code>unsigned long long s(unsigned long long n){</code> | Recursively computes the sum of a specific function or sequence values up to n modulo m. |
| [16](sol.cpp#L16) | <code>cin&gt;&gt;T;</code> | Reads the number of test cases. |
| [18-19](sol.cpp#L18-L19) | <code>unsigned long long l, r;</code> | Reads the range boundaries l and r for each query. |
| [20-21](sol.cpp#L20-L21) | <code>unsigned long long sm1=s(l-1);</code> | Computes the prefix sum up to l \- 1 and up to r using s. |
| [23](sol.cpp#L23) | <code>unsigned long long ans=(sm2+m-sm1)%m;</code> | Calculates the range result by subtracting the prefix sum sm1 from sm2 modulo m. |
| [25](sol.cpp#L25) | <code>cout&lt;&lt;ans&lt;&lt;"\n";</code> | Outputs the computed range answer for the current test case. |

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>m</code> | Stores the modulo value 1000000009ULL used to prevent integer overflow and keep results within bounds. |
| <code>T</code> | Stores the total number of test cases to process. |
| <code>l</code> | Stores the lower bound of the query range. |
| <code>r</code> | Stores the upper bound of the query range. |
| <code>sm1</code> | Stores the prefix sum result for l \- 1. |
| <code>sm2</code> | Stores the prefix sum result for r. |
| <code>ans</code> | Stores the final answer for the query after modular subtraction. |

## Why it works

The function s relies on dividing n by 2 at each step, which corresponds to evaluating the sum over a recursive substructure in logarithmic time. Subtracting the prefix sum at l \- 1 from the prefix sum at r isolates the sum for the range \[l, r\]. Taking modulo m at each addition and multiplication step preserves correctness under modular arithmetic.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(T log(R)), where T is the number of test cases and R is the maximum value of r, because each call to s performs logarithmic divisions by 2. |
| Auxiliary space | O(log(R)) auxiliary space for the recursion stack of function s. |

## Key insights

- Range queries can be answered in O(log n) time by computing prefix sums up to r and l \- 1.
- Dividing n by 2 at each recursive step reduces the time complexity from linear to logarithmic.
- Adding the modulo m before subtracting prevents negative values during modular subtraction.

## Common mistakes

- Forgetting to add m before taking the modulo during subtraction can lead to underflow with unsigned types.
- Failing to handle n = 0 correctly in the recursive function.
