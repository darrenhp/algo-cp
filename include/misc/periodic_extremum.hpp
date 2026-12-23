#pragma once
#include <functional>
#include <utility>
#include <cassert>

// 周期序列局部极值 · O(log n) 次求值
// 周期 n≥1，回调只接收 [0,n) 下标，返回 {值,下标}。传 std::greater<> 求局部最大。只保证局部极值。
namespace cp {
template <class F, class Compare = std::less<>>
auto periodic_extremum(long long n, F f, Compare comp = {}) {
    assert(n >= 1);
    long long l = 0, r = n, m = 1;
    if (n == 1)
        return std::pair{f(0), 0LL};
    if (comp(f(n - 1), f(1)))
        m = n - 1;
    auto best = f(m);
    if (!comp(best, f(0)))
        return std::pair{f(0), 0LL};
    while (r - l > 2) {
        long long x = m - l > r - m ? l + (m - l) / 2 : m + (r - m) / 2;
        auto val = f(x);
        if (comp(val, best)) {
            std::swap(x, m);
            best = val;
        }
        (x < m ? l : r) = x;
    }
    return std::pair{best, m};
}
} // namespace cp
