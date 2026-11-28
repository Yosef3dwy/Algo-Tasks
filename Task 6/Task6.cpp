#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

class KillingSquare
{
public:

    int size;
    vector<vector<bool>> grid;

    KillingSquare(int n): size(n), grid(vector(2*n + 1, vector(2*n + 1, false)))
    {
        bool c = false;
        for (int i = 0; i < (2*size + 1); i++)
        {
            for (int j = 0; j < (2*size + 1); j++)
            {
                grid[i][j] = c;
                c = !c;
            }
        }

    }
};

int main()
{
    int n = 3;
    KillingSquare KS(n);
    for (int i = 0; i < (2*n + 1); i++)
    {
        for (int j = 0; j < (2*n + 1); j++)
        {
            cout << KS.grid[i][j] << " ";
        }
        cout << endl;
    }
    return 0;
}