#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <algorithm>
#include <cstdlib>

using namespace std;

struct Point {
    int x;
    int y;
};

// Two neighbor points on the same row or column
struct PairEdge {
    int u;
    int v;
};

// Sort one line and pair its points: (1st, 2nd), (3rd, 4th), ...
// An odd last point stays alone.
void pairLine(vector<int>& line, bool sortByX, const vector<Point>& points,
              vector<PairEdge>& pairs, vector<vector<int>>& adj) {
    sort(line.begin(), line.end(), [&](int a, int b) {
        if (sortByX) return points[a].x < points[b].x;
        return points[a].y < points[b].y;
    });

    for (size_t i = 0; i + 1 < line.size(); i += 2) {
        int u = line[i];
        int v = line[i + 1];
        pairs.push_back({u, v});
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
}

// Group points by row and column, then pair them.
// Each point has at most 2 neighbors (one in its row, one in its column).
void buildPairs(int n, const vector<Point>& points,
                vector<PairEdge>& pairs, vector<vector<int>>& adj) {
    map<int, vector<int>> rows;
    map<int, vector<int>> cols;

    for (int i = 0; i < n; i++) {
        rows[points[i].y].push_back(i);
        cols[points[i].x].push_back(i);
    }

    for (auto& r : rows) pairLine(r.second, true, points, pairs, adj);
    for (auto& c : cols) pairLine(c.second, false, points, pairs, adj);
}

// Objective: number of pairs with the same color. We want 0.
int countBadPairs(const vector<PairEdge>& pairs, const vector<char>& colors) {
    int bad = 0;
    for (const auto& e : pairs) {
        if (colors[e.u] == colors[e.v]) bad++;
    }
    return bad;
}

// Next point on the chain, not going back to prev. Returns -1 at the end.
int getNextNode(int curr, int prev, const vector<vector<int>>& adj) {
    for (int next : adj[curr]) {
        if (next != prev) return next;
    }
    return -1;
}

// Improving move: start at bad pair (u, v), walk from v away from u
// and flip colors until the next bad pair or the end of the chain.
// Returns how many bad pairs were fixed (2 or 1).
int flipChainSegment(int u, int v, vector<char>& colors, const vector<vector<int>>& adj) {
    int prev = u;
    int curr = v;

    while (true) {
        int next = getNextNode(curr, prev, adj);

        // check the pair (curr, next) before flipping curr
        bool chainEnd = (next == -1);
        bool nextIsBad = (!chainEnd && colors[curr] == colors[next]);

        colors[curr] = (colors[curr] == 'B') ? 'W' : 'B';

        if (chainEnd) return 1;
        if (nextIsBad) return 2;

        prev = curr;
        curr = next;
    }
}

// Task 4 function (Iterative Improvement).
// Colors each point 'B' or 'W' so every row and column has equal counts
// of each color, or differs by 1. Returns an empty vector if points repeat.
vector<char> colorPoints(int n, const vector<Point>& points, bool showSteps = false) {
    if (n <= 0) return {};

    set<pair<int, int>> seen;
    for (const auto& p : points) {
        if (!seen.insert({p.x, p.y}).second) return {};
    }

    vector<PairEdge> pairs;
    vector<vector<int>> adj(n);
    buildPairs(n, points, pairs, adj);

    // 1. Start with all points black
    vector<char> colors(n, 'B');

    // 2. Count the bad pairs
    int badPairs = countBadPairs(pairs, colors);
    if (showSteps) cout << "Bad pairs: " << badPairs;

    // 3. Apply improving moves until no bad pair is left.
    // A move never breaks a good pair, so one forward scan is enough.
    size_t scan = 0;
    while (badPairs > 0) {
        while (scan < pairs.size() && colors[pairs[scan].u] != colors[pairs[scan].v]) {
            scan++;
        }
        if (scan >= pairs.size()) break; // should not happen

        badPairs -= flipChainSegment(pairs[scan].u, pairs[scan].v, colors, adj);
        if (showSteps) cout << " -> " << badPairs;
    }
    if (showSteps) cout << "\n";

    return colors;
}

// Checks the real rule: every row and column has |B - W| <= 1
bool isValid(const vector<Point>& points, const vector<char>& colors) {
    map<int, int> rowDiff;
    map<int, int> colDiff;

    for (size_t i = 0; i < points.size(); i++) {
        int d = (colors[i] == 'B') ? 1 : -1;
        rowDiff[points[i].y] += d;
        colDiff[points[i].x] += d;
    }

    for (auto& r : rowDiff) {
        if (abs(r.second) > 1) return false;
    }
    for (auto& c : colDiff) {
        if (abs(c.second) > 1) return false;
    }
    return true;
}

int main() {
    int n;
    cout << "Enter number of points (n): ";
    if (!(cin >> n) || n <= 0) {
        return 0;
    }

    vector<Point> points(n);
    cout << "Enter " << n << " points (x y):\n";
    for (int i = 0; i < n; i++) {
        cin >> points[i].x >> points[i].y;
    }

    vector<char> colors = colorPoints(n, points, true);
    if (colors.empty()) {
        cout << "Points must be distinct.\n";
        return 0;
    }

    cout << "Output Colors:";
    for (int i = 0; i < n; i++) {
        cout << " " << colors[i];
    }
    cout << "\n";

    for (int i = 0; i < n; i++) {
        cout << "P" << (i + 1) << "(" << points[i].x << ", " << points[i].y
             << ") -> " << colors[i] << "\n";
    }

    cout << "Valid: " << (isValid(points, colors) ? "yes" : "no") << "\n";
    return 0;
}
