/**
 * 1653
 * https://codeforces.com/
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
constexpr long long INF = 1e12;
constexpr long long MAXN = 2e6 + 5; // for factorial precomputation etc.
void min_self(pair<long long, long long> &a, pair<long long, long long> b) {
    a = min(a, b);
}

void solve() {
    int n, x;
    cin >> n >> x;
    vector<int> w(n);
    for (int &a: w) cin >> a;
    vector<pair<long long, long long> > dp((1 << n), {INF, INF});
    dp[0] = {1, 0};
    for (long long mask = 1; mask < (1 << n); mask++) {
        for (int p = 0; p < n; p++) {
            if (((1 << p) & mask) != 0) {
                auto &[cnt, weight] = dp[mask ^ (1 << p)];
                if (weight + w[p] <= x) {
                    min_self(dp[mask], {cnt, weight + w[p]});
                } else {
                    min_self(dp[mask], {cnt + 1, w[p]});
                }
            }
        }
    }
    cout << dp.back().first << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int T = 1;
    // cin >> T;
    while (T--) {
        solve();
    }

    return 0;
}
