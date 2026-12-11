# 106398B. Утренняя песня хомяков

[Problem](https://codeforces.com/gym/106398/problem/B) · [Accepted submission](https://codeforces.com/gym/106398/submission/367486306) · [C++ source](sol.cpp)

**Technique** · String parsing with a set for uniqueness counting

## Approach

The program reads a string and partitions it into consecutive disjoint two\-character pairs by stepping through indices with a stride of two. It maintains a set to store unique pairs and a size tracker to determine when a newly inserted pair is distinct. Each time a new distinct pair is inserted into the set, the answer counter is incremented. Finally, the total count of unique pairs is printed.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [6-8](sol.cpp#L6-L8) | <code>cin&gt;&gt;s;</code> | Reads the input string and initializes a set and its size tracker. |
| [9-13](sol.cpp#L9-L13) | <code>for(int i=1; i&lt;s.size(); i=i+2){</code> | Iterates through the string in steps of two, extracts consecutive pairs of characters, and inserts them into the set. |
| [14-17](sol.cpp#L14-L17) | <code>if(sz!=st.size()){</code> | Checks if the set size increased, and if so, increments the answer counter and updates the size tracker. |
| [19](sol.cpp#L19) | <code>cout&lt;&lt;answer&lt;&lt;"\n";</code> | Prints the final count of unique character pairs. |

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>s</code> | Stores the input string read from standard input. |
| <code>answer</code> | Counts the number of distinct two\-character pairs encountered. |
| <code>st</code> | A set storing unique two\-character substrings to check for duplicates. |
| <code>sz</code> | Tracks the previous size of the set to detect successful insertions. |

## Why it works

By extracting disjoint pairs at odd\-even index positions and inserting them into a set, duplicate pairs are automatically filtered out. Comparing the set size before and after each insertion accurately counts the number of distinct pairs encountered.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(N log K), where N is the length of the string s and K is the number of distinct pairs inserted into the set st. Each insertion into the set takes logarithmic time relative to the number of elements in the set. |
| Auxiliary space | O(K), where K is the number of distinct pairs stored in the set st. |

## Key insights

- Consecutive character pairs are formed by grouping characters at indices (0, 1), (2, 3), and so on.
- A set data structure efficiently filters out duplicate pairs without requiring prior sorting.
- Tracking size changes before and after insertion avoids extra lookups for uniqueness checks.
