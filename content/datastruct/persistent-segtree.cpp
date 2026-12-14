/**
 * Author: Yuhao Yao
 * Date: 22-10-23
 * Description: Persistent segment tree on $[0, n)$ with point updates and inclusive range queries.
 *  Always define a global $apply$ function to tell segment tree how you apply modification.
 *  Combine is set as + operation. If you use your own struct, then please define constructor and + operation.
 *  In the constructor, $q$ is an upper bound on the number of calls to update.
 *  Usage: Point Add and Range Sum. Range $k$-th.
 *  void apply(int \&a, int b) { a += b; } // global
 *  ...
 *  persistSegTree<int> pseg(10, 1); // indices [0, 10), one update.
 *  int rt = 0; // empty node.
 *  int root = pseg.update(rt, 9, 1); // add 1 at position 9.
 *  int sum = pseg.rangeAsk(root, 7, 9); // sum on [7, 9] in the new version.
 * Time: O(\log N) per operation.
 * Status: tested on https://codeforces.com/contest/1479/problem/D, https://www.luogu.com.cn/problem/P7361, https://www.luogu.com.cn/problem/P4094.
 */
void apply(int &a, int b) { a += b; }
template<class Info>
struct persistSegTree {
#define mid ((l + r) >> 1)
    struct node {
        Info info;
        int ls{}, rs{};
    };
    vector<node> t;
    int n;
    persistSegTree(int n, int q) : n(n), t(1) {
        assert(n > 0);
        t.reserve(q * (__lg(n) + 2) + 10);
    }
    void up(int x) {
        int ls = t[x].ls;
        int rs = t[x].rs;
        t[x].info = t[ls].info + t[rs].info;
    }
    template<class... T>
    int update(int rt, int pos, const T &... val) {
        auto dfs = [&](auto &dfs, int &id, int l, int r) -> void {
            t.push_back(t[id]);
            id = sz(t) - 1;
            if (l == r) {
                ::apply(t[id].info, val...);
                return;
            }
            if (pos <= mid) dfs(dfs, t[id].ls, l, mid);
            else dfs(dfs, t[id].rs, mid + 1, r);
            up(id);
        };
        dfs(dfs, rt, 0, n - 1);
        return rt;
    }
    //on a single version
    Info rangeAsk(int rt, int ql, int qr) {
        Info res{};
        auto dfs = [&](auto &dfs, int id, int l, int r) -> void {
            if (id == 0 || qr < l || r < ql) return;
            if (ql <= l && r <= qr) {
                res = res + t[id].info;
                return;
            }
            dfs(dfs, t[id].ls, l, mid);
            dfs(dfs, t[id].rs, mid + 1, r);
        };
        dfs(dfs, rt, 0, n - 1);
        return res;
    }
    // First index where the prefix difference reaches k, or n if none.
    int lower_bound(int rt_l, int rt_r, Info k) {
        Info sum{};
        auto dfs = [&](auto &dfs, int x, int y, int l, int r) -> int {
            if (l == r) {
                return sum + t[y].info - t[x].info >= k ? l : l + 1;
            }
            int lx = t[x].ls, rx = t[x].rs;
            int ly = t[y].ls, ry = t[y].rs;
            Info s = t[ly].info - t[lx].info;
            if (sum + s >= k) {
                return dfs(dfs, lx, ly, l, mid);
            } else {
                sum = sum + s;
                return dfs(dfs, rx, ry, mid + 1, r);
            }
        };
        return dfs(dfs, rt_l, rt_r, 0, n - 1);
    }
#undef mid
};
