#pragma once
#include "tree_fold.hpp"
// 树上仿射路径复合求和 · 期望均摊 O(log² n)
// 点和边节点统一从 0 编号。边变换双向相同。查询 subtree(r,r).sum，r 必须为原顶点。所有点与边在查询前分别赋值。
namespace cp {
template <class T> struct AffineTreeSum {
    struct S {
        T a = 1, b = 0, sum = 0, count = 0;
    };
    struct Rake {
        struct S {
            T sum = 0, count = 0;
        };
        static S e() { return {}; }
        static S op(S x, S y) { return {x.sum + y.sum, x.count + y.count}; }
    };
    static S identity() { return {}; }
    static S vertex(T x) { return {1, 0, x, 1}; }
    static S edge(T a, T b) { return {a, b, 0, 0}; }
    static S merge(S f, S g) {
        return {f.a * g.a, f.a * g.b + f.b, f.sum + f.a * g.sum + f.b * g.count, f.count + g.count};
    }
    static typename Rake::S branch(S x) { return {x.sum, x.count}; }
    static S attach(S x, typename Rake::S v) { return merge(x, {1, 0, v.sum, v.count}); }
};
} // namespace cp
