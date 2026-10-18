/**
 * 3405 - Sliding Window OR
 * https://cses.fi/problemset/task/3405/
 *
 * D&C block decomposition: split into blocks of size k.
 * Suffix ORs go backward within each block, prefix ORs go forward.
 * Any window of size k crosses at most one block boundary.
 */
#include <bits/stdc++.h>
#ifdef LOCAL
#include "algo/debug.hpp"
#else
#define debug(...) 42
#endif
using namespace std;

void solve() {
    int n, k;
    cin >> n >> k;
    long long x, a, b, c;
    cin >> x >> a >> b >> c;

    long long ans = 0;
    long long gen = x;
    vector<long long> vals(k), suf(k), pre(k), prev_suf(k);

    int num_blocks = (n + k - 1) / k;

    for (int blk = 0; blk < num_blocks; blk++) {
        int start = blk * k;
        int end = min(start + k, n);
        int sz = end - start;

        for (int i = 0; i < sz; i++) {
            vals[i] = gen;
            if (start + i + 1 < n)
                gen = (a * gen % c + b % c) % c;
        }

        suf[sz - 1] = vals[sz - 1];
        for (int i = sz - 2; i >= 0; i--)
            suf[i] = suf[i + 1] | vals[i];

        pre[0] = vals[0];
        for (int i = 1; i < sz; i++)
            pre[i] = pre[i - 1] | vals[i];

        if (sz == k)
            ans ^= suf[0];

        if (blk > 0) {
            for (int j = 1; j < k && j - 1 < sz; j++)
                ans ^= prev_suf[j] | pre[j - 1];
        }

        swap(prev_suf, suf);
    }

    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}
