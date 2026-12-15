/**
 * Author: Boboge adapted from Yuhao Yao and Astra
 * Source: https://qoj.ac/blog/milmon/blog/9836
 * Description: Maximum matching in a general graph. $match[u]$ is the partner of $u$ or $-1$ if unmatched.
 * Time: O(n^3) for simple graphs.
 * Status: stress-tested against the previous implementation and brute force.
 */
vi Blossom(int n, const vector<pii> &es) {
    vector<vi> g(n);
    for (auto [u, v]: es) {
        g[u].push_back(v);
        g[v].push_back(u);
    }
    vi match(n, -1), l(n), r(n);
    function<void(int, int)> flip = [&](int u, int v) {
        int w = exchange(match[u], v);
        if (w != -1 && match[w] == u) flip(l[u], r[u]), flip(r[u], l[u]);
    };
    auto aug = [&](int s) {
        vi b(n, -1), que{s};
        b[s] = 0;
        rep(i, 0, sz(que) - 1) {
            int u = que[i];
            for (auto v: g[u]) while (b[u] != b[v]) {
                int k = b[v] == -1 ? -1 : max(b[u], b[v]);
                int x = k == -1 ? v : que[k], w = match[x];
                if (w == -1) {
                    flip(u, v);
                    match[v] = u;
                    return;
                }
                if (b[w] != -1) break;
                l[w] = u, r[w] = v;
                b[w] = k == -1 ? sz(que) : b[l[x]];
                que.push_back(w);
                if (k != -1) replace(all(b), k, b[w]);
            }
        }
    };
    rep(i, 0, n - 1) if (match[i] == -1 && !g[i].empty()) aug(i);
    return match;
}
