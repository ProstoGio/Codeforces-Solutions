# 672273C. ახალი კომპიუტერები

[Problem](https://codeforces.com/gym/672273/problem/C) · [Accepted submission](https://codeforces.com/gym/672273/submission/364362343) · [C++ source](sol.cpp)

**Technique** · Digit counting by place value combined with prefix range subtraction

## Approach

The program calculates the total cost of representing a sequence of n integers starting from s. First, it sets up the upper bound r = s + n \- 1 and lower bound l = s. It counts the frequency of each decimal digit from 1 to r using digit DP or place\-value combinatorics implemented in function f, saves the result, and then subtracts the frequencies of numbers from 1 to l \- 1. Finally, it multiplies each digit's net frequency in the range \[l, r\] by its weight defined in vector p, sums the products, and prints the total cost.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [7-17](sol.cpp#L7-L17) | <code>void fill(vector&lt;long long&gt; &amp;tmp){</code> | Precomputes powers of ten from 10^0 up to 10^17 and stores them in temp. |
| [19-52](sol.cpp#L19-L52) | <code>void f(long long x){</code> | Counts the occurrences of each decimal digit across all integers from 1 up to x by iterating through each digit position. |
| [54-64](sol.cpp#L54-L64) | <code>p.push_back(6);</code> | Populates the vector p with the segment\-display or cost weights associated with digits 0 through 9. |
| [66-69](sol.cpp#L66-L69) | <code>l=s; r=s+n-1;</code> | Defines the inclusive range \[l, r\] of numbers from s to s + n \- 1 and computes digit frequencies up to r. |
| [70-77](sol.cpp#L70-L77) | <code>f(l-1);</code> | Computes digit frequencies up to l \- 1 and subtracts them from the frequencies of r to get the counts in the range. |
| [78-82](sol.cpp#L78-L82) | <code>for(int i=0; i&lt;=9; i++){</code> | Multiplies each digit's frequency by its corresponding weight in p, sums them up, and prints the answer. |

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>temp</code> | Stores precomputed powers of 10 from 10^0 to 10^17 to assist in place\-value extraction. |
| <code>freq</code> | Accumulates the total count of each decimal digit (0 through 9) across the numbers up to r (and later holds the subtracted range counts). |
| <code>freq2</code> | Temporarily preserves the digit frequency counts for numbers up to r before computing counts for l \- 1. |
| <code>p</code> | Stores the weight or segment count associated with each decimal digit from 0 to 9. |

## Why it works

Counting digit frequencies over a range \[l, r\] can be efficiently computed as the difference between the digit counts in \[1, r\] and \[1, l \- 1\]. Function f analyzes each decimal place independently by inspecting the current digit, higher\-order prefix, and lower\-order suffix, covering all numbers up to x without iterating through them individually.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(log10(R)) where R is the upper bound r. The helper function f iterates over the number of decimal digits in r (at most 18), performing constant\-number operations for each digit position and each of the 10 decimal values. |
| Auxiliary space | O(1) auxiliary space, using fixed\-size vectors temp, freq, freq2, and p of lengths at most 18 or 10. |

## Key insights

- Range counting problems for digit frequencies can be solved by prefix subtraction: count(l, r) = count(1, r) \- count(1, l \- 1).
- Digit counts at any position can be determined mathematically using the prefix, current digit, and suffix without generating every number.
- Precomputing powers of ten speeds up digit extraction and place\-value splitting.

## Common mistakes

- Failing to use 64\-bit integers (long long) for large ranges, leading to integer overflow.
- Incorrectly handling leading zeros when counting the occurrences of the digit 0.
