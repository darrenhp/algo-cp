#pragma once
#include <algorithm>
#include <cassert>
#include <functional>
#include <type_traits>
#include <utility>
#include <vector>

namespace cp {
// 移动端点在闭区间 [from,to] 内时，查询值均为 value，共 to-from+1 个端点。
template <class T> struct ProdRun {
    T value;
    int from, to;
    bool operator==(const ProdRun &) const = default;
};

namespace detail {
// 按扩展顺序合并等值段。要求投影值一旦改变就不再变回，k 段共 O(k log n)。
template <bool Left, class Tree, class Proj>
auto prod_runs(Tree &tree, [[maybe_unused]] int n, int fixed, int from, int to, Proj proj) {
    using S = decltype(tree.prod(0, 0));
    using T = std::remove_cvref_t<std::invoke_result_t<Proj &, const S &>>;
    std::vector<ProdRun<T>> runs;
    assert(0 <= fixed && fixed <= n);
    assert(from > to || (0 <= from && to <= n && (Left ? to <= fixed : fixed <= from)));
    while (from <= to) {
        const S cur = Left ? tree.prod(to, fixed) : tree.prod(fixed, from);
        T value = std::invoke(proj, cur);
        if (from == to) {
            runs.push_back({std::move(value), from, to});
            break;
        }
        // 用已算出的 cur 作为初值，只在新增部分上二分，起点一定通过判定。
        auto same = [&](const S &next) { return std::invoke(proj, next) == value; };
        if constexpr (Left) {
            int lo = std::max(from, tree.min_left(to, same, cur));
            runs.push_back({std::move(value), lo, to});
            to = lo - 1;
        } else {
            int hi = std::min(to, tree.max_right(from, same, cur));
            runs.push_back({std::move(value), from, hi});
            if (hi == to) break;
            from = hi + 1;
        }
    }
    return runs;
}
}
}
