# 647134C. Array with Odd Sum

[Problem](https://codeforces.com/gym/647134/problem/C) · [Accepted submission](https://codeforces.com/gym/647134/submission/346821969) · [C++ source](sol.cpp)

**Technique** · Parity counting

## Approach

We determine whether we can obtain a sum with an odd total by inspecting the counts of odd and even elements in the array. The algorithm reads each number, placing even numbers into vector l and odd numbers into vector k. An odd sum is possible if the count of odd numbers is already odd, or if there is at least one odd number and at least one even number so that swapping parities achieves an odd sum. If neither condition holds, an odd sum is impossible. The program repeats this check for each test case.

## State the code keeps

| Name | What it holds |
| --- | --- |
| <code>t</code> | Stores the number of test cases to process. |
| <code>n</code> | Stores the size of the array for the current test case. |
| <code>a</code> | Stores the elements of the array. |
| <code>k</code> | Stores all odd numbers encountered in the array. |
| <code>l</code> | Stores all even numbers encountered in the array. |

## Why it works

The sum of integers has an odd parity if and only if the count of odd numbers in the sum is odd. If the initial count of odd numbers is odd, the sum is already odd. If the count of odd numbers is even and non\-zero, and we also have at least one even number, we can swap one odd and one even number to change the total count of odd numbers by one, making it odd. If all numbers are even, the sum is always even. If all numbers are odd and their count is even, any replacement will preserve an even count of odds, making an odd sum impossible.

## Complexity

| Measure | Complexity |
| --- | --- |
| Time | O(n) per test case, where n is the number of elements in the array. We loop through the input array once to categorize each element. |
| Auxiliary space | O(n) per test case to store the array elements and separate vectors for odd and even numbers. |

## Key insights

- The total sum's parity depends entirely on the count of odd numbers in the selection.
- Having at least one odd and one even number allows changing the total parity by replacing an element.

## Common mistakes

- Failing to handle the case where all numbers are even, which always results in an even sum.
