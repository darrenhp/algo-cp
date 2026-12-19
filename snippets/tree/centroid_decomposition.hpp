#ifndef CPG_TREE_CENTROID_DECOMPOSITION_HPP
#define CPG_TREE_CENTROID_DECOMPOSITION_HPP
// hitonanode/cplib-cpp/tree/centroid_decomposition.hpp
#ifndef CPG_TREE_INPUT
#define CPG_TREE_INPUT
#include <iostream>
namespace cp::detail {
template <class Tree> void read_tree(Tree &t, int n, std::istream &in, int base) {
    for (int i = 1; i < n; ++i) {
        int u, v;
        if (!(in >> u >> v)) return;
        t.add(u - base, v - base);
    }
}
} // namespace cp::detail
#endif
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

// Centroid Decomposition
// Verification: https://yukicoder.me/problems/no/2892
// find_current_centroids(int r, int conn_size): Enumerate centroid(s) of the subtree which `r`
// belongs to.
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
        assert(is_alive.at(r));

        const int thres = conn_size / 2;

        int c1 = -1, c2 = -1;

        order.assign(1, r);
        par[r] = -1;
        for (int i = 0; i < (int)order.size(); ++i) {
            int u = order[i];
            subtree_size[u] = 1;
            for (int v : to[u]) if (v != par[u] && alive(v)) {
                par[v] = u;
                order.push_back(v);
            }
        }
        assert((int)order.size() == conn_size);
        for (auto it = order.rbegin(); it != order.rend(); ++it) {
            int u = *it;
            bool ok = conn_size - subtree_size[u] <= thres;
            for (int v : to[u]) if (v != par[u] && alive(v) && subtree_size[v] > thres) ok = false;
            if (ok) (c1 < 0 ? c1 : c2) = u;
            if (par[u] != -1) subtree_size[par[u]] += subtree_size[u];
        }
        return {c1, c2};
    }

    // Only the centroid recursion remains, with logarithmic depth.
    template <class F> void run(int r, F &&callback) {
        assert(0 <= r && r < V);
        std::fill(is_alive.begin(), is_alive.end(), 1);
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
} // namespace cp
#endif

/*
MIT License

Copyright (c) 2019 Ryotaro Sato

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/
