#pragma once
#include <algorithm>
#include <cassert>
#include <cmath>
#include <concepts>
#include <initializer_list>
#include <optional>
#include <utility>
#include <vector>

namespace cp {
// 矩阵乘法、幂、消元。消元要求域上除法。浮点类型使用列主元。
template <class T> struct Matrix {
    int n, m;
    std::vector<std::vector<T>> a;
    Matrix(int n, int m) : n(n), m(m), a(n, std::vector<T>(m)) {}
    // 各行等长，行列从 0 开始。Matrix a(v) 推导元素类型，Matrix a(std::move(v)) 接管存储。
    explicit Matrix(std::vector<std::vector<T>> rows)
        : n(rows.size()), m(n ? rows.front().size() : 0), a(std::move(rows)) {
        for (const auto &r : a) assert(int(r.size()) == m);
    }
    Matrix(std::initializer_list<std::vector<T>> rows)
        : Matrix(std::vector<std::vector<T>>(rows)) {}
    // 指定不同的元素类型时逐行转换，例如用二维 int 数组构造 Matrix<mint>。
    template <class U> requires std::constructible_from<T, const U &>
    explicit Matrix(const std::vector<std::vector<U>> &rows)
        : n(rows.size()), m(n ? rows.front().size() : 0) {
        a.reserve(n);
        for (const auto &r : rows) {
            assert(int(r.size()) == m);
            a.emplace_back(r.begin(), r.end());
        }
    }
    auto &operator[](int i) { return a[i]; }
    const auto &operator[](int i) const { return a[i]; }
    static Matrix identity(int n) {
        Matrix r(n,n);
        for (int i = 0; i < n; ++i) r[i][i] = 1;
        return r;
    }
    std::vector<T> operator*(const std::vector<T> &v) const {
        assert(int(v.size()) == m);
        std::vector<T> ans(n);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < m; ++j) ans[i] += a[i][j] * v[j];
        return ans;
    }
    Matrix operator*(const Matrix &b) const {
        assert(m == b.n);
        Matrix r(n,b.m);
        for (int i = 0; i < n; ++i)
            for (int k = 0; k < m; ++k)
                for (int j = 0; j < b.m; ++j) r[i][j] += a[i][k]*b[k][j];
        return r;
    }
    Matrix pow(long long k) const {
        assert(n == m && k >= 0);
        Matrix b = *this, r = identity(n);
        while (k) {
            if (k & 1) r = r*b;
            k >>= 1;
            if (k) b = b*b;
        }
        return r;
    }

    static bool zero(T v, double eps) {
        if constexpr (std::floating_point<T>) return std::abs(v) <= eps;
        else return v == T(0);
    }
    std::pair<std::vector<int>,T> reduce(int cols, double eps = 1e-10) {
        static_assert(!std::integral<T>, "Elimination needs field division");
        assert(0 <= cols && cols <= m);
        T det = 1;
        std::vector<int> pivots;
        int r = 0;
        for (int j = 0; j < cols && r < n; ++j) {
            int p = r;
            for (int i = r+1; i < n; ++i) {
                if constexpr (std::floating_point<T>) {
                    if (std::abs(a[i][j]) > std::abs(a[p][j])) p = i;
                } else if (zero(a[p][j],eps)) p = i;
            }
            if (zero(a[p][j],eps)) continue;
            if (p != r) { std::swap(a[p],a[r]); det = -det; }
            T x = a[r][j];
            det *= x;
            for (int k = j; k < m; ++k) a[r][k] /= x;
            for (int i = 0; i < n; ++i) if (i != r) {
                T f = a[i][j];
                for (int k = j; k < m; ++k) a[i][k] -= f*a[r][k];
            }
            pivots.push_back(j);
            ++r;
        }
        return {pivots,det};
    }
    int rank(double eps = 1e-10) const { return Matrix(*this).reduce(m,eps).first.size(); }
    T determinant(double eps = 1e-10) const {
        assert(n == m);
        auto [p,d] = Matrix(*this).reduce(n,eps);
        return int(p.size()) == n ? d : T(0);
    }
    std::optional<Matrix> inverse(double eps = 1e-10) const {
        assert(n == m);
        Matrix b(n,2*n), r(n,n);
        for (int i = 0; i < n; ++i) {
            std::copy(a[i].begin(),a[i].end(),b[i].begin());
            b[i][n+i] = 1;
        }
        if (int(b.reduce(n,eps).first.size()) != n) return std::nullopt;
        for (int i = 0; i < n; ++i) std::copy_n(b[i].begin()+n,n,r[i].begin());
        return r;
    }
    struct Solution { std::vector<T> x; int free_variables; };
    std::optional<Solution> solve(const std::vector<T> &rhs, double eps = 1e-10) const {
        assert(int(rhs.size()) == n);
        Matrix b = *this;
        for (int i = 0; i < n; ++i) b[i].push_back(rhs[i]);
        ++b.m;
        auto p = b.reduce(m,eps).first;
        for (int i = p.size(); i < n; ++i) if (!zero(b[i][m],eps)) return std::nullopt;
        Solution result{std::vector<T>(m), m-int(p.size())};
        for (int i = 0; i < int(p.size()); ++i) result.x[p[i]] = b[i][m];
        return result;
    }
};
}
