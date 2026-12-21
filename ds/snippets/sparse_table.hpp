#pragma once
#include <cassert>
#include <vector>

namespace cp {

// 稀疏表 · O(1) 查询
// 参考并致谢 hitonanode/cplib-cpp/sparse_table/sparse_table.hpp
// prod(l,r) 左闭右开。op 需结合且幂等，空区间返回 e()。
// cp::SparseTable<int, +[](int a, int b) { return a < b ? a : b; },
// +[]() {
// return 100;
// }>
// s({4, 2, 7});
// assert(s.prod(1, 3) == 2);
template <class S, S (*op)(S, S), S (*e)()> struct SparseTable {
    int N, lgN;
    std::vector<std::vector<S>> d;
    std::vector<int> lgx_table;
    SparseTable() {}
    SparseTable(const std::vector<S> &sequence) : N(sequence.size()) {
        lgx_table.resize(N + 1);
        for (int i = 2; i < N + 1; ++i)
            lgx_table[i] = lgx_table[i >> 1] + 1;
        lgN = lgx_table[N] + 1;
        d.assign(lgN, std::vector<S>(N, e()));
        d[0] = sequence;
        for (int h = 1; h < lgN; ++h) {
            for (int i = 0; i + (1 << h) <= N; ++i) {
                d[h][i] = op(d[h - 1][i], d[h - 1][i + (1 << (h - 1))]);
            }
        }
    }
    S prod(int l, int r) const {
        assert(l >= 0 and r <= N);
        if (l >= r) return e();
        int h = lgx_table[r - l];
        return op(d[h][l], d[h][r - (1 << h)]);
    }
};

}
