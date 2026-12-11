# 939D. Love Rescue

[Problem](https://codeforces.com/contest/939/problem/D) · [Accepted submission](https://codeforces.com/contest/939/submission/399373902) · [C++ source](sol.cpp)

**Technique** · Disjoint Set Union

## Approach

The program finds the minimum number of character conversion operations to make two strings equal by modeling the characters as nodes in a graph. It uses a Disjoint Set Union (DSU) data structure where every lowercase English letter starts in its own set. For each index from 0 to n\-1, it calls union\_set on the corresponding characters from the two input strings. If the characters belong to different sets, they are merged, and the character pair is recorded as a required spell. Finally, the total number of recorded spells and each spell pair are printed.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [37-39](sol.cpp#L37-L39) | <code>for(char i='a'; i&lt;='z'; i++){ make_set(i); }</code> | Initializes each lowercase English letter as its own disjoint set of size one. |
| [41-43](sol.cpp#L41-L43) | <code>for(int i=0; i&lt;n; i++){ union_set(s1[i], s2[i]); }</code> | Iterates through the characters of strings s1 and s2, merging the sets corresponding to each pair of characters. |
| [9-12](sol.cpp#L9-L12) | <code>void make_set(char v){ p[v]=v; siz[v]=1; }</code> | Sets the parent of character v to itself and initializes its component size to one. |
| [14-19](sol.cpp#L14-L19) | <code>char find_set(char v){ if(v==p[v]){ return v; } return p[v]=find_set(p[v]); }</code> | Finds the representative of the set containing character v with path compression. |
| [21-32](sol.cpp#L21-L32) | <code>void union_set(char a, char b){ a=find_set(a); b=find_set(b); if(a!=b){ if(siz[a]&lt;siz[b])swap(a, b); p[b]=a; siz[a]+=siz[b]; pair&lt;char, char&gt; spell; spell={a, b}; ans.push_back(spell); } }</code> | Merges the sets of characters a and b by rank/size, recording the operation as a spell if they were in different sets. |
| [45-48](sol.cpp#L45-L48) | <code>cout&lt;&lt;ans.size()&lt;&lt;"\n"; for(int i=0; i&lt;ans.size(); i++){ cout&lt;&lt;ans[i].first&lt;&lt;" "&lt;&lt;ans[i].second&lt;&lt;"\n"; }</code> | Outputs the total number of spells and prints each recorded spell. |

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>p</code> | Stores the parent pointer for each character in the disjoint set forest. |
| <code>siz</code> | Stores the size of the set rooted at each character for union by size. |
| <code>ans</code> | Stores the list of pairs of characters representing the spells needed to transform the strings. |

## Why it works

Each connected component in the DSU represents a set of characters that can be mutually transformed into one another. To make two differing characters at the same position identical with the minimum number of operations, we need to merge their respective components. Using DSU ensures we add a spell if and only if two previously unconnected components are joined, giving the minimum spanning forest of transformations which is both necessary and sufficient.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n \* alpha(26)) where n is the length of the strings and alpha is the inverse Ackermann function. Since the universe of characters is bounded by the alphabet size (26), set operations take nearly constant time, making the total time complexity dominated by the single pass over the strings of length n. |
| Auxiliary space | O(1) auxiliary space because the DSU arrays p and siz and the alphabet size are fixed to 150 elements, independent of n. |

## Key insights

- Character transformations are transitive, so if character A can transform to B and B to C, then A can transform to C.
- Finding the minimum number of transformations is equivalent to finding the minimum edges needed to connect components, which can be solved via DSU.

## Common mistakes

- Forgetting to initialize all lowercase letters in the DSU before processing the string characters.
