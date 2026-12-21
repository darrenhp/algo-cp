#pragma once
#include "monoid.hpp"
#include <bit>
#include <cassert>
#include <utility>
#include <vector>

namespace cp {
// 静态稀疏表。M::op 需结合且幂等，构建 O(n log n)，查询 O(1)。
// 参考并致谢 hitonanode/cplib-cpp/sparse_table/sparse_table.hpp
// cp::MinSparseTable<int> t({4, 2, 7});
// assert(t.prod(1, 3) == 2);
template <class M> class SparseTable {
    using S = typename M::S;
    std::vector<std::vector<S>> rows;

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
};

template <class T> using MinSparseTable = SparseTable<MinMonoid<T>>;
template <class T> using MaxSparseTable = SparseTable<MaxMonoid<T>>;
// GCD 的输入为非负整数，空区间返回 0。
template <class T> using GcdSparseTable = SparseTable<GcdMonoid<T>>;
}
