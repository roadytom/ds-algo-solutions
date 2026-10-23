/**
 * 3405 - Sliding Window OR
 * https://cses.fi/problemset/task/3405/
 *
 * Block decomposition (two-stack trick, offline view).
 * Split array into blocks of size k. Precompute suffix/prefix ORs.
 * Any window of size k crosses at most one block boundary.
 * O(n) time, O(k) space.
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

    long long answer = 0;
    long long cur = x;
    vector<long long> block(k), suffix(k), prefix(k), prev_suffix(k);

    int num_blocks = (n + k - 1) / k;

    for (int bi = 0; bi < num_blocks; bi++) {
        int start = bi * k;
        int end = min(start + k, n);
        int size = end - start;

        for (int i = 0; i < size; i++) {
            block[i] = cur;
            if (start + i + 1 < n)
                cur = (a * cur % c + b % c) % c;
        }

        suffix[size - 1] = block[size - 1];
        for (int i = size - 2; i >= 0; i--)
            suffix[i] = suffix[i + 1] | block[i];

        prefix[0] = block[0];
        for (int i = 1; i < size; i++)
            prefix[i] = prefix[i - 1] | block[i];

        if (size == k)
            answer ^= suffix[0];

        if (bi > 0) {
            for (int offset = 1; offset < k && offset - 1 < size; offset++)
                answer ^= prev_suffix[offset] | prefix[offset - 1];
        }

        swap(prev_suffix, suffix);
    }

    cout << answer << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}
