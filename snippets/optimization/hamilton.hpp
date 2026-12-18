#ifndef CPG_HAMILTON
#define CPG_HAMILTON
#include <algorithm>
#include <cassert>
#include <climits>
#include <utility>
#include <vector>
namespace cp {
// Held-Karp. Supports negative edge weights. Use n <= 20 in practice.
struct Hamilton {
    using W = long long;
    static constexpr W INF = LLONG_MAX / 4;
    int n;
    std::vector<std::vector<W>> w;
    explicit Hamilton(int n) : n(n), w(n, std::vector<W>(n, INF)) { assert(n > 0 && n < 31); }
    void arc(int u, int v, W cost) { w[u][v] = std::min(w[u][v], cost); }
    void add(int u, int v, W cost) {
        arc(u, v, cost);
        arc(v, u, cost);
    }
    // t=-1: any endpoint. t=s: close the tour.
    std::pair<W, std::vector<int>> work(int s, int t = -1) const {
        if (n == 1)
            return {0, {s}};
        int all = (1 << n) - 1;
        std::vector<W> dp((std::size_t)(all + 1) * n, INF);
        auto at = [&](int mask, int u) -> W & { return dp[(std::size_t)mask * n + u]; };
        at(1 << s, s) = 0;
        for (int mask = 1; mask <= all; mask++)
            if (mask >> s & 1) {
                for (int u = 0; u < n; u++)
                    if (at(mask, u) != INF) {
                        for (int v = 0; v < n; v++)
                            if (!(mask >> v & 1) && w[u][v] != INF) {
                                W &dst = at(mask | (1 << v), v);
                                dst = std::min(dst, at(mask, u) + w[u][v]);
                            }
                    }
            }
        W ans = INF;
        int last = -1;
        for (int u = 0; u < n; u++)
            if (t < 0 || t == s || t == u) {
                W extra = t == s ? w[u][s] : 0;
                if (at(all, u) != INF && extra != INF && at(all, u) + extra < ans) {
                    ans = at(all, u) + extra;
                    last = u;
                }
            }
        if (last < 0)
            return {INF, {}};
        std::vector<int> path;
        if (t == s)
            path.push_back(s);
        while (last != s) {
            path.push_back(last);
            W d = at(all, last);
            all ^= 1 << last;
            for (int u = 0; u < n; u++)
                if (at(all, u) != INF && w[u][last] != INF && at(all, u) + w[u][last] == d) {
                    last = u;
                    break;
                }
        }
        path.push_back(s);
        std::reverse(path.begin(), path.end());
        return {ans, path};
    }
};
} // namespace cp
#endif
