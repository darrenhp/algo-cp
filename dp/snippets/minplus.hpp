#pragma once
#include "smawk.hpp"
#include <functional>
#include <vector>

// 单侧凸 min-plus 卷积 · n+m
// 一列凸、一列任意，不能同时归并两列差分。
namespace cp {
template <class T, class Better>
std::vector<T> convex_convolve(const std::vector<T> &a, const std::vector<T> &b,
                       Better better, std::vector<int> *arg) {
    int n = a.size(), m = b.size();
    if (!n || !m) {
        if (arg) arg->clear();
        return {};
    }
    auto val = [&](int k, int i) { return a[i] + b[k-i]; };
    auto opt = smawk_argmin(n + m - 1, n, [&](int k, int x, int y) {
        if (x > k) return false;
        if (k-y >= m) return true;
        return better(val(k, x), val(k, y));
    });
    std::vector<T> c(n + m - 1);
    for (int k = 0; k < n + m - 1; ++k) c[k] = val(k, opt[k]);
    if (arg) arg->swap(opt);
    return c;
}

template <class T>
std::vector<T> minplus(const std::vector<T> &a, const std::vector<T> &b,
                       std::vector<int> *arg = nullptr) {
    return convex_convolve(a, b, std::less<>{}, arg);
}
template <class T>
std::vector<T> maxplus(const std::vector<T> &a, const std::vector<T> &b,
                       std::vector<int> *arg = nullptr) {
    return convex_convolve(a, b, std::greater<>{}, arg);
}
}
