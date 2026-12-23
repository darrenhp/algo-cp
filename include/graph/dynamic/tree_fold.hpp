#pragma once
#include "link_cut.hpp"
#include "../../ds/extra/fold_map.hpp"
// 动态换根与虚子树聚合 · 期望均摊 O(log² n)，空间 O(n)
// 顶点 0 基，subtree(r,u) 要求连通。Rule 的 merge 从上往下合并实链，Rake 是合并虚孩子的交换幺半群，branch 将链转为虚边，attach 将虚孩子并入点。路径作用仅改变主链点值。
namespace cp {
namespace detail {
template <class Rule> struct VirtualChildren {
    using S = typename Rule::S;
    FoldMap<std::pair<int, int>, typename Rule::Rake> values;
    void insert(int u, int v, const S &x) { values.set({u, v}, Rule::branch(x)); }
    void erase(int u, int v) {
        bool ok = values.erase({u, v});
        assert(ok);
        (void)ok;
    }
    S attach(int u, const S &x) const { return Rule::attach(x, values.prod({u, 0}, {u + 1, 0})); }
};
} // namespace detail
struct TreeSumRule : RangeAddSum {
    using Rake = SumMonoid<long long>;
    static S branch(S x) { return x; }
    static S attach(S x, S y) { return x + y; }
};
template <class Rule = TreeSumRule> using TreeFold = PathLinkCut<Rule, detail::VirtualChildren<Rule>>;
} // namespace cp
