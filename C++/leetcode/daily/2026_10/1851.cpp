/**
 * 1851
 * https://leetcode.com/problems/
 */
#include <bits/stdc++.h>
#ifdef LOCAL
#include "algo/debug.hpp"
CPP_DUMP_SET_OPTION_GLOBAL(max_iteration_count, 1000);
#else
#define debug(...) 42
#endif
using namespace std;

#define len(x) static_cast<int>((x).size())

// Constants
constexpr long long MOD = 1e9 + 7;
constexpr long long INF = 1e18;
constexpr long long MAXN = 2e6 + 5; // for factorial precomputation etc.
class SegTree {
public:
    vector<long long> tree; // tree[node] = smallest value assigned to node's whole segment

    SegTree(int n) : tree(4 * n, INT_MAX), n(n) {
    }

    void update(int l, int r, long long val) { update(1, 0, n - 1, l, r, val); }

    long long query(int point) {
        return query(1, 0, n - 1, point);
    }

private:
    int n;
    void update(int node, int tree_left, int tree_right, int query_left, int query_right, long long val) {
        if (query_right < tree_left || query_left > tree_right) return;
        if (query_left <= tree_left && tree_right <= query_right) {
            tree[node] = min(tree[node], val);
            return;
        }
        int mid = (tree_left + tree_right) / 2;
        update(2 * node, tree_left, mid, query_left, query_right, val);
        update(2 * node + 1, mid + 1, tree_right, query_left, query_right, val);
    }

    long long query(int node, int tree_left, int tree_right, int point) {
        if (tree_left == tree_right) return tree[node];
        int mid = (tree_left + tree_right) / 2;
        long long below = (point <= mid)
                              ? query(2 * node, tree_left, mid, point)
                              : query(2 * node + 1, mid + 1, tree_right, point);
        return min(tree[node], below);
    }
};

class Solution {
public:
    vector<int> minInterval(vector<vector<int> > &intervals, vector<int> &queries) {
        int mx = INT_MIN;
        for (const auto &interval: intervals) {
            mx = max(mx, max(interval[0], interval[1]));
        }
        debug(mx);
        SegTree seg_tree(mx + 1);
        for (const auto &interval: intervals) {
            seg_tree.update(interval[0], interval[1], interval[1] - interval[0] + 1);
        }
        debug(seg_tree.tree);
        vector<int> ans;
        for (int i = 0; i < len(queries); i++) {
            const auto &point = queries[i];
            long long res = seg_tree.query(point);
            ans.push_back(res >= INT_MAX ? -1 : res);
        }
        return ans;
    }
};

// int main() {
//     ios::sync_with_stdio(false);
//     cin.tie(nullptr);
//     cout.tie(nullptr);
//
//     Solution sol;
//     vector<vector<int>> temp[[1,4],[2,4],[3,6],[4,4]];
//     debug(sol.minInterval(temp));
//
//     return 0;
// }
