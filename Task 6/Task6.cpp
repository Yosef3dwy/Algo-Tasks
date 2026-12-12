#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

class KillingSquare
{
public:

    unordered_map<unsigned long long, unsigned long> memo;
    
    int size;
    vector<vector<pair<bool, unsigned long long>>> grid;

    KillingSquare(int n): size(n), grid(vector(2*n + 1, vector(2*n + 1, pair(false, 0ULL))))
    {
        bool c = false;
        for (int i = 0; i < (2*size + 1); i++)
        {
            for (int j = 0; j < (2*size + 1); j++)
            {
                grid[i][j].first = c;
                c = !c;
            }
        }

        int sqNum = 0;
        for(int k = 1; k <= size; k++)
        {
            for(int row = 0; row < (size - k + 1); row++)
            {
                for(int col = 0; col < (size - k + 1); col++, sqNum++)
                {
                    int center_r = k + 2*row;
                    int center_c = k + 2*col;
                    for(int offset = -(k - 1); offset <= +(k - 1); offset+=2)
                    {
                        int cells[4][2] = {{center_r + k, center_c + offset}, 
                                           {center_r - k, center_c + offset},
                                           {center_r + offset, center_c + k}, 
                                           {center_r + offset, center_c - k}};

                        for(auto cell: cells)
                        {
                            grid[cell[0]][cell[1]].second |= (1ULL << sqNum);
                        }
                    }
                }
            }
        }
    }


    int solveDP(unsigned long long key)
    {   

        if(memo.find(key) != memo.end()) return memo[key];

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
                    if(((key >> sqNum) & 1) == 1) continue;

                    for(int offset = -(k - 1); offset <= +(k - 1); offset+=2)
                    {
                        int cells[4][2] = {{center_r + k, center_c + offset}, 
                                           {center_r - k, center_c + offset},
                                           {center_r + offset, center_c + k}, 
                                           {center_r + offset, center_c - k}};

                        for(auto cell: cells)
                        {
                            grid[cell[0]][cell[1]].first = false;
                            Minimum = min(Minimum, solveDP(key | grid[cell[0]][cell[1]].second) + 1);
                            grid[cell[0]][cell[1]].first = true;   
                        }
                    }

                    memo[key] = Minimum;
                    return Minimum;
                }
            }
        }
        
        return 0;
    }

    void printGrid() const
    {
        cout << endl << "The Toothpick Grid of size: " << size << endl;
        for (int i = 0; i < 2 * size + 1; ++i)
        {
            for (int j = 0; j < 2 * size + 1; ++j)
            {
                if (i % 2 == 0 && j % 2 == 0)
                    cout << "+";
                else if (i % 2 == 0 && j % 2 == 1)
                    cout << (grid[i][j].first ? "---" : "   ");
                else if (i % 2 == 1 && j % 2 == 0)
                    cout << (grid[i][j].first ? "|" : " ");
                else
                    cout << "   ";
            }
            cout << '\n';
        }
        cout << endl;
    }
};

int main()
{
    int n;

    do
    {
        cout << endl << "Please enter the size of the Square (maximum is size of 5): " << endl;
        cin >> n;
    } while (!(n <= 5 && n > 0));
    
    
    KillingSquare KS(n);
    KS.printGrid();

    cout << "Minimum Number of removal toothpicks: " << KS.solveDP(0) << endl << endl;;
    cout << "=========================================" << endl;

    return 0;
}