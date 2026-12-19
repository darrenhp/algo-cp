#ifndef CPG_EULER_COUNT
#define CPG_EULER_COUNT
#include "../detail/determinant.hpp"
#include <algorithm>
#include <cassert>
#include <vector>
namespace cp {
// Directed matrix tree + BEST. Arcs are distinguishable, P is prime.
template <int P = 998244353> struct EulerCount {
    static constexpr bool directed_only = true;
    using W = long long;
    int n;
    std::vector<std::vector<W>> lap;
    std::vector<int> in, out;
    void reset(int vertices) { *this = EulerCount(vertices); }
    explicit EulerCount(int n) : n(n), lap(n, std::vector<W>(n)), in(n), out(n) {}
    void arc(int u, int v) { add(u, v); }
    void add(int u, int v) {
        ++in[v];
        ++out[u];
        ++lap[u][u];
        --lap[u][v];
    }
    // Number of trees oriented toward root. Optionally ignore isolated vertices.
    W trees(int root, bool skip_isolated = false) const {
        std::vector<int> vs;
        for (int i = 0; i < n; i++)
            if (i != root && (!skip_isolated || in[i] || out[i])) vs.push_back(i);
        return detail::principal_minor<P>(lap, vs);
    }
    // Count linear edge sequences. For s != t the last-exit tree is rooted at t.
    W trail(int s, int t) const {
        if (s == t) return work(s, false);
        for (int v = 0; v < n; v++) if (out[v] - in[v] != (v == s) - (v == t)) return 0;
        return arrangements(t) * std::max(1, out[t]) % P;
    }
    // One representative per cyclic rotation, or all choices of first edge at root.
    W work(int root, bool fixed_first = true) const {
        if (in != out) return 0;
        if (!out[root]) return std::all_of(out.begin(), out.end(), [](int d) { return d == 0; });
        W ans = arrangements(root);
        return fixed_first ? ans : ans * out[root] % P;
    }

  private:
    W arrangements(int root) const {
        W ans = trees(root, true);
        for (int d : out)
            for (int i = 2; i < d; i++) ans = ans * i % P;
        return ans;
    }
};
} // namespace cp
#endif
