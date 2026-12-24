#pragma once
#include "static_top_tree.hpp"
#include "../../comb/ntt.hpp"
#include <array>

namespace cp {
// 静态顶树上的匹配计数与树形矩阵行列式，参考并致谢 maspypy/library/graph/count_matching_on_tree.hpp。
// 按匹配边数或多项式次数升序返回。NTT 卷积时 O(n log² n) 时间，顶树缓存 O(n log n) 空间。
namespace detail {
template <class M> struct TreeMatchingDP {
    using Poly = std::vector<M>;
    // 轻分支按是否占用连接点分类，重链矩阵按两端是否还可连接分类。
    struct Point {
        Poly free, used;
    };
    using Path = std::array<std::array<Poly, 2>, 2>;
    std::vector<M> edge, diagonal;
    int step;
    static Poly add(Poly a, const Poly &b) {
        if (a.size() < b.size())
            a.resize(b.size());
        for (int i = 0; i < int(b.size()); ++i)
            a[i] += b[i];
        return a;
    }
    static Poly mul(const Poly &a, const Poly &b) {
        if (a.empty() || b.empty())
            return {};
        return NTT<M>::multiply(a, b);
    }
    Poly take(Poly a, int e) const {
        if (a.empty() || edge[e] == M{})
            return {};
        for (auto &x : a)
            x *= edge[e];
        a.insert(a.begin(), step, M{});
        return a;
    }
    Point add_edge(const Path &a, int e) const { return {a[0][0], take(a[1][0], e)}; }
    Point rake(const Point &a, const Point &b) const {
        return {mul(a.free, b.free), add(mul(a.used, b.free), mul(a.free, b.used))};
    }
    Path add_vertex(const Point &p, int u) const {
        Path a;
        a[0][1] = a[1][0] = p.free;
        a[0][0] = add(p.free, p.used);
        // 未匹配的顶点贡献 1−x A[u][u]。计数模式下恒为 1。
        if (!diagonal.empty() && diagonal[u] != M{})
            a[0][0] = add(a[0][0], mul(p.free, {0, -diagonal[u]}));
        return a;
    }
    Path vertex(int u) const { return add_vertex({{1}, {}}, u); }
    Path compress(const Path &a, const Path &b, int e) const {
        Path c;
        for (int i = 0; i < 2; ++i)
            for (int j = 0; j < 2; ++j) {
                // 连接边不选，或两端都空闲并选中该边。
                c[i][j] = add(mul(a[i][0], b[0][j]), take(mul(a[i][1], b[1][j]), e));
            }
        return c;
    }
    template <class G> Poly solve(G &g, int root) const {
        StaticTopTree st(g, root);
        StaticTopTreeDP dp(st, *this);
        return dp.all_prod()[0][0];
    }
};
} // namespace detail
// 输入非空有根树，0 基，按父到子调用 arc。第 k 项是选 k 条边的匹配数，含空匹配，忽略原边权。
template <class M = mint, class T> std::vector<M> tree_matchings(AdjGraph<T> g, int root = 0) {
    assert(g.size());
    detail::TreeMatchingDP<M> info{std::vector<M>(g.size() - 1, 1), {}, 1};
    auto ans = info.solve(g, root);
    ans.resize(g.size() / 2 + 1);
    return ans;
}
// 返回 det(I−xA) 的 n+1 项系数。反转即 det(xI−A) 的升幂系数。
// 树形同上。weight(i,j) 提供对角线和树边两个方向的矩阵元素，其余视为 0。
template <class M = mint, class T, class Weight>
std::vector<M> tree_determinant(AdjGraph<T> g, Weight weight, int root = 0) {
    int n = g.size();
    assert(n > 0 && g.es == n - 1);
    detail::TreeMatchingDP<M> info{std::vector<M>(n - 1), std::vector<M>(n), 2};
    for (int u = 0; u < n; ++u) {
        info.diagonal[u] = weight(u, u);
        for (auto e : g[u])
            info.edge[e.idx] = -M(weight(u, e.to)) * M(weight(e.to, u));
    }
    auto ans = info.solve(g, root);
    ans.resize(n + 1);
    return ans;
}
} // namespace cp
