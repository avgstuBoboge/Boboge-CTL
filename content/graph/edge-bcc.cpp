/**
 * Author: Boboge adapted from Yuhao Yao
 * Date: 23-02-07
 * Description: Compute the Edge-BiConnected Components of graph. Multiple edges and self loops are allowed. Return the size of BCCs and the index of the component each vertex belongs to.
 * Time: O(|V| + |E|).
 * Status: tested on https://www.luogu.com.cn/problem/P8436
 */
auto EdgeBCC(int n, const vector<pii> &es) {
    vi dfn(n, -1), low(n), id(n), mark(sz(es), 0), sta;
    int cnt = 0, bcc = 0;
    vector<vi> g(n);
    rep(i, 0, sz(es) - 1) {
        auto [x, y] = es[i];
        g[x].push_back(i);
        g[y].push_back(i);
    }
    auto dfs = [&](auto &dfs, int u) -> void {
        low[u] = dfn[u] = cnt++;
        sta.push_back(u);
        for (auto ind: g[u])
            if (mark[ind] == 0) {
                mark[ind] = 1;
                auto [x, y] = es[ind];
                int v = u ^ x ^ y;
                if (dfn[v] == -1) {
                    dfs(dfs, v);
                    low[u] = min(low[u], low[v]);
                } else low[u] = min(low[u], dfn[v]);
            }
        if (low[u] == dfn[u]) {
            while (1) {
                int x = sta.back();
                id[x] = bcc;
                sta.pop_back();
                if (x == u) break;
            }
            bcc++;
        }
    };
    rep(i, 0, n - 1) {
        if (dfn[i] == -1) {
            dfs(dfs, i);
        }
    }
    return make_tuple(bcc, id);
}