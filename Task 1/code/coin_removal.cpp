#include <iostream>
#include <vector>
#include <utility>
#include <string>

using namespace std;

pair<bool, vector<int>> removeCoins(vector<char> coins){
    if (coins.size()== 1 && coins[0] == 'H') return {true, {1}};
    if (coins.size() < 1 ) return {false, {-1}};

    vector<int> flips;
    for (int i = 0; i < coins.size(); i++){
        bool removed = false;
        for (int j =0; j<coins.size(); j++){
            if (j == 0 && coins[j] == 'H'){
                coins[j] = '-';
                flips.push_back(j+1);
                removed = true;
                if (coins[j+1] == 'T') coins[j+1] = 'H';
                else if (coins[j+1] == 'H') coins[j+1] = 'T';
                break;
            }
            else if (j == coins.size()-1 && coins[j] == 'H'){
                coins[j] = '-';
                flips.push_back(j+1);
                removed = true;
                if (coins[j-1] == 'T') coins[j-1] = 'H';
                else if (coins[j-1] == 'H') coins[j-1] = 'T';
                break;
            }
            else if(coins[j] == 'H' && (coins[j+1] == '-' || coins[j-1] == '-')){
                coins[j] = '-';
                flips.push_back(j+1);
                removed = true;
                if (coins[j+1] == 'T') coins[j+1] = 'H';
                else if (coins[j+1] == 'H') coins[j+1] = 'T';

                if (coins[j-1] == 'T') coins[j-1] = 'H';
                else if (coins[j-1] == 'H') coins[j-1] = 'T';
                break;
            }
        }

        if (removed == false){
            for (int j =0; j<coins.size(); j++){
                if (coins[j] == 'H'){
                    coins[j] = '-';
                    flips.push_back(j+1);
                    removed = true;
                    if (coins[j+1] == 'T') coins[j+1] = 'H';
                    else if (coins[j+1] == 'H') coins[j+1] = 'T';
                    if (coins[j-1] == 'T') coins[j-1] = 'H';
                    else if (coins[j-1] == 'H') coins[j-1] = 'T';
                    break;
                }
            }
        }
        if (removed == false) return {false,flips};
    }
    return {true,flips};

}

// Runs one row and prints the answer and the removal order.
void runTest(const string& row){
    vector<char> coins(row.begin(), row.end());
    pair<bool, vector<int>> res = removeCoins(coins);

    cout << row << " -> ";
    if (res.first){
        cout << "possible, order:";
        for (int idx : res.second) cout << " " << idx;
    } else {
        cout << "not possible";
    }
    cout << "\n";
}

int main(){
    runTest("H");              // possible
    runTest("T");              // not possible
    runTest("HT");             // possible
    runTest("HH");             // not possible
    runTest("HHH");            // possible
    runTest("THT");            // possible
    runTest("HTH");            // not possible
    runTest("HTHH");           // possible
    runTest("THHTHH");         // not possible (the row from the task picture)
    runTest("HHHHH");          // possible
    runTest("TTTTT");          // not possible
    runTest("HTTHHTHHTTHHT");  // possible (13 coins)
    return 0;
}
