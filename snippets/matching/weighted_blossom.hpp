#ifndef CPG_WEIGHTED_BLOSSOM
#define CPG_WEIGHTED_BLOSSOM
// Adapted from tko919/library/Graph/generalweightedmatching.hpp (CC0 1.0)
#include <algorithm>
#include <cassert>
#include <queue>
#include <utility>
#include <vector>
namespace cp {

// reference: http://www.cs.kent.edu/~dragan/GraphAn/p23-galil.pdf
class GeneralWeightedMatching {
    using ll = long long;
    static constexpr ll INF = 1LL << 60;
    struct E {
        int u, v;
        ll w;
    };
    int n, m, in;
    std::vector<std::vector<E>> G;
    std::vector<int> mate, slack, root, par, isS, used;
    std::vector<std::vector<int>> flower, belong;
    std::vector<ll> dual;
    std::queue<int> que;

    ll dist(const E &e) { return dual[e.u] + dual[e.v] - e.w; }
    void update(int u, int v) {
        if (!slack[v] or dist(G[u][v]) < dist(G[slack[v]][v])) slack[v] = u;
    }
    void recalc(int v) {
        slack[v] = 0;
        for (int i = 1; i < n + 1; ++i)
            if (G[i][v].w and root[i] != v and isS[root[i]] == 1) update(i, v);
    }
    void push(int v) {
        if (v <= n)
            que.push(v);
        else
            for (auto &nxt : flower[v]) push(nxt);
    }
    void set(int v, int rt) {
        root[v] = rt;
        if (v > n)
            for (auto &nxt : flower[v]) set(nxt, rt);
    }
    int findeven(int b, int v) {
        int pos = std::find(flower[b].begin(), flower[b].end(), v) - flower[b].begin();
        if (pos & 1) {
            std::reverse(flower[b].begin() + 1, flower[b].end());
            pos = flower[b].size() - pos;
        }
        return pos;
    }
    void match(int u, int v) {
        mate[u] = G[u][v].v;
        if (u > n) {
            int x = belong[u][G[u][v].u];
            int pos = findeven(u, x);
            for (int i = 0; i < pos; ++i) match(flower[u][i], flower[u][i ^ 1]);
            match(x, v);
            std::rotate(flower[u].begin(), flower[u].begin() + pos, flower[u].end());
        }
    }
    void link(int u, int v) {
        for (;;) {
            int nv = root[mate[u]];
            match(u, v);
            if (!nv) break;
            v = nv;
            u = root[par[nv]];
            match(v, u);
        }
    }
    void make(int u, int v, int lca) {
        int id = n + 1;
        while (id <= m and root[id]) id++;
        if (id > m) m++;
        flower[id].clear();
        for (int i = 1; i < m + 1; ++i) G[id][i].w = G[i][id].w = 0;
        for (int i = 1; i < n + 1; ++i) belong[id][i] = 0;
        isS[id] = 1;
        dual[id] = 0;
        mate[id] = mate[lca];
        while (u != lca) {
            flower[id].push_back(u);
            u = root[mate[u]];
            push(u);
            flower[id].push_back(u);
            u = root[par[u]];
        }
        flower[id].push_back(lca);
        std::reverse(flower[id].begin(), flower[id].end());
        while (v != lca) {
            flower[id].push_back(v);
            v = root[mate[v]];
            push(v);
            flower[id].push_back(v);
            v = root[par[v]];
        }
        set(id, id);
        for (auto &c : flower[id]) {
            for (int i = 1; i < m + 1; ++i) if (!G[id][i].w or dist(G[c][i]) < dist(G[id][i])) {
                G[id][i] = G[c][i];
                G[i][id] = G[i][c];
            }
            for (int i = 1; i < n + 1; ++i) if (belong[c][i]) belong[id][i] = c;
        }
        recalc(id);
    }
    void expand(int b) {
        for (auto &c : flower[b]) set(c, c);
        int x = belong[b][G[b][par[b]].u];
        isS[x] = 2;
        par[x] = par[b];
        int pos = findeven(b, x);
        for (int i = 0; i < pos; i += 2) {
            int T = flower[b][i], S = flower[b][i + 1];
            isS[S] = 1;
            isS[T] = 2;
            par[T] = G[S][T].u;
            slack[S] = slack[T] = 0;
            push(S);
        }
        for (int i = pos + 1; i < (int)flower[b].size(); ++i) {
            isS[flower[b][i]] = 0;
            recalc(flower[b][i]);
        }
        flower[b].clear();
        root[b] = 0;
    }
    bool path(const E &e) {
        int u = root[e.u], v = root[e.v];
        if (!isS[v]) {
            par[v] = e.u;
            isS[v] = 2;
            int nu = root[mate[v]];
            slack[v] = slack[nu] = 0;
            isS[nu] = 1;
            push(nu);
        } else if (isS[v] == 1) {
            int lca = 0, bu = u, bv = v;
            in++;
            while (bu) {
                used[bu] = in;
                bu = root[mate[bu]];
                if (bu) bu = root[par[bu]];
            }
            while (bv) {
                if (used[bv] == in) {
                    lca = bv;
                    break;
                }
                bv = root[mate[bv]];
                if (bv) bv = root[par[bv]];
            }
            if (lca)
                make(u, v, lca);
            else {
                link(u, v);
                link(v, u);
                return true;
            }
        }
        return false;
    }
    bool augment() {
        isS = slack = par = std::vector<int>((n * 2 + 1));
        que = std::queue<int>();
        for (int i = 1; i < m + 1; ++i) if (root[i] == i and !mate[i]) {
            isS[i] = 1;
            push(i);
        }
        if (que.empty()) return false;
        for (;;) {
            while (!que.empty()) {
                int v = que.front();
                que.pop();
                for (int i = 1; i < n + 1; ++i) if (G[v][i].w and root[i] != root[v]) {
                    if (!dist(G[v][i])) {
                        if (path(G[v][i])) return true;
                    } else if (isS[root[i]] != 2)
                        update(v, root[i]);
                }
            }
            ll delta = INF;
            for (int i = n + 1; i < m + 1; ++i)
                if (root[i] == i and isS[i] == 2) delta = std::min(delta, dual[i] / 2);
            for (int i = 1; i < m + 1; ++i) if (root[i] == i and slack[i] and isS[i] != 2) {
                if (!isS[i])
                    delta = std::min(delta, dist(G[slack[i]][i]));
                else
                    delta = std::min(delta, dist(G[slack[i]][i]) / 2);
            }
            for (int i = 1; i < n + 1; ++i) {
                if (isS[root[i]] == 1) {
                    dual[i] -= delta;
                    if (dual[i] <= 0) return false;
                } else if (isS[root[i]] == 2)
                    dual[i] += delta;
            }
            for (int i = n + 1; i < m + 1; ++i) if (root[i] == i and isS[i]) {
                if (isS[i] == 1)
                    dual[i] += delta * 2;
                else
                    dual[i] -= delta * 2;
            }
            for (int i = 1; i < m + 1; ++i) if (root[i] == i and slack[i] and root[slack[i]] != i) {
                if (dist(G[slack[i]][i]) == 0 and path(G[slack[i]][i])) return true;
            }
            for (int i = n + 1; i < m + 1; ++i)
                if (root[i] == i and isS[i] == 2 and dual[i] == 0) expand(i);
        }
    }

