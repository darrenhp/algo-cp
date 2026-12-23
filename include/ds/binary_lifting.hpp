#pragma once
#include <bit>
#include <cassert>
#include <cstdint>
#include <ranges>
#include <type_traits>
#include <utility>
#include <vector>

namespace cp {
// 一次求所有起点的 k 步后继。a[i]∈[0,n)，允许多点指向同一点，无 -1。
// 逐层复用缓冲区，时间 O(n log(k+2))，额外空间 O(n)。反复查询用 BinaryLifting。
inline std::vector<int> function_pow(std::vector<int> a,std::uint64_t k){
    int n=a.size();
    std::vector<int> p(n),tmp(n);
    for(int i=0;i<n;++i){
        assert(0<=a[i]&&a[i]<n);
        p[i]=i;
    }
    while(k){
        if(k&1)for(int &v:p)v=a[v];
        k>>=1;
        if(!k)break;
        for(int i=0;i<n;++i)tmp[i]=a[a[i]];
        a.swap(tmp);
    }
    return p;
}
// 返回 out[i] = b[a^k(i)]，下标从 0 开始。
template<class T>
std::vector<T> function_apply(std::vector<int> a,std::uint64_t k,const std::vector<T>&b){
    assert(a.size()==b.size());
    std::vector<T> out;
    out.reserve(a.size());
    for(int i:function_pow(std::move(a),k))out.push_back(b[i]);
    return out;
}

namespace detail {
struct NoWeight {
    using S = int;
};
}

// 每点一个后继，-1 表示终止。跳转、聚合、环信息分别按需建立。
// cp::BinaryLifting t({1, 2, 1, -1});
// assert(!t.in_cycle(0) && t.in_cycle(1));
// assert(t.cycle_entry(0) == 1 && t.cycle_length(0) == 2);
// assert(t.jump(3, 1) == -1 && t.cycle_entry(3) == -1);
template <class M = detail::NoWeight> class BinaryLifting {
    using U = std::uint64_t;
    using S = typename M::S;

  public:
    static constexpr bool weighted = !std::is_same_v<M, detail::NoWeight>;

  private:
    std::vector<std::vector<int>> up;
    std::vector<std::vector<S>> agg;
    [[no_unique_address]] M rule;
    struct Cycle {
        int entry = -1, depth = -1, length = 0;
    };
    mutable std::vector<Cycle> cycles;

    int size() const { return int(up[0].size()); }
    void check(int v) const { assert(-1 <= v && v < size()); }
    void build_cycles() const {
        const auto &to = up[0];
        std::vector<int> deg(size()), order;
        for (int v : to) {
            if (v != -1) ++deg[v];
        }
        for (int i = 0; i < size(); ++i) {
            if (!deg[i]) order.push_back(i);
        }
        for (int i = 0; i < int(order.size()); ++i) {
            int v = to[order[i]];
            if (v != -1 && --deg[v] == 0) order.push_back(v);
        }
        // 剥去入度为零的点后，每个剩余点都在环上。
        cycles.resize(size());
        for (int i = 0; i < size(); ++i) {
            if (!deg[i]) continue;
            int len = 1;
            for (int v = to[i]; v != i; v = to[v])
                ++len;
            int v = i;
            do {
                cycles[v] = {v, 0, len};
                deg[v] = 0;
                v = to[v];
            } while (v != i);
        }
        for (int u : std::views::reverse(order)) {
            int v = to[u];
            if (v == -1 || cycles[v].entry == -1) continue;
            cycles[u] = cycles[v];
            ++cycles[u].depth;
        }
    }
    Cycle cycle(int v) const {
        check(v);
        if (v == -1) return {};
        if (cycles.empty()) build_cycles();
        return cycles[v];
    }
    void ensure_next(U k) {
        while (int(up.size()) < std::bit_width(k)) {
            auto row = up.back();
            for (int &v : row) {
                if (v != -1) v = up.back()[v];
            }
            up.push_back(std::move(row));
        }
    }
    // 只接受以有效点为终点的完整块。到达 -1 的最后一步由调用方处理。
    template <class Accept> std::pair<U, int> advance(int v, U limit, Accept accept) {
        U used = 0;
        for (int d = std::bit_width(limit); d-- > 0;) {
            U step = U(1) << d;
            if (step > limit - used) continue;
            int w = up[d][v];
            if (w != -1 && accept(d, v, w)) {
                v = w;
                used += step;
            }
        }
        return {used, v};
    }
    template <class Pred> std::pair<U, int> prefix(int v, U limit, Pred pred) {
        check(v);
        if (v == -1) return {0, -1};
        reserve(limit);
        S val = rule.e();
        auto [used, last] = advance(v, limit, [&](int d, int u, int) {
            S next = rule.op(val, agg[d][u]);
            if (!pred(next)) return false;
            val = std::move(next);
            return true;
        });
        if (used < limit && up[0][last] == -1 && pred(rule.op(val, agg[0][last])))
            return {used + 1, -1};
        return {used, last};
    }

  public:
    explicit BinaryLifting(const std::vector<int> &next)
        requires(!weighted)
        : up{next} {
        for (int v : next)
            check(v);
    }
    // weight[v] 是边 v → next[v] 的权值。若填点权，则计离开的点，不计最终落点。
    BinaryLifting(const std::vector<int> &next, const std::vector<S> &weight, M m = {})
        requires weighted
        : up{next}, agg{weight}, rule(std::move(m)) {
        assert(next.size() == weight.size());
        for (int v : next)
            check(v);
    }
    bool in_cycle(int v) const { return cycle(v).depth == 0; }
    int cycle_entry(int v) const { return cycle(v).entry; }
    int distance_to_cycle(int v) const { return cycle(v).depth; }
    int cycle_length(int v) const { return cycle(v).length; }
    void reserve(U k) {
        ensure_next(k);
        if constexpr (weighted) {
            while (int(agg.size()) < std::bit_width(k)) {
                const auto &to = up[agg.size() - 1];
                auto row = agg.back();
                for (int i = 0; i < size(); ++i) {
                    if (to[i] != -1) row[i] = rule.op(row[i], agg.back()[to[i]]);
                }
                agg.push_back(std::move(row));
            }
        }
    }
    int pow_next(int v, int d) {
        check(v);
        assert(0 <= d && d < 64);
        if (v == -1) return -1;
        ensure_next(U(1) << d);
        return up[d][v];
    }
    S pow_prod(int v, int d)
        requires weighted
    {
        check(v);
        assert(0 <= d && d < 64);
        if (v == -1) return rule.e();
        reserve(U(1) << d);
        return agg[d][v];
    }
    int jump(int v, U k) {
        check(v);
        if (v == -1) return -1;
        ensure_next(k);
        while (k && v != -1) {
            v = up[std::countr_zero(k)][v];
            k &= k - 1;
        }
        return v;
    }
    // 从 v 最多跳 k 步，返回 {落点, 沿途权值}。零步取单位元，跳到 -1 的最后一步也计权。
    std::pair<int, S> jump_prod(int v, U k)
        requires weighted
    {
        check(v);
        if (v == -1) return {-1, rule.e()};
        reserve(k);
        S val = rule.e();
        while (k && v != -1) {
            int d = std::countr_zero(k);
            val = rule.op(val, agg[d][v]);
            v = up[d][v];
            k &= k - 1;
        }
        return {v, val};
    }
    // w[v] 是 v → next[v] 的边权。按点权理解时，累计前 k 个离开的点，含起点、不含落点。
    S prod(int v, U k)
        requires weighted
    {
        return jump_prod(v, k).second;
    }
    template <class Pred>
    U max_right(int v, U limit, Pred pred)
        requires weighted
    {
        assert(pred(rule.e()));
        return prefix(v, limit, pred).first;
    }
    // 点从 0 开始，两种搜索均在 [0,limit] 返回 {是否命中, 最早步数}。
    // 搜索有效点，包含起点。谓词沿轨迹先假后真。
    template <class Pred> std::pair<bool, U> first_vertex(int v, U limit, Pred pred) {
        check(v);
        if (v == -1) return {false, 0};
        if (pred(v)) return {true, 0};
        ensure_next(limit);
        auto [used, last] = advance(v, limit, [&](int, int, int w) { return !pred(w); });
        if (used == limit || up[0][last] == -1) return {false, 0};
        return {true, used + 1};
    }
    // 无权时检查落点，带权时检查前缀聚合（含空前缀）。
    template <class Pred> std::pair<bool, U> first_true(int v, U limit, Pred pred) {
        if constexpr (weighted) {
            if (pred(rule.e())) return {true, 0};
            auto [used, last] = prefix(v, limit, [&](const S &x) { return !pred(x); });
            if (used == limit || last == -1) return {false, 0};
            return {true, used + 1};
        } else {
            return first_vertex(v, limit, std::move(pred));
        }
    }
};

// w[v] 对应 v → to[v]。树上若根无出边，令 to[root] = -1，w[root] = unit。
template <class T, class Op>
auto make_binary_lifting(const std::vector<int> &to, const std::vector<T> &w, Op op, T unit) {
    struct Rule {
        using S = T;
        Op op;
        T unit;
        T e() const { return unit; }
    };
    return BinaryLifting<Rule>(to, w, {std::move(op), std::move(unit)});
}
}
