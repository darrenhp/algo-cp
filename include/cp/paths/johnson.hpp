#ifndef CPG_JOHNSON
#define CPG_JOHNSON
#include "../detail/arc_input.hpp"
#include "../detail/dijkstra.hpp"
#include "../detail/path_result.hpp"
#include "difference_constraints.hpp"
namespace cp {
// Reweight once, then query selected rows. All intermediate and final labels are wide.
struct Johnson {
    using W = long long;
    using Wide = __int128;
    static constexpr Wide INF = Wide(1) << 120;
    using Paths = detail::PathResult<Wide, INF>;
    explicit Johnson(int n) : constraints(n), out(n) {}
    void reset(int n) { *this = Johnson(n); }
    int arc(int u, int v, W w = 1) {
        assert(0 <= u && u < constraints.n && 0 <= v && v < constraints.n);
        ready = false;
        constraints.cycle.clear();
        int id = constraints.arc(u, v, w);
        out[u].push_back(id);
        return id;
    }
    void read_arcs(int m, bool weighted = true, int base = 1, std::istream &in = std::cin) {
        detail::read_arcs<W>(*this, m, weighted, base, in);
    }
    bool work() { return ready = constraints.work(); }
    const std::vector<int> &negative_cycle() const { return constraints.cycle; }
    Paths from(int s) const {
        assert(ready);
        const auto &h = constraints.x;
        Paths p(constraints.n);
        detail::heap_dijkstra(p.dist, {s}, [&](int u, auto relax) {
            for (int id : out[u]) {
                const auto &e = constraints.edges[id];
                if (relax(e.v, h[u] + e.w - h[e.v])) {
                    p.par[e.v] = u;
                    p.pe[e.v] = id;
                }
            }
        });
        for (int v = 0; v < constraints.n; v++) if (p.reachable(v)) p.dist[v] += h[v] - h[s];
        return p;
    }
    template <class F> void each_row(F &&visit) const {
        assert(ready);
        for (int s = 0; s < constraints.n; s++) visit(s, from(s));
    }

  private:
    DifferenceConstraints constraints;
    std::vector<std::vector<int>> out;
    bool ready = false;
};
} // namespace cp
#endif
