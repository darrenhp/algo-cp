#ifndef CPG_EI_GRAPH_TREE_STATIC_TOP_TREE_HPP
#define CPG_EI_GRAPH_TREE_STATIC_TOP_TREE_HPP
#include "../detail/adj_graph.hpp"
#include <cassert>
// 参考并致谢 ei1333/library/graph/tree/static-top-tree.hpp
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <variant>
#include <vector>
// 静态 Top Tree · 树簇合并
// 把固定树的动态 DP 拆成轻子树合并和重链合并。
// 顶点从 0 开始编号。
namespace cp {
template <typename G> struct StaticTopTree {
    enum OpType { Vertex, AddVertex, AddEdge, Rake, Compress };

    struct Node {
        OpType op;

        int l, r, p;

        int e_id;

        Node(OpType op, int l, int r) : op{op}, l{l}, r{r}, p{-1}, e_id{-1} {}
    };

    std::vector<Node> vs;

    std::vector<int> edge_to_vs;

    int root;

    explicit StaticTopTree(G &g, int r = 0) : edge_to_vs(g.size() ? g.size() - 1 : 0), g(g) {
        std::size_t e_sz = 0;
        for (std::size_t i = 0; i < g.size(); i++) e_sz += g[i].size();
        if (e_sz + 1 != g.size()) {
            throw std::runtime_error("`g` must be a directed tree.");
        }
        order_children(r);

        vs.assign(g.size(), {Vertex, -1, -1});
        vs.reserve(g.size() * 4);
        root = compress(r).first;
        vs.shrink_to_fit();
    }

    const Node &operator[](int k) const { return vs[k]; }

    std::size_t size() const { return vs.size(); }

  private:
    G &g;

    using P = std::pair<int, int>;

    // 长链也只使用线性辅助数组，避免按原树深度递归。
    void order_children(int root) {
        assert(0 <= root && std::size_t(root) < g.size());
        std::vector<int> order{root}, sizes(g.size());
        sizes[root] = 1;
        for (std::size_t i = 0; i < order.size(); ++i)
            for (auto &v : g[order[i]]) {
                if (sizes[v]) throw std::runtime_error("有向树中存在重复访问");
                sizes[v] = 1;
                order.push_back(v);
            }
        if (order.size() != g.size()) throw std::runtime_error("根无法到达所有顶点");
        for (auto it = order.rbegin(); it != order.rend(); ++it) {
            int u = *it;
            for (auto &v : g[u]) {
                sizes[u] += sizes[v];
                if (sizes[v] > sizes[g[u][0]]) std::swap(v, g[u][0]);
            }
        }
    }

    int make_node(OpType t, int l, int r, int k = -1) {
        if (k == -1) {
            k = (int)vs.size();
            vs.emplace_back(t, l, r);
        } else {
            vs[k] = {t, l, r};
        }
        if (l != -1) vs[l].p = k;
        if (r != -1) vs[r].p = k;
        return k;
    }

    P merge_forRake(const std::vector<P> &a) {
        if (a.size() == 1) return a[0];
        int size_sum = 0;
        for (auto &[_, size] : a) {
            size_sum += size;
        }
        std::vector<P> b, c;
        for (auto &[it, size] : a) {
            (size_sum > size ? b : c).emplace_back(it, size);
            size_sum -= size * 2;
        }
        auto [l, l_size] = merge_forRake(b);
        auto [r, r_size] = merge_forRake(c);
        return {make_node(Rake, l, r), l_size + r_size};
    }

    P merge_forCompress(const std::vector<std::pair<P, int>> &a) {
        if (a.size() == 1) return a[0].first;
        int size_sum = 0;
        for (auto &[it, _] : a) {
            size_sum += it.second;
        }
        std::vector<std::pair<P, int>> b, c;
        for (auto &[it, _] : a) {
            (size_sum > it.second ? b : c).emplace_back(it, _);
            size_sum -= it.second * 2;
        }
        auto [l, l_size] = merge_forCompress(b);
        auto [r, r_size] = merge_forCompress(c);
        int idx = make_node(Compress, l, r);
        edge_to_vs[c[0].second] = idx;
        vs[idx].e_id = c[0].second;
        return {idx, l_size + r_size};
    }

    P add_edge(int u, int e_idx) {
        auto [it, size] = compress(u);
        int idx = make_node(AddEdge, it, -1);
        edge_to_vs[e_idx] = idx;
        vs[idx].e_id = e_idx;
        return {idx, size};
    }

    P rake(int u) {
        std::vector<P> chs;
        for (int j = 1; j < (int)g[u].size(); j++) {
            chs.emplace_back(add_edge(g[u][j].to, g[u][j].idx));
        }
        return merge_forRake(chs);
    }

    P add_vertex(int u) {
        if (g[u].size() < 2) {
            return {make_node(OpType::Vertex, -1, -1, u), 1};
        } else {
            auto [it, size] = rake(u);
            return {make_node(OpType::AddVertex, it, -1, u), size + 1};
        }
    }

    P compress(int u) {
        std::vector<std::pair<P, int>> chs{{add_vertex(u), -1}};
        std::vector<int> ids{-1};
        while (not g[u].empty()) {
            int e_idx = g[u][0].idx;
            u = g[u][0];
            chs.emplace_back(add_vertex(u), e_idx);
        }
        return merge_forCompress(chs);
    }
};
}
#endif
#ifndef CPG_EI_GRAPH_TREE_STATIC_TOP_TREE_DP_HPP
#define CPG_EI_GRAPH_TREE_STATIC_TOP_TREE_DP_HPP
// 参考并致谢 ei1333/library/graph/tree/static-top-tree-dp.hpp
#include <variant>
#include <vector>
namespace cp {
template <typename TreeDPInfo, typename G> struct StaticTopTreeDP {
    using Path = typename TreeDPInfo::Path;
    using Point = typename TreeDPInfo::Point;

    using STT = StaticTopTree<G>;

    const STT &g;

    const TreeDPInfo &info;

    explicit StaticTopTreeDP(const STT &g, const TreeDPInfo &info) : g(g), info(info) {
        dp.resize(g.size());
        dfs(g.root);
    }

    const Path &all_prod() const { return std::get<Path>(dp[g.root]); }

    Path update_vertex(int u) {
        while (u != -1) {
            modify(u);
            u = g[u].p;
        }
        return all_prod();
    }

    Path update_edge(int e) { return update_vertex(g.edge_to_vs[e]); }

  private:
    std::vector<std::variant<Point, Path>> dp;

    void modify(int k) {
        switch (g[k].op) {
        case STT::Vertex:
            dp[k] = info.vertex(k);
            return;
        case STT::Compress:
            dp[k] =
                info.compress(std::get<Path>(dp[g[k].l]), std::get<Path>(dp[g[k].r]), g[k].e_id);
            return;
        case STT::Rake:
            dp[k] = info.rake(std::get<Point>(dp[g[k].l]), std::get<Point>(dp[g[k].r]));
            return;
        case STT::AddEdge:
            dp[k] = info.add_edge(std::get<Path>(dp[g[k].l]), g[k].e_id);
            return;
        case STT::AddVertex:
            dp[k] = info.add_vertex(std::get<Point>(dp[g[k].l]), k);
            return;
        }
    }

    void dfs(int u) {
        if (u == -1) return;
        dfs(g[u].l);
        dfs(g[u].r);
        modify(u);
    }
};

}
#endif
