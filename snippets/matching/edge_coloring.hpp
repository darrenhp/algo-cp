#ifndef CPG_EI_GRAPH_OTHERS_BIPARTITE_GRAPH_EDGE_COLORING_HPP
#define CPG_EI_GRAPH_OTHERS_BIPARTITE_GRAPH_EDGE_COLORING_HPP
// Adapted from ei1333/library/graph/others/bipartite-graph-edge-coloring.hpp (Unlicense)
#ifndef CPG_HOPCROFT_KARP
#define CPG_HOPCROFT_KARP
#include <algorithm>
#include <utility>
#include <vector>

namespace cp::detail {
// left and right can alias when the partitions use disjoint vertex numbers.
// Keep a valid initial matching. On exit d marks alternating reachability.
inline int hopcroft_karp(const std::vector<std::vector<int>> &g, std::vector<int> &left,
                         std::vector<int> &right, std::vector<int> &d,
                         const std::vector<int> &color = {}) {
    int n = g.size(), size = 0;
    std::vector<int> roots, q, next(n), path;
    for (int u = 0; u < n; u++) if (color.empty() || !color[u]) {
        roots.push_back(u);
        size += left[u] >= 0;
    }
    for (;;) {
        q.clear();
        d.assign(n, -1);
        for (int u : roots) if (left[u] < 0) {
            q.push_back(u);
            d[u] = 0;
        }
        int last = n;
        for (int i = 0; i < (int)q.size() && d[q[i]] <= last; i++) {
            int u = q[i];
            for (int v : g[u]) {
                int w = right[v];
                if (w < 0)
                    last = d[u];
                else if (d[w] < 0) {
                    d[w] = d[u] + 1;
                    q.push_back(w);
                }
            }
        }
        if (last == n) return size;
        std::fill(next.begin(), next.end(), 0);
        for (int s : roots) if (left[s] < 0) {
            path = {s};
            while (!path.empty()) {
                int u = path.back();
                if (next[u] == (int)g[u].size()) {
                    d[u] = -1;
                    path.pop_back();
                    continue;
                }
                int v = g[u][next[u]++], w = right[v];
                if (w >= 0) {
                    if (d[u] < last && d[w] == d[u] + 1) path.push_back(w);
                    continue;
                }
                if (d[u] != last) continue;
                // The previous match of each left vertex leads back to its parent.
                for (auto it = path.rbegin(); it != path.rend(); ++it) {
                    right[v] = *it;
                    std::swap(left[*it], v);
                    d[*it] = -1;
                }
                ++size;
                break;
            }
        }
    }
}
} // namespace cp::detail
#endif
#ifndef CPG_EI_STRUCTURE_UNION_FIND_UNION_FIND_HPP
#define CPG_EI_STRUCTURE_UNION_FIND_UNION_FIND_HPP
// Adapted from ei1333/library/structure/union-find/union-find.hpp (Unlicense)
#include <cstddef>
namespace cp {
struct UnionFind {
    std::vector<int> data;

    UnionFind() = default;

    explicit UnionFind(std::size_t sz) : data(sz, -1) {}

    bool unite(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) return false;
        if (data[x] > data[y]) std::swap(x, y);
        data[x] += data[y];
        data[y] = x;
        return true;
    }

    int find(int k) {
        if (data[k] < 0) return (k);
        return data[k] = find(data[k]);
    }

    int size(int k) { return -data[find(k)]; }

    bool same(int x, int y) { return find(x) == find(y); }

    std::vector<std::vector<int>> groups() {
        int n = (int)data.size();
        std::vector<std::vector<int>> ret(n);
        for (int i = 0; i < n; i++) {
            ret[find(i)].emplace_back(i);
        }
        ret.erase(std::remove_if(ret.begin(), ret.end(),
                                 [&](const std::vector<int> &v) { return v.empty(); }),
                  ret.end());
        return ret;
    }
};
} // namespace cp
#endif
#ifndef CPG_GRAPH_EULERIAN_TRAIL_HPP
#define CPG_GRAPH_EULERIAN_TRAIL_HPP
// hitonanode/cplib-cpp/graph/eulerian_trail.hpp
#include <cassert>

