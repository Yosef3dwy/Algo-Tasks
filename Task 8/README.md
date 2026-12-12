# Task 8: Colored Tromino Tiling (Divide and Conquer)

Course: Design and Analysis of Algorithms (CSE431s), Ain Shams University

## Problem

Given a 2^n x 2^n board (n >= 2) with one missing square, cover every other square with L-shaped trominoes (3 squares each). Only 3 colours are allowed, and two trominoes that share a side must have different colours.

The required function is:

```
tileTromino(n, missingRow, missingCol) -> tiles: Tromino[]
```

Each tile stores its 3 squares (row, column) and its colour: `B` (blue), `Y` (yellow) or `G` (green).

## How to build and run

Needs only a C++ compiler (no libraries).

```
g++ Task_8.cpp -o tromino
./tromino
```

Then type three numbers: `n  missingRow  missingCol`. Rows and columns start at 0 from the top-left corner. The program accepts n from 2 to 6 (up to 64 x 64) and prints `Invalid input` for anything else.

### Example

Input: `2 0 0`

```
Tile 1 (G): (1,2) (2,1) (2,2)
Tile 2 (B): (0,1) (1,0) (1,1)
Tile 3 (Y): (0,2) (0,3) (1,3)
Tile 4 (Y): (2,0) (3,0) (3,1)
Tile 5 (B): (2,3) (3,2) (3,3)

X B Y Y
B B G Y
Y G G B
Y Y B B
```

`X` is the missing square. More inputs and outputs are in `test_cases.md`.

## Assumptions

- n >= 2, rows and columns are counted from 0, and the missing square can be anywhere on the board.
- Two tiles "touch" only when they share a side. Touching at a corner is allowed.
- The board size is at most 64 x 64 (n <= 6) because the tile array has a fixed size.

## Algorithm

1. **Divide:** cut the block into 4 quarters. Exactly one quarter contains the hole (the missing or already-covered square).
2. **Place:** put one tromino on the 3 centre squares that belong to the other three quarters. Now every quarter has exactly one covered square.
3. **Conquer:** solve the 4 quarters recursively. The base case is a 2 x 2 block, whose 3 free squares are one tromino.
4. **Colours:** the centre tile of a block larger than 2 x 2 is green. A 2 x 2 block is blue if `top/2 + left/2` is even and yellow if it is odd (like a chessboard). So green tiles only touch at corners, and no two neighbouring tiles have the same colour.

## Complexity

- **Time:** each call places one tromino with constant work, so the time equals the number of tiles, (4^n - 1) / 3. This is T(N) = 4T(N/2) + c, which gives Theta(N^2) = Theta(4^n). It is optimal because the output has that many tiles.
- **Space:** Theta(N^2) to store the tiles, plus a recursion stack of depth n, so Theta(N^2) overall.

## Files

| File | Description |
|---|---|
| `Task_8.cpp` | The solution (contains `tileTromino`) |
| `test_cases.md` | Test inputs with their outputs |
| `Task8_Report_Final.pdf` | Project report |

## Team

| Name | College ID | Contribution |
|---|---|---|
|  |  |  |
|  |  |  |
|  |  |  |