  public:
    GeneralWeightedMatching(int _n)
        : n(_n), m(n), in(0), G((n * 2 + 1), std::vector<E>((n * 2 + 1))), mate((n * 2 + 1)),
          root((n * 2 + 1)), used((n * 2 + 1)), flower((n * 2 + 1)),
          belong((n * 2 + 1), std::vector<int>((n * 2 + 1))), dual((n * 2 + 1)) {
        for (int i = 0; i < n + 1; ++i) {
            root[i] = i;
            belong[i][i] = i;
            if (i) dual[i] = INF;
            for (int j = 0; j < n + 1; ++j) G[i][j] = E{i, j, 0};
        }
    }
    void add(int u, int v, ll w) { add_edge(u, v, w); }
    void add_edge(int u, int v, ll w) {
        if (u == v || w <= 0) return;
        assert(w < INF / 2);
        u++;
        v++;
        G[u][v].w = std::max(G[u][v].w, w * 2);
        G[v][u].w = std::max(G[v][u].w, w * 2);
    }
    void reset(int vertices) { *this = GeneralWeightedMatching(vertices); }
    auto work() { return run(); }
    std::vector<std::pair<int, int>> pairs() const {
        std::vector<std::pair<int, int>> ans;
        for (int i = 1; i <= n; i++) if (i < mate[i]) ans.emplace_back(i - 1, mate[i] - 1);
        return ans;
    }
    std::vector<int> run() {
        // G[1..n][1..n] is the input. Discard only the alternating forest
        // and contracted blossoms, avoiding a second dense matrix.
        m = n;
        in = 0;
        mate.assign(2 * n + 1, 0);
        used.assign(2 * n + 1, 0);
        root.assign(2 * n + 1, 0);
        dual.assign(2 * n + 1, 0);
        for (int i = 1; i <= n; i++) {
            root[i] = i;
            dual[i] = INF;
        }
        while (augment()) {
        }
        std::vector<int> res(n, -1);
        for (int i = 1; i < n + 1; ++i) if (mate[i]) res[i - 1] = mate[i] - 1;
        return res;
    }
};

/**
 * @brief General Weighted Matching
 */
} // namespace cp
#endif
