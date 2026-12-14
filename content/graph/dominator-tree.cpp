/**
 * Author: Boboge
 * Date: 24-11-25
 * Description: Get the Dominator Tree of directed graph $G=(V, E)$. idm[root] = root, and idm[u] = -1 for vertices not reachable from root.
 * Time: O((|V|+|E|) \alpha(|V|,|E|)).
 * Status: tested on https://judge.yosupo.jp/submission/252293.
 */
auto domTree(int n, const vector<pii> &es, int rt = 0) {
    vector g(3, vector<vi>(n));
    for (auto [u, v]: es) {
        g[0][u].push_back(v);
        g[1][v].push_back(u);
    }
    vi dfn(n, -1), pos(n), fth(n, -1), fa(n), mn(n), sdm(n), idm(n, -1);
    iota(all(fa), 0);
    iota(all(mn), 0);
    iota(all(sdm), 0);
    int now = 0;
    auto dfs = [&](auto &dfs, int u) -> void {
        pos[now] = u;
        dfn[u] = now++;
        for (int v: g[0][u]) {
            if (dfn[v] == -1) {
                dfs(dfs, v);
                fth[v] = u;
            }
        }
    };
    auto better = [&](int x, int y) {
        return dfn[sdm[x]] <= dfn[sdm[y]] ? x : y;
    };
    auto eval = [&](int x) {
        int best = mn[x];
        while (x != fa[x]) {
            // mn[x] covers the shortened link, best covers the whole path so far.
            mn[x] = better(mn[x], mn[fa[x]]);
            best = better(best, mn[x]);
            fa[x] = fa[fa[x]];
            x = fa[x];
        }
        return best;
    };
    dfs(dfs, rt);
    revrep(i, 1, now - 1) {
        int u = pos[i], res = 1e9;
        for (int v: g[1][u]) {
            if (dfn[v] == -1) continue;
            if (dfn[v] < dfn[u]) {
                res = min(res, dfn[v]);
            } else {
                res = min(res, dfn[sdm[eval(v)]]);
            }
        }
        sdm[u] = pos[res];
        fa[u] = fth[u];
        g[2][sdm[u]].push_back(u);
        u = fth[u];
        for (int v: g[2][u]) {
            int w = eval(v);
            if (u == sdm[w]) {
                idm[v] = u;
            } else {
                idm[v] = w;
            }
        }
        g[2][u].clear();
    }
    rep(i, 1, now - 1) {
        int u = pos[i];
        if (idm[u] != sdm[u]) {
            idm[u] = idm[idm[u]];
        }
    }
    idm[rt] = rt;
    return idm;
}
