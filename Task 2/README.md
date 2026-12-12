# Task 2 - Domino Tiling (Brute Force)

Backtracking search: take the first empty square (row by row), try a domino pointing right, then down, and take it back when stuck.

## Files
- `code/domino_tiling.cpp` - the solution (`tileDominoes`) plus a demo `main` that runs 12 boards
- `code/test_runner.cpp` - runs one input file
- `code/tests/` - input files: `n` on the first line, then the two missing squares as `row col` (0-based)
- `code/screenshots/` - output of the four test files
- `code/demo_output.txt` - what the demo `main` prints
- `report/` - the report section (Word and PDF)

## Build and run
```
cd code
g++ -std=c++17 -O2 domino_tiling.cpp -o domino_tiling
./domino_tiling

g++ -std=c++17 -O2 test_runner.cpp -o test_runner
./test_runner tests/test1.txt
```
On Windows use `domino_tiling.exe` and `test_runner.exe`.
