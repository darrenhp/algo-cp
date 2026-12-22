#pragma once
#include <algorithm>
#include <bit>
#include <vector>

// Karatsuba 分治卷积 · 等长 O(n^1.585)，辅助空间 O(n)
// 系数从常数项开始，两输入任一为空返回空。支持加减乘，注意中间值可能比答案大。
namespace cp {
template <class T> std::vector<T> karatsuba(const std::vector<T> &a, const std::vector<T> &b) {
    if (a.empty() || b.empty())
        return {};
    if (a.size() < b.size())
        return karatsuba(b, a);
    int n = std::bit_ceil(b.size());
    std::vector<T> ans(a.size() + b.size() - 1);
    auto mul = [](auto &&self, const T *x, const T *y, int n) -> std::vector<T> {
        std::vector<T> z(2 * n);
        if (n <= 32) {
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    z[i + j] += x[i] * y[j];
            return z;
        }
        int m = n / 2;
        auto l = self(self, x, y, m), r = self(self, x + m, y + m, m);
        std::vector<T> u(m), v(m);
        for (int i = 0; i < m; ++i) {
            u[i] = x[i] + x[i + m];
            v[i] = y[i] + y[i + m];
        }
        auto mid = self(self, u.data(), v.data(), m);
        for (int i = 0; i < n; ++i) {
            z[i] += l[i];
            z[i + n] += r[i];
            z[i + m] += mid[i] - l[i] - r[i];
        }
        return z;
    };
    std::vector<T> y = b;
    y.resize(n);
    for (std::size_t i = 0; i < a.size(); i += n) {
        std::vector<T> x(n);
        std::copy_n(a.begin() + i, std::min<std::size_t>(n, a.size() - i), x.begin());
        auto part = mul(mul, x.data(), y.data(), n);
        for (int j = 0; j < 2 * n && i + j < ans.size(); ++j)
            ans[i + j] += part[j];
    }
    return ans;
}
} // namespace cp
