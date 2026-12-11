# 105974A. Distinct Xor Subsequences

[Problem](https://codeforces.com/gym/105974/problem/A) · [Accepted submission](https://codeforces.com/gym/105974/submission/357664114) · [C++ source](sol.cpp)

**Technique** · Linear basis construction

## Approach

We maintain a linear basis of the input numbers under the XOR operation. As each number is read from the input, we attempt to reduce it using the existing elements in the basis vector. If the reduced value is non\-zero, we append it to our basis. Once all numbers are processed, the number of distinct XOR sums obtainable from any subsequence equals two raised to the power of the basis size, which we compute and print.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [3-5](sol.cpp#L3-L5) | <code>vector&lt;long long&gt; basis;</code> | Declares the global variables n and the vector basis to store the linear basis elements. |
| [7-14](sol.cpp#L7-L14) | <code>void add(long long x){</code> | Defines the add function which reduces an element against the current basis and inserts it if non\-zero. |
| [18-23](sol.cpp#L18-L23) | <code>cin&gt;&gt;n;</code> | Reads the number of elements n, then reads each input element and inserts it into the linear basis using add. |
| [25-29](sol.cpp#L25-L29) | <code>long long bs=basis.size();</code> | Retrieves the size of the basis and computes 2 raised to the power of the basis size. |
| [31](sol.cpp#L31) | <code>cout&lt;&lt;ans;</code> | Prints the final computed answer representing the number of distinct XOR subsequences. |

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>basis</code> | Stores the basis vectors for the vector space spanned by the input numbers under XOR. |
| <code>n</code> | Stores the number of elements in the input sequence. |

## Why it works

A set of numbers under XOR forms a vector space over GF(2). The size of its linear basis equals the dimension of the subspace spanned by the input elements, meaning there are 2^k distinct XOR sums, where k is the basis size. Every distinct XOR sum corresponds to a valid subsequence sum.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n \* B) where n is the number of elements and B is the maximum number of bits (at most 62 for long long), since each insertion reduces the number against at most B existing basis elements. |
| Auxiliary space | O(B) auxiliary space to store the basis vector, where B is at most 62. |

## Key insights

- The set of all possible XOR sums of a subset of elements forms a vector space.
- The number of distinct XOR sums of subsequences is determined entirely by the size of the linear basis of the input set.

## Common mistakes

- Using standard Gaussian elimination with fixed bit\-slots instead of a dynamic vector basis might fail if not careful, but the vector\-based reduction handles elements correctly.
