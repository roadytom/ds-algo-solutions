/**
 * 3222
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
constexpr long long INF = 1e18;
constexpr long long MAXN = 2e6 + 5; // for factorial precomputation etc.

void solve() {
    int k, n; cin >> k >> n;
    vector<long long> arr(n);
    for (int i = 0; i < len(arr); i++) {
        cin >> arr[i];
    }
    map<long long, int> dist_vals;
    int left = 0, right = 0;
    int dist_count = 0;
    while (right < n) {
        if (!dist_vals.contains(arr[right])) {
            dist_count++;
            dist_vals[arr[right]]++;
        }
        right++;
    }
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