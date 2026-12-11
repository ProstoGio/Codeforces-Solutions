# 59A. Word

[Problem](https://codeforces.com/contest/59/problem/A) · [Accepted submission](https://codeforces.com/contest/59/submission/208483244) · [C++ source](sol.cpp)

**Technique** · Letter\-case counting followed by conversion

## Approach

Count the uppercase and lowercase letters in the input word. Choose uppercase only when uppercase letters have a strict majority. Print each character in the chosen case.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [13](sol.cpp#L13) | <code>if(big==small){</code> | Handles the tie explicitly before testing for an uppercase majority. |

## Why it works

Making the word uppercase changes exactly the lowercase letters, and making it lowercase changes exactly the uppercase letters. Choosing the more frequent case minimizes changes, with lowercase chosen for a tie.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n) for a word of n characters. |
| Auxiliary space | O(n) including the stored input word, with O(1) additional working space. |

## Key insights

- The tie branch follows the same conversion as the lowercase\-majority branch.
