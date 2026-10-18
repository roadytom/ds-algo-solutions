/**
 * 3405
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

void update(map<int, int> &count, long long num) {
    int pos = 0;
    while (num != 0) {
        int bit = num & 1;
        count[pos] += bit;
        num = num >> 1;
        pos++;
    }
}

void remove(long long &window_or, map<int, int> &count, long long removed) {
    int pos = 0;
    while (removed != 0) {
        int bit = removed & 1;
        count[pos] -= bit;
        if (bit && count[pos] == 0) {
            window_or ^= (1LL << pos);
        }
        pos++;
        removed = removed >> 1;
    }
}

void solve() {
int n, k;
    cin >> n >> k;
    long long x, a, b, c;
    cin >> x >> a >> b >> c;
    map<int, int> count;
    long long prev1 = x;
    long long prev2 = x;
    int left = 0, right = 0;
    long long ans = 0;
    long long window_or = 0;
    while (right < n) {
        update(count, prev1);
        window_or |= prev1;
        debug(prev1, count, window_or);

        prev1 = next(prev1, a, b, c);
        if (right - left + 1 == k) {
            ans ^= window_or;
            remove(window_or, count, prev2);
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
