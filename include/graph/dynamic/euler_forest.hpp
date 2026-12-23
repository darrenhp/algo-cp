#pragma once
#include "../../ds/extra/splay.hpp"
#include "../../ds/actions.hpp"
#include <map>
// 欧拉游走树与动态子树更新 · 均摊 O(log n)，空间 O(n)
// 顶点 0 基。subtree(v,p) 的 p 是相邻父点，省略或传 −1 作用于整个连通块。A 的聚合须可交换，标记作用保持单位元。重复连边或断开不存在的边返回 false。
namespace cp {
template <class A = AffineSumAction<>> class EulerForest {
    using S = typename A::S;
    Splay<A> t;
    std::vector<int> vertex, spare;
    std::map<std::pair<int, int>, int> arc;
    int node(S x) {
        int a = 0;
        t.insert(a, 0, x);
        return a;
    }
    int marker() {
        if (spare.empty())
            return node(A::e());
        int a = spare.back();
        spare.pop_back();
        return a;
    }
    int rotate_to(int x) {
        int k = t.access_node(x).second;
        auto [l, r] = t.split(x, k);
        return t.merge(r, l);
    }
    // 返回 {当前根,前缀长度}，进入标记是单位元。
    std::pair<int, int> part(int v, int p) {
        if (p == -1) {
            int x = vertex[v];
            t.access_node(x);
            return {x, t.size(x)};
        }
        rotate_to(arc.at({p, v}));
        int b = arc.at({v, p});
        int r = t.access_node(b).second;
        return {b, r};
    }

  public:
    explicit EulerForest(const std::vector<S> &a) {
        for (auto &x : a)
            vertex.push_back(node(x));
    }
    bool same(int u, int v) {
        t.access_node(vertex[u]);
        return t.access_node(vertex[v]).first == vertex[u];
    }
    bool link(int u, int v) {
        if (same(u, v))
            return false;
        int x = rotate_to(vertex[u]), y = rotate_to(vertex[v]);
        int a = arc[{u, v}] = marker(), b = arc[{v, u}] = marker();
        t.merge(t.merge(x, a), t.merge(y, b));
        return true;
    }
    bool cut(int u, int v) {
        if (!arc.contains({u, v}))
            return false;
        int a = arc.at({u, v}), b = arc.at({v, u});
        rotate_to(a);
        int r = t.access_node(b).second;
        auto [x, y] = t.split(b, r);
        spare.push_back(t.split(x, 1).first);
        spare.push_back(t.split(y, 1).first);
        arc.erase({u, v});
        arc.erase({v, u});
        return true;
    }
    S subtree(int v, int p = -1) {
        auto [x, r] = part(v, p);
        return t.prod(x, 0, r);
    }
    void apply(int v, int p, typename A::F f) {
        auto [x, r] = part(v, p);
        t.apply(x, 0, r, f);
    }
    void set(int v, S value) {
        int x = vertex[v];
        int k = t.access_node(x).second;
        t.set(x, k, value);
    }
};
} // namespace cp
