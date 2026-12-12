#include <iostream>
#include <string>
#include <utility>
#include <vector>
using namespace std;

using Cell = pair<int, int>;        // row then col and both start from 0
using Domino = pair<Cell, Cell>;    // the two squares one domino covers

class Solution {
    // board values 0 empty 1 covered -1 missing
    int n;
    vector<vector<int>> board;   // one board shared by every recursive call
    vector<Domino> placed;       // dominoes placed so far

    // first empty square going row by row or -1 -1 if the board is full
    Cell next_empty() {
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                if(board[i][j] == 0){
                    return {i,j};
                }
            }

        }

        return {-1, -1};
    }

    // true if the rest of the board can be covered
    bool solve() {
        Cell empty = next_empty();
        int r = empty.first, c = empty.second;
        if(r == -1 && c == -1){ // nothing empty so we are done
            return true;
        }
        if( (c + 1 < n) && (board[r][c+1] == 0)){ // try it lying flat
            board[r][c] = 1;
            board[r][c+1] = 1;
            placed.push_back({{r,c},{r,c+1}});
            if(solve() == true){
                return true;
            }
            board[r][c] = 0;  // dead end so take it back
            board[r][c+1] = 0;
            placed.pop_back();
        }
        if( (r + 1 < n) && (board[r+1][c] == 0)){ // try it standing up
            board[r][c] = 1;
            board[r+1][c] = 1;
            placed.push_back({{r,c},{r+1,c}});
            if(solve() == true){
                return true;
            }
            board[r][c] = 0;
            board[r+1][c] = 0;
            placed.pop_back();
        }

        return false; // this square cant be covered either way
    }

public:
    // returns possible and the dominoes
    // the list is empty when its not possible
    pair<bool, vector<Domino>> tileDominoes(int n, Cell missing1, Cell missing2) {
        this->n = n;
        board.assign(n, vector<int>(n, 0));
        placed.clear();
        board[missing1.first][missing1.second] = -1;
        board[missing2.first][missing2.second] = -1;

        bool possible = solve();
        return {possible, placed};
    }
};

// prints the board with the same letter on both halves of each domino
// x means missing and . means not covered
void print_board(int n, Cell m1, Cell m2, vector<Domino> dominoes) {
    string letters = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    vector<string> grid(n, string(n, '.'));
    grid[m1.first][m1.second] = 'X';
    grid[m2.first][m2.second] = 'X';
    for (int k = 0; k < (int)dominoes.size(); k++)
    {
        grid[dominoes[k].first.first][dominoes[k].first.second] = letters[k];
        grid[dominoes[k].second.first][dominoes[k].second.second] = letters[k];
    }
    for (int i = 0; i < n; i++)
    {
        cout << "    ";
        for (int j = 0; j < n; j++)
        {
            cout << grid[i][j] << ' ';
        }
        cout << '\n';
    }
}

void run_test(int n, Cell m1, Cell m2) {
    Solution s;
    pair<bool, vector<Domino>> result = s.tileDominoes(n, m1, m2);

    cout << "n = " << n
         << ", missing (" << m1.first << "," << m1.second << ") and ("
         << m2.first << "," << m2.second << ")\n";
    if (result.first) {
        cout << "  possible: yes, dominoes used: " << result.second.size() << "\n";
        print_board(n, m1, m2, result.second);
        cout << "  dominoes:";
        for (int k = 0; k < (int)result.second.size(); k++)
        {
            Domino d = result.second[k];
            if (k % 4 == 0) cout << "\n    ";
            cout << "(" << d.first.first << "," << d.first.second << ")-("
                 << d.second.first << "," << d.second.second << ")  ";
        }
        cout << "\n";
    } else {
        cout << "  possible: no, no tiling exists\n";
        print_board(n, m1, m2, {});
    }
    cout << "\n";
}

int main() {
    cout << "test 1  ";
    run_test(2, {0, 0}, {0, 1});
    cout << "test 2  ";
    run_test(2, {0, 0}, {1, 1});
    cout << "test 3  ";
    run_test(3, {0, 0}, {0, 1});
    cout << "test 4  ";
    run_test(4, {0, 0}, {3, 2});
    cout << "test 5  ";
    run_test(4, {1, 1}, {2, 1});
    cout << "test 6  ";
    run_test(5, {2, 2}, {2, 3});
    cout << "test 7  ";
    run_test(6, {0, 0}, {5, 4});
    cout << "test 8  ";
    run_test(6, {2, 2}, {2, 3});
    cout << "test 9  ";
    run_test(7, {0, 0}, {6, 5});
    cout << "test 10  ";
    run_test(8, {0, 0}, {7, 6});
    cout << "test 11  ";
    run_test(8, {3, 3}, {4, 3});
    cout << "test 12  ";
    run_test(8, {0, 7}, {6, 0});
    return 0;
}
