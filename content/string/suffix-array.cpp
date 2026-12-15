/**
 * Author: Boboge adapted from Yuhao Yao and Astra
 * Source: https://qoj.ac/blog/milmon/blog/9836
 * Description: SA-IS. For vi, pass the alphabet size $m$ with $s[i] \in [0,m)$.
 *  $str$ is compressed from 1 with $str[n]=0$. $sa[i]$ is the start of the $i$-th smallest suffix.
 *  $rank[sa[i]]=i$, $h[i]$ is the LCP of suffixes starting at $sa[i]$ and $sa[i+1]$.
 * Usage: SA suf(v, m); // vi v, alphabet [0, m)
 * Time: O(n+m).
 * Status: stress-tested against doubling and brute force.
 */
struct SA {
    int n;
    vi str, sa, rank, h;
    vi build(vi s, int m) {
        int n = sz(s), k = 0, last = -1;
        if (n == 1) return {0};
        vi cnt(2 * m + 1), id(n, -1), p, q;
        s[n - 1] = 1; // low bit marks S-type
        revrep(i, 0, n - 2) s[i] = 2 * s[i] + (2 * s[i] < s[i + 1]);
        rep(i, 0, n - 1) {
            cnt[s[i] + 1]++;
            if (i && (s[i] & 1) && !(s[i - 1] & 1))
                id[i] = sz(p), p.push_back(i);
        }
        partial_sum(all(cnt), cnt.begin());
        for (;;) {
            vi a(n, -1), l = cnt, r = cnt;
            for (int x: q.empty() ? p : q) a[l[s[x]]++] = x;
            for (int d: {0, 1}) rep(i, 0, n - 1) {
                int x = a[d ? n - 1 - i : i] - 1;
                if (x >= 0 && (s[x] & 1) == d)
                    a[d ? --r[s[x] + 1] : l[s[x]]++] = x;
            }
            if (!q.empty() || sz(p) == 1) return a;
            vi t(sz(p));
            for (int x: a) if (id[x] != -1) {
                if (last != -1) {
                    int i = x, j = last;
                    while (s[i] == s[j] && (i == x || id[i] == -1)) i++, j++;
                    k += s[i] != s[j];
                }
                t[id[x]] = k, last = x;
            }
            q = build(move(t), k + 1);
            for (int &i: q) i = p[i];
        }
    }
    SA(const vi &s, int m): n(sz(s)), str(n + 1), rank(n), h(max(0, n - 1)) {
        assert(m >= 0);
        vi cnt(m + 1);
        for (int x: s) {
            assert(0 <= x && x < m);
            cnt[x] = 1;
        }
        partial_sum(all(cnt), cnt.begin());
        rep(i, 0, n - 1) str[i] = cnt[s[i]];
        sa = build(str, cnt.back() + 1);
        sa.erase(sa.begin());
        rep(i, 0, n - 1) rank[sa[i]] = i;
        int len = 0;
        rep(i, 0, n - 1) {
            if (len) len--;
            int rk = rank[i];
            if (rk == n - 1) continue;
            while (str[i + len] == str[sa[rk + 1] + len]) len++;
            h[rk] = len;
        }
    }
};
