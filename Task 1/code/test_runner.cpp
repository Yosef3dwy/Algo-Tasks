// Reads a row of H/T from a file, runs removeCoins from coin_removal.cpp, prints the result.
#define main demo_main
#include "coin_removal.cpp"
#undef main
#include <fstream>
int main(int argc, char** argv){
    if (argc < 2){ cerr << "usage: ./test_runner tests/test1.txt\n"; return 1; }
    ifstream in(argv[1]);
    string row; in >> row;
    runTest(row);
    return 0;
}
