#pragma once
#include "tree_fold.hpp"
#include "../../ds/actions.hpp"
// 动态森林的路径和子树联合更新 · 期望均摊 O(log² n)，空间 O(n)
// 顶点 0 基，路径含两端，subtree(r,u) 以 r 为根。查询与更新要求连通。A 需提供可交换的区间作用以及 leaf，标记保持单位元。默认支持仿射变换与求和。
namespace cp {
namespace detail {
template <class A> struct SplitAction {
    using V = typename A::S;
    using Tag = typename A::F;
    struct S {
        V path = A::e(), side = A::e();
    };
    struct F {
        Tag path, side;
    };
    static S identity() { return {}; }
    static S merge(S x, S y) { return {A::op(x.path, y.path), A::op(x.side, y.side)}; }
    static S apply(F f, S x, int) { return {A::mapping(f.path, x.path), A::mapping(f.side, x.side)}; }
    static F compose(F f, F g) {
        return {A::composition(f.path, g.path), A::composition(f.side, g.side)};
    }
    struct Rake {
        using F = Tag;
        struct S {
            V sum = A::e();
            F tag = A::id();
            bool empty = true;
        };
        static S e() { return {}; }
        // 单条边查询须保留延迟标记，多个孩子合并后只读聚合。
        static S op(S x, S y) {
            if (x.empty)
                return y;
            if (y.empty)
                return x;
            return {A::op(x.sum, y.sum), A::id(), false};
        }
        static F id() { return A::id(); }
        static F composition(F f, F g) { return A::composition(f, g); }
        static S mapping(F f, S x) {
            return x.empty ? x : S{A::mapping(f, x.sum), composition(f, x.tag), false};
        }
    };
    static typename Rake::S branch(S x) { return {A::op(x.path, x.side), A::id(), false}; }
    static S attach(S x, typename Rake::S y) { return {x.path, y.sum}; }
};
template <class A> struct LazyBranches : VirtualChildren<SplitAction<A>> {
    using F = typename SplitAction<A>::F;
    void spread(int u, F f) { this->values.apply({u, 0}, {u + 1, 0}, f.side); }
    F pending(int u, int v) const {
        auto tag = this->values.prod({u, v}, {u, v + 1}).tag;
        return {tag, tag};
    }
};
} // namespace detail
template <class A = AffineSumAction<>> class LazyForest {
    using Rule = detail::SplitAction<A>;
    using S = typename A::S;
    using F = typename A::F;
    PathLinkCut<Rule, detail::LazyBranches<A>> t;

  public:
    explicit LazyForest(int n) : t(n) {
        for (int i = 0; i < n; i++)
            set(i, A::leaf(0));
    }
    bool link(int u, int v) { return t.link(u, v); }
    bool cut(int u, int v) { return t.cut(u, v); }
    bool same(int u, int v) { return t.same(u, v); }
    void set(int u, S x) { t.set(u, {x, A::e()}); }
    S get(int u) { return t.get(u).path; }
    S prod_path(int u, int v) { return t.prod_path(u, v).path; }
    void apply_path(int u, int v, F f) { t.apply_path(u, v, {f, A::id()}); }
    S subtree(int r, int u) {
        auto x = t.subtree(r, u);
        return A::op(x.path, x.side);
    }
    void apply_subtree(int r, int u, F f) {
        t.expose(r, u);
        auto &x = t.t[u].val.path;
        x = A::mapping(f, x);
        t.branches.spread(u, {A::id(), f});
        t.pull(u);
    }
};
} // namespace cp
