#pragma once
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>
#include "matrix.hpp"
#include "../comb/fps.hpp"

// Frobenius 标准形与不变因子 · 多项式行列消元，适合小矩阵
// 精确模域上计算。返回 {P,F,不变因子}，满足 AP=PF，系数按低次到高次。中间多项式可能膨胀。
namespace cp {
template <class M> struct FrobeniusForm {
    Matrix<M> basis, form;
    std::vector<FPS<M>> factors;
};
template <class M> FrobeniusForm<M> frobenius_form(const Matrix<M> &a) {
    using F = FPS<M>;
    using V = std::vector<M>;
    int n = a.n;
    assert(a.m == n);
    std::vector<std::vector<F>> d(n, std::vector<F>(n));
    std::vector<V> g(n, V(n));
    for (int i = 0; i < n; ++i) {
        g[i][i] = 1;
        for (int j = 0; j < n; ++j) {
            d[i][j] = {-a[i][j], M(i == j)};
            d[i][j].trim();
        }
    }
    auto row = [&](int i, int k, const F &q) {
        for (int j = 0; j < n; ++j)
            if (!d[k][j].empty()) {
                d[i][j] -= d[k][j] * q;
                d[i][j].trim();
            }
        V v(n);
        for (int j = q.len(); j-- > 0;) {
            v = a * v;
            for (int t = 0; t < n; ++t)
                v[t] += q[j] * g[i][t];
        }
        for (int t = 0; t < n; ++t)
            g[k][t] += v[t];
    };
    Matrix<M> p(n, n), f(n, n);
    std::vector<F> factors;
    int start = 0;
    for (int k = 0; k < n; ++k) {
        while (true) {
            int x = -1, y = -1;
            for (int i = k; i < n; ++i)
                for (int j = k; j < n; ++j)
                    if (!d[i][j].empty() && (x < 0 || d[i][j].len() < d[x][y].len()))
                        x = i, y = j;
            assert(x >= 0);
            std::swap(d[k], d[x]);
            std::swap(g[k], g[x]);
            for (auto &r : d)
                std::swap(r[k], r[y]);
            bool retry = false;
            for (int i = k + 1; i < n; ++i)
                if (!d[i][k].empty()) {
                    auto q = d[i][k].divmod(d[k][k]).first;
                    row(i, k, q);
                    retry |= !d[i][k].empty();
                }
            if (retry)
                continue;
            for (int j = k + 1; j < n; ++j)
                if (!d[k][j].empty()) {
                    d[k][j] = d[k][j].divmod(d[k][k]).second;
                    retry |= !d[k][j].empty();
                }
            if (retry)
                continue;
            for (int i = k + 1; i < n && !retry; ++i)
                for (int j = k + 1; j < n; ++j)
                    if (!d[i][j].divmod(d[k][k]).second.empty()) {
                        row(k, i, F{M(-1)});
                        retry = true;
                        break;
                    }
            if (!retry)
                break;
        }
        auto h = d[k][k];
        h /= h.back();
        int m = h.deg();
        if (!m)
            continue;
        factors.push_back(h);
        auto v = g[k];
        for (int j = 0; j < m; ++j) {
            for (int i = 0; i < n; ++i)
                p[i][start + j] = v[i];
            if (j + 1 < m)
                f[start + j + 1][start + j] = 1;
            f[start + j][start + m - 1] = -h[j];
            v = a * v;
        }
        start += m;
    }
    assert(start == n);
    return {std::move(p), std::move(f), std::move(factors)};
}
} // namespace cp
