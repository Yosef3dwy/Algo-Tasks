# Test Cases - Task 8: Colored Tromino Tiling

Program: `Task_8.cpp`. Input is three numbers on one line: `n  missingRow  missingCol` (rows and columns start at 0, top-left corner).
Output is one line per tile (`Tile k (colour): three squares`) followed by the board. `X` = the missing square, `B` = blue, `Y` = yellow, `G` = green.

| # | Input | Board | Missing square | Tiles | What it tests |
|---|---|---|---|---|---|
| 1 | `2 0 0` | 4 x 4 | row 0, col 0 | 5 | smallest board, missing square in a corner |
| 2 | `3 2 5` | 8 x 8 | row 2, col 5 | 21 | missing square inside the board, 3 levels of recursion |
| 3 | `4 15 7` | 16 x 16 | row 15, col 7 | 85 | bigger board, missing square on the bottom edge |
| 4 | `2 1 2` | 4 x 4 | row 1, col 2 | 5 | missing square in the middle part of a small board |
| 5 | `5 31 31` | 32 x 32 | row 31, col 31 | 341 | opposite corner on a larger board |
| 6 | `6 17 40` | 64 x 64 | row 17, col 40 | 1365 | largest board the program accepts |
| 7 | `7 0 0`, `3 8 0`, `3 0 -1` | - | - | - | invalid input, prints `Invalid input` |

Tiles on an N x N board = (N x N - 1) / 3, which is (4^n - 1) / 3.

## Test 1: input `2 0 0`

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

## Test 2: input `3 2 5`

```
Tile 1 (G): (3,3) (4,3) (4,4) 
Tile 2 (G): (1,1) (1,2) (2,1) 
Tile 3 (B): (0,0) (0,1) (1,0) 
Tile 4 (Y): (0,2) (0,3) (1,3) 
Tile 5 (Y): (2,0) (3,0) (3,1) 
Tile 6 (B): (2,2) (2,3) (3,2) 
Tile 7 (G): (1,5) (1,6) (2,6) 
Tile 8 (B): (0,4) (0,5) (1,4) 
Tile 9 (Y): (0,6) (0,7) (1,7) 
Tile 10 (Y): (2,4) (3,4) (3,5) 
Tile 11 (B): (2,7) (3,6) (3,7) 
Tile 12 (G): (5,1) (6,1) (6,2) 
Tile 13 (B): (4,0) (4,1) (5,0) 
Tile 14 (Y): (4,2) (5,2) (5,3) 
Tile 15 (Y): (6,0) (7,0) (7,1) 
Tile 16 (B): (6,3) (7,2) (7,3) 
Tile 17 (G): (5,6) (6,5) (6,6) 
Tile 18 (B): (4,5) (5,4) (5,5) 
Tile 19 (Y): (4,6) (4,7) (5,7) 
Tile 20 (Y): (6,4) (7,4) (7,5) 
Tile 21 (B): (6,7) (7,6) (7,7) 

B B Y Y B B Y Y 
B G G Y B G G Y 
Y G B B Y X G B 
Y Y B G Y Y B B 
B B Y G G B Y Y 
B G Y Y B B G Y 
Y G G B Y G G B 
Y Y B B Y Y B B 
```

## Test 3: input `4 15 7`

