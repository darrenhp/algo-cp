#ifndef CPG_EULER_COUNT
#define CPG_EULER_COUNT
#include <algorithm>
#include <cassert>
#include <vector>
namespace cp {
// Directed matrix tree + BEST. Arcs are distinguishable, P is prime.
template <int P = 998244353> struct EulerCount {
    using W = long long;
    int n;
    std::vector<std::vector<W>> lap;
    std::vector<int> in, out;
    explicit EulerCount(int n) : n(n), lap(n, std::vector<W>(n)), in(n), out(n) {}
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
            if (i != root && (!skip_isolated || in[i] || out[i]))
                vs.push_back(i);
        auto a = lap;
        W ans = 1;
        for (int j = 0; j < (int)vs.size(); j++) {
            int u = vs[j], k = j;
            while (k < (int)vs.size() && a[vs[k]][u] % P == 0)
                ++k;
            if (k == (int)vs.size())
                return 0;
            if (k != j) {
                a[u].swap(a[vs[k]]);
                ans = P - ans;
            }
            W x = (a[u][u] % P + P) % P, inv = 1;
            ans = ans * x % P;
            for (int b = P - 2; b; b /= 2, x = x * x % P)
                if (b & 1)
                    inv = inv * x % P;
            for (int i = j + 1; i < (int)vs.size(); i++) {
                int v = vs[i];
                W f = a[v][u] * inv % P;
                for (int w : vs)
                    a[v][w] = (a[v][w] - a[u][w] * f) % P;
            }
        }
        return ans;
    }
    // One representative per cyclic rotation, or all choices of first edge at root.
    W work(int root, bool fixed_first = true) const {
        if (in != out)
            return 0;
        if (!out[root])
            return std::all_of(out.begin(), out.end(), [](int d) { return d == 0; });
        W ans = trees(root, true);
        for (int d : out)
            for (int i = 2; i < d; i++)
                ans = ans * i % P;
        return fixed_first ? ans : ans * out[root] % P;
    }
};
} // namespace cp
#endif
