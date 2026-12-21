#pragma once
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <numeric>
#include <utility>
#include <vector>

// 带总量约束的离散凸函数和 · 二分边际代价
// 找出最后一个需要购买的边际代价，再把并列部分按每类允许的增量分配。
// k[i] 是同类函数份数，取值闭区间 [lb,ub]。返回最优值与各类的取值、份数。方案为空表示总量不可行。
// 参考并致谢 hitonanode/cplib-cpp/combinatorial_opt/convex_sum.hpp
namespace cp {
struct ConvexQuadratic {
    using Int = long long;
    Int a, b, c, lb, ub;
    ConvexQuadratic(Int a, Int b, Int c, Int lb, Int ub) : a(a), b(b), c(c), lb(lb), ub(ub) {}
    Int slope(Int s) const noexcept {
        if (a == 0)
            return b <= s ? ub : lb;
        const Int num = s + a - b, den = a * 2;
        auto ret = num / den;
        if (num < 0 and num % den)
            --ret;
        return ret > ub ? ub : ret < lb ? lb : ret;
    }
    Int eval(Int x) const noexcept { return (a * x + b) * x + c; }

    Int next_cost(Int x) const noexcept { return 2 * a * x - a + b; }
};

struct ConvexCubic {
    int a, lb, ub;
    ConvexCubic(int a, int ub) : a(a), lb(0), ub(ub) {}
    int slope(long long s) const noexcept {
        int lo = lb, hi = ub + 1;
        while (hi - lo > 1) {
            int x = (lo + hi) / 2;
            (next_cost(x) <= s ? lo : hi) = x;
        }
        return lo;
    }
    long long eval(long long x) const noexcept { return (x * x - a) * x; }

    long long next_cost(long long x) const noexcept { return 3 * x * x - 3 * x + 1 - a; }
};

// k[i] 个相同的整数凸函数，所有变量之和为 target。返回最小代价和每类的 (取值,个数)。
// 边际代价绝对值必须严格小于 bound，累计代价与数量用 long long 保存。无解时方案为空。
template <class F>
auto convex_sum(const std::vector<long long> &k, const std::vector<F> &f, long long target,
                long long bound = (1LL << 60)) {
    using I = long long;
    using Result = std::pair<I, std::vector<std::vector<std::pair<I, I>>>>;
    assert(k.size() == f.size() && !k.empty() && bound > 0);
    auto count = [&](I slope) {
        I total = 0;
        for (size_t i = 0; i < k.size(); ++i) {
            assert(k[i] > 0);
            total += k[i] * f[i].slope(slope);
        }
        return total;
    };
    I l = -bound, r = bound;
    if (count(l) > target || count(r) < target)
        return Result{};
    while (l + 1 < r) {
        I mid = std::midpoint(l, r);
        (count(mid) < target ? l : r) = mid;
    }
    I rest = target - count(l);
    Result result;
    result.second.resize(k.size());
    for (size_t i = 0; i < k.size(); ++i) {
        I x = f[i].slope(l), y = f[i].slope(r);
        I add = std::min(rest, (y - x) * k[i]);
        rest -= add;
        I v = x + add / k[i], rem = add % k[i];
        auto record = [&](I a, I b) {
            result.second[i].emplace_back(a, b);
            result.first += f[i].eval(a) * b;
        };
        record(v, k[i] - rem);
        if (rem)
            record(v + 1, rem);
    }
    assert(!rest);
    return result;
}
} // namespace cp
