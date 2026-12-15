/**
 * Author: Boboge adapted from Yuhao Yao
 * Description: Suffix array with RMQ on $h$ for longest common prefix queries.
 * Usage: SA_lcp suf(v, m); suf.lcp(i, j);
 * Time: SA construction plus RMQ preprocessing, O(1) per query.
 * Status: stress-tested against brute force.
 */
#include "suffix-array.cpp"
#include "../datastruct/rmq.cpp"
struct SA_lcp : SA {
    RMQ<int> rmq;
    SA_lcp(const vi &s, int m): SA(s, m), rmq(h, [](int x, int y) { return min(x, y); }) {}
    int lcp(int i, int j) const {
        if (i == j) return n - i;
        if (i == n || j == n) return 0;
        int l = rank[i], r = rank[j];
        if (l > r) swap(l, r);
        return rmq.ask(l, r - 1);
    }
};
