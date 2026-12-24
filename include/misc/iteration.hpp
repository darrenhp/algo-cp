#pragma once
#include <cstdint>
#include <limits>
#include <type_traits>
#include <algorithm>
#include <atomic>
#include <bit>
#include <bitset>
#include <cassert>
#include <cmath>
#include <concepts>
#include <cstddef>
#include <exception>
#include <functional>
#include <mutex>
#include <numeric>
#include <stdexcept>
#include <thread>
#include <utility>
#include <vector>

// 二分、分组、组合枚举与位集分派 · 二分 O(log n)，分组 O(n)
// 按相邻键切分连续段。组合从最右可递增的位置推进。按实际位宽选用编译期 bitset，也可以并行分发独立任务。
// 下标从 0 开始，区间 [l,r)。parallel_for 只用于互不干扰的任务，需确认评测环境支持多线程。
namespace cp {
// 按相邻相等键分组，返回从 0 开始的半开区间。
template <class R, class Key = std::identity> auto group_runs(const R &a, Key key = {}) {
    std::vector<std::pair<int, int>> out;
    for (int i = 0; i < int(a.size());) {
        int j = i + 1;
        while (j < int(a.size()) && std::invoke(key, a[i]) == std::invoke(key, a[j]))
            ++j;
        out.emplace_back(i, j);
        i = j;
    }
    return out;
}
// 枚举 [0,n) 内严格递增的 k 元组。末组返回 false，保持原值。
inline bool next_combination(std::vector<int> &a, int n) {
    for (int i = int(a.size()) - 1; i >= 0; --i)
        if (a[i] < n - int(a.size()) + i) {
            ++a[i];
            for (int j = i + 1; j < int(a.size()); ++j)
                a[j] = a[j - 1] + 1;
            return true;
        }
    return false;
}
// [l,r) 上第一个为真的位置，不存在返回 r。
template <std::integral T, class F> T bisect_first(T l, T r, F f) {
    while (l < r) {
        T m = std::midpoint(l, r);
        if (f(m))
            r = m;
        else
            l = m + 1;
    }
    return l;
}
// 在 [l,r) 上倍增找第一个真值，无解返回 r。要求谓词先假后真。
template <std::integral T, class F> T exponential_first(T l, T r, F f) {
    using U = std::make_unsigned_t<T>;
    if (l == r || f(l))
        return l;
    U step = 1;
    while (step < U(U(r) - U(l))) {
        T next = l + T(step);
        if (f(next))
            return bisect_first<T>(l + 1, next, std::ref(f));
        l = next;
        constexpr U cap = std::numeric_limits<T>::max();
        step = step > cap / 2 ? cap : step * 2;
    }
    return bisect_first<T>(l + 1, r, std::ref(f));
}
// 非空整数区间 [l,r)，严格下降、最小平台、严格上升，返回最左最小点。
template <std::integral T, class F> T discrete_argmin(T l, T r, F f) {
    assert(l < r);
    return bisect_first<T>(l, r - 1, [&](T m) { return !(f(T(m + 1)) < f(m)); });
}
// 实数闭区间 [from,to] 上三分求单谷函数的一个近似最小点。
template <std::floating_point T, class F> T ternary_argmin(T from, T to, F f, int rounds = 120) {
    for (int i = 0; i < rounds; ++i) {
        T a = std::lerp(from, to, T(1) / 3), b = std::lerp(from, to, T(2) / 3);
        if (f(b) < f(a))
            from = a;
        else
            to = b;
    }
    return std::midpoint(from, to);
}
// 降序遍历 mask 的所有子集，包括自身与空集。
template <class F> void for_each_submask(std::uint64_t mask, F visit) {
    for (auto x = mask;; x = (x - 1) & mask) {
        visit(x);
        if (!x)
            break;
    }
}
// 只遍历含 k 个置位的子集，每项 O(k+1)。k=0 时只访问空集。
template <class F> void for_each_submask(std::uint64_t mask, int k, F visit) {
    int n = std::popcount(mask);
    if (k < 0 || k > n)
        return;
    std::uint64_t bits[64];
    for (int i = 0; i < n; ++i, mask &= mask - 1)
        bits[i] = mask & -mask;
    std::vector<int> p(k);
    std::iota(p.begin(), p.end(), 0);
    do {
        std::uint64_t x = 0;
        for (int j : p)
            x |= bits[j];
        visit(x);
    } while (next_combination(p, n));
}
// 选择不小于 n 的最小二次幂作为位集宽度，回调对所有宽度返回同类型。
template <size_t Max, size_t W = 1, class F> decltype(auto) dispatch_bitset(size_t n, F &&f) {
    static_assert(std::has_single_bit(Max));
    if (n > Max)
        throw std::length_error("位集超限");
    if constexpr (W < Max)
        if (n > W)
            return dispatch_bitset<Max, 2 * W>(n, std::forward<F>(f));
    return f(std::bitset<W>{});
}
// 将任务下标 [0,n) 分配给线程。回调写入互不重叠的位置，异常在所有线程退出后重抛。
template <class F> void parallel_for(int n, int workers, F f) {
    assert(n >= 0 && workers > 0);
    std::atomic<int> next = 0;
    std::exception_ptr failure;
    std::mutex m;
    std::vector<std::jthread> pool;
    for (int k = 0; k < std::min(n, workers); ++k)
        pool.emplace_back([&] {
            try {
                for (;;) {
                    int i = next++;
                    if (i >= n)
                        break;
                    f(i);
                }
            } catch (...) {
                std::lock_guard lock(m);
                if (!failure)
                    failure = std::current_exception();
                next = n;
            }
        });
    pool.clear();
    if (failure)
        std::rethrow_exception(failure);
}
} // namespace cp
