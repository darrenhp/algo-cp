#pragma once
#include <algorithm>
#include <cassert>
#include <limits>
#include <tuple>
#include <utility>
#include <vector>
#include "../ds/fenwick.hpp"

// 点分治距离区间与动态距离和 · 构建 O(n log² n)，点加与查询 O(log² n)
// 点从 0 开始。非负整数边长，距离 [l,r) 包含左端，l=0 时包含自身。初始点权为零，所有中间量需可表示。
namespace cp {
template <class W = long long> class ContourTree {
    using D = long long;
    struct Bucket {
        std::vector<D> x;
        Fenwick<W> a{0}, b{0};
        void init() {
            std::sort(x.begin(), x.end());
            x.erase(std::unique(x.begin(), x.end()), x.end());
            a = Fenwick<W>(x.size());
            b = Fenwick<W>(x.size());
        }
        int rank(D d) const { return std::lower_bound(x.begin(), x.end(), d) - x.begin(); }
        void add(D d, W w) {
            int i = rank(d);
            a.add(i, w);
            b.add(i, w * d);
        }
    };
    struct Entry {
        int bucket, sign;
        D d;
    };
    std::vector<std::vector<std::pair<int, D>>> g;
    std::vector<std::vector<Entry>> path;
    std::vector<Bucket> data;
    std::vector<int> par, sz;
    std::vector<bool> used;
    W pairs{};
    void record(int v, int i, int sign, D d) {
        path[v].push_back({i, sign, d});
        data[i].x.push_back(d);
    }
    int bucket() {
        data.emplace_back();
        return int(data.size()) - 1;
    }
    void build(int root) {
        std::vector<int> a{root};
        par[root] = -1;
        for (int i = 0; i < int(a.size()); ++i) {
            int v = a[i];
            sz[v] = 1;
            for (auto [u, w] : g[v])
                if (!used[u] && u != par[v])
                    par[u] = v, a.push_back(u);
        }
        int c = root;
        for (int i = int(a.size()) - 1; i > 0; --i) {
            int v = a[i];
            sz[par[v]] += sz[v];
            if (sz[v] > int(a.size()) / 2)
                c = v;
        }
        while (true) {
            int next = -1;
            for (auto [u, w] : g[c])
                if (!used[u] && par[u] == c && sz[u] > int(a.size()) / 2)
                    next = u;
            if (next < 0)
                break;
            c = next;
        }
        used[c] = true;
        int all = bucket();
        record(c, all, 1, 0);
        for (auto [u, w] : g[c])
            if (!used[u]) {
                int sub = bucket();
                std::vector<std::tuple<int, int, D>> stack{{u, c, w}};
                while (!stack.empty()) {
                    auto [v, p, d] = stack.back();
                    stack.pop_back();
                    record(v, all, 1, d);
                    record(v, sub, -1, d);
                    for (auto [y, cost] : g[v])
                        if (!used[y] && y != p)
                            stack.emplace_back(y, v, d + cost);
                }
                data[sub].init();
            }
        data[all].init();
        for (auto [u, w] : g[c])
            if (!used[u])
                build(u);
    }

  public:
    explicit ContourTree(int n) : g(n), path(n), par(n), sz(n), used(n) {}
    int size() const { return int(g.size()); }
    void add_edge(int u, int v, D d = 1) {
        assert(d >= 0 && data.empty());
        g.at(u).emplace_back(v, d);
        g.at(v).emplace_back(u, d);
    }
    // 在非空树上构建一次。
    void build() {
        assert(data.empty() && !g.empty());
        build(0);
    }
    // 逐个重心给出当前连通块的 (分支编号,距离,顶点)。重心自成一支，编号只用于分组。
    template <class Visit> void for_each_split(Visit visit) const {
        assert(!data.empty());
        using Item = std::tuple<int,D,int>;
        std::vector<std::vector<Item>> parts(data.size());
        for (int v = 0; v < int(path.size()); ++v) {
            const auto &p = path[v];
            for (int j = 0; j < int(p.size()); ++j) {
                auto [i, sign, d] = p[j];
                if (sign < 0) continue;
                int branch = j+1 < int(p.size()) ? p[j+1].bucket : i;
                parts[i].emplace_back(branch, d, v);
            }
        }
        for (auto &part : parts) if (part.size() > 1) visit(part);
    }
    // 返回 {权值和, 带权距离和}。
    std::pair<W, W> range(int v, D l, D r) const {
        assert(!data.empty() && 0 <= l && l <= r);
        W a{}, b{};
        for (auto [i, s, d] : path.at(v)) {
            if (r <= d)
                continue;
            auto &z = data[i];
            int x = z.rank(l - d), y = z.rank(r - d);
            W w = z.a.sum(x, y);
            a += s * w;
            b += s * (z.b.sum(x, y) + w * d);
        }
        return {a, b};
    }
    W distance_sum(int v) const { return range(v, 0, std::numeric_limits<D>::max()).second; }
    W pair_sum() const { return pairs; }
    void add(int v, W delta) {
        pairs += delta * distance_sum(v);
        for (auto [i, s, d] : path[v])
            data[i].add(d, delta);
    }
};
} // namespace cp
