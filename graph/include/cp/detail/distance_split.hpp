#ifndef CPG_DISTANCE_SPLIT
#define CPG_DISTANCE_SPLIT
#include "../detail/tree_input.hpp"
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
