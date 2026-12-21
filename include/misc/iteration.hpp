#pragma once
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
