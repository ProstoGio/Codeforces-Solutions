# 2290A. Three Piles

[Problem](https://codeforces.com/contest/2290/problem/A) · [Accepted submission](https://codeforces.com/contest/2290/submission/398272295) · [C++ source](sol.cpp)

**Technique** · Sorting and condition checking

## Approach

We read the number of test cases and loop through each test case. For each test case, we read the three integers representing the pile sizes and store them in a vector. We sort the vector in ascending order. Finally, we check if the difference between the maximum and minimum elements equals 2 and the middle element is equal to the maximum element minus 1, which corresponds to checking if the three numbers are consecutive integers. We print Yes if the condition holds and No otherwise.

## How the code works

| Lines | Code | What it does |
| --- | --- | --- |
| [5-6](sol.cpp#L5-L6) | <code>int t; cin&gt;&gt;t; while(t--){</code> | Reads the number of test cases and loops over each test case. |
| [7-8](sol.cpp#L7-L8) | <code>int a, b, c; cin&gt;&gt;a&gt;&gt;b&gt;&gt;c;</code> | Reads three integer values representing the sizes of the three piles. |
| [9-12](sol.cpp#L9-L12) | <code>vector&lt;int&gt; v; v.push_back(a); v.push_back(b); v.push_back(c);</code> | Stores the three pile sizes inside a vector. |
| [14](sol.cpp#L14) | <code>sort(v.begin(), v.end());</code> | Sorts the three pile sizes in ascending order. |
| [15-19](sol.cpp#L15-L19) | <code>if(v[2]-v[0]==2 &amp;&amp; v[1]==v[2]-1){ cout&lt;&lt;"Yes\n"; }else{ cout&lt;&lt;"No\n"; }</code> | Checks if the sorted elements form a consecutive sequence of three integers, printing Yes if they do and No otherwise. |

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>t</code> | Stores the number of test cases to process. |
| <code>v</code> | Stores the three pile sizes for the current testcase to allow sorting and indexing. |

## Why it works

Sorting the three numbers allows us to easily check if they are consecutive integers. If they are consecutive, the middle element must be the minimum plus one and the maximum must be the minimum plus two, which is equivalent to checking that v\[2\] \- v\[0\] == 2 and v\[1\] == v\[2\] \- 1.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(t) where t is the number of test cases. Sorting a vector of 3 elements takes constant time O(1). |
| Auxiliary space | O(1) auxiliary space, as the vector holds at most 3 elements. |

## Key insights

- Three numbers can form a specific consecutive pattern if and only if their sorted representation forms an arithmetic progression with a common difference of 1.
- Sorting arrays of fixed tiny sizes like three elements takes negligible constant time.

## Common mistakes

- Failing to sort the input variables before checking the consecutive sequence condition would cause incorrect answers when the input is not already ordered.
