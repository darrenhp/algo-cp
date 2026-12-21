#pragma once
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <random>
#include <ranges>
#include <utility>
#include <vector>
#include "../comb/recurrence.hpp"

// 黑盒矩阵、稀疏乘法与 Toeplitz · 递推采样 O(n) 次矩阵向量乘法
// 投影出标量序列并推断线性递推。求行列式时先用随机对角矩阵缩放，幂乘向量则在递推多项式下取余。
// 大素数域随机算法，可能误判。向量从 0 开始。乘法回调必须保持维数。
namespace cp {
// 只用矩阵乘向量。行列从 0 开始，重复边贡献相加。
template <class T> struct SparseMatrix {
    std::vector<std::vector<std::pair<int, T>>> rows;
    int cols;
    explicit SparseMatrix(int n) : SparseMatrix(n, n) {}
    SparseMatrix(int n, int m) : rows(n), cols(m) {}
    int height() const { return int(rows.size()); }
    int width() const { return cols; }
    std::vector<T> transpose_mul(const std::vector<T> &v) const {
        assert(int(v.size()) == height());
        std::vector<T> r(cols);
        for (int i = 0; i < height(); ++i)
            for (auto [j, x] : rows[i])
                r.at(j) += v[i] * x;
        return r;
    }
    void add(int i, int j, T x) {
        assert(0 <= j && j < cols);
        rows.at(i).emplace_back(j, x);
    }
    std::vector<T> operator()(const std::vector<T> &v) const {
        assert(int(v.size()) == cols);
        std::vector<T> r(rows.size());
        for (int i = 0; i < int(rows.size()); ++i)
            for (auto [j, x] : rows[i])
                r[i] += x * v.at(j);
        return r;
    }
};
// n 行 m 列，A[i][j] = diag[m-1+i-j]，卷积后截取中段。
template <class T> struct ToeplitzMatrix {
    std::vector<T> diag;
    std::vector<T> operator()(std::vector<T> v) const {
        assert(!v.empty() && v.size() <= diag.size());
        int l = v.size() - 1;
        auto c = NTT<T>::multiply(diag, std::move(v));
        return {c.begin() + l, c.begin() + diag.size()};
    }
};
// 大素数域上的随机投影，存在误判概率。乘法回调需返回同维向量。
template <class T> struct BlackBox {
    using V = std::vector<T>;
    std::mt19937_64 gen;
    explicit BlackBox(std::uint64_t seed = std::random_device{}()) : gen(seed) {}
    V random_vector(int n) {
        V r(n);
        for (auto &x : r)
            x = T(1 + gen() % (T::mod() - 1));
        return r;
    }
    V recurrence(const auto &mul, V b) {
        int n = b.size();
        V u = random_vector(n);
        FPS<T> s(2 * n);
        for (auto &x : s) {
            x = std::inner_product(u.begin(), u.end(), b.begin(), T{});
            b = mul(b);
        }
        return Recurrence<T>::infer(s);
    }
    // 投影所得的候选最小多项式，系数从常数项到最高次。
    V minimal_polynomial(int n, const auto &mul) {
        auto c = recurrence(mul, random_vector(n));
        std::ranges::reverse(c);
        for (T &x : c)
            x = -x;
        c.push_back(1);
        return c;
    }
    // 求 A x = b 的一组解。传入列数、A 与转置乘向量的回调。返回前代回验证。
    // false 表示未找到解。随机投影可能失败，不能据此断言无解。
    std::pair<bool, V> solve(int cols, const auto &mul, const auto &transpose_mul, const V &b) {
        if (std::ranges::all_of(b, [](T x) { return x == T{}; }))
            return {true, V(cols)};
        for (int retry = 0; retry < 4; ++retry) {
            auto l = random_vector(b.size()), r = random_vector(cols);
            auto project = [&](V x) {
                for (size_t i = 0; i < x.size(); ++i)
                    x[i] *= l[i];
                auto v = transpose_mul(x);
                for (int i = 0; i < cols; ++i)
                    v[i] *= r[i];
                return v;
            };
            auto normal = [&](const V &x) { return project(mul(x)); };
            V v = project(b), c = recurrence(normal, v);
            if (c.empty() || c.back() == T{})
                continue;
            // 若 B^d v 等于前 d 项的线性组合，常数项非零时可消去一个 B。
            V x(cols);
            for (int i = int(c.size()) - 1; i >= 0; --i) {
                T f = i == 0 ? T(1) : -c[i - 1];
                for (int j = 0; j < cols; ++j)
                    x[j] += f * v[j];
                if (i)
                    v = normal(v);
            }
            T inv = T(1) / c.back();
            for (T &a : x)
                a *= inv;
            if (mul(x) == b)
                return {true, std::move(x)};
        }
        return {false, {}};
    }
    T determinant(int n, const auto &mul) {
        if (!n)
            return T(1);
        for (int attempt = 0; attempt < 3; ++attempt) {
            auto d = random_vector(n);
            auto c = recurrence(
                [&](V v) {
                    for (int i = 0; i < n; ++i)
                        v[i] *= d[i];
                    return mul(v);
                },
                random_vector(n));
            if (int(c.size()) == n) {
                T result = n % 2 ? c.back() : -c.back();
                for (T x : d)
                    result /= x;
                return result;
            }
        }
        return T{};
    }
    V power(const auto &mul, unsigned long long k, V b) {
        if (!k)
            return b;
        auto c = recurrence(mul, b);
        int n = c.size();
        V result(b.size());
        if (!n)
            return result;
        FPS<T> p(n + 1);
        p[n] = 1;
        for (int i = 0; i < n; ++i)
            p[n - 1 - i] = -c[i];
        FPS<T> r{1}, x{0, 1};
        for (; k; k >>= 1) {
            if (k & 1)
                r = (r * x).divmod(p).second;
            if (k > 1)
                x = (x * x).divmod(p).second;
        }
        for (T a : r) {
            for (size_t i = 0; i < b.size(); ++i)
                result[i] += a * b[i];
            b = mul(b);
        }
        return result;
    }
};
} // namespace cp
