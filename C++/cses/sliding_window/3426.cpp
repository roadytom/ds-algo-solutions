/**
 * 3426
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
long long next(long long prev, long long a, long long b, long long c) {
    return (a * prev % c + b % c) % c;
}

void solve() {
    int n, k;
    cin >> n >> k;
    long long x, a, b, c;
    cin >> x >> a >> b >> c;
    int left = 0, right = 0;
    long long window_xor = 0;
    long long ans = 0;
    long long prev1 = x;
    long long prev2 = x;
    while (right < n) {
        window_xor ^= prev1;
        prev1 = next(prev1, a, b, c);

        if (right - left + 1 == k) {
            ans ^= window_xor;
            window_xor ^= prev2;
            prev2 = next(prev2, a, b, c);
            left++;
        }
        right++;
    }
    cout << ans << endl;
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
