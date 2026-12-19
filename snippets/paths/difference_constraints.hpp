#ifndef CPG_DIFFERENCE_CONSTRAINTS
#define CPG_DIFFERENCE_CONSTRAINTS
#include <algorithm>
#include <cassert>
#include <vector>
namespace cp {
// x[v]-x[u] <= w. All vertices start reachable from a virtual source.
struct DifferenceConstraints {
    static constexpr bool directed_only = true;
    struct Edge {
        int u, v;
        long long w;
    };
    int n;
    std::vector<Edge> edges;
    std::vector<__int128> x;
    std::vector<int> cycle;
    void reset(int vertices) { *this = DifferenceConstraints(vertices); }
    explicit DifferenceConstraints(int n) : n(n) {}
    int arc(int u, int v, long long w) { return add(u, v, w); }
    int add(int u, int v, long long w) {
        edges.push_back({u, v, w});
        return (int)edges.size() - 1;
    }
    bool work() {
        x.assign(n, 0);
        cycle.clear();
        if (!n) return true;
        std::vector<int> prev(n, -1);
        int last = -1;
        for (int round = 0; round < n; round++) {
            last = -1;
            for (int i = 0; i < (int)edges.size(); i++) {
                auto [u, v, w] = edges[i];
                if (x[v] > x[u] + w) {
                    x[v] = x[u] + w;
                    prev[v] = i;
                    last = v;
                }
            }
            if (last < 0) return true;
        }
        for (int i = 0; i < n; i++) last = edges[prev[last]].u;
        int u = last;
        do {
            cycle.push_back(prev[u]);
            u = edges[prev[u]].u;
        } while (u != last);
        std::reverse(cycle.begin(), cycle.end());
        return false;
    }
};
} // namespace cp
#endif
