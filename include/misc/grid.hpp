#pragma once
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <ranges>
#include <utility>
#include <vector>

// 多维下标与网格旋转 · 下标转换 O(d)，旋转 O(nm)
// 以各维大小为进制进行行优先编码，转置后反转每行得到顺时针旋转。
// 坐标从 0 开始，维度乘积需在 size_t 范围内。矩阵要求各行等长。
namespace cp {
// 行优先，下标从 0 开始，各维范围为 [0,shape[i])。
struct MultiIndex {
    std::vector<int> shape;
    size_t total = 1;
    explicit MultiIndex(std::vector<int> dims) : shape(std::move(dims)) {
        for (int n : shape) {
            assert(n > 0 && total <= SIZE_MAX / n);
            total *= n;
        }
    }
    size_t index(const std::vector<int> &x) const {
        assert(x.size() == shape.size());
        size_t id = 0;
        for (int i = 0; i < int(x.size()); ++i) {
            assert(0 <= x[i] && x[i] < shape[i]);
            id = id * shape[i] + x[i];
        }
        return id;
    }
    std::vector<int> position(size_t id) const {
        assert(id < total);
        auto x = shape;
        for (int i = int(shape.size()) - 1; i >= 0; --i) {
            x[i] = id % shape[i];
            id /= shape[i];
        }
        return x;
    }
};
template <class Row> std::vector<Row> transpose(const std::vector<Row> &a) {
    if (a.empty())
        return {};
    std::vector<Row> b(a[0].size());
    for (auto &row : b)
        row.resize(a.size());
    for (size_t i = 0; i < a.size(); ++i) {
        assert(a[i].size() == b.size());
        for (size_t j = 0; j < b.size(); ++j)
            b[j][i] = a[i][j];
    }
    return b;
}
template <class Row> auto rotate90(const std::vector<Row> &a) {
    auto b = transpose(a);
    for (auto &row : b)
        std::ranges::reverse(row);
    return b;
}
} // namespace cp
