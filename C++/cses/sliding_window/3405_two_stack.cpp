/**
 * 3405 - Sliding Window OR (Two-Stack Trick)
 * https://cses.fi/problemset/task/3405/
 */
#include <bits/stdc++.h>
#ifdef LOCAL
#include "algo/debug.hpp"
#else
#define debug(...) 42
#endif
using namespace std;

struct AggStack {
    stack<pair<long long, long long>> st; // {value, cumulative OR from bottom to here}

    void push(long long val) {
        long long top_agg = st.empty() ? 0 : st.top().second;
        st.push({val, top_agg | val});
    }

    void pop() { st.pop(); }
    bool empty() { return st.empty(); }
    int size() { return st.size(); }
    long long aggregate() { return st.empty() ? 0 : st.top().second; }
};

void solve() {
    int n, k;
    cin >> n >> k;
    long long x, a, b, c;
    cin >> x >> a >> b >> c;

    long long ans = 0;
    long long gen = x;

    AggStack front, back;

    for (int i = 0; i < n; i++) {
        back.push(gen);
        if (i + 1 < n)
            gen = (a * gen % c + b % c) % c;

        if (i >= k - 1) {
            if (front.empty()) {
                while (!back.empty()) {
                    front.push(back.st.top().first);
                    back.pop();
                }
            }
            ans ^= front.aggregate() | back.aggregate();
            front.pop();
        }
    }

    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}
