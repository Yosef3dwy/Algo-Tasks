#include <iostream>
#include <vector>
using namespace std;

int n;
vector<int> toggles;   // the switches we flip, in order

void turnOn(int i);

// Turn OFF switches i..n (they are all ON now)
void turnOff(int i) {
    if (i > n) return;                         // no switches left
    if (i == n) { toggles.push_back(n); return; }   // last switch: flip it

    turnOff(i + 2);          // Step 1: turn off switches i+2..n
    toggles.push_back(i);    // Step 2: flip switch i
    turnOn(i + 2);           // Step 3: turn switches i+2..n back ON
    turnOff(i + 1);          // Step 4: turn off switches i+1..n
}

// Turn ON switches i..n (they are all OFF now)
void turnOn(int i) {
    if (i > n) return;
    if (i == n) { toggles.push_back(n); return; }

    turnOn(i + 1);           // turn on switches i+1..n
    turnOff(i + 2);          // turn off switches i+2..n (switch i+1 stays ON)
    toggles.push_back(i);    // flip switch i
    turnOn(i + 2);           // turn switches i+2..n back ON
}

pair<int, vector<int>> turnOffSwitches(int count) {
    n = count;
    toggles.clear();
    turnOff(1);
    return {(int)toggles.size(), toggles};
}

int main() {
    int count;
    cout << "Enter number of switches: ";
    cin >> count;

    pair<int, vector<int>> result = turnOffSwitches(count);

    cout << "Minimum moves: " << result.first << endl;
    cout << "Toggles: [ ";
    for (int s : result.second) cout << s << " ";
    cout << "]" << endl;
    return 0;
}
