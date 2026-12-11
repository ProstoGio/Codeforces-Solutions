# 277A. Learning Languages

[Problem](https://codeforces.com/contest/277/problem/A) · [Accepted submission](https://codeforces.com/contest/277/submission/400422119) · [C++ source](sol.cpp)

**Technique** · Disjoint Set Union

## Approach

We model employees and their shared languages using a Disjoint Set Union (DSU) data structure. For each employee, we read their list of known languages. We maintain a map mp to track the last employee who spoke each language. When an employee knows a language already encountered with a previous employee, we union the two employees together in the DSU structure. After processing all employees and languages, we count the total number of connected components. If all employees know zero languages, we need to pay to teach one language to every employee, so the answer is the number of components. Otherwise, the minimum cost is the number of connected components minus one.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>p</code> | Stores the parent pointer for each element in the disjoint set forest. |
| <code>siz</code> | Stores the size of each component for union by size. |
| <code>mp</code> | Maps each language identifier to the last employee seen who knows that language. |
| <code>fls</code> | Counts how many employees know zero languages. |
| <code>cnt</code> | Counts the total number of connected components. |

## Why it works

The DSU structure groups employees into connected components based on shared languages, meaning two employees can communicate directly or indirectly if and only if they belong to the same set. To make all employees able to communicate, we need to connect all separate components together, which requires one extra edge per component beyond the first. An exception occurs if no employee knows any language at all, in which case every employee must learn at least one language.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n + sum(k\_i) \* log(m) \* alpha(n)) where n is the number of employees, m is the number of languages, and k\_i is the number of languages known by the i\-th employee. Here alpha is the inverse Ackermann function, and map operations take logarithmic time in the number of unique languages. |
| Auxiliary space | O(n + m) auxiliary space to store the DSU parent and size arrays, and the language map. |

## Key insights

- Employees who share at least one language can be grouped into the same connected component.
- A map linking each language to an employee who speaks it allows us to union all employees who speak the same language.
- The number of edges to add to a graph with c connected components to make it fully connected is c \- 1, unless no vertices have any edges.

## Common mistakes

- Failing to handle the edge case where all employees know zero languages, which would incorrectly output cnt \- 1 instead of n components.
