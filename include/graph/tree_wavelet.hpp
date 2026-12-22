#pragma once
#include <algorithm>
#include <cassert>
#include <bit>
#include <utility>
#include <vector>
#include "detail/heavy_light.hpp"

// 树上小波矩阵 · 预处理 O(n log n)，路径查询 O(log² n)
// 点与 k 从 0 开始，路径含两端，值域 [lo,hi)。边权放在较深端，开启边权模式后跳过公共祖先。构造时传已 work 的 HLD。
namespace cp {
template <class T, class W = long long> class TreeWavelet {
    using R = std::vector<std::pair<int, int>>;
    struct Level {
        int mid;
        std::vector<int> zero;
        std::vector<W> sum;
    };
    HLD h;
    bool edges;
    std::vector<Level> levels;
    std::vector<T> xs;
    std::vector<W> prefix;
    int rank(T x) const { return std::lower_bound(xs.begin(), xs.end(), x) - xs.begin(); }
    static int length(const R &q) {
        int n = 0;
        for (auto [l, r] : q)
            n += r - l;
        return n;
    }
    static void descend(R &q, const Level &d, bool right) {
        for (auto &[l, r] : q) {
            auto f = [&](int i) { return right ? d.mid + i - d.zero[i] : d.zero[i]; };
            l = f(l);
            r = f(r);
        }
    }

  public:
    TreeWavelet(const HLD &tree, const std::vector<T> &a, std::vector<W> w = {},
                bool edge_values = false)
        : h(tree), edges(edge_values), xs(a) {
        int n = h.n;
        assert(n && int(a.size()) == n);
        if (w.empty())
            w.assign(a.begin(), a.end());
        assert(int(w.size()) == n);
        std::sort(xs.begin(), xs.end());
        xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
        std::vector<int> id = h.rev, key(n);
        prefix.resize(n + 1);
        for (int i = 0; i < n; ++i) {
            key[i] = rank(a[i]);
            prefix[i + 1] = prefix[i] + w[id[i]];
        }
        for (int b = std::bit_width(unsigned(xs.size() - 1)); b-- > 0;) {
            Level d{0, std::vector<int>(n + 1), std::vector<W>(n + 1)};
            auto zero = [&](int v) { return !(key[v] >> b & 1); };
            for (int i = 0; i < n; ++i) {
                int v = id[i];
                d.zero[i + 1] = d.zero[i] + zero(v);
                d.sum[i + 1] = d.sum[i] + (zero(v) ? w[v] : W{});
            }
            d.mid = d.zero[n];
            std::stable_partition(id.begin(), id.end(), zero);
            levels.push_back(std::move(d));
        }
    }
    R path(int u, int v) const {
        R q;
        h.path(u, v, [&](int l, int r, bool) { q.emplace_back(l, r); }, edges);
        return q;
    }
    R subtree(int u) const {
        auto [l, r] = h.subtree(u);
        return {{l + edges, r}};
    }
    T kth(R q, int k) const {
        assert(0 <= k && k < length(q));
        int x = 0;
        for (auto &d : levels) {
            int z = 0;
            for (auto [l, r] : q)
                z += d.zero[r] - d.zero[l];
            bool right = k >= z;
            if (right)
                k -= z;
            x = x * 2 + right;
            descend(q, d, right);
        }
        return xs[x];
    }
    std::pair<int, W> less(R q, T x) const {
        int k = rank(x), b = levels.size(), cnt = 0;
        W sum{};
        if (k == int(xs.size())) {
            for (auto [l, r] : q)
                sum += prefix[r] - prefix[l];
            return {length(q), sum};
        }
        for (auto &d : levels) {
            bool right = k >> --b & 1;
            if (right)
                for (auto [l, r] : q) {
                    cnt += d.zero[r] - d.zero[l];
                    sum += d.sum[r] - d.sum[l];
                }
            descend(q, d, right);
        }
        return {cnt, sum};
    }
    std::pair<int, W> range(const R &q, T lo, T hi) const {
        assert(lo <= hi);
        auto [a, b] = less(q, lo);
        auto [c, d] = less(q, hi);
        return {c - a, d - b};
    }
};
} // namespace cp
