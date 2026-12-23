#pragma once
#include <algorithm>
#include <cassert>
#include <tuple>
#include <vector>
#include "contour_tree.hpp"
#include "../ds/monoid.hpp"

// 树上距离区间作用与单点查询 · 建表 O(n log³ n)，空间 O(n log² n)，操作 O(log³ n)
// 顶点从 0 开始，距离 [l,r)，非负边长允许为 0。先对 ContourTree 调用 build。M 必须是可交换幺半群，同一实例只记录区间作用，不更改原树点权。
namespace cp {
template <class M> class ContourUpdates {
    using S = typename M::S;
    using D = long long;
    struct Bucket {
        std::vector<D> d;
        std::vector<S> t;
        int index(D x) const { return d.size() + (std::lower_bound(d.begin(), d.end(), x) - d.begin()); }
        void apply(D l, D r, S f) {
            for (int x = index(l), y = index(r); x < y; x /= 2, y /= 2) {
                if (x & 1) {
                    t[x] = M::op(t[x], f);
                    ++x;
                }
                if (y & 1) {
                    --y;
                    t[y] = M::op(t[y], f);
                }
            }
        }
        S get(D x) const {
            S r = M::e();
            for (int i = index(x); i; i /= 2)
                r = M::op(r, t[i]);
            return r;
        }
    };
    std::vector<Bucket> b;
    std::vector<std::vector<std::pair<int, D>>> paths;
    std::vector<S> self;

  public:
    template <class W>
    explicit ContourUpdates(const ContourTree<W> &tree) : paths(tree.size()), self(tree.size(), M::e()) {
        tree.for_each_split([&](auto &a) {
            std::ranges::sort(a);
            std::vector<int> p{0};
            for (int i = 1; i < int(a.size()); ++i)
                if (std::get<0>(a[i]) != std::get<0>(a[i - 1]))
                    p.push_back(i);
            p.push_back(a.size());
            auto build = [&](auto &&go, int l, int r) -> void {
                if (l + 1 == r)
                    return;
                int m = (l + r) / 2;
                auto side = [&](int x, int y) {
                    int id = b.size();
                    auto &z = b.emplace_back();
                    for (int i = p[x]; i < p[y]; ++i) {
                        auto [_, d, v] = a[i];
                        z.d.push_back(d);
                        paths[v].emplace_back(id, d);
                    }
                    std::ranges::sort(z.d);
                    z.t.assign(z.d.size() * 2, M::e());
                };
                side(l, m);
                side(m, r);
                go(go, l, m);
                go(go, m, r);
            };
            build(build, 0, int(p.size()) - 1);
        });
    }
    void apply(int v, D l, D r, S f) {
        assert(0 <= l && l <= r);
        if (l == r)
            return;
        if (l == 0)
            self[v] = M::op(self[v], f);
        for (auto [i, d] : paths[v])
            if (d < r)
                b[i ^ 1].apply(l - d, r - d, f);
    }
    S get(int v) const {
        S x = self[v];
        for (auto [i, d] : paths[v])
            x = M::op(x, b[i].get(d));
        return x;
    }
};
} // namespace cp
