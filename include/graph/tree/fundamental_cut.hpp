#pragma once
#include "../detail/heavy_light.hpp"
#include "../../ds/segtree.hpp"
#include "../../ds/monoid.hpp"
// 树边基本割与跨割点对 · 构造 O(n+m log m)，更新查询 O(log(m+2))
// 传入已 work 的 HLD，顶点和点对编号均从 0 开始。初始全部禁用，query(v) 无解返回 -1，根没有父边。
namespace cp {
class FundamentalCut {
    using P = std::pair<int, int>;
    using M = MinMaxMonoid<long long>;
    std::vector<P> sub, pos;
    std::vector<int> start, finish;
    SegTree<M> t;

  public:
    FundamentalCut(const HLD &h, const std::vector<P> &pairs) : pos(pairs.size()), t(2 * pairs.size()) {
        for (int i = 0; i < int(h.in.size()); i++)
            sub.push_back(h.subtree(i));
        std::vector<P> order;
        for (int i = 0; i < int(pairs.size()); i++) {
            auto [u, v] = pairs[i];
            order.emplace_back(h.in[u], 2 * i);
            order.emplace_back(h.in[v], 2 * i + 1);
        }
        std::ranges::sort(order);
        for (auto [x, i] : order) {
            auto [u, v] = pairs[i / 2];
            (i % 2 ? pos[i / 2].second : pos[i / 2].first) = start.size();
            start.push_back(x);
            finish.push_back(h.in[i % 2 ? u : v]);
        }
    }
    void set(int i, bool on) {
        for (int j : {pos[i].first, pos[i].second}) {
            long long v = (1LL * finish[j] << 32) + i;
            t.set(j, on ? M::leaf(v) : M::e());
        }
    }
    int query(int v) const {
        auto [l, r] = sub[v];
        auto index = [&](int x) {
            return std::lower_bound(start.begin(), start.end(), x) - start.begin();
        };
        auto [x, y] = t.prod(index(l), index(r));
        if (x == std::numeric_limits<long long>::max())
            return -1;
        if ((x >> 32) < l)
            return int(unsigned(x));
        return (y >> 32) >= r ? int(unsigned(y)) : -1;
    }
};
} // namespace cp
