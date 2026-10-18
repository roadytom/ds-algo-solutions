/**
 * 1218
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
int add(int a, int b) {
    a += b;
    if (a >= MOD) return a - MOD;
    return a;
}

int query(int nd, int l, int r, int ql, int qr) {
    if (qr < l || ql > r) return 0;
    if (ql <= l && r <= qr) return tree[nd];
    int m = (r - l) / 2 + l;

    return add(query(2 * nd, l, m, ql, qr), query(2 * nd + 1, m + 1, r, ql, qr));
}

class Solution {
public:
    int longestSubsequence(vector<int> &arr, int difference) {
        map<int, int> dp;
        int mx = 0;
        for (int i = 0; i < len(arr); i++) {
            dp[i] = dp[i - difference] + 1;
            mx = max(mx, dp[i]);
        }
        return mx;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    Solution sol;
    // vector<int> temp{1, 2};
    // debug(sol.method(temp));

    return 0;
}
