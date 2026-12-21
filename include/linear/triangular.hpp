#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include <functional>

// 定长上三角矩阵 · 乘法 O(n³)
// 按列压缩只保存上三角，乘积第 i,j 项只枚举 i 到 j。
// 下标从 0 开始。读写存储仅访问 i≤j。
namespace cp {
// 从 0 开始，只存上三角含对角线。乘法略过下三角的零。
template <class T, int N = 3> struct UpperTriangular {
    std::array<T, N *(N + 1) / 2> a{};
    auto &operator()(int i, int j) {
        assert(0 <= i && i <= j && j < N);
        return a[j * (j + 1) / 2 + i];
    }
    T operator()(int i, int j) const { return i <= j ? a[j * (j + 1) / 2 + i] : T{}; }
    static UpperTriangular identity() {
        UpperTriangular r;
        for (int i = 0; i < N; ++i)
            r(i, i) = 1;
        return r;
    }
    UpperTriangular operator*(const UpperTriangular &b) const {
        UpperTriangular r;
        for (int j = 0; j < N; ++j)
            for (int i = 0; i <= j; ++i)
                for (int k = i; k <= j; ++k)
                    r(i, j) += (*this)(i, k) * b(k, j);
        return r;
    }
    UpperTriangular operator+(const UpperTriangular &b) const {
        auto c = *this;
        for (size_t i = 0; i < a.size(); ++i)
            c.a[i] += b.a[i];
        return c;
    }
    UpperTriangular operator-() const {
        auto c = *this;
        for (auto &x : c.a)
            x = -x;
        return c;
    }
    auto operator<=>(const UpperTriangular &) const = default;
};
} // namespace cp
