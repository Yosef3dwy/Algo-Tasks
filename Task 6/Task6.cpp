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
    
    bool isSqBroken(int k, int center_r, int center_c)
    {
        bool res = true;

        for(int offset = -(k - 1); offset <= +(k - 1); offset+=2)
        {
            if(!(grid[center_r + k][center_c + offset]
            &grid[center_r - k][center_c + offset]
            &grid[center_r + offset][center_c + k]
            &grid[center_r + offset][center_c - k]))
            {   
                return true;
            }
        }
        return false;
    }


    int ops = 0;
    int BruteForce()
    {   
        ops++;
        int Minimum = __INT_MAX__;

        int sqNum = 0;
        for(int k = 1; k <= size; k++)
        {
            for(int row = 0; row < (size - k + 1); row++)
            {
                for(int col = 0; col < (size - k + 1); col++, sqNum++)
                {
                    int center_r = k + 2*row;
                    int center_c = k + 2*col;
                    if(isSqBroken(k, center_r, center_c)) continue;

                    for(int offset = -(k - 1); offset <= +(k - 1); offset+=2)
                    {
                        int cells[4][2] = {{center_r + k, center_c + offset}, 
                                           {center_r - k, center_c + offset},
                                           {center_r + offset, center_c + k}, 
                                           {center_r + offset, center_c - k}};

                        for(auto cell: cells)
                        {
                            grid[cell[0]][cell[1]] = false;
                            Minimum = min(Minimum, BruteForce() + 1);
                            grid[cell[0]][cell[1]] = true;   
                        }
                    }

                    return Minimum;
                }
            }
        }
        
        return 0;
    }
};

int main()
{
    int n = 4;
    KillingSquare KS(n);
    for (int i = 0; i < (2*n + 1); i++)
    {
        for (int j = 0; j < (2*n + 1); j++)
        {
            cout << KS.grid[i][j]<< " ";
        }
        cout << endl;
    }
    cout << endl << endl;

    cout << "Minimum Number of removal toothpicks: " << KS.BruteForce() << endl;
    cout << "ops: " << KS.ops;


    return 0;
}