// CUT begin
// This implementation is based on https://ei1333.github.io/library/graph/others/eulerian-trail.cpp
namespace cp {
template <bool directed> struct EulerianTrail {
    using Vertex = int;
    using Edge = int;
    int M;
    std::vector<int> deg;
    std::vector<std::pair<Vertex, Vertex>> edges;
    std::vector<std::vector<std::pair<Vertex, Edge>>> to;
    std::vector<int> used_vertex, used_edge;
    EulerianTrail(int V = 0) : M(0), deg(V, 0), to(V), used_vertex(V) {}
    void arc(int u, int v)
        requires directed
    {
        add_edge(u, v);
    }
    void add(int u, int v)
        requires(!directed)
    {
        add_edge(u, v);
    }
    void reset(int n) { *this = EulerianTrail(n); }
    auto work() { return solve(); }
    std::vector<int> cursor;
    void add_edge(Vertex a, Vertex b) {
        to[a].emplace_back(b, M);
        if (directed) {
            deg[a]++;
            deg[b]--;
        } else {
            to[b].emplace_back(a, M);
            deg[a]++;
            deg[b]++;
        }
        edges.emplace_back(a, b);
        M++;
        used_edge.push_back(0);
    }

    std::vector<std::vector<Edge>> solve() {
        if (directed) {
            if (std::count_if(deg.begin(), deg.end(), [](int x) { return x != 0; })) return {};
        } else {
            if (std::count_if(deg.begin(), deg.end(), [](int x) { return (x & 1) != 0; }))
                return {};
        }
        used_vertex.assign(to.size(), 0);
        used_edge.assign(M, 0);
        cursor.resize(to.size());
        for (int u = 0; u < (int)to.size(); ++u) cursor[u] = to[u].size();
        std::vector<std::vector<Edge>> ret;
        for (int i = 0; i < int(to.size()); i++) {
            if (to[i].empty() or used_vertex[i]) continue;
            ret.emplace_back(go(i));
        }
        return ret;
    }

    std::vector<Edge> go(Vertex s) {
        std::vector<std::pair<Vertex, Edge>> st;
        std::vector<Edge> ord;
        st.emplace_back(s, -1);
        while (!st.empty()) {
            Vertex now = st.back().first;
            used_vertex[now] = true;
            if (!cursor[now]) {
                ord.emplace_back(st.back().second);
                st.pop_back();
            } else {
                auto e = to[now][--cursor[now]];
                if (used_edge[e.second]) continue;
                used_edge[e.second] = true;
                st.emplace_back(e);
            }
        }
        ord.pop_back();
        std::reverse(ord.begin(), ord.end());
        return ord;
    }
};
} // namespace cp
#endif

/*
MIT License

Copyright (c) 2019 Ryotaro Sato

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/
#include <functional>
#include <iterator>
#include <numeric>
#include <queue>
#include <valarray>
namespace cp {
/**
 * @brief Bipartite AdjGraph Edge Coloring(二部グラフの辺彩色)
 *
 * @see https://ei1333.hateblo.jp/entry/2020/08/25/015955
 */
struct BipartiteEdgeColoring {
  private:
    std::vector<std::vector<int>> ans;
    std::vector<int> A, B;
    int L, R;

    struct RegularGraph {
        int k{}, n{};
        std::vector<int> A, B;
    };
    RegularGraph g;

    static UnionFind contract(std::valarray<int> &deg, int k) {
        using pi = std::pair<int, int>;
        std::priority_queue<pi, std::vector<pi>, std::greater<>> que;
        for (int i = 0; i < (int)deg.size(); i++) {
            que.emplace(deg[i], i);
        }
        UnionFind uf(deg.size());
        while (que.size() > 1) {
            auto p = que.top();
            que.pop();
            auto q = que.top();
            que.pop();
            if (p.first + q.first > k) break;
            p.first += q.first;
            uf.unite(p.second, q.second);
            que.emplace(p);
        }
        return uf;
    }

