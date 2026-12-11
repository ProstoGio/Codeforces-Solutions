# 1263D. Secret Passwords

[Problem](https://codeforces.com/contest/1263/problem/D) · [Accepted submission](https://codeforces.com/contest/1263/submission/399349884) · [C++ source](sol.cpp)

**Technique** · Disjoint Set Union

## Approach

We find the minimum number of password groups needed to guarantee access by grouping passwords that share at least one common letter. We model this as finding connected components in a graph where each password is a vertex. We use a Disjoint Set Union (DSU) data structure with path compression and union by size. For each password, we read its characters and bucket the password's index into a 2D vector v indexed by character ASCII codes. Then, for every letter from 'a' to 'z', we union all pairs of passwords that contain that letter. Finally, we count how many set representatives remain, representing the number of independent equivalent password classes.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [33](sol.cpp#L33) | <code>for(int i=1; i&lt;=n; i++)make_set(i);</code> | Initializes each password as its own disjoint set with size one. |
| [34-40](sol.cpp#L34-L40) | <code>for(int i=1; i&lt;=n; i++){</code> | Reads each password string and records which indices contain each character by pushing the password index into the corresponding bucket in v. |
| [42-46](sol.cpp#L42-L46) | <code>for(int i=97; i&lt;=122; i++){</code> | Iterates over ASCII values for lowercase English letters ('a' through 'z') and merges all password indices that share the same letter using union\_set. |
| [48-49](sol.cpp#L48-L49) | <code>for(int i=1; i&lt;=n; i++)if(p[i]==i)cnt++;</code> | Counts how many set roots exist by checking if an element is its own parent. |
| [52](sol.cpp#L52) | <code>cout&lt;&lt;cnt&lt;&lt;"\n";</code> | Prints the total number of connected components, which corresponds to the minimum number of passwords needed. |

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>p</code> | Stores the parent pointer for each element in the disjoint set forest for path compression. |
| <code>siz</code> | Stores the size of each disjoint set to support union by size. |
| <code>v</code> | An array of vectors mapping each ASCII character to a list of password indices containing that character. |

## Why it works

Two passwords are equivalent if there is a chain of shared letters connecting them. By grouping every password that contains a specific letter into the same set, the DSU transitive closure correctly merges all passwords that belong to the same connected component. Counting the number of set roots gives the exact number of disjoint equivalence classes.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n + L + Α(n)  Γ), where n is the number of passwords, L is the total length of all passwords, Α is the inverse Ackermann function, and Γ is the total number of character occurrences across all strings. |
| Auxiliary space | O(n + L), where n is the number of passwords and L is the total length of all password strings stored in the adjacency lists v. |

## Key insights

- Passwords sharing any common letter form an equivalence class, meaning we can chain unions through shared characters.
- Instead of comparing every pair of passwords directly, we can link each password containing a character to the first password containing that same character.
- The number of connected components in the resulting graph equals the minimum number of passwords needed to cover all equivalence classes.
