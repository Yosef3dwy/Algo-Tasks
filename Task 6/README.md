# Task 6 – Killing Squares

## Problem
An n × n board is made of toothpicks. Remove the minimum number of toothpicks so that
every square of every size (1×1, 2×2, …, n×n) has at least one missing side.
Solved with Dynamic Programming (memoised recursion over a bitmask of broken squares).

## Test Cases
| Input n | Total squares | Minimum toothpicks removed |
|---------|---------------|----------------------------|
| 1       | 1             | 1                          |
| 2       | 5             | 3                          |
| 3       | 14            | 6                          |
| 4       | 30            | 9                          |
| 5       | 55            | 14                         |

## Limit
The state is stored in a 64-bit `unsigned long long` (one bit per square), so the program
works only for **n ≤ 5** (55 squares). n = 6 has 91 squares, which needs more than 64 bits.