    RegularGraph build_k_regular_graph() {
        std::valarray<int> deg[2];
        deg[0] = std::valarray<int>(L);
        deg[1] = std::valarray<int>(R);
        for (auto &p : A) deg[0][p]++;
        for (auto &p : B) deg[1][p]++;

        int k = std::max(deg[0].max(), deg[1].max());

        /* step 1 */
        UnionFind uf[2];
        uf[0] = contract(deg[0], k);
        uf[1] = contract(deg[1], k);

        std::vector<int> id[2];
        int ptr[] = {0, 0};
        id[0] = std::vector<int>(L);
        id[1] = std::vector<int>(R);
        for (int i = 0; i < L; i++) if (uf[0].find(i) == i) id[0][i] = ptr[0]++;
        for (int i = 0; i < R; i++) if (uf[1].find(i) == i) id[1][i] = ptr[1]++;

        /* step 2 */
        int N = std::max(ptr[0], ptr[1]);
        deg[0] = std::valarray<int>(N);
        deg[1] = std::valarray<int>(N);

        /* step 3 */
        std::vector<int> C, D;
        C.reserve(N * k);
        D.reserve(N * k);
        for (int i = 0; i < (int)A.size(); i++) {
            int u = id[0][uf[0].find(A[i])];
            int v = id[1][uf[1].find(B[i])];
            C.emplace_back(u);
            D.emplace_back(v);
            deg[0][u]++;
            deg[1][v]++;
        }
        int j = 0;
        for (int i = 0; i < N; i++) {
            while (deg[0][i] < k) {
                while (deg[1][j] == k) ++j;
                C.emplace_back(i);
                D.emplace_back(j);
                ++deg[0][i];
                ++deg[1][j];
            }
        }

        return {k, N, C, D};
    }

    void rec(const std::vector<int> &ord, int k) {
        if (k == 0) {
            return;
        } else if (k == 1) {
            ans.emplace_back(ord);
            return;
        } else if ((k & 1) == 0) {
            EulerianTrail<false> trail(2 * g.n);
            for (int id : ord) trail.add(g.A[id], g.n + g.B[id]);
            std::vector<int> half[2];
            for (const auto &cycle : trail.work())
                for (int i = 0; i < (int)cycle.size(); i++) half[i & 1].push_back(ord[cycle[i]]);
            rec(half[0], k / 2);
            rec(half[1], k / 2);
        } else {
            std::vector<std::vector<int>> adj(g.n);
            for (int id : ord) adj[g.A[id]].push_back(g.B[id]);
            std::vector<int> left(g.n, -1), right(g.n, -1), dist, rest;
            detail::hopcroft_karp(adj, left, right, dist);
            ans.emplace_back();
            for (int id : ord) {
                int u = g.A[id];
                if (left[u] == g.B[id]) {
                    left[u] = -1;
                    ans.back().push_back(id);
                } else
                    rest.push_back(id);
            }
            rec(rest, k - 1);
        }
    }

  public:
    void reset() { *this = BipartiteEdgeColoring(); }
    explicit BipartiteEdgeColoring() : L(0), R(0) {}

    int add(int u, int v) {
        add_edge(u, v);
        return int(A.size()) - 1;
    }
    void add_edge(int a, int b) {
        A.emplace_back(a);
        B.emplace_back(b);
        L = std::max(L, a + 1);
        R = std::max(R, b + 1);
    }

    auto work() { return build(); }
    // Color of each input edge, numbered from zero.
    std::vector<int> colors() {
        auto groups = work();
        std::vector<int> result(A.size());
        for (int i = 0; i < (int)groups.size(); i++)
            for (int id : groups[i]) result[id] = i;
        return result;
    }
    std::vector<std::vector<int>> build() {
        ans.clear();
        if (A.empty()) return {};
        g = build_k_regular_graph();
        std::vector<int> ord(g.A.size());
        std::iota(ord.begin(), ord.end(), 0);
        rec(ord, g.k);
        std::vector<std::vector<int>> res;
        for (int i = 0; i < (int)ans.size(); i++) {
            res.emplace_back();
            for (auto &j : ans[i]) if (j < (int)A.size()) res.back().emplace_back(j);
        }
        return res;
    }
};
} // namespace cp
#endif
