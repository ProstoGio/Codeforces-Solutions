# 678789D. დიდი რიცხვები

[Problem](https://codeforces.com/gym/678789/problem/D) · [Accepted submission](https://codeforces.com/gym/678789/submission/366986677) · [C++ source](sol.cpp)

**Technique** · Euclidean algorithm for GCD

## Approach

We read two integers n and m alongside a digit d. The algorithm computes the greatest common divisor of n and m using the Euclidean algorithm with variables mx and mn. Once the greatest common divisor is found, its value is stored in cnt. If cnt exceeds one million, the code caps the output length at one million characters. Finally, it constructs a string consisting of the digit d repeated cnt times (converted to a character via d + 48) and prints the resulting string.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [6](sol.cpp#L6) | <code>cin&gt;&gt;n&gt;&gt;m&gt;&gt;d;</code> | Reads the three input values representing two numbers and a digit. |
| [7](sol.cpp#L7) | <code>long long mx=max(n, m), mn=min(n, m);</code> | Assigns the larger input to mx and the smaller to mn. |
| [8-16](sol.cpp#L8-L16) | <code>while(true){</code> | Computes the greatest common divisor of n and m using the Euclidean algorithm. |
| [18](sol.cpp#L18) | <code>long long cnt=max(mn, mx);</code> | Stores the resulting GCD value in cnt. |
| [19-24](sol.cpp#L19-L24) | <code>if(cnt&gt;1000000){</code> | If the GCD exceeds one million, caps the output length at one million repeated digits. |
| [25-31](sol.cpp#L25-L31) | <code>}else{</code> | Otherwise, appends the character corresponding to digit d to answer cnt times and prints it. |

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>n</code> | Stores the first input number read from the standard input. |
| <code>m</code> | Stores the second input number read from the standard input. |
| <code>d</code> | Stores the digit used to build the result string. |
| <code>mx</code> | Tracks the larger value during the Euclidean GCD algorithm and later holds the result. |
| <code>mn</code> | Tracks the remainder during the Euclidean GCD algorithm. |
| <code>answer</code> | Accumulates the repeated digit characters before printing. |
| <code>cnt</code> | Holds the final GCD count used to determine the string length. |

## Why it works

The Euclidean algorithm correctly and efficiently computes the greatest common divisor of any two non\-negative integers. Repeating the digit d according to this count matches the problem's requirements, with an explicit upper bound safeguard preventing excessive memory usage or output length.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(log(min(n, m)) + min(cnt, 1000000)) |
| Auxiliary space | O(min(cnt, 1000000)) |

## Key insights

- The core mathematical relationship needed is the greatest common divisor of the two input numbers.
- String construction is safely capped at one million characters to prevent memory issues for very large GCD results.

## Common mistakes

- Failing to cap the maximum output length could lead to memory allocation failures if the GCD is extremely large.
