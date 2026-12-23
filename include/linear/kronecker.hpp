#pragma once
#include <vector>
#include <cassert>
#include <cstddef>

// Kronecker 积作用与多维变换 · N 个元素，各维长度 dᵢ，稠密矩阵 O(N∑dᵢ)
// 维度从 0 开始，第 0 维变化最快。传入矩阵顺序 A₀,…,Aₖ，实际作用为 Aₖ⊗…⊗A₀。空维度对应一个标量，矩阵必须为非空方阵。
namespace cp {
template <class T, class F>
void axis_transform(std::vector<T> &v, const std::vector<int> &dims, F transform) {
    std::size_t s = 1;
    for (int k = 0; k < int(dims.size()); ++k) {
        int d = dims[k];
        assert(d > 0 && s <= v.size() / d && v.size() % (s * d) == 0);
        std::vector<T> line(d);
        for (std::size_t i = 0; i < v.size(); i += s * d)
            for (std::size_t j = i; j < i + s; ++j) {
                for (int t = 0; t < d; ++t)
                    line[t] = v[j + t * s];
                transform(k, line);
                assert(int(line.size()) == d);
                for (int t = 0; t < d; ++t)
                    v[j + t * s] = line[t];
            }
        s *= d;
    }
    assert(s == v.size());
}
template <class T> void kronecker(std::vector<T> &v, const std::vector<std::vector<std::vector<T>>> &a) {
    std::vector<int> dims;
    for (auto &x : a)
        dims.push_back(x.size());
    axis_transform(v, dims, [&](int k, auto &x) {
        auto old = x;
        for (int i = 0; i < dims[k]; ++i) {
            assert(int(a[k][i].size()) == dims[k]);
            x[i] = T{};
            for (int j = 0; j < dims[k]; ++j)
                x[i] += a[k][i][j] * old[j];
        }
    });
}
template <class T> void kronecker_power(std::vector<T> &v, const std::vector<std::vector<T>> &a, int k) {
    assert(k >= 0);
    kronecker(v, std::vector<std::vector<std::vector<T>>>(k, a));
}
} // namespace cp
