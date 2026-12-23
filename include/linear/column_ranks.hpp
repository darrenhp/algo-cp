#pragma once
#include <cassert>
#include <vector>
#include <utility>

// 所有列子集的秩 · n 行 m 列，O(nm² + 2ᵐ) 时间，O(2ᵐ + m²) 额外空间
// 使用精确域元素，m 在 [0,25]，位 i 对应第 i 列，空集秩为 0。显式传入列数，支持零行。
namespace cp {
template <class T> std::vector<int> column_ranks(int m, const std::vector<std::vector<T>> &a) {
    assert(0 <= m && m <= 25);
    std::vector<std::vector<T>> basis(m);
    auto insert = [&](int l, std::vector<T> v) {
        for (int j = l; j < m; ++j) {
            T x = v[j - l];
            if (x == T(0))
                continue;
            if (basis[j].empty()) {
                T inv = T(1) / x;
                for (int k = j; k < m; ++k)
                    basis[j].push_back(v[k - l] * inv);
                return j;
            }
            for (int k = j; k < m; ++k)
                v[k - l] -= x * basis[j][k - j];
        }
        return -1;
    };
    for (const auto &row : a) {
        assert(int(row.size()) == m);
        insert(0, row);
    }
    std::vector<int> r(1 << m);
    auto dfs = [&](auto &&self, int i, int mask, int rank) -> void {
        if (i == m) {
            r[mask] = rank;
            return;
        }
        auto &b = basis[i];
        self(self, i + 1, mask | (1 << i), rank + !b.empty());
        int j = b.empty() ? -1 : insert(i + 1, std::vector<T>(b.begin() + 1, b.end()));
        self(self, i + 1, mask, rank);
        if (j >= 0)
            basis[j].clear();
    };
    dfs(dfs, 0, 0, 0);
    return r;
}
} // namespace cp
