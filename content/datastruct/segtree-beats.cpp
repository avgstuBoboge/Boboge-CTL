/**
 * Author: Boboge, adapted from ZAwei
 * Date: 23-02-01
 * License: MIT
 * Description: Adapt lazy-segtree.cpp for range add, chmin, chmax, sum and current/historical extrema.
 * Usage: Paste the three sections below into a copy of lazy-segtree.cpp as indicated.
 *  vector<Info> init(all(a)); segTree<Info, Tag> seg(init);
 *  Min(l, r, x) caps at x, Max(l, r, x) floors at x, Add(l, r, x) adds x.
 *  ask(l, r) returns sum, mx, mn, his\_max and his\_min. History includes initial values.
 *  Indices are 0-based, all intervals inclusive. This file contains member snippets.
 * Time: Amortized O(\log^2 N) per update.
 * Status: stress-tested
 */
// 1. Define before segTree; keep its apply and pull unchanged.
struct Info {
    i64 mx = -inf, smx = -inf, mn = inf, smn = inf;
    i64 sum = 0, his_max = -inf, his_min = inf;
    int mx_cnt = 0, mn_cnt = 0, len = 0;
    Info() = default;
    Info(i64 x) : mx(x), mn(x), sum(x), his_max(x), his_min(x),
                  mx_cnt(1), mn_cnt(1), len(1) {}
    friend Info operator+(const Info &x, const Info &y) {
        if (!x.len) return y;
        if (!y.len) return x;
        Info t;
        t.mx = max(x.mx, y.mx);
        t.mn = min(x.mn, y.mn);
        t.smx = max(x.mx == t.mx ? x.smx : x.mx, y.mx == t.mx ? y.smx : y.mx);
        t.smn = min(x.mn == t.mn ? x.smn : x.mn, y.mn == t.mn ? y.smn : y.mn);
        t.mx_cnt = (x.mx == t.mx) * x.mx_cnt + (y.mx == t.mx) * y.mx_cnt;
        t.mn_cnt = (x.mn == t.mn) * x.mn_cnt + (y.mn == t.mn) * y.mn_cnt;
        t.sum = x.sum + y.sum;
        t.his_max = max(x.his_max, y.his_max);
        t.his_min = min(x.his_min, y.his_min);
        t.len = x.len + y.len;
        return t;
    }
};
struct Tag {
    struct Delta { // Net addition and extrema of prefix additions.
        i64 add, hi, lo;
        Delta(i64 d = 0) : add(d), hi(max(0LL, d)), lo(min(0LL, d)) {}
        void apply(const Delta &k) {
            hi = max(hi, add + k.hi);
            lo = min(lo, add + k.lo);
            add += k.add;
        }
    } mx, mn, other;
};
void infoApply(Info &x, int, int, const Tag &k) {
    x.his_max = max(x.his_max, x.mx + k.mx.hi);
    x.his_min = min(x.his_min, x.mn + k.mn.lo);
    if (x.mx == x.mn) {
        x.sum += k.mx.add * x.len;
        x.mx = x.mn = x.mx + k.mx.add;
        return;
    }
    x.sum += k.mx.add * x.mx_cnt + k.mn.add * x.mn_cnt
           + k.other.add * (x.len - x.mx_cnt - x.mn_cnt);
    x.smx += x.smx == x.mn ? k.mn.add : k.other.add;
    x.smn += x.smn == x.mx ? k.mx.add : k.other.add;
    x.mx += k.mx.add;
    x.mn += k.mn.add;
}
void tagApply(Tag &t, int, int, const Tag &k) {
    t.mx.apply(k.mx);
    t.mn.apply(k.mn);
    t.other.apply(k.other);
}
// 2. Replace private push. Classify both children before updating either.
void push(int i, int l, int r) {
    const Tag &t = tag[i];
    i64 hi = max(info[ls].mx, info[rs].mx);
    i64 lo = min(info[ls].mn, info[rs].mn);
    auto get = [&](i64 v) { return v == hi ? t.mx : v == lo ? t.mn : t.other; };
    auto child = [&](const Info &x) {
        return Tag{get(x.mx), get(x.mn), x.mx == x.mn ? get(x.mx) : t.other};
    };
    apply(lson, child(info[ls]));
    apply(rson, child(info[rs]));
    tag[i] = {};
}
// 3. Add public members before the #undef lines; reuse rangeApply/rangeAsk.
void limit(int ql, int qr, i64 x, bool cap) {
    auto dfs = [&](auto &dfs, int i, int l, int r) {
        const Info &u = info[i];
        if (qr < l || r < ql || (cap ? u.mx <= x : u.mn >= x)) return;
        if (ql <= l && r <= qr && (u.mx == u.mn || (cap ? u.smx < x : u.smn > x))) {
            i64 d = x - (cap ? u.mx : u.mn);
            if (u.mx == u.mn) apply(i, l, r, Tag{d, d, d});
            else if (cap) apply(i, l, r, Tag{d, 0, 0});
            else apply(i, l, r, Tag{0, d, 0});
            return;
        }
        push(i, l, r);
        dfs(dfs, lson);
        dfs(dfs, rson);
        pull(i);
    };
    dfs(dfs, 1, 0, n - 1);
}
void Min(int l, int r, i64 x) { limit(l, r, x, true); }
void Max(int l, int r, i64 x) { limit(l, r, x, false); }
void Add(int l, int r, i64 x) { rangeApply(l, r, Tag{x, x, x}); }
Info ask(int l, int r) { return rangeAsk(l, r); }
