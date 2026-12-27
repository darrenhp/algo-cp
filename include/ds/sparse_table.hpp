#pragma once
#include "detail/prod_runs.hpp"
#include "monoid.hpp"
#include <bit>
#include <cassert>
#include <utility>
#include <vector>

namespace cp {
// 静态稀疏表。M::op 需结合且幂等，构建 O(n log n)，查询 O(1)，二分 O(log n)。
// 参考并致谢 hitonanode/cplib-cpp/sparse_table/sparse_table.hpp
// cp::MinSparseTable<int> t({4, 2, 7});
// assert(t.prod(1, 3) == 2);
template <class M> class SparseTable {
    using S = typename M::S;
    std::vector<std::vector<S>> rows;

    template <bool, class Tree, class Proj>
    friend auto detail::prod_runs(Tree &, int, int, int, int, Proj);

    // 只在 [l,r) 内从大到小试拼整块，每层至多合并一次。向左时保持原数组顺序。
    template <bool Left> int boundary(int l, int r, auto &pred, S acc) const {
        assert(0 <= l && l <= r && r <= size() && pred(acc));
        int p = Left ? r : l, remaining = r - l;
        for (int h = std::bit_width(unsigned(remaining)); h-- > 0;) {
            int len = 1 << h;
            if (len > remaining) continue;
            S next = Left ? M::op(rows[h][p - len], acc) : M::op(acc, rows[h][p]);
            if (pred(next)) {
                acc = std::move(next);
                p += Left ? -len : len;
                remaining -= len;
            }
        }
        return p;
    }

  public:
    explicit SparseTable(std::vector<S> a = {}) {
        int n = a.size();
        rows.push_back(std::move(a));
        for (int half = 1; half <= n / 2; half *= 2) {
            int len = n - 2 * half + 1;
            auto &row = rows.emplace_back();
            const auto &prev = rows[rows.size() - 2];
            row.reserve(len);
            for (int i = 0; i < len; ++i)
                row.push_back(M::op(prev[i], prev[i + half]));
        }
    }
    int size() const { return int(rows.front().size()); }
    // 下标从 0 开始，查询 [l,r)，空区间返回 M::e()。
    S prod(int l, int r) const {
        assert(0 <= l && l <= r && r <= size());
        if (l == r) return M::e();
        int h = std::bit_width(unsigned(r - l)) - 1;
        return M::op(rows[h][l], rows[h][r - (1 << h)]);
    }

    // 固定 l，求使 pred(op(init,prod(l,r))) 成立的最大 r∈[l,n]。
    // 初值 init 默认为单位元，pred(init) 须为真，扩展时只能由真变假。
    template <bool (*pred)(S)> int max_right(int l, S init = M::e()) const {
        return max_right(l, pred, std::move(init));
    }
    template <class F> int max_right(int l, F pred, S init = M::e()) const {
        return boundary<false>(l, size(), pred, std::move(init));
    }
    // 固定 r，求使 pred(op(prod(l,r),init)) 成立的最小 l∈[0,r]。
    // 初值 init 默认为单位元，pred(init) 须为真，扩展时只能由真变假。
    template <bool (*pred)(S)> int min_left(int r, S init = M::e()) const {
        return min_left(r, pred, std::move(init));
    }
    template <class F> int min_left(int r, F pred, S init = M::e()) const {
        return boundary<true>(0, r, pred, std::move(init));
    }

    // 返回 {value,from,to}，闭区间包含两端。proj 默认取整个聚合值，也可用成员指针。
    // 固定 l，按 r 递增合并 [from,to] 中 proj(prod(l,r)) 相同的端点，允许 from=l。
    template <class Proj = std::identity>
    auto right_runs(int l, int from, int to, Proj proj = {}) const {
        return detail::prod_runs<false>(*this, size(), l, from, to, std::move(proj));
    }
    // 默认枚举非空段 r∈[l+1,n]。值改变后不能再变回，如 GCD、最值、按位与或。k 段 O(k log n)。
    template <class Proj = std::identity> auto right_runs(int l, Proj proj = {}) const {
        return right_runs(l, l + 1, size(), std::move(proj));
    }
    // 固定 r，按 l 递减合并 [from,to] 中 proj(prod(l,r)) 相同的端点，允许 to=r。
    template <class Proj = std::identity>
    auto left_runs(int r, int from, int to, Proj proj = {}) const {
        return detail::prod_runs<true>(*this, size(), r, from, to, std::move(proj));
    }
    // 默认枚举非空段 l∈[0,r-1]。同样要求值不回返，返回的每段仍满足 from<=to。
    template <class Proj = std::identity> auto left_runs(int r, Proj proj = {}) const {
        return left_runs(r, 0, r - 1, std::move(proj));
    }
};

template <class T> using MinSparseTable = SparseTable<MinMonoid<T>>;
template <class T> using MaxSparseTable = SparseTable<MaxMonoid<T>>;
// GCD 的输入为非负整数，空区间返回 0。
template <class T> using GcdSparseTable = SparseTable<GcdMonoid<T>>;
}
