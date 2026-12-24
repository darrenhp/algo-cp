#ifndef CPG_TREE_CENTROID_DECOMPOSITION_HPP
#define CPG_TREE_CENTROID_DECOMPOSITION_HPP
// 参考并致谢 hitonanode/cplib-cpp/tree/centroid_decomposition.hpp
#include "../detail/tree_input.hpp"
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

// 参考 https://yukicoder.me/problems/no/2892
// 点分治 · O(n log n) + 回调
// 按重心递归分解，统计经过重心的路径。
// 顶点从 0 开始编号。读入函数默认按 1 编号，传 base = 0 可读入从 0 开始的数据。
namespace cp {
struct CentroidDecomposition {
    int V;
    std::vector<std::vector<int>> to;

  private:
    std::vector<int> is_alive, subtree_size, par, order;

    template <class F> void decompose(int r, int conn_size, F &callback, int prev) {

        const int c = find_current_centroids(r, conn_size).first;
        is_alive.at(c) = 0;

        parent[c] = prev;
        callback(c);

        for (int nxt : to.at(c)) {
            if (!is_alive.at(nxt)) continue;
            int next_size = subtree_size.at(nxt);
            if (subtree_size.at(nxt) > subtree_size.at(c))
                next_size = subtree_size.at(r) - subtree_size.at(c);
            decompose(nxt, next_size, callback, c);
        }
    }

  public:
    std::vector<int> parent;
    bool alive(int u) const { return is_alive[u]; }
    void read_tree(std::istream &in = std::cin, int base = 1) {
        cp::detail::read_tree(*this, V, in, base);
    }
    void add(int u, int v) { add_edge(u, v); }
    void reset(int n) { *this = CentroidDecomposition(n); }
    const std::vector<int> &work(int root = 0) {
        run(root, [](int) {});
        return parent;
    }
    CentroidDecomposition(int v = 0) : V(v), to(v), is_alive(v, 1), subtree_size(v), par(v) {}

    CentroidDecomposition(int v, const std::vector<std::pair<int, int>> &tree_edges)
        : CentroidDecomposition(v) {
        for (auto e : tree_edges) add_edge(e.first, e.second);
    }

    void add_edge(int v1, int v2) {
        assert(0 <= v1 and v1 < V and 0 <= v2 and v2 < V);
        assert(v1 != v2);
        to.at(v1).push_back(v2);
        to.at(v2).emplace_back(v1);
    }

    std::pair<int, int> find_current_centroids(int r, int conn_size) {
        int a = -1, b = -1;
        locate(r, conn_size, par, subtree_size, order, [&](int u) { return alive(u); },
               [](int) { return 1; }, [&](int u) { (a < 0 ? a : b) = u; });
        return {a, b};
    }

  private:
    template <class Sum>
    void locate(int r, int conn_size, std::vector<int> &par, std::vector<Sum> &subtree_size,
                std::vector<int> &order, auto live, auto weight, auto emit) const {
        assert(live(r));
        Sum total = 0;
        order.assign(1, r);
        par[r] = -1;
        for (int i = 0; i < int(order.size()); ++i) {
            int u = order[i];
            subtree_size[u] = weight(u);
            assert(subtree_size[u] >= 0);
            total += subtree_size[u];
            for (int v : to[u]) if (v != par[u] && live(v)) {
                par[v] = u;
                order.push_back(v);
            }
        }
        assert(int(order.size()) == conn_size);
        for (auto it = order.rbegin(); it != order.rend(); ++it) {
            int u = *it;
            bool ok = total - subtree_size[u] <= total / 2;
            for (int v : to[u])
                if (v != par[u] && live(v) && subtree_size[v] > total / 2) ok = false;
            if (ok) emit(u);
            if (par[u] != -1) subtree_size[par[u]] += subtree_size[u];
        }
    }

  public:
    // O(n) 返回整棵树的全部重心，0 基升序。点权为非负整数，省略时全为 1。
    // 零权点可能使重心超过两个。查询不改变点分治的状态。
    template <class T = long long>
    std::vector<int> centroids(const std::vector<T> &weight = {}) const {
        assert(weight.empty() || int(weight.size()) == V);
        if (!V) return {};
        std::vector<int> p(V), q, answer;
        std::vector<__int128> sums(V);
        std::vector<bool> center(V);
        locate(0, V, p, sums, q, [](int) { return true; },
               [&](int u) -> __int128 { return weight.empty() ? 1 : weight[u]; },
               [&](int u) { center[u] = true; });
        for (int u = 0; u < V; ++u) if (center[u]) answer.push_back(u);
        return answer;
    }

    template <class F> void run(int r, F &&callback) {
        assert(0 <= r && r < V);
        std::ranges::fill(is_alive, 1);
        parent.assign(V, -1);
        order.assign(1, r);
        par[r] = -1;
        for (int i = 0; i < (int)order.size(); ++i) {
            int u = order[i];
            for (int v : to[u]) if (v != par[u]) {
                par[v] = u;
                order.push_back(v);
            }
        }
        decompose(r, (int)order.size(), callback, -1);
    }

    std::vector<int> centroid_decomposition(int r) {
        std::vector<int> res;
        run(r, [&](int v) { res.push_back(v); });
        return res;
    }
};
using Centroid = CentroidDecomposition;
}
#endif
