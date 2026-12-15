/**
 * Author: Boboge adapted from Astra
 * Source: https://qoj.ac/blog/milmon/blog/9836
 * Description: Immediate dominators in a directed graph. $idm[rt]=rt$ and $idm[u]=-1$ for unreachable vertices.
 * Time: O((n+m) \log n).
 * Status: stress-tested against the previous implementation and brute force.
 */
auto domTree(int n, const vector<pii> &es, int rt = 0) {
    vector<vi> g(n), rg(n), bucket(n);
    for (auto [u, v]: es) g[u].push_back(v);
    vi dfn(n, -1), pos, fa(n, rt), mn(n), sdm(n), idm(n, -1), stk{rt};
    while (!stk.empty()) {
        int u = stk.back();
        if (dfn[u] == -1) {
            dfn[u] = sdm[u] = sz(pos);
            mn[u] = u;
            pos.push_back(u);
        }
        if (g[u].empty()) {
            stk.pop_back();
            continue;
        }
        int v = g[u].back();
        g[u].pop_back();
        rg[v].push_back(u); // Only reachable predecessors.
        if (dfn[v] == -1) fa[v] = u, stk.push_back(v);
    }
    revrep(i, 0, sz(pos) - 1) {
        // Minimize sdm on the path up from u while dfn > i.
        auto get = [&](int u) {
            for (int v = u; dfn[fa[v]] > i; v = fa[v]) stk.push_back(v);
            while (!stk.empty()) {
                int x = stk.back(), y = fa[x];
                stk.pop_back();
                if (sdm[mn[y]] < sdm[mn[x]]) mn[x] = mn[y];
                fa[x] = fa[y];
            }
            return mn[u];
        };
        int u = pos[i];
        for (auto v: rg[u]) sdm[u] = min(sdm[u], sdm[get(v)]);
        for (auto v: bucket[i]) idm[v] = get(v);
        bucket[sdm[u]].push_back(u);
    }
    idm[rt] = rt;
    for (auto u: pos) idm[u] = idm[u] == u ? pos[sdm[u]] : idm[idm[u]];
    return idm;
}
