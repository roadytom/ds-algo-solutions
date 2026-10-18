/**
 * 221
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

class Solution {
public:
    int maximalSquare(vector<vector<char> > &matrix) {
        int r = len(matrix), c = len(matrix[0]);
        vector<vector<int> > ans(r + 1, vector<int>(c + 1, 0));
        vector<vector<int> > horizontal(r + 1, vector<int>(c + 1, 0));
        vector<vector<int> > vertical(r + 1, vector<int>(c + 1, 0));
        int mx = 0;
        for (int i = 1; i <= r; i++) {
            for (int j = 1; j <= c; j++) {
                if (matrix[i - 1][j - 1] == '1') {
                    vertical[i][j] = vertical[i - 1][j] + 1;
                    horizontal[i][j] = horizontal[i][j - 1] + 1;
                    ans[i][j] = min(min(vertical[i][j], horizontal[i][j]), ans[i - 1][j - 1] + 1);
                    mx = max(mx, ans[i][j] * ans[i][j]);
                }
            }
        }
        return mx;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    Solution sol;
    vector<vector<int> > temp{{0, "1"}, {"1", "0"}};
    debug(sol.method(temp));

    return 0;
}
