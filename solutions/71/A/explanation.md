# 71A. Way Too Long Words

[Problem](https://codeforces.com/contest/71/problem/A) · [Accepted submission](https://codeforces.com/contest/71/submission/208451283) · [C++ source](sol.cpp)

**Technique** · Length test with endpoint abbreviation

## Approach

Read each word into the same string. Words with more than ten characters are printed as their first letter, the number of interior characters, and their last letter. Shorter words are printed as received.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [13](sol.cpp#L13) | <code>cout&lt;&lt;letter[0]&lt;&lt;size-2&lt;&lt;letter[size-1]&lt;&lt;endl;</code> | Prints the two endpoints with the number of omitted characters between them. |

## Why it works

The first and last positions account for exactly two characters. Subtracting two from the length therefore gives the required interior count, and the strict comparison preserves words of length ten.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(S) for S total input characters. |
| Auxiliary space | O(L) for the longest word of length L stored at one time. |

## Key insights

- The abbreviation threshold is eleven characters.
