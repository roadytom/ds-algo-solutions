/**
 * 2181
 * https://codeforces.com/
 */
#include <bits/stdc++.h>
#ifdef LOCAL
#include "algo/debug.hpp"
#else
#define debug(...) 42
#endif
using namespace std;
using ll = long long;

#define len(x) static_cast<int>((x).size())

// Constants
constexpr ll MOD = 1e9 + 7;
constexpr ll INF = 1e18;
constexpr ll MAXN = 2e6 + 5; // for factorial precomputation etc.
// smaller, prev_num, index
ll dp[2][11][20];

ll solve(ll num) {
    memset(dp, 0, sizeof(dp));
    string s = to_string(num);
    int len = s.length();
    dp[0][10][0] = 1;
    for (int i = 1; i <= len; i++) {
        for (int smaller = 0; smaller <= 1; smaller++) {
            for (int prev_num = 0; prev_num <= 10; prev_num++) {
                int limit = smaller ? 9 : (s[i - 1] - '0');
                for (int d = 0; d <= limit; d++) {
                    if (prev_num == d) continue;
                    int new_smaller = smaller || (d < limit);
                    int new_digit = d;
                    if (d == 0 && prev_num == 10) new_digit = 10;
                    dp[new_smaller][new_digit][i] += dp[smaller][prev_num][i - 1];
                }
            }
        }
    }
    debug(dp);
    ll ans = 0;
    for (int d = 0; d <= 10; d++) {
        ans += dp[1][d][len];
    }
    return ans;
}

void solve() {
    ll a, b;
    cin >> a >> b;
    cout << solve(b + 1) - solve(a) << endl;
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
