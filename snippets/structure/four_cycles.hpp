#ifndef CPG_FOUR_CYCLES
#define CPG_FOUR_CYCLES
#include <cassert>
#include <tuple>
#include <vector>
namespace cp {
// Simple undirected graph. Chords are allowed.
struct FourCycles {
    int n;
    std::vector<std::vector<int>> g;
    explicit FourCycles(int n) : n(n), g(n) {}
    void add(int u, int v) {
        assert(u != v);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    long long work() const {
        auto lower = [&](int a, int b) {
            return std::make_tuple(g[a].size(), a) < std::make_tuple(g[b].size(), b);
        };
        long long ans = 0;
        std::vector<int> last(n, -1), count(n);
        // u is the unique largest vertex. Pair two distinct paths u-v-w.
        for (int u = 0; u < n; u++)
            for (int v : g[u])
                if (lower(v, u)) {
                    for (int w : g[v])
                        if (lower(w, u)) {
                            if (last[w] != u) {
                                last[w] = u;
                                count[w] = 0;
                            }
                            ans += count[w]++;
                        }
                }
        return ans;
    }
};
} // namespace cp
#endif
