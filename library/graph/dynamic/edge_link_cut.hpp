#ifndef CPG_EDGE_LINK_CUT
#define CPG_EDGE_LINK_CUT
#include "link_cut.hpp"
// 边权动态树 · 均摊 O(log n)
// 按边号改权、删边，整条路径只聚合和更新边。
// 顶点从 0 开始编号。jump(u,v,k) 的 k 为从 u 出发的边数，k = 0 返回 u。
namespace cp {
template <class Ops = RangeAddSum> struct EdgeLinkCut {
    using S = typename Ops::S;
    using F = typename detail::PathTag<Ops>::type;
    explicit EdgeLinkCut(int n) : tree(n) {}
    void reset(int n) { *this = EdgeLinkCut(n); }
    bool same(int u, int v) { return tree.same(u, v); }
    bool contains(int id) const { return 0 <= id && id < (int)edges.size() && edges[id].node >= 0; }
    int link(int u, int v, S w) {
        if (same(u, v)) return -1;
        int x;
        if (free_nodes.empty()) {
            x = tree.t.size();
            tree.t.emplace_back();
        } else {
            x = free_nodes.back();
            free_nodes.pop_back();
            tree.t[x] = {};
        }
        int id = edges.size();
        edges.push_back({u, v, x});
        tree.set(x, {detail::path_value<Ops>(w), 1});
        tree.link(u, x);
        tree.link(x, v);
        return id;
    }
    bool cut(int id) {
        if (!contains(id)) return false;
        auto &[u, v, x] = edges[id];
        tree.cut(u, x);
        tree.cut(x, v);
        free_nodes.push_back(x);
        x = -1;
        return true;
    }
    S get(int id) { return tree.get(node(id)).value; }
    void set(int id, S w) { tree.set(node(id), {detail::path_value<Ops>(w), 1}); }
    S prod_path(int u, int v) { return tree.prod_path(u, v).value; }
    void apply_path(int u, int v, const F &f)
        requires(!std::is_same_v<F, detail::NoTag>)
    {
        if (u != v) tree.apply_path(u, v, f);
    }
    int dist(int u, int v) { return tree.dist(u, v) / 2; }
    int jump(int u, int v, int k) {
        if (k < 0 || k >= (int)tree.t.size() / 2 + 1) return -1;
        return tree.jump(u, v, 2 * k);
    }

  private:
    struct Edge {
        int u, v, node;
    };
    struct Fold {
        struct S {
            typename Ops::S value;
            int count;
        };
        using F = typename EdgeLinkCut::F;
        static S identity() { return {Ops::identity(), 0}; }
        static S merge(const S &a, const S &b) {
            return {Ops::merge(a.value, b.value), a.count + b.count};
        }
        static S apply(const F &f, S a, int) {
            if constexpr (!std::is_same_v<F, detail::NoTag>)
                if (a.count) a.value = Ops::apply(f, a.value, a.count);
            return a;
        }
        static F compose(const F &f, const F &g) {
            if constexpr (!std::is_same_v<F, detail::NoTag>)
                return Ops::compose(f, g);
            else
                return {};
        }
    };
    PathLinkCut<Fold> tree;
    std::vector<Edge> edges;
    std::vector<int> free_nodes;
    int node(int id) const {
        assert(contains(id));
        return edges[id].node;
    }
};
}
#endif
