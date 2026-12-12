# Task 3 – Security Switches

**Technique:** Decrease and Conquer  **Language:** C++  **Author:** Somaia Ahmed Mohamed Hussien (2300283)

A row of `n` security switches starts with every switch ON. The program finds the **minimum number of moves** needed to turn all of them OFF, and prints the order in which the switches are toggled.

---

## Problem

Switches are numbered `1` to `n` from left to right. One switch is toggled per move, and a move is allowed only if:

1. the switch is the **rightmost** one (switch `n`), which can be toggled at any time, **or**
2. its **immediate right neighbor is ON** and **every switch farther to the right is OFF**.

In other words, to toggle switch `i`, the switches to its right must read `1 0 0 … 0`. The state of switch `i` itself and of the switches to its left does not matter.

| | Name | Type | Meaning |
|---|---|---|---|
| Input | `n` | `int` | number of switches (`n ≥ 1`) |
| Output | `minMoves` | `int` | minimum number of moves |
| Output | `toggles` | `vector<int>` | switch toggled at each move, in order |

```cpp
pair<int, vector<int>> turnOffSwitches(int n);
```

---

## Files

| File | Description |
|---|---|
| `switches.cpp` | Source code (algorithm + `main`) |
| `test_cases.txt` | Test inputs with their expected outputs |
| `README.md` | This file |

---

## Build and run

Requires a C++ compiler such as `g++` (C++11 or newer).

```bash
g++ switches.cpp -o switches
./switches            # Linux / macOS
.\switches.exe        # Windows
```

The program asks for `n`:

```
Enter number of switches: 3
Minimum moves: 5
Toggles: [ 3 1 3 2 3 ]
```

---

## Algorithm

The hardest switch is switch `1`: it can only be toggled when the row is `1 1 0 0 … 0`. Because a switch only depends on the switches to its right, the right part of the row behaves like a **smaller row of its own**, which lets us use smaller copies of the same problem.

To turn **OFF** switches `i … n` (all ON):

| Step | Action | Sub-problem |
|---|---|---|
| 1. Clear | Turn OFF switches `i+2 … n` | size `n − 2` |
| 2. Flip | Toggle switch `i` | 1 move |
| 3. Refill | Turn switches `i+2 … n` back ON (step 1 in reverse order) | size `n − 2` |
| 4. Repeat | Turn OFF switches `i+1 … n` | size `n − 1` |

**Base cases**

- `i > n`: no switches in the range → 0 moves
- `i == n`: only the last switch → toggle it, 1 move

This is implemented with two mutually recursive functions:

```cpp
void turnOff(int i) {                 // switches i..n are ON → make them OFF
    if (i > n) return;
    if (i == n) { toggles.push_back(n); return; }
    turnOff(i + 2);                   // 1. clear
    toggles.push_back(i);             // 2. flip switch i
    turnOn(i + 2);                    // 3. refill
    turnOff(i + 1);                   // 4. smaller problem
}

void turnOn(int i) {                  // switches i..n are OFF → make them ON
    if (i > n) return;
    if (i == n) { toggles.push_back(n); return; }
    turnOn(i + 1);
    turnOff(i + 2);
    toggles.push_back(i);
    turnOn(i + 2);
}
```

**Why it is minimal:** switch `1` must be turned off at some point, and the only row that allows it is `1 1 0 … 0`, so steps 1 and 2 are forced. The same argument then applies to the smaller row `2 … n`. No move can be skipped.

### Example: `n = 4`

| Move | Toggle | Row after | Step |
|---|---|---|---|
| start | – | `1 1 1 1` | |
| 1 | 3 | `1 1 0 1` | Clear |
| 2 | 4 | `1 1 0 0` | Clear |
| 3 | 1 | `0 1 0 0` | Flip |
| 4 | 4 | `0 1 0 1` | Refill |
| 5 | 3 | `0 1 1 1` | Refill |
| 6 | 4 | `0 1 1 0` | Repeat |
| 7 | 2 | `0 0 1 0` | Repeat |
| 8 | 4 | `0 0 1 1` | Repeat |
| 9 | 3 | `0 0 0 1` | Repeat |
| 10 | 4 | `0 0 0 0` | Repeat |

Total: 2 + 1 + 2 + 5 = **10 moves**.

---

## Test cases

See [`test_cases.txt`](test_cases.txt).

| n | Minimum moves | Toggles |
|---|---|---|
| 1 | 1 | `[ 1 ]` |
| 2 | 2 | `[ 1 2 ]` |
| 3 | 5 | `[ 3 1 3 2 3 ]` |
| 4 | 10 | `[ 3 4 1 4 3 4 2 4 3 4 ]` |
| 5 | 21 | `[ 5 3 5 4 5 1 5 4 5 3 5 4 5 2 5 4 5 3 5 4 5 ]` |

---

## Complexity

**Number of moves**

```
M(n) = M(n−2) + 1 + M(n−2) + M(n−1)
     = M(n−1) + 2·M(n−2) + 1,        M(0) = 0,  M(1) = 1
```

| n | 1 | 2 | 3 | 4 | 5 | 6 | 10 |
|---|---|---|---|---|---|---|---|
| M(n) | 1 | 2 | 5 | 10 | 21 | 42 | 682 |

Closed form: `(2ⁿ⁺¹ − 1) / 3` for odd `n`, `(2ⁿ⁺¹ − 2) / 3` for even `n` (about `(2/3)·2ⁿ`).

**Time: Θ(2ⁿ).** Each move is one constant-time `push_back`. Since `M(n) + M(n−1) = 2ⁿ − 1`, we get `(2ⁿ − 1)/2 ≤ M(n) ≤ 2ⁿ − 1`, so `M(n) = Θ(2ⁿ)`. This is optimal, because the output itself contains Θ(2ⁿ) moves.

**Space: O(n) auxiliary.** Each call recurses on `i + 1` or `i + 2`, so the call stack is at most about `n` deep, and each call stores only `i`. The output list `toggles` takes Θ(2ⁿ) space.
