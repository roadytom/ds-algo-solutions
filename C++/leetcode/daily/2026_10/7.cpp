/**
 * 7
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
    bool possible(string &x_string, bool positive) {
        string st = positive ? to_string(INT_MAX) : to_string(INT_MIN);
        if (!positive) st = st.substr(1);
        if (len(x_string) > len(st)) return false;
        if (len(x_string) < len(st)) return true;
        for (int i = 0; i < len(x_string); i++) {
            if (x_string[i] < st[i]) return true;
            if (x_string[i] > st[i]) return false;
        }
        return true;
    }

    int reverse(int x) {
        bool positive = x >= 0;
        string x_string = to_string(x);
        if (!positive) x_string = x_string.substr(1);
        std::reverse(x_string.begin(), x_string.end());
        if (!possible(x_string, positive)) return 0;
        return positive ? stoi(x_string) : -1 * stoi(x_string);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    Solution sol;
    // vector<int> temp{1, 2};
    debug(sol.reverse(0));

    return 0;
}
