#ifndef CPG_EI_STRUCTURE_UNION_FIND_UNION_FIND_HPP
#define CPG_EI_STRUCTURE_UNION_FIND_UNION_FIND_HPP
// Adapted from ei1333/library/structure/union-find/union-find.hpp (Unlicense)
#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>
namespace cp {
struct UnionFind {
    std::vector<int> data;

    UnionFind() = default;

    explicit UnionFind(std::size_t sz) : data(sz, -1) {}

    bool unite(int x, int y) {
        x = find(x), y = find(y);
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
#ifndef CPG_EI_GRAPH_FLOW_BIPARTITE_FLOW_HPP
#define CPG_EI_GRAPH_FLOW_BIPARTITE_FLOW_HPP
// Adapted from ei1333/library/graph/flow/bipartite-flow.hpp (Unlicense)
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
        for (int u : roots) if (left[u] < 0) q.push_back(u), d[u] = 0;
        int last = n;
        for (int i = 0; i < (int)q.size() && d[q[i]] <= last; i++) {
            int u = q[i];
            for (int v : g[u]) {
                int w = right[v];
                if (w < 0)
                    last = d[u];
                else if (d[w] < 0)
                    d[w] = d[u] + 1, q.push_back(w);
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
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iterator>
#include <queue>
#include <utility>
#include <vector>
namespace cp {
struct BipartiteFlow {
    std::size_t n, m;
    std::vector<std::vector<int>> g, rg;
    std::vector<int> match_l, match_r, dist;
    bool matched;
    int cardinality = 0;

  public:
    explicit BipartiteFlow(std::size_t n, std::size_t m)
        : n(n), m(m), g(n), rg(m), match_l(n, -1), match_r(m, -1), matched(false) {}

    void add(int u, int v) { add_edge(u, v); }
    void add_edge(int u, int v) {
        matched = false;
        g[u].push_back(v);
        rg[v].emplace_back(u);
    }

    void reset(int left, int right) { *this = BipartiteFlow(left, right); }
    auto work() { return max_matching(); }
    int matching_size() {
        if (!matched) cardinality = detail::hopcroft_karp(g, match_l, match_r, dist);
        matched = true;
        return cardinality;
    }
    std::vector<std::pair<int, int>> max_matching() {
        matching_size();
        return pairs();
    }
    // Endpoints retain the two independent input index spaces.
    std::vector<std::pair<int, int>> pairs() const {
        std::vector<std::pair<int, int>> ret;
        for (int i = 0; i < (int)n; i++) {
            if (match_l[i] >= 0) ret.emplace_back(i, match_l[i]);
        }
        return ret;
    }

    /* http://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=3198 */
    bool erase_edge(int a, int b) {
        auto it = std::find(g[a].begin(), g[a].end(), b);
        if (it == g[a].end()) return false;
        matched = false;
        if (match_l[a] == b) match_l[a] = match_r[b] = -1;
        g[a].erase(it);
        rg[b].erase(std::find(rg[b].begin(), rg[b].end(), a));
        return true;
    }

    /* http://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=0334 */
    std::vector<std::pair<int, int>> lex_max_matching() {
        int matching_size = this->matching_size();
        int dummy_size = (int)n - matching_size;
        BipartiteFlow aux(n, m + dummy_size);
        for (int i = 0; i < (int)n; i++) {
            for (auto &j : g[i]) aux.add_edge(i, j);
            for (int j = 0; j < dummy_size; j++) aux.add_edge(i, m + j);
        }
        auto es = aux.lex_left_perfect_matching();
        std::vector<std::pair<int, int>> ret;
        for (auto &[a, b] : es) {
            if (b < (int)m) ret.emplace_back(a, b);
        }
        return ret;
    }

    using Sides = std::pair<std::vector<int>, std::vector<int>>;
    // If not left-perfect, X and N(X) certify Hall deficiency. Otherwise both are empty.
    Sides hall_witness() {
        matching_size();
        Sides ans;
        for (int i = 0; i < (int)n; i++) if (dist[i] >= 0) ans.first.push_back(i);
        for (int j = 0; j < (int)m; j++)
            if (match_r[j] >= 0 && dist[match_r[j]] >= 0) ans.second.push_back(j);
        return ans;
    }
    Sides cover() {
        matching_size();
        Sides ans;
        for (int i = 0; i < (int)n; i++) if (dist[i] < 0) ans.first.push_back(i);
        for (int j = 0; j < (int)m; j++)
            if (match_r[j] >= 0 && dist[match_r[j]] >= 0) ans.second.push_back(j);
        return ans;
    }
    std::vector<int> min_vertex_cover() {
        auto [a, b] = cover();
        for (int v : b) a.push_back(n + v);
        return a;
    }

    /* https://atcoder.jp/contests/utpc2013/tasks/utpc2013_11 */
    std::vector<int> lex_min_vertex_cover(const std::vector<int> &ord) {
        assert(ord.size() == n + m);
        auto res = build_risidual_graph();
        std::vector<std::vector<int>> r_res(n + m + 2);
        for (int i = 0; i < (int)(n + m + 2); i++) {
            for (auto &j : res[i]) r_res[j].emplace_back(i);
        }
        std::queue<int> que;
        std::vector<int> visited(n + m + 2, -1);
        auto expand_left = [&](int t) {
            if (visited[t] != -1) return;
            que.emplace(t);
            visited[t] = 1;
            while (!que.empty()) {
                int idx = que.front();
                que.pop();
                for (auto &to : r_res[idx]) {
                    if (visited[to] != -1) continue;
                    visited[to] = 1;
                    que.emplace(to);
                }
            }
        };
        auto expand_right = [&](int t) {
            if (visited[t] != -1) return;
            que.emplace(t);
            visited[t] = 0;
            while (!que.empty()) {
                int idx = que.front();
                que.pop();
                for (auto &to : res[idx]) {
                    if (visited[to] != -1) continue;
                    visited[to] = 0;
                    que.emplace(to);
                }
            }
        };
        expand_right(n + m);
        expand_left(n + m + 1);
        std::vector<int> ret;
        for (auto &t : ord) {
            if (t < (int)n) {
                expand_left(t);
                if (visited[t] & 1) ret.emplace_back(t);
            } else {
                expand_right(t);
                if (~visited[t] & 1) ret.emplace_back(t);
            }
        }
        return ret;
    }

    std::vector<int> max_independent_set() {
        auto [a, b] = hall_witness();
        for (int v = 0; v < (int)m; v++)
            if (match_r[v] < 0 || dist[match_r[v]] < 0) a.push_back(n + v);
        return a;
    }

    std::vector<std::pair<int, int>> min_edge_cover() {
        auto es = max_matching();
        for (int i = 0; i < (int)n; i++) if (match_l[i] < 0) {
            if (g[i].empty()) return {};
            es.emplace_back(i, g[i][0]);
        }
        for (int i = 0; i < (int)m; i++) if (match_r[i] < 0) {
            if (rg[i].empty()) return {};
            es.emplace_back(rg[i][0], i);
        }
        return es;
    }

    // left: [0,n), right: [n,n+m), S: n+m, T: n+m+1
    std::vector<std::vector<int>> build_risidual_graph() {
        matching_size();
        const std::size_t S = n + m;
        const std::size_t T = n + m + 1;
        std::vector<std::vector<int>> ris(n + m + 2);
        for (int i = 0; i < (int)n; i++) {
            if (match_l[i] == -1)
                ris[S].emplace_back(i);
            else
                ris[i].emplace_back(S);
        }
        for (int i = 0; i < (int)m; i++) {
            if (match_r[i] == -1)
                ris[i + n].emplace_back(T);
            else
                ris[T].emplace_back(i + n);
        }
        for (int i = 0; i < (int)n; i++) {
            for (auto &j : g[i]) {
                if (match_l[i] == j)
                    ris[j + n].emplace_back(i);
                else
                    ris[i].emplace_back(j + n);
            }
        }
        return ris;
    }

  private:
    std::vector<std::pair<int, int>> lex_left_perfect_matching() {
        auto es = max_matching();
        assert(es.size() == n);
        for (auto &vs : g) std::sort(std::begin(vs), std::end(vs));
        std::vector<int> seen(n, -1), next(n), path;
        for (int i = 0; i < (int)n; i++) {
            match_r[match_l[i]] = -1;
            match_l[i] = -1;
            path = {i};
            seen[i] = i;
            next[i] = 0;
            while (!path.empty()) {
                int u = path.back();
                if (next[u] == (int)g[u].size()) {
                    path.pop_back();
                    continue;
                }
                int v = g[u][next[u]++], w = match_r[v];
                if (w < 0) {
                    for (auto it = path.rbegin(); it != path.rend(); ++it) {
                        match_r[v] = *it;
                        std::swap(match_l[*it], v);
                    }
                    break;
                }
                if (w > i && seen[w] != i) seen[w] = i, next[w] = 0, path.push_back(w);
            }
        }
        return pairs();
    }
};
} // namespace cp
#endif
#include <cassert>
#ifndef CPG_EI_GRAPH_OTHERS_EULERIAN_TRAIL_HPP
#define CPG_EI_GRAPH_OTHERS_EULERIAN_TRAIL_HPP
// Adapted from ei1333/library/graph/others/eulerian-trail.hpp (Unlicense)
#include <algorithm>
#include <cstdlib>
#include <iterator>
#include <stack>
#include <utility>
#include <vector>
namespace cp {
/**
 * @brief Eulerian Trail(オイラー路)
 *
 */
template <bool directed> struct ColoringEulerTrail {
    std::vector<std::vector<std::pair<int, int>>> g;
    std::vector<std::pair<int, int>> es;
    int M;
    std::vector<int> used_vertex, used_edge, deg;

    explicit ColoringEulerTrail(int V) : g(V), M(0), used_vertex(V), deg(V) {}

    void add_edge(int a, int b) {
        es.emplace_back(a, b);
        g[a].emplace_back(b, M);
        if (directed) {
            deg[a]++;
            deg[b]--;
        } else {
            g[b].emplace_back(a, M);
            deg[a]++;
            deg[b]++;
        }
        M++;
    }

    std::pair<int, int> get_edge(int idx) const { return es[idx]; }

    std::vector<std::vector<int>> enumerate_eulerian_trail() {
        if (directed) {
            for (auto &p : deg) if (p != 0) return {};
        } else {
            for (auto &p : deg) if (p & 1) return {};
        }
        used_edge.assign(M, 0);
        std::vector<std::vector<int>> ret;
        for (int i = 0; i < (int)g.size(); i++) {
            if (g[i].empty() || used_vertex[i]) continue;
            ret.emplace_back(go(i));
        }
        return ret;
    }

    std::vector<std::vector<int>> enumerate_semi_eulerian_trail() {
        UnionFind uf(g.size());
        for (auto &p : es) uf.unite(p.first, p.second);
        std::vector<std::vector<int>> group(g.size());
        for (int i = 0; i < (int)g.size(); i++) group[uf.find(i)].emplace_back(i);
        std::vector<std::vector<int>> ret;
        used_edge.assign(M, 0);
        for (auto &vs : group) {
            if (vs.empty()) continue;
            int latte = -1, malta = -1;
            if (directed) {
                for (auto &p : vs) {
                    if (std::abs(deg[p]) > 1) {
                        return {};
                    } else if (deg[p] == 1) {
                        if (latte >= 0) return {};
                        latte = p;
                    }
                }
            } else {
                for (auto &p : vs) {
                    if (deg[p] & 1) {
                        if (latte == -1)
                            latte = p;
                        else if (malta == -1)
                            malta = p;
                        else
                            return {};
                    }
                }
            }
            ret.emplace_back(go(latte == -1 ? vs.front() : latte));
            if (ret.back().empty()) ret.pop_back();
        }
        return ret;
    }

    std::vector<int> go(int s) {
        std::stack<std::pair<int, int>> st;
        std::vector<int> ord;
        st.emplace(s, -1);
        while (!st.empty()) {
            int idx = st.top().first;
            used_vertex[idx] = true;
            if (g[idx].empty()) {
                ord.emplace_back(st.top().second);
                st.pop();
            } else {
                auto e = g[idx].back();
                g[idx].pop_back();
                if (used_edge[e.second]) continue;
                used_edge[e.second] = true;
                st.emplace(e);
            }
        }
        ord.pop_back();
        std::reverse(ord.begin(), ord.end());
        return ord;
    }
};
} // namespace cp
#endif
#ifndef CPG_EI_GRAPH_OTHERS_BIPARTITE_GRAPH_EDGE_COLORING_HPP
#define CPG_EI_GRAPH_OTHERS_BIPARTITE_GRAPH_EDGE_COLORING_HPP
// Adapted from ei1333/library/graph/others/bipartite-graph-edge-coloring.hpp (Unlicense)
#include <algorithm>
#include <functional>
#include <iterator>
#include <numeric>
#include <utility>
#include <valarray>
#include <vector>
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
            if (p.first + q.first > k) continue;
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
            ColoringEulerTrail<false> et(g.n + g.n);
            for (auto &p : ord) et.add_edge(g.A[p], g.B[p] + g.n);
            auto paths = et.enumerate_eulerian_trail();
            std::vector<int> path;
            for (auto &ps : paths) {
                for (auto &e : ps) path.emplace_back(ord[e]);
            }
            std::vector<int> beet[2];
            for (int i = 0; i < (int)path.size(); i++) {
                beet[i & 1].emplace_back(path[i]);
            }
            rec(beet[0], k / 2);
            rec(beet[1], k / 2);
        } else {
            BipartiteFlow flow(g.n, g.n);
            for (auto &i : ord) flow.add_edge(g.A[i], g.B[i]);
            flow.max_matching();
            std::vector<int> beet;
            ans.emplace_back();
            for (auto &i : ord) {
                if (flow.match_l[g.A[i]] == g.B[i]) {
                    flow.match_l[g.A[i]] = -1;
                    ans.back().emplace_back(i);
                } else {
                    beet.emplace_back(i);
                }
            }
            rec(beet, k - 1);
        }
    }

  public:
    void reset() { *this = BipartiteEdgeColoring(); }
    explicit BipartiteEdgeColoring() : L(0), R(0) {}

    void add(int u, int v) { add_edge(u, v); }
    void add_edge(int a, int b) {
        A.emplace_back(a);
        B.emplace_back(b);
        L = std::max(L, a + 1);
        R = std::max(R, b + 1);
    }

    auto work() { return build(); }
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
