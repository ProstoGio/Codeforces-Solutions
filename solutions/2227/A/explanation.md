# 2227A. Koshary

[Problem](https://codeforces.com/contest/2227/problem/A) · [Accepted submission](https://codeforces.com/contest/2227/submission/373232505) · [C++ source](sol.cpp)

**Technique** · Parity check

## Approach

The program processes multiple test cases by reading two integers, x and y, for each test case. It checks whether both numbers are odd using the modulo operator. If both x and y have an odd parity, it outputs 'No'. Otherwise, it outputs 'Yes'.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [5-6](sol.cpp#L5-L6) | <code>cin&gt;&gt;t;</code> | Read the number of test cases into t. |
| [7](sol.cpp#L7) | <code>while(t--){</code> | Iterate through each test case. |
| [8-9](sol.cpp#L8-L9) | <code>cin&gt;&gt;x&gt;&gt;y;</code> | Read the two integer coordinates or values x and y for the current test case. |
| [10](sol.cpp#L10) | <code>if(x%2!=0 &amp;&amp; y%2!=0){</code> | Check if both x and y are odd numbers. |
| [11-14](sol.cpp#L11-L14) | <code>cout&lt;&lt;"No\n"; }else{ cout&lt;&lt;"Yes\n"; }</code> | Print 'No' if both are odd, otherwise print 'Yes'. |

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>t</code> | Stores the remaining number of test cases to process. |
| <code>x</code> | Stores the first input value for the current test case. |
| <code>y</code> | Stores the second input value for the current test case. |

## Why it works

The problem conditions require checking the parities of x and y. When both values are odd, the condition evaluates to true and outputs 'No'; otherwise, at least one number is even or both are even, satisfying the alternative condition to output 'Yes'.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(t) where t is the number of test cases, since each test case performs a constant number of arithmetic and I/O operations. |
| Auxiliary space | O(1) auxiliary space, as only a few scalar variables are used. |

## Key insights

- Checking parity with modulo operation provides an immediate condition check in constant time.
- Only test cases with both inputs being odd yield a 'No' response.
