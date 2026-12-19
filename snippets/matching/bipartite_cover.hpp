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
#include <cassert>
#include <cstddef>
#include <iterator>
#include <queue>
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
                if (w > i && seen[w] != i) {
                    seen[w] = i;
                    next[w] = 0;
                    path.push_back(w);
                }
            }
        }
        return pairs();
    }
};
} // namespace cp
#endif
