#pragma once
#include <bit>
#include <cassert>
#include <cstdint>
#include <optional>
#include <ranges>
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
        table[0].reserve(next.size());
        for (auto [v, w] : std::views::zip(next, weight)) {
            assert(-1 <= v && v < int(next.size()));
            table[0].push_back({v, w});
        }
    }
    void reserve(U k) {
        while (int(table.size()) < std::bit_width(k)) {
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
        if (v == -1) return {-1, unit};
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

  private:
    // 返回最后一个合法前缀的步数和落点，避免 first_true 再跳一次。
    template <class Pred> std::pair<U, int> advance_while(int v, U limit, Pred &&pred) {
        check(v);
        if (v == -1) return {0, -1};
        reserve(limit);
        T val = unit;
        U used = 0;
        for (int d = std::bit_width(limit); d-- > 0;) {
            U step = U(1) << d;
            if (step > limit - used) continue;
            const auto &e = table[d][v];
            // 到达 -1 的块可能不足 2^d 步，先只走到最后一个有效状态。
            if (e.to == -1) continue;
            T cand = op(val, e.val);
            if (pred(cand)) {
                used += step;
                val = cand;
                v = e.to;
            }
        }
        const auto &last = table[0][v];
        if (used < limit && last.to == -1 && pred(op(val, last.val))) return {used + 1, -1};
        return {used, v};
    }

  public:
    template <class Pred> U max_right(int v, U limit, Pred pred) {
        assert(pred(unit));
        return advance_while(v, limit, pred).first;
    }
    template <class Pred> std::optional<U> first_true(int v, U limit, Pred pred) {
        if (pred(unit)) return U(0);
        auto [k, dest] = advance_while(v, limit, [&](const T &x) { return !pred(x); });
        if (k == limit || dest == -1) return {};
        return k + 1;
    }
};
template <class T, class Op>
auto make_doubling(const std::vector<int> &next, const std::vector<T> &w, Op op, T unit) {
    return Doubling<T, Op>(next, w, op, unit);
}

template <class M>
auto make_doubling(const std::vector<int> &next, const std::vector<typename M::S> &weight) {
    return make_doubling(next, weight, M::op, M::e());
}

} // namespace cp
