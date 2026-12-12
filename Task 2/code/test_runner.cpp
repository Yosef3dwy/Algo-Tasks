// reads one test file and runs it
// file format is n on the first line then row col of each missing square
// build  g++ -std=c++17 -O2 test_runner.cpp -o test_runner
// run    test_runner tests/test1.txt
#define main demo_main
#include "domino_tiling.cpp"
#undef main

#include <fstream>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "usage: test_runner tests/test1.txt\n";
        return 1;
    }
    ifstream in(argv[1]);
    int n, r1, c1, r2, c2;
    if (!(in >> n >> r1 >> c1 >> r2 >> c2)) {
        cout << "could not read " << argv[1] << "\n";
        return 1;
    }
    run_test(n, {r1, c1}, {r2, c2});
    return 0;
}
