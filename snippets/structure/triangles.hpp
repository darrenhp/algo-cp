#ifndef CPG_TRIANGLES
#define CPG_TRIANGLES
#include <cassert>
#include <tuple>
#include <utility>
#include <vector>
namespace cp {
// Simple undirected graph. Orient by (degree, id).
struct Triangles {
    int n;
    std::vector<int> deg;
    std::vector<std::pair<int, int>> edges;
    explicit Triangles(int n) : n(n), deg(n) {}
    void add(int u, int v) {
        edges.emplace_back(u, v);
        ++deg[u];
        ++deg[v];
    }
    template <class F> void work(F emit) const {
        std::vector<std::vector<int>> out(n);
        for (auto [u, v] : edges) {
            if (std::tie(deg[u], u) > std::tie(deg[v], v))
                std::swap(u, v);
            out[u].push_back(v);
        }
        std::vector<int> mark(n, -1);
        for (int u = 0; u < n; u++) {
            for (int v : out[u])
                mark[v] = u;
            for (int v : out[u])
                for (int w : out[v])
                    if (mark[w] == u)
                        emit(u, v, w);
        }
    }
};
} // namespace cp
#endif
