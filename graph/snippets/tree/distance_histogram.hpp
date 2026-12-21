#ifndef CPG_DISTANCE_HISTOGRAM
#define CPG_DISTANCE_HISTOGRAM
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
struct DistanceHistogram : detail::DistanceSplit {
    using DistanceSplit::DistanceSplit;
    void reset(int vertices) { *this = DistanceHistogram(vertices); }
    static std::vector<W> square(const std::vector<int> &a) {
        int m = a.size();
        std::vector<W> ans(2 * m - 1);
        if (m <= 48) {
            for (int i = 0; i < m; i++)
                for (int j = 0; j < m; j++) ans[i + j] += W(a[i]) * a[j];
            return ans;
        }
        int h = 1;
        while (h < 2 * m - 1) h *= 2;
        auto calc = [&](int mod) {
            auto v = a;
            v.resize(h);
            ntt(v, mod, false);
            for (int &x : v) x = W(x) * x % mod;
            ntt(v, mod, true);
            return v;
        };
        auto x = calc(P), y = calc(Q);
        static const W inv = power(P, Q - 2, Q);
        for (int i = 0; i < 2 * m - 1; i++)
            ans[i] = x[i] + ((y[i] - x[i] + 2LL * Q + Q) * inv % Q) * P;
        return ans;
    }
    std::vector<W> work() const {
        std::vector<W> ans(n);
        groups([&](const Group &a, int start, int h, int sign) {
            if (!h) return;
            std::vector<int> count(h + 1);
            for (int i = start; i < (int)a.size(); i++) ++count[a[i].second];
            auto conv = square(count);
            for (int d = 1; d < n && d < (int)conv.size(); d++) ans[d] += sign * conv[d];
        });
        for (auto &x : ans) x /= 2;
        return ans;
    }
};
} // namespace cp
#endif
