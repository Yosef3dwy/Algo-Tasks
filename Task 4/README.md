# Task 4: Point Coloring (Iterative Improvement)

- **Student Name:** Kevin Hany Beshara
- **Student ID:** 2300381
- **Course:** EED461 — Design and Analysis of Algorithms

## Problem Statement

Given `n` distinct points on a 2D plane, color each point either **Black (`B`)** or **White (`W`)** such that on every horizontal row and every vertical column, the number of black and white points is equal or differs by at most 1 (`|B - W| <= 1`).

## Algorithm Overview

This solution uses **Iterative Improvement**:

1. **Form Pairs:** In each row and each column, sort the points and group them into consecutive pairs: `(1st, 2nd), (3rd, 4th), ...` (if a line has an odd number of points, the last point stays unpaired).
2. **Chains and Cycles:** Each point belongs to at most two pairs—one in its row and one in its column—so all pairs form simple chains or even-length cycles.
3. **Initialize:** Color all points black (`B`) and count the **bad pairs** (pairs where both points have the same color).
4. **Improve:** While any bad pair remains, start from a bad pair and flip point colors along the chain until reaching the next bad pair or the end of the chain. Each move fixes 1 or 2 bad pairs and never breaks a good pair.
5. **Stop:** When 0 bad pairs remain, every row and column is guaranteed to be balanced.

## Complexity

- **Time Complexity:** `O(n²)` in the worst case (`O(n log n)` for sorting, and at most `n` improving moves walking along chains).
- **Space Complexity:** `O(n)` for storing pairs, neighbor lists, and point colors.

## Files

- [`Task4.cpp`](Task4.cpp) — C++ implementation of the iterative improvement algorithm and balance verification (`isValid`).
- [`test_cases.txt`](test_cases.txt) — Sample inputs and expected outputs for testing the program.
- [`Task4_Video_Presentation.html`](Task4_Video_Presentation.html) — Slide presentation summarizing the problem, algorithm, step-by-step 5-point example, and complexity.

## How to Compile and Run

```bash
g++ -std=c++17 Task4.cpp -o Task4
./Task4
```

On Windows PowerShell:

```powershell
g++ -std=c++17 Task4.cpp -o Task4.exe
.\Task4.exe
```

Enter the number of points `n`, followed by `n` lines of `x y` coordinates. You can use any of the sample cases in [`test_cases.txt`](test_cases.txt) to verify the output.
