#include <iostream>
using namespace std;

struct Tromino {
    int row[3];      // rows of its 3 squares
    int col[3];      // columns of its 3 squares
    char color;      
};

Tromino tiles[1365];   // all placed tiles ((64*64) - 1)/3
int tileCount = 0;     
// save one tromino in the tiles array
void placeTile(int r1, int c1, int r2, int c2, int r3, int c3, char color) {
    tiles[tileCount].row[0] = r1;  tiles[tileCount].col[0] = c1;
    tiles[tileCount].row[1] = r2;  tiles[tileCount].col[1] = c2;
    tiles[tileCount].row[2] = r3;  tiles[tileCount].col[2] = c3;
    tiles[tileCount].color = color;
    tileCount++;
}

// top, left = where the block starts, size = side of the block, holeR and holeC = the square of this block that is already taken
void solve(int top, int left, int size, int holeR, int holeC) {
    int half = size / 2;
    int midR = top + half - 1;    // last row of the upper half
    int midC = left + half - 1;   // last column of the left half

    // the taken square of each quarter
    int tlR = midR,     tlC = midC;        // top-left quarter
    int trR = midR,     trC = midC + 1;    // top-right quarter
    int blR = midR + 1, blC = midC;        // bottom-left quarter
    int brR = midR + 1, brC = midC + 1;    // bottom-right quarter

    char color;
    if (size > 2)
        color = 'G'; // Green for the centers of quarters
    else if ((top / 2 + left / 2) % 2 == 0) // Blue when even sum of top/2 and left/2
        color = 'B';
    else
        color = 'Y'; // Yellow when odd 

    // find the quarter that has the hole, then put the center tile on the center squares of the other three quarters
    if (holeR <= midR && holeC <= midC) {          // hole in top-left
        tlR = holeR; tlC = holeC;
        placeTile(trR, trC, blR, blC, brR, brC, color);
    }
    else if (holeR <= midR && holeC > midC) {      // hole in top-right
        trR = holeR; trC = holeC;
        placeTile(tlR, tlC, blR, blC, brR, brC, color);
    }
    else if (holeR > midR && holeC <= midC) {      // hole in bottom-left
        blR = holeR; blC = holeC;
        placeTile(tlR, tlC, trR, trC, brR, brC, color);
    }
    else {                                         // hole in bottom-right
        brR = holeR; brC = holeC;
        placeTile(tlR, tlC, trR, trC, blR, blC, color);
    }
    if (size > 2) {
        solve(top,        left,        half, tlR, tlC);
        solve(top,        left + half, half, trR, trC);
        solve(top + half, left,        half, blR, blC);
        solve(top + half, left + half, half, brR, brC);
    }
}

// returns the number of tiles 
int tileTromino(int n, int missingRow, int missingCol) {
    int size = 1 << n;             

    tileCount = 0;
    solve(0, 0, size, missingRow, missingCol);
    return tileCount;
}

int main() {
    int n = 0, row = 0, col = 0;
    cout << "Enter n (2 to 6), missing row, missing column: ";
    cin >> n >> row >> col;

    if (n < 2 || n > 6) {         
        cout << "Invalid input" << endl;
        return 0;
    }

    int size = 1 << n;
    if (row < 0 || row >= size || col < 0 || col >= size) {
        cout << "Invalid input" << endl;
        return 0;
    }

    int count = tileTromino(n, row, col);

    // print the positions and colors of the tiles
    cout << endl;
    for (int i = 0; i < count; i++) {
        cout << "Tile " << i + 1 << " (" << tiles[i].color << "): ";
        for (int j = 0; j < 3; j++)
            cout << "(" << tiles[i].row[j] << "," << tiles[i].col[j] << ") ";
        cout << endl;
    }

    // draw the board
    char board[64][64];
    for (int r = 0; r < size; r++)
        for (int c = 0; c < size; c++)
            board[r][c] = 'X';
    for (int i = 0; i < count; i++)
        for (int j = 0; j < 3; j++)
            board[tiles[i].row[j]][tiles[i].col[j]] = tiles[i].color;

    cout << endl;
    for (int r = 0; r < size; r++) {
        for (int c = 0; c < size; c++)
            cout << board[r][c] << " ";
        cout << endl;
    }
    return 0;
}