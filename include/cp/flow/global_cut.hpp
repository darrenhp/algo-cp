#ifndef CPG_GLOBAL_CUT
#define CPG_GLOBAL_CUT
#include <algorithm>
#include <cassert>
#include <climits>
#include <numeric>
#include <utility>
#include <vector>
namespace cp {
struct GlobalCut {
    using W = long long;
    int n;
    std::vector<std::vector<W>> a;
    void reset(int vertices) { *this = GlobalCut(vertices); }
    explicit GlobalCut(int n) : n(n), a(n, std::vector<W>(n)) {}
    void add(int u, int v, W w) {
        assert(w >= 0);
        if (u != v) {
            a[u][v] += w;
            a[v][u] += w;
        }
    }
    // Stoer-Wagner: contract the last two vertices in each maximum adjacency order.
    std::pair<W, std::vector<int>> work() const {
        assert(n >= 2);
        auto b = a;
        std::vector<int> vs(n), side;
        std::iota(vs.begin(), vs.end(), 0);
        std::vector<std::vector<int>> group(n);
        for (int u : vs) group[u] = {u};
        W ans = LLONG_MAX;
        while (vs.size() > 1) {
            std::vector<W> d(n);
            int last = -1;
            for (int i = 0; i < (int)vs.size(); ++i) {
                int u = -1;
                for (int v : vs) if (d[v] >= 0 && (u < 0 || d[v] > d[u])) u = v;
                if (i + 1 == (int)vs.size()) {
                    if (d[u] < ans || side.empty()) {
                        ans = d[u];
                        side = group[u];
                    }
                    for (int v : vs)
                        if (v != u && v != last) b[last][v] = b[v][last] = b[last][v] + b[u][v];
                    group[last].insert(group[last].end(), group[u].begin(), group[u].end());
                    vs.erase(std::find(vs.begin(), vs.end(), u));
                    break;
                }
                d[u] = -1;
                last = u;
                for (int v : vs) if (d[v] >= 0) d[v] += b[u][v];
            }
        }
        return {ans, side};
    }
};
} // namespace cp
#endif
