#pragma once
#include <bit>
#include <cassert>
#include <cstdint>
#include <optional>
#include <utility>
#include <vector>

// CUT begin
namespace cp {

// 带聚合的倍增 · O(log K) 查询 · CP DS
// 进入 -1 的最后一步计权，随后停止。max_right 要求单位元通过且谓词先真后假。按需扩层总计 O(n log K)，类型须容纳整个预处理表。
// std::vector<int> to{1, 2, -1};
// std::vector<long long> w{3, 2, 4};
// auto d = cp::make_doubling(to, w, [](auto a, auto b) { return a + b; }, 0LL);
// auto [v, s] = d.jump_prod(0, 2);
// assert(v == 2 && s == 5);
// assert(d.max_right(0, 10, [](auto x) { return x <= 5; }) == 2);
// assert(d.first_true(0, 10, [](auto x) { return x >= 8; }) == 3);
template <class T, class Op> class Doubling {
    using U = std::uint64_t;
    struct Step {
        int to;
        T val;
    };
    std::vector<std::vector<Step>> table;
    Op op;
    T unit;
    void check(int v) const { assert(-1 <= v && v < int(table[0].size())); }

  public:
    Doubling(const std::vector<int> &next, const std::vector<T> &weight, Op op, T unit)
        : table(1), op(op), unit(unit) {
        assert(next.size() == weight.size());
        for (int i = 0; i < int(next.size()); i++) {
            assert(-1 <= next[i] && next[i] < int(next.size()));
            table[0].push_back({next[i], weight[i]});
        }
    }
    void reserve(U k) {
        while (table.size() < std::bit_width(k)) {
            auto row = table.back();
            for (auto &e : row) {
                if (e.to != -1) {
                    const auto &b = table.back()[e.to];
                    e = {b.to, op(e.val, b.val)};
                }
            }
            table.push_back(std::move(row));
        }
    }
    // 离开一个状态时累计一次权值，走到 -1 后不再累加
    std::pair<int, T> jump_prod(int v, U k) {
        check(v);
        reserve(k);
        T val = unit;
        while (k && v != -1) {
            auto &e = table[std::countr_zero(k)][v];
            val = op(val, e.val);
            v = e.to;
            k &= k - 1;
        }
        return {v, val};
    }
    T prod(int v, U k) { return jump_prod(v, k).second; }
    int jump(int v, U k) { return jump_prod(v, k).first; }
    // 在真实存在的步数内搜索，终点为 -1 的最后一步也计入
    template <class Pred> U max_right(int v, U limit, Pred pred) {
        check(v);
        assert(pred(unit));
        reserve(limit);
        T val = unit;
        U used = 0;
        for (int d = std::bit_width(limit); d-- > 0 && v != -1;) {
            U step = U(1) << d;
            if (step > limit - used) continue;
            auto &e = table[d][v];
            if (e.to == -1 && d > 0) continue;
            T cand = op(val, e.val);
            if (pred(cand)) {
                used += step;
                val = cand;
                v = e.to;
            }
        }
        // 终点为 -1 的大块可能不足整块。补上恰好剩下的最后一步。
        if (v != -1 && used < limit && table[0][v].to == -1 && pred(op(val, table[0][v].val)))
            ++used;
        return used;
    }
    template <class Pred> std::optional<U> first_true(int v, U limit, Pred pred) {
        if (pred(unit)) return U(0);
        U k = max_right(v, limit, [&](const T &x) { return !pred(x); });
        if (k == limit || jump(v, k) == -1) return {};
        return k + 1;
    }
};
template <class T, class Op>
auto make_doubling(const std::vector<int> &next, const std::vector<T> &w, Op op, T unit) {
    return Doubling<T, Op>(next, w, op, unit);
}

} // namespace cp
