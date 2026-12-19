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
#include <cassert>
#ifndef CPG_EI_STRUCTURE_OTHERS_SPARSE_TABLE_HPP
#define CPG_EI_STRUCTURE_OTHERS_SPARSE_TABLE_HPP
// Adapted from ei1333/library/structure/others/sparse-table.hpp (Unlicense)
#include <vector>
namespace cp {
/**
 * @brief Sparse-Table(スパーステーブル)
 *
 */
template <typename T, typename F> struct SparseTable {
    F f;
    std::vector<std::vector<T>> st;
    std::vector<int> lookup;

    SparseTable() = default;

    explicit SparseTable(const std::vector<T> &v, const F &f) : f(f) {
        const int n = (int)v.size();
        const int b = 32 - __builtin_clz(n);
        st.assign(b, std::vector<T>(n));
        for (int i = 0; i < n; i++) {
            st[0][i] = v[i];
        }
        for (int i = 1; i < b; i++) {
            for (int j = 0; j + (1 << i) <= n; j++) {
                st[i][j] = f(st[i - 1][j], st[i - 1][j + (1 << (i - 1))]);
            }
        }
        lookup.resize(v.size() + 1);
        for (int i = 2; i <= n; i++) {
            lookup[i] = lookup[i >> 1] + 1;
        }
    }

    inline T fold(int l, int r) const {
        int b = lookup[r - l];
        return f(st[b][l], st[b][r - (1 << b)]);
    }
};

template <typename T, typename F>
SparseTable<T, F> get_sparse_table(const std::vector<T> &v, const F &f) {
    return SparseTable<T, F>(v, f);
}
} // namespace cp
#endif
#ifndef CPG_EI_STRUCTURE_OTHERS_PLUS_MINUS_ONE_RMQ_HPP
#define CPG_EI_STRUCTURE_OTHERS_PLUS_MINUS_ONE_RMQ_HPP
// Adapted from ei1333/library/structure/others/plus-minus-one-rmq.hpp (Unlicense)
#include <algorithm>
#include <functional>
#include <utility>
#include <vector>
namespace cp {
/**
 * @brief Plus-Minus-One-RMQ
 **/
template <typename T> struct PlusMinusOneRMQ {
    using F = std::function<int(int, int)>;

    int backet = 1;
    std::vector<T> vs;
    std::vector<int> bidx, bbit;
    SparseTable<int, F> st;
    std::vector<std::vector<std::vector<int>>> lookup;

    explicit PlusMinusOneRMQ() = default;

    explicit PlusMinusOneRMQ(const std::vector<T> &vs) : vs(vs) {
        int n = (int)vs.size();
        backet = std::max(1, (31 - __builtin_clz(n)) / 2);
        int sz = (n + backet - 1) / backet;
        bidx.assign(sz, -1);
        bbit.assign(sz, 0);
        for (int i = 0; i < sz; i++) {
            int l = i * backet;
            int r = std::min(l + backet, n);
            bidx[i] = l;
            for (int j = l + 1; j < r; j++) {
                if (vs[j] < vs[bidx[i]]) bidx[i] = j;
                if (vs[j - 1] < vs[j]) bbit[i] |= 1 << (j - l - 1);
            }
        }
        F f = [values = vs](int a, int b) { return values[a] < values[b] ? a : b; };
        st = get_sparse_table(bidx, f);
        lookup.assign(1 << (backet - 1),
                      std::vector<std::vector<int>>(backet, std::vector<int>(backet + 1)));
        for (int i = 0; i < (1 << (backet - 1)); i++) {
            for (int j = 0; j < backet; j++) {
                int sum = 0, ret = 0, pos = j;
                for (int k = j + 1; k <= backet; k++) {
                    lookup[i][j][k] = pos;
                    if (i & (1 << (k - 1)))
                        ++sum;
                    else
                        --sum;
                    if (sum < ret) {
                        pos = k;
                        ret = sum;
                    }
                }
            }
        }
    }

    std::pair<T, int> fold(int l, int r) const {
        int lb = l / backet;
        int rb = r / backet;
        if (lb == rb) {
            int pos = lb * backet + lookup[bbit[lb]][l % backet][r % backet];
            return {vs[pos], pos};
        }
        int pos = lb * backet + lookup[bbit[lb]][l % backet][backet];
        if (r % backet > 0) {
            int sub = rb * backet + lookup[bbit[rb]][0][r % backet];
            if (vs[sub] < vs[pos]) pos = sub;
        }
        if (lb + 1 == rb) {
            return {vs[pos], pos};
        } else {
            int sub = st.fold(lb + 1, rb);
            if (vs[sub] < vs[pos]) pos = sub;
            return {vs[pos], pos};
        }
    }
};
} // namespace cp
#endif
#ifndef CPG_EI_GRAPH_GRAPH_TEMPLATE_HPP
#define CPG_EI_GRAPH_GRAPH_TEMPLATE_HPP
// Adapted from ei1333/library/graph/graph-template.hpp (Unlicense)
#include <cstddef>
#include <iostream>
#include <vector>
namespace cp {
template <typename T = int> struct Edge {
    int from, to;
    T cost;
    int idx;

    Edge() = default;

    Edge(int from, int to, T cost = 1, int idx = -1) : from(from), to(to), cost(cost), idx(idx) {}

    operator int() const { return to; }
};

template <typename T = int> struct AdjGraph {
    std::vector<std::vector<Edge<T>>> g;
    int es = 0;

    AdjGraph() = default;

    void reset(int vertices) { *this = AdjGraph(vertices); }
    explicit AdjGraph(int n) : g(n), es(0) {}

    std::size_t size() const { return g.size(); }

    void add_directed_edge(int from, int to, T cost = 1) {
        g[from].emplace_back(from, to, cost, es++);
    }

    void add_edge(int from, int to, T cost = 1) {
        g[from].emplace_back(from, to, cost, es);
        g[to].emplace_back(to, from, cost, es++);
    }

    void add(int u, int v, T w = 1) { add_edge(u, v, w); }
    void arc(int u, int v, T w = 1) { add_directed_edge(u, v, w); }

    inline std::vector<Edge<T>> &operator[](const int &k) { return g[k]; }

    inline const std::vector<Edge<T>> &operator[](const int &k) const { return g[k]; }
};

template <typename T = int> using Edges = std::vector<Edge<T>>;
} // namespace cp
#endif
#ifndef CPG_EI_GRAPH_TREE_PMORMQ_LOWEST_COMMON_ANCESTOR_HPP
#define CPG_EI_GRAPH_TREE_PMORMQ_LOWEST_COMMON_ANCESTOR_HPP
// Adapted from ei1333/library/graph/tree/pmormq-lowest-common-ancestor.hpp (Unlicense)
#include <functional>
#include <iterator>
#include <numeric>
#include <utility>
#include <vector>
namespace cp {
/**
 * @brief PMORMQ-Lowest-Common-Ancestor(最小共通祖先)
 *
 **/
template <typename T = int> struct PMORMQLowestCommonAncestor : AdjGraph<T> {
  public:
    using AdjGraph<T>::AdjGraph;
    void reset(int vertices) { *this = PMORMQLowestCommonAncestor(vertices); }
    using AdjGraph<T>::g;
    using F = std::function<int(int, int)>;

    void read_tree(std::istream &in = std::cin, int base = 1) {
        detail::read_tree(*this, this->size(), in, base);
    }
    auto work(int root = 0) { return build(root); }
    void build(int root = 0) {
        ord.clear();
        dep.clear();
        ord.reserve(g.size() * 2 - 1);
        dep.reserve(g.size() * 2 - 1);
        in.resize(g.size());
        // Emit the parent again after each child to keep depth differences ±1.
        struct Frame {
            int u, parent, next = 0;
        };
        std::vector<Frame> stack{{root, -1}};
        while (!stack.empty()) {
            auto &f = stack.back();
            if (f.next == 0) {
                in[f.u] = ord.size();
                ord.push_back(f.u);
                dep.push_back((int)stack.size() - 1);
            }
            if (f.next == (int)g[f.u].size()) {
                stack.pop_back();
                if (!stack.empty()) {
                    ord.push_back(stack.back().u);
                    dep.push_back((int)stack.size() - 1);
                }
                continue;
            }
            int v = g[f.u][f.next++].to;
            if (v != f.parent) stack.push_back({v, f.u});
        }
        st = PlusMinusOneRMQ<int>(dep);
    }

    int lca(int x, int y) const {
        if (in[x] > in[y]) std::swap(x, y);
        return ord[st.fold(in[x], in[y] + 1).second];
    }

  private:
    std::vector<int> ord, dep, in;
    PlusMinusOneRMQ<int> st;
};
} // namespace cp
#endif
