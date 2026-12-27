#pragma once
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
// 在指定端点范围内按扩展顺序合并等值段。投影值改变后不能变回，k 段共 O(k log n)。
template <bool Left, class Tree, class Proj>
auto prod_runs(Tree &tree, [[maybe_unused]] int n, int fixed, int from, int to, Proj proj) {
    using S = decltype(tree.prod(0, 0));
    using T = std::remove_cvref_t<std::invoke_result_t<Proj &, const S &>>;
    std::vector<ProdRun<T>> runs;
    assert(0 <= fixed && fixed <= n);
    assert(from > to || (0 <= from && to <= n && (Left ? to <= fixed : fixed <= from)));
    while (from <= to) {
        S cur = Left ? tree.prod(to, fixed) : tree.prod(fixed, from);
        T value = std::invoke(proj, std::as_const(cur));
        // 仅在 [from,to) 内试拼新块。范围外即使再次出现 value，也不能影响本段的边界。
        auto same = [&](const S &next) { return std::invoke(proj, next) == value; };
        int end = from == to ? from : tree.template boundary<Left>(from, to, same, std::move(cur));
        if constexpr (Left) {
            runs.push_back({std::move(value), end, to});
            to = end - 1;
        } else {
            runs.push_back({std::move(value), from, end});
            if (end == to) break;
            from = end + 1;
        }
    }
    return runs;
}
}
}
