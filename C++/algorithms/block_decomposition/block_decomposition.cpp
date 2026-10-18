#include <bits/stdc++.h>
#ifdef LOCAL
#include "algo/debug.hpp"
#else
#define debug(...) 42
#endif
using namespace std;

/**
 * BLOCK DECOMPOSITION (D&C trick for Sliding Window Aggregates)
 * ============================================================
 *
 * Problem class:
 *   Compute f(window) for every contiguous window of size k in an array,
 *   where f is associative but has NO INVERSE (so you can't "subtract"
 *   an element when it leaves the window).
 *
 *   Examples: OR, AND, GCD, LCM, MIN, MAX
 *   Counter-examples: SUM, XOR (these have inverses, use prefix sums)
 *
 * Why standard sliding window fails:
 *   With SUM you do window_sum += new - old. With OR there's no way to
 *   "un-OR" a bit when multiple elements contributed it. You'd need to
 *   track counts per bit (O(log V) per step) or use a segment tree (O(n log n)).
 *   Block decomposition does it in O(n) time and O(k) space.
 *
 * -----------------------------------------------------------------------
 * THE TRICK
 * -----------------------------------------------------------------------
 *
 * 1. Place "pillars" (block boundaries) every k positions: 0, k, 2k, 3k, ...
 *
 * 2. For each block [B, B+k):
 *      suffix[i] = f(a[i], a[i+1], ..., a[B+k-1])   (right to left)
 *      prefix[i] = f(a[B], a[B+1], ..., a[i])        (left to right)
 *
 * 3. Key observation: any window of size k contains at least one pillar,
 *    because pillars are spaced exactly k apart. So the window is split
 *    into two halves at the pillar:
 *
 *      window [l, l+k-1]:
 *        - If l is a pillar: window fits in one block → answer = suffix[l]
 *        - Otherwise: answer = f(suffix[l], prefix[l+k-1])
 *          where suffix[l] covers [l .. next_pillar-1]
 *          and   prefix[l+k-1] covers [next_pillar .. l+k-1]
 *
 *      ┌─────────────────── block b ───────────────────┬──── block b+1 ────
 *      │                                               │
 *      │   l ·············· pillar                     │
 *      │   ╰── suffix[l] ──╯╰──── prefix[r] ──────────╯
 *      │                    │
 *      │          window [l, r] of size k              │
 *
 * Complexity:
 *   Time:  O(n) — each element touched O(1) times across all blocks
 *   Space: O(k) — only store current and previous block's arrays
 *
 * -----------------------------------------------------------------------
 * TEMPLATE
 * -----------------------------------------------------------------------
 */

// Change this to the aggregate you need (OR, AND, GCD, min, max, LCM, ...)
long long combine(long long a, long long b) {
    return a | b;
}

// identity element for combine: 0 for OR, ~0 for AND, 0 for GCD, LLONG_MAX for min, etc.
const long long IDENTITY = 0;

/**
 * Compute combine() over every window of size k.
 * Calls process(window_index, result) for each window.
 */
template <typename Process>
void sliding_window_aggregate(const vector<long long>& a, int k, Process process) {
    int n = a.size();
    vector<long long> suf(k), pre(k), prev_suf(k, IDENTITY);

    int num_blocks = (n + k - 1) / k;

    for (int blk = 0; blk < num_blocks; blk++) {
        int start = blk * k;
        int end = min(start + k, n);
        int sz = end - start;

        suf[sz - 1] = a[end - 1];
        for (int i = sz - 2; i >= 0; i--)
            suf[i] = combine(a[start + i], suf[i + 1]);

        pre[0] = a[start];
        for (int i = 1; i < sz; i++)
            pre[i] = combine(pre[i - 1], a[start + i]);

        // window that starts at a block boundary (fits entirely in one block)
        if (sz == k)
            process(start, suf[0]);

        // windows crossing from previous block into this block
        if (blk > 0) {
            for (int j = 1; j < k && j - 1 < sz; j++) {
                int l = (blk - 1) * k + j;
                process(l, combine(prev_suf[j], pre[j - 1]));
            }
        }

        swap(prev_suf, suf);
    }
}

/**
 * -----------------------------------------------------------------------
 * EXAMPLE: CSES 3405 — Sliding Window OR
 * https://cses.fi/problemset/task/3405/
 *
 * Given n generated integers and window size k,
 * print XOR of (OR of each window of size k).
 * -----------------------------------------------------------------------
 */
void example_cses_3405() {
    int n, k;
    cin >> n >> k;
    long long x, a, b, c;
    cin >> x >> a >> b >> c;

    vector<long long> v(n);
    v[0] = x;
    for (int i = 1; i < n; i++)
        v[i] = (a * v[i - 1] % c + b % c) % c;

    long long ans = 0;
    sliding_window_aggregate(v, k, [&](int, long long val) {
        ans ^= val;
    });

    cout << ans << endl;
}

/**
 * -----------------------------------------------------------------------
 * MEMORY-EFFICIENT VARIANT (generates values on the fly, O(k) total space)
 * Use when n is huge and you can't afford to store the full array.
 * -----------------------------------------------------------------------
 */
void example_cses_3405_memory_efficient() {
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

/**
 * -----------------------------------------------------------------------
 * APPLICABLE PROBLEMS
 * -----------------------------------------------------------------------
 *
 * The trick works whenever you need a sliding window aggregate and the
 * operation is associative but has no inverse:
 *
 *   ┌──────────────┬───────────┬────────────────────────────────────────┐
 *   │ Operation    │ combine() │ IDENTITY                              │
 *   ├──────────────┼───────────┼────────────────────────────────────────┤
 *   │ Bitwise OR   │ a | b     │ 0                                     │
 *   │ Bitwise AND  │ a & b     │ ~0LL (all bits set)                   │
 *   │ GCD          │ gcd(a,b)  │ 0                                     │
 *   │ LCM          │ lcm(a,b)  │ 1                                     │
 *   │ Min          │ min(a,b)  │ LLONG_MAX                             │
 *   │ Max          │ max(a,b)  │ LLONG_MIN                             │
 *   └──────────────┴───────────┴────────────────────────────────────────┘
 *
 * Known problems:
 *   - CSES 3405  Sliding Window OR    (bitwise OR)
 *   - CSES 3221  Sliding Window Min   (minimum, also solvable with deque)
 *   - CF 514D    R2D2 and Droid Army  (sliding window min/max)
 *   - CF 1208E   Let Them Slide       (sliding window max with gaps)
 *
 * Alternatives and when to prefer them:
 *   - Monotone deque: O(n) for min/max only, simpler but doesn't generalize
 *   - Sparse table:   O(n log n) build, O(1) query, good for random access
 *   - Segment tree:   O(n log n), most general, supports updates
 *   - Two-stack trick: O(n) amortized, equivalent power, different style
 *     (block decomposition is the "offline" view, two-stack is "online")
 *
 * -----------------------------------------------------------------------
 */

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    example_cses_3405();
    return 0;
}