```
Tile 1 (G): (7,7) (7,8) (8,8) 
Tile 2 (G): (3,3) (3,4) (4,3) 
Tile 3 (G): (1,1) (1,2) (2,1) 
Tile 4 (B): (0,0) (0,1) (1,0) 
Tile 5 (Y): (0,2) (0,3) (1,3) 
Tile 6 (Y): (2,0) (3,0) (3,1) 
Tile 7 (B): (2,2) (2,3) (3,2) 
Tile 8 (G): (1,5) (1,6) (2,6) 
Tile 9 (B): (0,4) (0,5) (1,4) 
Tile 10 (Y): (0,6) (0,7) (1,7) 
Tile 11 (Y): (2,4) (2,5) (3,5) 
Tile 12 (B): (2,7) (3,6) (3,7) 
Tile 13 (G): (5,1) (6,1) (6,2) 
Tile 14 (B): (4,0) (4,1) (5,0) 
Tile 15 (Y): (4,2) (5,2) (5,3) 
Tile 16 (Y): (6,0) (7,0) (7,1) 
Tile 17 (B): (6,3) (7,2) (7,3) 
Tile 18 (G): (5,5) (5,6) (6,5) 
Tile 19 (B): (4,4) (4,5) (5,4) 
Tile 20 (Y): (4,6) (4,7) (5,7) 
Tile 21 (Y): (6,4) (7,4) (7,5) 
Tile 22 (B): (6,6) (6,7) (7,6) 
Tile 23 (G): (3,11) (3,12) (4,12) 
Tile 24 (G): (1,9) (1,10) (2,9) 
Tile 25 (B): (0,8) (0,9) (1,8) 
Tile 26 (Y): (0,10) (0,11) (1,11) 
Tile 27 (Y): (2,8) (3,8) (3,9) 
Tile 28 (B): (2,10) (2,11) (3,10) 
Tile 29 (G): (1,13) (1,14) (2,14) 
Tile 30 (B): (0,12) (0,13) (1,12) 
Tile 31 (Y): (0,14) (0,15) (1,15) 
Tile 32 (Y): (2,12) (2,13) (3,13) 
Tile 33 (B): (2,15) (3,14) (3,15) 
Tile 34 (G): (5,9) (5,10) (6,10) 
Tile 35 (B): (4,8) (4,9) (5,8) 
Tile 36 (Y): (4,10) (4,11) (5,11) 
Tile 37 (Y): (6,8) (6,9) (7,9) 
Tile 38 (B): (6,11) (7,10) (7,11) 
Tile 39 (G): (5,14) (6,13) (6,14) 
Tile 40 (B): (4,13) (5,12) (5,13) 
Tile 41 (Y): (4,14) (4,15) (5,15) 
Tile 42 (Y): (6,12) (7,12) (7,13) 
Tile 43 (B): (6,15) (7,14) (7,15) 
Tile 44 (G): (11,3) (11,4) (12,3) 
Tile 45 (G): (9,1) (9,2) (10,1) 
Tile 46 (B): (8,0) (8,1) (9,0) 
Tile 47 (Y): (8,2) (8,3) (9,3) 
Tile 48 (Y): (10,0) (11,0) (11,1) 
Tile 49 (B): (10,2) (10,3) (11,2) 
Tile 50 (G): (9,5) (9,6) (10,6) 
Tile 51 (B): (8,4) (8,5) (9,4) 
Tile 52 (Y): (8,6) (8,7) (9,7) 
Tile 53 (Y): (10,4) (10,5) (11,5) 
Tile 54 (B): (10,7) (11,6) (11,7) 
Tile 55 (G): (13,1) (14,1) (14,2) 
Tile 56 (B): (12,0) (12,1) (13,0) 
Tile 57 (Y): (12,2) (13,2) (13,3) 
Tile 58 (Y): (14,0) (15,0) (15,1) 
Tile 59 (B): (14,3) (15,2) (15,3) 
Tile 60 (G): (13,5) (13,6) (14,5) 
Tile 61 (B): (12,4) (12,5) (13,4) 
Tile 62 (Y): (12,6) (12,7) (13,7) 
Tile 63 (Y): (14,4) (15,4) (15,5) 
Tile 64 (B): (14,6) (14,7) (15,6) 
Tile 65 (G): (11,12) (12,11) (12,12) 
Tile 66 (G): (9,10) (10,9) (10,10) 
Tile 67 (B): (8,9) (9,8) (9,9) 
Tile 68 (Y): (8,10) (8,11) (9,11) 
Tile 69 (Y): (10,8) (11,8) (11,9) 
Tile 70 (B): (10,11) (11,10) (11,11) 
Tile 71 (G): (9,13) (9,14) (10,14) 
Tile 72 (B): (8,12) (8,13) (9,12) 
Tile 73 (Y): (8,14) (8,15) (9,15) 
Tile 74 (Y): (10,12) (10,13) (11,13) 
Tile 75 (B): (10,15) (11,14) (11,15) 
Tile 76 (G): (13,9) (14,9) (14,10) 
Tile 77 (B): (12,8) (12,9) (13,8) 
Tile 78 (Y): (12,10) (13,10) (13,11) 
Tile 79 (Y): (14,8) (15,8) (15,9) 
Tile 80 (B): (14,11) (15,10) (15,11) 
Tile 81 (G): (13,14) (14,13) (14,14) 
Tile 82 (B): (12,13) (13,12) (13,13) 
Tile 83 (Y): (12,14) (12,15) (13,15) 
Tile 84 (Y): (14,12) (15,12) (15,13) 
Tile 85 (B): (14,15) (15,14) (15,15) 

B B Y Y B B Y Y B B Y Y B B Y Y 
B G G Y B G G Y B G G Y B G G Y 
Y G B B Y Y G B Y G B B Y Y G B 
Y Y B G G Y B B Y Y B G G Y B B 
B B Y G B B Y Y B B Y Y G B Y Y 
B G Y Y B G G Y B G G Y B B G Y 
Y G G B Y G B B Y Y G B Y G G B 
Y Y B B Y Y B G G Y B B Y Y B B 
B B Y Y B B Y Y G B Y Y B B Y Y 
B G G Y B G G Y B B G Y B G G Y 
Y G B B Y Y G B Y G G B Y Y G B 
Y Y B G G Y B B Y Y B B G Y B B 
B B Y G B B Y Y B B Y G G B Y Y 
B G Y Y B G G Y B G Y Y B B G Y 
Y G G B Y G B B Y G G B Y G G B 
Y Y B B Y Y B X Y Y B B Y Y B B 
```

