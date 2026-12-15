/**
 * Author: Boboge adapted from Astra
 * Source: https://qoj.ac/blog/milmon/blog/9836
 * Description: Only supports min/max on $[l,r]$. Use ST for gcd, bitwise AND or OR.
 * Usage: RMQ<int> rmq(a, [](int x, int y) { return min(x, y); });
 * Time: O(n + (n/16) \log n) construction, O(1) query.
 * Status: stress-tested against brute force.
 */
template<class T, class F = function<T(const T &, const T &)>>
struct RMQ {
    vector<T> a, st[32];
    vector<unsigned> s;
    const F func;
    T ask(int l, int r) const {
        if (r - l < 32)
            return a[l + __builtin_clz(s[r] << (31 - r + l))];
        int x = l / 16 + 1, y = r / 16, k = __lg(y - x);
        return func(func(ask(l, l + 31), ask(r - 31, r)),
                    func(st[k][x], st[k][y - (1 << k)]));
    }
    RMQ(const vector<T> &a, const F &f) : a(a), s(sz(a)), func(f) {
        unsigned mask = 0;
        rep(i, 0, sz(a) - 1) {
            while (mask && func(a[i - 1 - __builtin_ctz(mask)], a[i]) == a[i])
                mask &= mask - 1;
            s[i] = mask = mask * 2 + 1;
            if (i % 16 == 15) {
                for (int j = 0; (16LL << j) <= i + 1; j++)
                    st[j].push_back(ask(i + 1 - (16 << j), i));
            }
        }
    }
};
