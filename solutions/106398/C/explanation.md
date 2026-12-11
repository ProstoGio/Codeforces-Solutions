# 106398C. Зарядка для хомяков

[Problem](https://codeforces.com/gym/106398/problem/C) · [Accepted submission](https://codeforces.com/gym/106398/submission/367489372) · [C++ source](sol.cpp)

**Technique** · Greedy string balancing

## Approach

The code aims to balance the number of 'x' and 'X' characters in a given string so that each occurs in equal proportion, minimizing the number of character replacements. First, it reads the input string and tallies the counts of 'x' and 'X'. Depending on which character is more frequent, it iterates through the string from left to right, changing the excess characters into the deficient ones. The modification stops as soon as the target count of half the string length is reached for the deficient character. Finally, it outputs the total number of changes made and the modified string.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [7-8](sol.cpp#L7-L8) | <code>cin&gt;&gt;n;</code> | Reads the length of the string and the string itself into variables. |
| [9-12](sol.cpp#L9-L12) | <code>for(int i=0; i&lt;n; i++){</code> | Counts the initial frequencies of uppercase 'X' and lowercase 'x' characters. |
| [13-24](sol.cpp#L13-L24) | <code>if(x&gt;=X){</code> | If lowercase characters are at least as numerous as uppercase ones, converts excess lowercase characters to uppercase until uppercase count reaches half the total length. |
| [25-37](sol.cpp#L25-L37) | <code>}else{</code> | Otherwise, converts excess uppercase characters to lowercase until lowercase count reaches half the total length. |

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>n</code> | Stores the length of the input string. |
| <code>x</code> | Tracks the current count of lowercase 'x' characters in the string. |
| <code>X</code> | Tracks the current count of uppercase 'X' characters in the string. |
| <code>answer</code> | Counts the total number of character replacements made. |
| <code>c</code> | Stores the string being modified and eventually printed. |

## Why it works

Greedily replacing characters from left to right achieves the minimum number of changes because every replacement directly increases the count of the rarer character and decreases the count of the overrepresented character by one. Stopping precisely when half of the length is reached ensures the final string has an equal number of both characters.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n) where n is the length of the string, because the algorithm scans the string a constant number of times during the counting and modification phases. |
| Auxiliary space | O(n) to store the input string of length n. |

## Key insights

- The target balance requires each character to appear exactly n / 2 times.
- A greedy left\-to\-right pass minimizes the number of operations needed to achieve the balanced state.
