/**
 * Author: Boboge adapted from Yuhao Yao
 * Date: 22-10-30
 * Description: General Suffix Automaton of a given Trie $T$. (Using map to store sons makes it 2$\sim$3 times slower but it should be fine in most cases. If $T$ is of size > $10^6$, then you should think of using int[] instead of map.)
 *  $len$ is the length of the longest substring corresponding to the state. 
 *  $fa$ is the father in the reversed prefix tree. Note that fa[i] < i doesn't hold.
 *  $occ$ should be set manually when building Trie $T$.
 *  root is 0.
 * Usage: GSAM sam(T); // $T$ should be vector<GSAM::node>.
 * Time: O(|T|).
 * Status: tested on https://www.luogu.com.cn/problem/P6139, https://nanti.jisuanke.com/t/42551, https://codeforces.com/contest/316/problem/G3.
 */
struct node {
    array<int, 26> nxt;
    int fa, len; // keep fa = -1 and len = 0 initially.
    int occ; // should be assigned when building the trie.
    node() {
        fa = -1;
        len = occ = 0;
        nxt.fill(-1);
    }
};
struct GSAM {
    vector<node> t;
    GSAM(vector<node> &trie) {
        swap(t, trie); //breaks the trie
        auto ins = [&](int u, int c) {
            int last = t[u].nxt[c];
            t[last].len = t[u].len + 1;
            u = t[u].fa;
            while (u != -1 && t[u].nxt[c] == -1) {
                t[u].nxt[c] = last;
                u = t[u].fa;
            }
            if (u == -1) t[last].fa = 0;
            else {
                int p = t[u].nxt[c];
                if (t[p].len == t[u].len + 1) t[last].fa = p;
                else { // clone a node np from node p.
                    t.emplace_back();
                    int np = sz(t) - 1;
                    rep(i, 0, 25) {
                        if (t[p].nxt[i] == -1) continue;
                        int v = t[p].nxt[i];
                        if (t[v].len > 0) {
                            t[np].nxt[i] = v;
                        }
                    }
                    t[np].fa = t[p].fa;
                    t[np].len = t[u].len + 1;
                    t[last].fa = t[p].fa = np;
                    while (u != -1 && t[u].nxt[c] == p) {
                        t[u].nxt[c] = np;
                        u = t[u].fa;
                    }
                }
            }
        };
        vi que{0};
        rep(ind, 0, sz(que) - 1) {
            int u = que[ind];
            vi cs;
            rep(c, 0, 25) {
                int v = t[u].nxt[c];
                if (v == -1) continue;
                cs.push_back(c);
                que.push_back(v);
            }
            for (auto c: cs) ins(u, c);
        }
    }
};