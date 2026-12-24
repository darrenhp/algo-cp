#pragma once
#include "../../ds/lazy_segtree.hpp"
#include <array>
#include <limits>
#include <map>
#include <tuple>

// 直线上动态增删源汇。以公共点为起点或终点，相邻位置之间移动免费。
// 位置 0 基，right[i] 是 i→i+1 的容量，left[i] 是反向容量。运输量可选，空流费用为 0。
// 修改 k 单位容量耗时 O((k+1) log(n+m))，m 为不同端点费用的数量。费用须为有符号数，取负、加减及累计费用和容量均不得溢出。
namespace cp {
template <class Cost = long long> class LineFlow {
    static_assert(std::numeric_limits<Cost>::is_signed);
    using I = long long;
    using Candidate = std::tuple<Cost, int, int>;
    static constexpr I inf = std::numeric_limits<I>::max();
    static constexpr Candidate none{std::numeric_limits<Cost>::max(), std::numeric_limits<int>::max(),
                                    0};
    // 在同一棵树中保存两种方向的剩余通行能力，以及两类最便宜的端点。
    struct Rule {
        struct S {
            I cap[2]{inf, inf};
            Candidate best[2]{none, none};
        };
        using F = I;
        static S e() { return {}; }
        static S op(S x, const S &y) {
            for (int d = 0; d < 2; d++) {
                x.cap[d] = std::min(x.cap[d], y.cap[d]);
                x.best[d] = std::min(x.best[d], y.best[d]);
            }
            return x;
        }
        static S mapping(I f, S x) {
            if (x.cap[0] != inf) {
                x.cap[0] -= f;
                x.cap[1] += f;
            }
            return x;
        }
        static I id() { return 0; }
        static I composition(I f, I g) { return f + g; }
    };
    // 方向 0 为源，1 为汇。按残量费用区分未使用的正向边与可撤销的反向边。
    std::vector<std::array<std::map<Cost, std::array<I, 2>>, 2>> ports;
    LazySegTree<Rule> seg;
    Cost answer{};
    void adjust(int v, int d, Cost cost, int reverse, I delta) {
        auto &m = ports[v][d];
        auto &cnt = m[cost];
        cnt[reverse] += delta;
        assert(cnt[reverse] >= 0);
        if (!cnt[0] && !cnt[1])
            m.erase(cost);
        auto x = seg.get(v);
        x.best[d] = none;
        if (!m.empty())
            x.best[d] = {m.begin()->first, v, !m.begin()->second[0]};
        seg.set(v, x);
    }
    // 求能与 v 配对的残量端点。方向反转时，从可达区间切换到能到达 v 的区间。
    Candidate partner(int v, int d) {
        int l = seg.min_left(v, [&](auto s) { return s.cap[d ^ 1] > 0; });
        int r = seg.max_right(v, [&](auto s) { return s.cap[d] > 0; });
        return seg.prod(l, std::min(r + 1, int(ports.size()))).best[d ^ 1];
    }
    void send(int v, int d, Candidate edge) {
        auto [cost, w, rev] = edge;
        assert(edge != none);
        adjust(w, d ^ 1, cost, rev, -1);
        adjust(w, d, -cost, rev ^ 1, 1);
        answer += cost;
        if (d)
            std::swap(v, w);
        if (v < w)
            seg.apply(v, w, 1);
        if (w < v)
            seg.apply(w, v, -1);
    }
    void change(int v, int d, Cost c, I k) {
        assert(0 <= v && v < int(ports.size()));
        if (k > 0) {
            // 只需考虑经过新增边的负环。先完成增广，余量最后统一入表。
            while (k > 0) {
                auto e = partner(v, d);
                if (e == none || std::get<0>(e) >= -c)
                    break;
                send(v, d, e);
                answer += c;
                adjust(v, d ^ 1, -c, 1, 1);
                --k;
            }
            if (k)
                adjust(v, d, c, 0, k);
        } else if (k < 0) {
            I remove = -k;
            auto &m = ports[v][d];
            I free = m.contains(c) ? std::min(remove, m.at(c)[0]) : 0;
            if (free)
                adjust(v, d, c, 0, -free);
            // 已用容量被删除时，必须沿最便宜的残量路径恢复流量平衡。
            for (I i = free; i < remove; i++) {
                adjust(v, d ^ 1, -c, 1, -1);
                answer -= c;
                send(v, d ^ 1, partner(v, d ^ 1));
            }
        }
    }

  public:
    LineFlow(const std::vector<I> &right, const std::vector<I> &left)
        : ports(right.size() + 1), seg(int(ports.size())) {
        assert(right.size() == left.size());
        for (int i = 0; i < int(right.size()); i++) {
            assert(right[i] >= 0 && left[i] >= 0 && right[i] < inf - left[i]);
            typename Rule::S x;
            x.cap[0] = right[i];
            x.cap[1] = left[i];
            seg.set(i, x);
        }
    }
    // delta 为负表示撤销相同位置、相同费用的容量，不能超过已加入的数量。
    void source(int v, Cost cost, I delta = 1) { change(v, 0, cost, delta); }
    void sink(int v, Cost cost, I delta = 1) { change(v, 1, cost, delta); }
    Cost cost() const { return answer; }
};
} // namespace cp
