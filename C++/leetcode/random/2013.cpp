/**
 * 2012
 * https://leetcode.com/problems/
 */
#include <bits/stdc++.h>
#ifdef LOCAL
#include "algo/debug.hpp"
#else
#define debug(...) 42
#endif
using namespace std;

#define len(x) static_cast<int>((x).size())

// Constants
constexpr long long MOD = 1e9 + 7;
constexpr long long INF = 1e18;
constexpr long long MAXN = 2e6 + 5; // for factorial precomputation etc.

class DetectSquares {
    int cnt[1001][1001] = {};

public:
    void add(vector<int> p) { cnt[p[0]][p[1]]++; }

    int count(vector<int> p) {
        int x = p[0], y1 = p[1], ans = 0;
        for (int y2 = 0; y2 <= 1000; ++y2) {
            if (y2 == y1 || cnt[x][y2] == 0) continue;
            int d = abs(y2 - y1);
            if (x + d <= 1000) ans += cnt[x][y2] * cnt[x + d][y1] * cnt[x + d][y2];
            if (x - d >= 0) ans += cnt[x][y2] * cnt[x - d][y1] * cnt[x - d][y2];
        }
        return ans;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    DetectSquares sol;
    sol.add({3, 10});
    sol.add({11, 2});
    sol.add({3, 2});
    debug(sol.count({11, 10}));
    debug(sol.count({14, 8});
    sol.add({11, 2});
    sol.count({11, 10});
    // vector<int> temp{1, 2};
    // debug(sol.method(temp));

    return 0;
}
