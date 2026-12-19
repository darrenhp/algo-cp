#ifndef CPG_TREE_CONVOLUTION
#define CPG_TREE_CONVOLUTION
#ifndef CPG_DISTANCE_SPLIT
#define CPG_DISTANCE_SPLIT
#ifndef CPG_TREE_INPUT
#define CPG_TREE_INPUT
#include <iostream>
namespace cp::detail {
template <class Tree> void read_tree(Tree &t, int n, std::istream &in, int base) {
    for (int i = 1; i < n; ++i) {
        int u, v;
        if (!(in >> u >> v)) return;
        t.add(u - base, v - base);
    }
}
} // namespace cp::detail
#endif
#include <algorithm>
#include <cassert>
#include <tuple>
#include <vector>
namespace cp::detail {
// Signed groups of (vertex, depth). Pairs from one branch cancel at this level.
struct DistanceSplit {
    using W = long long;
    static constexpr int P = 998244353, Q = 469762049;
    int n;
    std::vector<std::vector<int>> g;
    explicit DistanceSplit(int n) : n(n), g(n) { assert(n > 0 && n <= (1 << 22)); }
    void read_tree(std::istream &in = std::cin, int base = 1) {
        detail::read_tree(*this, n, in, base);
    }
    void add(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }
    static W power(W a, int k, int mod) {
        W b = 1;
        for (; k; k >>= 1, a = a * a % mod) if (k & 1) b = b * a % mod;
        return b;
    }
    static void ntt(std::vector<int> &a, int mod, bool invert) {
        int m = a.size();
        for (int i = 1, j = 0; i < m; i++) {
            int bit = m >> 1;
            while (j & bit) {
                j ^= bit;
                bit >>= 1;
            }
            j ^= bit;
            if (i < j) std::swap(a[i], a[j]);
        }
        for (int len = 2; len <= m; len *= 2) {
            W step = power(3, (mod - 1) / len, mod);
            if (invert) step = power(step, mod - 2, mod);
            for (int i = 0; i < m; i += len) {
                W w = 1;
                for (int j = 0; j < len / 2; j++) {
                    int x = a[i + j], y = a[i + j + len / 2] * w % mod;
                    a[i + j] = x + y >= mod ? x + y - mod : x + y;
                    a[i + j + len / 2] = x < y ? x - y + mod : x - y;
                    w = w * step % mod;
                }
            }
        }
        if (invert) {
            W inv = power(m, mod - 2, mod);
            for (int &x : a) x = x * inv % mod;
        }
    }

  protected:
    using Group = std::vector<std::pair<int, int>>;
    template <class F> void groups(F apply) const {
        Group points;
        std::vector<std::tuple<int, int, int>> stack;
        std::vector<int> tasks{0}, par(n), sz(n);
        std::vector<bool> dead(n);
        while (!tasks.empty()) {
            int r = tasks.back();
            tasks.pop_back();
            std::vector<int> a{r};
            par[r] = -1;
            for (int i = 0; i < (int)a.size(); i++) {
                int u = a[i];
                sz[u] = 1;
                for (int v : g[u]) if (!dead[v] && v != par[u]) {
                    par[v] = u;
                    a.push_back(v);
                }
            }
            int c = r;
            for (int i = (int)a.size() - 1; i >= 0; i--) {
                int u = a[i];
                if (2 * sz[u] > (int)a.size()) {
                    c = u;
                    break;
                }
                sz[par[u]] += sz[u];
            }
            dead[c] = true;
            points.clear();
            points.emplace_back(c, 0);
            int height = 0;
            for (int v : g[c]) if (!dead[v]) {
                tasks.push_back(v);
                int start = points.size(), h = 0;
                stack.emplace_back(v, c, 1);
                while (!stack.empty()) {
                    auto [u, p, d] = stack.back();
                    stack.pop_back();
                    points.emplace_back(u, d);
                    h = std::max(h, d);
                    for (int w : g[u]) if (w != p && !dead[w]) stack.emplace_back(w, u, d + 1);
                }
                apply(points, start, h, -1);
                height = std::max(height, h);
            }
            apply(points, 0, height, 1);
        }
    }
};
} // namespace cp::detail
#endif
namespace cp {
// ans[u] = sum_v value[v] * kernel[dist(u,v)] modulo 998244353.
struct TreeConvolution : detail::DistanceSplit {
    using DistanceSplit::DistanceSplit;
    void reset(int n) { *this = TreeConvolution(n); }
    std::vector<int> work(const std::vector<int> &value, const std::vector<int> &kernel) const {
        assert((int)value.size() == n);
        std::vector<int> ans(n), f(n), k(n);
        auto norm = [](int x) { return (x % P + P) % P; };
        for (int i = 0; i < n; i++) f[i] = norm(value[i]);
        for (int i = 0; i < std::min(n, (int)kernel.size()); i++) k[i] = norm(kernel[i]);
        groups([&](const Group &a, int start, int h, int sign) {
            h = std::min(h, int(kernel.size()) - 1);
            if (h < 0) return;
            std::vector<int> b(h + 1);
            for (int i = start; i < (int)a.size(); i++) {
                auto [u, d] = a[i];
                if (d <= h) b[d] = (b[d] + f[u]) % P;
            }
            if (h <= 32) {
                std::vector<int> c(h + 1);
                for (int i = 0; i <= h; i++)
                    for (int j = 0; j <= h && i + j < n; j++)
                        c[i] = (c[i] + W(b[j]) * k[i + j]) % P;
                b.swap(c);
            } else {
                // Reverse the depth sums. Only coefficients h..2h are needed.
                // A cyclic convolution of length > 2h wraps solely below h.
                int m = 1;
                while (m <= 2 * h) m *= 2;
                std::reverse(b.begin(), b.end());
                b.resize(m);
                std::vector<int> c(m);
                std::copy_n(k.begin(), std::min(n, 2 * h + 1), c.begin());
                ntt(b, P, false);
                ntt(c, P, false);
                for (int i = 0; i < m; i++) b[i] = W(b[i]) * c[i] % P;
                ntt(b, P, true);
                for (int i = 0; i <= h; i++) b[i] = b[h + i];
            }
            for (int i = start; i < (int)a.size(); i++) {
                auto [u, d] = a[i];
                if (d <= h) ans[u] = (ans[u] + W(P) + sign * b[d]) % P;
            }
        });
        return ans;
    }
};
} // namespace cp
#endif