## Tests 4 to 6 (board only)

### Test 4: input `2 1 2` (5 tiles)

```
B B Y Y 
B G X Y 
Y G G B 
Y Y B B 
```

### Test 5: input `5 31 31` (341 tiles)

```
B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y 
B G G Y B G G Y B G G Y B G G Y B G G Y B G G Y B G G Y B G G Y 
Y G B B Y Y G B Y G B B Y Y G B Y G B B Y Y G B Y G B B Y Y G B 
Y Y B G G Y B B Y Y B G G Y B B Y Y B G G Y B B Y Y B G G Y B B 
B B Y G B B Y Y B B Y Y G B Y Y B B Y G B B Y Y B B Y Y G B Y Y 
B G Y Y B G G Y B G G Y B B G Y B G Y Y B G G Y B G G Y B B G Y 
Y G G B Y G B B Y Y G B Y G G B Y G G B Y G B B Y Y G B Y G G B 
Y Y B B Y Y B G G Y B B Y Y B B Y Y B B Y Y B G G Y B B Y Y B B 
B B Y Y B B Y G B B Y Y B B Y Y B B Y Y B B Y Y G B Y Y B B Y Y 
B G G Y B G Y Y B G G Y B G G Y B G G Y B G G Y B B G Y B G G Y 
Y G B B Y G G B Y G B B Y Y G B Y G B B Y Y G B Y G G B Y Y G B 
Y Y B G Y Y B B Y Y B G G Y B B Y Y B G G Y B B Y Y B B G Y B B 
B B Y G G B Y Y B B Y G B B Y Y B B Y Y G B Y Y B B Y G G B Y Y 
B G Y Y B B G Y B G Y Y B G G Y B G G Y B B G Y B G Y Y B B G Y 
Y G G B Y G G B Y G G B Y G B B Y Y G B Y G G B Y G G B Y G G B 
Y Y B B Y Y B B Y Y B B Y Y B G G Y B B Y Y B B Y Y B B Y Y B B 
B B Y Y B B Y Y B B Y Y B B Y G B B Y Y B B Y Y B B Y Y B B Y Y 
B G G Y B G G Y B G G Y B G Y Y B G G Y B G G Y B G G Y B G G Y 
Y G B B Y Y G B Y G B B Y G G B Y G B B Y Y G B Y G B B Y Y G B 
Y Y B G G Y B B Y Y B G Y Y B B Y Y B G G Y B B Y Y B G G Y B B 
B B Y G B B Y Y B B Y G G B Y Y B B Y G B B Y Y B B Y Y G B Y Y 
B G Y Y B G G Y B G Y Y B B G Y B G Y Y B G G Y B G G Y B B G Y 
Y G G B Y G B B Y G G B Y G G B Y G G B Y G B B Y Y G B Y G G B 
Y Y B B Y Y B G Y Y B B Y Y B B Y Y B B Y Y B G G Y B B Y Y B B 
B B Y Y B B Y G G B Y Y B B Y Y B B Y Y B B Y G B B Y Y B B Y Y 
B G G Y B G Y Y B B G Y B G G Y B G G Y B G Y Y B G G Y B G G Y 
Y G B B Y G G B Y G G B Y Y G B Y G B B Y G G B Y G B B Y Y G B 
Y Y B G Y Y B B Y Y B B G Y B B Y Y B G Y Y B B Y Y B G G Y B B 
B B Y G G B Y Y B B Y G G B Y Y B B Y G G B Y Y B B Y G B B Y Y 
B G Y Y B B G Y B G Y Y B B G Y B G Y Y B B G Y B G Y Y B G G Y 
Y G G B Y G G B Y G G B Y G G B Y G G B Y G G B Y G G B Y G B B 
Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B X 
```

