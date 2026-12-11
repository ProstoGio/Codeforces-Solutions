# 2236B. Tatar TV Show

[Problem](https://codeforces.com/contest/2236/problem/B) · [Accepted submission](https://codeforces.com/contest/2236/submission/378671743) · [C++ source](sol.cpp)

**Technique** · Greedy simulation with modular interval traversal

## Approach

The solution simulates a greedy left\-to\-right pass across the string grouped into k independent residue classes. For each starting offset j from 0 to k\-1, the code steps through the string with increments of k. Whenever it encounters a character '1', it turns it into '0' and propagates a flip to the next character at distance k. After processing all remainder classes, it checks if every character in the string has been reduced to '0', printing YES if successful and NO otherwise.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [5-9](sol.cpp#L5-L9) | <code>int t; cin&gt;&gt;t; while(t--){ int n, k; cin&gt;&gt;n&gt;&gt;k;</code> | Reads the number of test cases, and for each test case reads the string length n and interval offset k. |
| [10-11](sol.cpp#L10-L11) | <code>string s; cin&gt;&gt;s;</code> | Reads the binary string s of length n. |
| [12-19](sol.cpp#L12-L19) | <code>for(int j=0; j&lt;k; j++){ for(int t=j; t&lt;n-k; t+=k){</code> | Iterates through remainder classes j from 0 to k\-1, and sweeps each stride from left to right. |
| [14-17](sol.cpp#L14-L17) | <code>if(s[t]=='1'){ s[t]='0'; s[t+k]=(s[t+k]=='1') ? '0' : '1'; }</code> | If the current character is '1', resets it to '0' and flips the character at distance k. |
| [21-26](sol.cpp#L21-L26) | <code>int cnt=0; for(int i=0; i&lt;n; i++){ if(s[i]=='0')cnt++; } if(cnt==n)cout&lt;&lt;"YES\n";</code> | Counts the number of '0' characters in the modified string and prints YES if all characters became '0', otherwise NO. |

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>t</code> | Stores the remaining number of test cases to process. |
| <code>n</code> | Stores the length of the binary string s. |
| <code>k</code> | Stores the step size or stride for the character modification operations. |
| <code>s</code> | Stores the binary string whose characters are updated during the simulation. |
| <code>cnt</code> | Counts how many characters in the final string are '0'. |

## Why it works

Because elements at distance k in each residue class can only affect the next element in the same class during a left\-to\-right sweep, making each element '0' forces a unique deterministic change on its neighbor. Simulating this exact propagation matches the only possible sequence of operations that can clear characters from left to right within each residue class.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n) per test case, where n is the length of the string. Each character is visited a constant number of times during the nested loops over the residue classes and strides. |
| Auxiliary space | O(n) per test case to store the string s of length n in memory. |

## Key insights

- Operations at stride k decouple the string into k independent residue classes based on index modulo k.
- A left\-to\-right greedy pass uniquely determines whether all characters can be cleared within each residue class.

## Common mistakes

- Failing to process indices independently by remainder modulo k, which would corrupt the stride order.
