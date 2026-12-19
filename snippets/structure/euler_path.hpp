#ifndef CPG_EULER_PATH
#define CPG_EULER_PATH
#include <algorithm>
#include <cassert>
#include <optional>
#include <utility>
#include <vector>
namespace cp {
// Hierholzer. Choose an endpoint automatically unless a start vertex is supplied.
template <bool Directed = false> struct EulerPath {
    static constexpr bool directed_only = Directed;
    struct Result {
        std::vector<int> vertices, ids;
    };
    int n;
    std::vector<std::pair<int, int>> edges;
    void reset(int vertices) { *this = EulerPath(vertices); }
    explicit EulerPath(int n) : n(n) { assert(n > 0); }
    void arc(int u, int v)
        requires Directed
    {
        add(u, v);
    }
    void add(int u, int v) { edges.emplace_back(u, v); }
    std::optional<Result> work(int s = -1) const {
        std::vector<std::vector<std::pair<int, int>>> g(n);
        std::vector<int> deg(n);
        for (int i = 0; i < (int)edges.size(); i++) {
            auto [u, v] = edges[i];
            g[u].emplace_back(v, i);
            ++deg[u];
            if (Directed)
                --deg[v];
            else {
                ++deg[v];
                g[v].emplace_back(u, i);
            }
        }
        int start = -1, ends = 0;
        for (int u = 0; u < n; u++) {
            if (Directed) {
                if (deg[u] < -1 || deg[u] > 1) return std::nullopt;
                if (deg[u] == 1) start = u;
                ends += deg[u] != 0;
            } else if (deg[u] % 2) {
                if (start < 0 || s == u) start = u;
                ++ends;
            }
        }
        if (ends != 0 && ends != 2) return std::nullopt;
        if (start >= 0 && s >= 0 && s != start) return std::nullopt;
        if (s < 0) s = start >= 0 ? start : edges.empty() ? 0 : edges.front().first;
        std::vector<std::pair<int, int>> st{{s, -1}};
        std::vector<bool> used(edges.size());
        Result a;
        while (!st.empty()) {
            auto [u, i] = st.back();
            if (g[u].empty()) {
                a.vertices.push_back(u);
                if (i >= 0) a.ids.push_back(i);
                st.pop_back();
            } else {
                auto [v, j] = g[u].back();
                g[u].pop_back();
                if (!used[j]) {
                    used[j] = true;
                    st.emplace_back(v, j);
                }
            }
        }
        if (a.ids.size() != edges.size()) return std::nullopt;
        std::reverse(a.vertices.begin(), a.vertices.end());
        std::reverse(a.ids.begin(), a.ids.end());
        return a;
    }
};
} // namespace cp
#endif