### Test 6: input `6 17 40` (1365 tiles)

```
B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y 
B G G Y B G G Y B G G Y B G G Y B G G Y B G G Y B G G Y B G G Y B G G Y B G G Y B G G Y B G G Y B G G Y B G G Y B G G Y B G G Y 
Y G B B Y Y G B Y G B B Y Y G B Y G B B Y Y G B Y G B B Y Y G B Y G B B Y Y G B Y G B B Y Y G B Y G B B Y Y G B Y G B B Y Y G B 
Y Y B G G Y B B Y Y B G G Y B B Y Y B G G Y B B Y Y B G G Y B B Y Y B G G Y B B Y Y B G G Y B B Y Y B G G Y B B Y Y B G G Y B B 
B B Y G B B Y Y B B Y Y G B Y Y B B Y G B B Y Y B B Y Y G B Y Y B B Y G B B Y Y B B Y Y G B Y Y B B Y G B B Y Y B B Y Y G B Y Y 
B G Y Y B G G Y B G G Y B B G Y B G Y Y B G G Y B G G Y B B G Y B G Y Y B G G Y B G G Y B B G Y B G Y Y B G G Y B G G Y B B G Y 
Y G G B Y G B B Y Y G B Y G G B Y G G B Y G B B Y Y G B Y G G B Y G G B Y G B B Y Y G B Y G G B Y G G B Y G B B Y Y G B Y G G B 
Y Y B B Y Y B G G Y B B Y Y B B Y Y B B Y Y B G G Y B B Y Y B B Y Y B B Y Y B G G Y B B Y Y B B Y Y B B Y Y B G G Y B B Y Y B B 
B B Y Y B B Y G B B Y Y B B Y Y B B Y Y B B Y Y G B Y Y B B Y Y B B Y Y B B Y G B B Y Y B B Y Y B B Y Y B B Y Y G B Y Y B B Y Y 
B G G Y B G Y Y B G G Y B G G Y B G G Y B G G Y B B G Y B G G Y B G G Y B G Y Y B G G Y B G G Y B G G Y B G G Y B B G Y B G G Y 
Y G B B Y G G B Y G B B Y Y G B Y G B B Y Y G B Y G G B Y Y G B Y G B B Y G G B Y G B B Y Y G B Y G B B Y Y G B Y G G B Y Y G B 
Y Y B G Y Y B B Y Y B G G Y B B Y Y B G G Y B B Y Y B B G Y B B Y Y B G Y Y B B Y Y B G G Y B B Y Y B G G Y B B Y Y B B G Y B B 
B B Y G G B Y Y B B Y G B B Y Y B B Y Y G B Y Y B B Y G G B Y Y B B Y G G B Y Y B B Y G B B Y Y B B Y Y G B Y Y B B Y G G B Y Y 
B G Y Y B B G Y B G Y Y B G G Y B G G Y B B G Y B G Y Y B B G Y B G Y Y B B G Y B G Y Y B G G Y B G G Y B B G Y B G Y Y B B G Y 
Y G G B Y G G B Y G G B Y G B B Y Y G B Y G G B Y G G B Y G G B Y G G B Y G G B Y G G B Y G B B Y Y G B Y G G B Y G G B Y G G B 
Y Y B B Y Y B B Y Y B B Y Y B G G Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B G G Y B B Y Y B B Y Y B B Y Y B B 
B B Y Y B B Y Y B B Y Y B B Y G B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y G B Y Y B B Y Y B B Y Y B B Y Y 
B G G Y B G G Y B G G Y B G Y Y B G G Y B G G Y B G G Y B G G Y B G G Y B G G Y X B G Y B G G Y B B G Y B G G Y B G G Y B G G Y 
Y G B B Y Y G B Y G B B Y G G B Y G B B Y Y G B Y G B B Y Y G B Y G B B Y Y G B Y G G B Y Y G B Y G G B Y Y G B Y G B B Y Y G B 
Y Y B G G Y B B Y Y B G Y Y B B Y Y B G G Y B B Y Y B G G Y B B Y Y B G G Y B B Y Y B B G Y B B Y Y B B G Y B B Y Y B G G Y B B 
B B Y G B B Y Y B B Y G G B Y Y B B Y G B B Y Y B B Y Y G B Y Y B B Y G B B Y Y B B Y G G B Y Y B B Y G G B Y Y B B Y Y G B Y Y 
B G Y Y B G G Y B G Y Y B B G Y B G Y Y B G G Y B G G Y B B G Y B G Y Y B G G Y B G Y Y B B G Y B G Y Y B B G Y B G G Y B B G Y 
Y G G B Y G B B Y G G B Y G G B Y G G B Y G B B Y Y G B Y G G B Y G G B Y G B B Y G G B Y G G B Y G G B Y G G B Y Y G B Y G G B 
Y Y B B Y Y B G Y Y B B Y Y B B Y Y B B Y Y B G G Y B B Y Y B B Y Y B B Y Y B G Y Y B B Y Y B B Y Y B B Y Y B B G Y B B Y Y B B 
B B Y Y B B Y G G B Y Y B B Y Y B B Y Y B B Y G B B Y Y B B Y Y B B Y Y B B Y G G B Y Y B B Y Y B B Y Y B B Y G G B Y Y B B Y Y 
B G G Y B G Y Y B B G Y B G G Y B G G Y B G Y Y B G G Y B G G Y B G G Y B G Y Y B B G Y B G G Y B G G Y B G Y Y B B G Y B G G Y 
Y G B B Y G G B Y G G B Y Y G B Y G B B Y G G B Y G B B Y Y G B Y G B B Y G G B Y G G B Y Y G B Y G B B Y G G B Y G G B Y Y G B 
Y Y B G Y Y B B Y Y B B G Y B B Y Y B G Y Y B B Y Y B G G Y B B Y Y B G Y Y B B Y Y B B G Y B B Y Y B G Y Y B B Y Y B B G Y B B 
B B Y G G B Y Y B B Y G G B Y Y B B Y G G B Y Y B B Y G B B Y Y B B Y G G B Y Y B B Y G G B Y Y B B Y G G B Y Y B B Y G G B Y Y 
B G Y Y B B G Y B G Y Y B B G Y B G Y Y B B G Y B G Y Y B G G Y B G Y Y B B G Y B G Y Y B B G Y B G Y Y B B G Y B G Y Y B B G Y 
Y G G B Y G G B Y G G B Y G G B Y G G B Y G G B Y G G B Y G B B Y G G B Y G G B Y G G B Y G G B Y G G B Y G G B Y G G B Y G G B 
Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B G Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B 
B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y G G B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y 
B G G Y B G G Y B G G Y B G G Y B G G Y B G G Y B G G Y B G Y Y B B G Y B G G Y B G G Y B G G Y B G G Y B G G Y B G G Y B G G Y 
Y G B B Y Y G B Y G B B Y Y G B Y G B B Y Y G B Y G B B Y G G B Y G G B Y Y G B Y G B B Y Y G B Y G B B Y Y G B Y G B B Y Y G B 
Y Y B G G Y B B Y Y B G G Y B B Y Y B G G Y B B Y Y B G Y Y B B Y Y B B G Y B B Y Y B G G Y B B Y Y B G G Y B B Y Y B G G Y B B 
B B Y G B B Y Y B B Y Y G B Y Y B B Y G B B Y Y B B Y G G B Y Y B B Y G G B Y Y B B Y Y G B Y Y B B Y G B B Y Y B B Y Y G B Y Y 
B G Y Y B G G Y B G G Y B B G Y B G Y Y B G G Y B G Y Y B B G Y B G Y Y B B G Y B G G Y B B G Y B G Y Y B G G Y B G G Y B B G Y 
Y G G B Y G B B Y Y G B Y G G B Y G G B Y G B B Y G G B Y G G B Y G G B Y G G B Y Y G B Y G G B Y G G B Y G B B Y Y G B Y G G B 
Y Y B B Y Y B G G Y B B Y Y B B Y Y B B Y Y B G Y Y B B Y Y B B Y Y B B Y Y B B G Y B B Y Y B B Y Y B B Y Y B G G Y B B Y Y B B 
B B Y Y B B Y G B B Y Y B B Y Y B B Y Y B B Y G G B Y Y B B Y Y B B Y Y B B Y G G B Y Y B B Y Y B B Y Y B B Y Y G B Y Y B B Y Y 
B G G Y B G Y Y B G G Y B G G Y B G G Y B G Y Y B B G Y B G G Y B G G Y B G Y Y B B G Y B G G Y B G G Y B G G Y B B G Y B G G Y 
Y G B B Y G G B Y G B B Y Y G B Y G B B Y G G B Y G G B Y Y G B Y G B B Y G G B Y G G B Y Y G B Y G B B Y Y G B Y G G B Y Y G B 
Y Y B G Y Y B B Y Y B G G Y B B Y Y B G Y Y B B Y Y B B G Y B B Y Y B G Y Y B B Y Y B B G Y B B Y Y B G G Y B B Y Y B B G Y B B 
B B Y G G B Y Y B B Y G B B Y Y B B Y G G B Y Y B B Y G G B Y Y B B Y G G B Y Y B B Y G G B Y Y B B Y Y G B Y Y B B Y G G B Y Y 
B G Y Y B B G Y B G Y Y B G G Y B G Y Y B B G Y B G Y Y B B G Y B G Y Y B B G Y B G Y Y B B G Y B G G Y B B G Y B G Y Y B B G Y 
Y G G B Y G G B Y G G B Y G B B Y G G B Y G G B Y G G B Y G G B Y G G B Y G G B Y G G B Y G G B Y Y G B Y G G B Y G G B Y G G B 
Y Y B B Y Y B B Y Y B B Y Y B G Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B G Y B B Y Y B B Y Y B B Y Y B B 
B B Y Y B B Y Y B B Y Y B B Y G G B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y G G B Y Y B B Y Y B B Y Y B B Y Y 
B G G Y B G G Y B G G Y B G Y Y B B G Y B G G Y B G G Y B G G Y B G G Y B G G Y B G G Y B G Y Y B B G Y B G G Y B G G Y B G G Y 
Y G B B Y Y G B Y G B B Y G G B Y G G B Y Y G B Y G B B Y Y G B Y G B B Y Y G B Y G B B Y G G B Y G G B Y Y G B Y G B B Y Y G B 
Y Y B G G Y B B Y Y B G Y Y B B Y Y B B G Y B B Y Y B G G Y B B Y Y B G G Y B B Y Y B G Y Y B B Y Y B B G Y B B Y Y B G G Y B B 
B B Y G B B Y Y B B Y G G B Y Y B B Y G G B Y Y B B Y Y G B Y Y B B Y G B B Y Y B B Y G G B Y Y B B Y G G B Y Y B B Y Y G B Y Y 
B G Y Y B G G Y B G Y Y B B G Y B G Y Y B B G Y B G G Y B B G Y B G Y Y B G G Y B G Y Y B B G Y B G Y Y B B G Y B G G Y B B G Y 
Y G G B Y G B B Y G G B Y G G B Y G G B Y G G B Y Y G B Y G G B Y G G B Y G B B Y G G B Y G G B Y G G B Y G G B Y Y G B Y G G B 
Y Y B B Y Y B G Y Y B B Y Y B B Y Y B B Y Y B B G Y B B Y Y B B Y Y B B Y Y B G Y Y B B Y Y B B Y Y B B Y Y B B G Y B B Y Y B B 
B B Y Y B B Y G G B Y Y B B Y Y B B Y Y B B Y G G B Y Y B B Y Y B B Y Y B B Y G G B Y Y B B Y Y B B Y Y B B Y G G B Y Y B B Y Y 
B G G Y B G Y Y B B G Y B G G Y B G G Y B G Y Y B B G Y B G G Y B G G Y B G Y Y B B G Y B G G Y B G G Y B G Y Y B B G Y B G G Y 
Y G B B Y G G B Y G G B Y Y G B Y G B B Y G G B Y G G B Y Y G B Y G B B Y G G B Y G G B Y Y G B Y G B B Y G G B Y G G B Y Y G B 
Y Y B G Y Y B B Y Y B B G Y B B Y Y B G Y Y B B Y Y B B G Y B B Y Y B G Y Y B B Y Y B B G Y B B Y Y B G Y Y B B Y Y B B G Y B B 
B B Y G G B Y Y B B Y G G B Y Y B B Y G G B Y Y B B Y G G B Y Y B B Y G G B Y Y B B Y G G B Y Y B B Y G G B Y Y B B Y G G B Y Y 
B G Y Y B B G Y B G Y Y B B G Y B G Y Y B B G Y B G Y Y B B G Y B G Y Y B B G Y B G Y Y B B G Y B G Y Y B B G Y B G Y Y B B G Y 
Y G G B Y G G B Y G G B Y G G B Y G G B Y G G B Y G G B Y G G B Y G G B Y G G B Y G G B Y G G B Y G G B Y G G B Y G G B Y G G B 
Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B Y Y B B 
```

## Test 7: invalid input

```
input: 7 0 0   ->   Invalid input
input: 3 8 0   ->   Invalid input
input: 3 0 -1   ->   Invalid input
```

## Checks done on every result

- Every square except the missing one is covered exactly once.
- No two tiles overlap.
- Two tiles that share a side never have the same colour.
- Number of tiles = (N x N - 1) / 3.

These checks passed for every missing-square position on boards from 4 x 4 up to 32 x 32, and for several 64 x 64 cases.
