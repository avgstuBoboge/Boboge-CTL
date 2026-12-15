/**
 * Author: Yuhao Yao
 * Source: Insertion adapted from https://qoj.ac/blog/milmon/blog/9836
 * Date: 22-10-30
 * Description: Suffix automaton rooted at 0. $len$ is the maximum substring length in a state.
 *  $fa$ is the suffix link. Its index may exceed the child's.
 *  Initially $occ$ counts nonempty prefixes ending at each state (0 or 1 for a single string).
 *  Call $calOccurrence$ once after all insertions. It propagates counts along suffix links in
 *  decreasing $len$ order to count all occurrences of nonempty substrings, including overlaps.
 *  For GSAM, reset $p$ to 0 for each string and set $n$ to the maximum string length.
 *  $ReversedPrefixTree$ builds the ordered suffix link tree (single string only).
 *  Its preorder restricted to $at[i]$ lists the reversed prefixes $s[i]\ldots s[0]$ in lexicographic order.
 * Usage: SAM sam(s); // $s$ can be string or vector<int>.
 *  SAM<string> g(""); // GSAM
 *  for (auto s: strs) {
 *      int p = 0;
 *      g.n = max(g.n, sz(s));
 *      for (int c: s) {
 *          p = g.ins(p, c);
 *          g.t[p].occ++;
 *      }
 *  }
 *  g.calOccurrence();
 * Time: O(|s| \log(1+|\Sigma|)) each for map-based construction and $ReversedPrefixTree$, O(n+|t|) for $calOccurrence$.
 * Status: tested on https://ac.nowcoder.com/acm/contest/884/I, https://ac.nowcoder.com/acm/contest/33188/H, https://codeforces.com/gym/101194/problem/F, https://nanti.jisuanke.com/t/A2018, https://darkbzoj.cc/problem/3238, https://nanti.jisuanke.com/t/A1623, https://www.spoj.com/problems/NSUBSTR/en/, https://codeforces.com/contest/235/problem/C.
 */
template<class T>
struct SAM {
    struct node { /// start-hash
        map<int, int> nxt; // change this if it is slow.
        int fa, len;
        int occ, pos; // count and one end position (pos for single string only)
        node(int fa = -1, int len = 0) : fa(fa), len(len) {
            occ = pos = 0;
        }
    };
    T s;
    int n;
    vector<node> t;
    vi at; // state of s[0..i] (single string only)
    int ins(int p, int c) {
        int q = t[p].nxt[c], len = t[p].len + 1;
        if (t[q].len == len) return q;
        int u = sz(t);
        if (q) t.push_back(t[q]);
        else t.emplace_back();
        t[u].len = len;
        t[u].occ = 0;
        while (p != -1 && t[p].nxt[c] == q) {
            t[p].nxt[c] = u;
            p = t[p].fa;
        }
        if (q) t[q].fa = u;
        else t[u].fa = p == -1 ? 0 : ins(p, c);
        return u;
    }
    SAM(const T &s) : s(s), n(sz(s)), t(1), at(n) {
        int last = 0;
        rep(i, 0, n - 1) {
            at[i] = last = ins(last, s[i]);
            t[last].occ = 1;
            t[last].pos = i;
        }
    } /// end-hash
    void calOccurrence() { /// start-hash
        vi sum(n + 1), que(sz(t));
        for (auto &it: t) sum[it.len]++;
        rep(i, 1, n)
            sum[i] += sum[i - 1];
        rep(i, 0, sz(t) - 1)
            que[--sum[t[i].len]] = i;
        reverse(all(que));
        for (auto u: que) if (u != 0) t[t[u].fa].occ += t[u].occ;
    } /// end-hash
    vector<vi> ReversedPrefixTree() { /// start-hash
        vector<vi> g(sz(t));
        rep(u, 1, sz(t) - 1)
            g[t[u].fa].push_back(u);
        rep(u, 0, sz(t) - 1) {
            // First character to the left of the common suffix.
            sort(all(g[u]), [&](int i, int j) {
                return s[t[i].pos - t[u].len] < s[t[j].pos - t[u].len];
            });
        }
        return g;
    } /// end-hash
};
