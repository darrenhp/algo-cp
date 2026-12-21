#ifndef CPG_COLOR_FOREST
#define CPG_COLOR_FOREST
#ifndef CPG_COMBINATORIAL_OPT_MATROID_INTERSECTION_HPP
#define CPG_COMBINATORIAL_OPT_MATROID_INTERSECTION_HPP
// hitonanode/cplib-cpp/combinatorial_opt/matroid_intersection.hpp
#include <type_traits>
#include <utility>

#include <cassert>
#include <vector>

// Find minimum weight augmenting path of matroid intersection.
// m1, m2: matroids
// I: independent set (will be updated if augmenting path is found)
//
// Return `true` iff augmenting path is found.
// I must already have minimum weight at its size. Unweighted BFS, otherwise Bellman-Ford.
namespace cp {
template <class Matroid1, class Matroid2, class T = int>
bool matroid_intersection_augment(Matroid1 &m1, Matroid2 &m2, std::vector<bool> &I,
                                  const std::vector<T> &weights = {}) {
    const int n = m1.size();
    assert(m2.size() == n);
    assert((int)I.size() == n);

    assert(weights.empty() || (int)weights.size() == n);
    const int source = n, sink = n + 1;
    std::vector<std::vector<int>> adj(n + 2);
    m1.set(I);
    m2.set(I);
    for (int e = 0; e < n; e++) if (!I[e]) {
        auto a = m1.circuit(e);
        auto b = m2.circuit(e);
        if (a.empty()) adj[e].push_back(sink);
        if (b.empty()) adj[source].push_back(e);
        for (int f : a) if (f != e) adj[e].push_back(f);
        for (int f : b) if (f != e) adj[f].push_back(e);
    }
    // Charge each vertex on entry. Break ties by hops without scaling weights.
    using W = std::conditional_t<std::is_integral_v<T>, __int128, T>;
    using Label = std::pair<W, int>;
    std::vector<Label> d(n + 2);
    std::vector<int> par(n + 2, -1), frontier{source}, next, queued(n + 2, -1);
    par[source] = source;
    for (int round = 0; !frontier.empty(); round++) {
        if (round > n + 1) {
            assert(false && "negative exchange cycle");
            return false;
        }
        next.clear();
        for (int u : frontier)
            for (int v : adj[u]) {
                W cost = 0;
                if (v < n && !weights.empty()) cost = I[v] ? -W(weights[v]) : W(weights[v]);
                Label cand{d[u].first + cost, d[u].second + 1};
                if (par[v] >= 0 && !(cand < d[v])) continue;
                d[v] = cand;
                par[v] = u;
                if (queued[v] != round) {
                    next.push_back(v);
                    queued[v] = round;
                }
            }
        frontier.swap(next);
    }
    if (par[sink] < 0) return false;
    for (int e = par[sink]; e != source; e = par[e]) I[e] = !I[e];
    return true;
}

// Minimum weight matroid intersection solver
// Algorithm based on http://dopal.cs.uec.ac.jp/okamotoy/lect/2015/matroid/
// Complexity: O(Cn^2 + n^3) (C : circuit query, non-weighted)
template <class Matroid1, class Matroid2, class T = int>
std::vector<bool> MatroidIntersection(Matroid1 matroid1, Matroid2 matroid2,
                                      std::vector<T> weights = {}) {
    const int n = matroid1.size();
    assert(matroid2.size() == n);
    assert(weights.empty() or (int) weights.size() == n);

    std::vector<bool> I(n);

    if (weights.empty()) {
        matroid1.set(I);
        matroid2.set(I);
        for (int e = 0; e < n; ++e) {
            if (matroid1.circuit(e).empty() and matroid2.circuit(e).empty()) {
                I.at(e) = true;
                matroid1.set(I);
                matroid2.set(I);
            }
        }
    }

    while (matroid_intersection_augment(matroid1, matroid2, I, weights)) {
    }
    return I;
}
} // namespace cp
#endif
#ifndef CPG_COMBINATORIAL_OPT_MATROIDS_GRAPHIC_MATROID_HPP
#define CPG_COMBINATORIAL_OPT_MATROIDS_GRAPHIC_MATROID_HPP
// hitonanode/cplib-cpp/combinatorial_opt/matroids/graphic_matroid.hpp

// GraphicMatroid: subgraph of undirected graphs, without loops
namespace cp {
class GraphicMatroid {
    using Vertex = int;
    using Element = int;
    int M;
    int V; // # of vertices of graph
    std::vector<std::vector<std::pair<Vertex, Element>>> to;
    std::vector<std::pair<Vertex, Vertex>> edges;
    std::vector<Element> backtrack;
    std::vector<Vertex> vprev;
    std::vector<int> depth, root;

  public:
    GraphicMatroid(int V, const std::vector<std::pair<Vertex, Vertex>> &edges_)
        : M(edges_.size()), V(V), to(V), edges(edges_) {
        for (int e = 0; e < int(edges_.size()); e++) {
            int u = edges_[e].first, v = edges_[e].second;
            assert(0 <= u and u < V);
            assert(0 <= v and v < V);
            if (u != v) {
                to[u].emplace_back(v, e);
                to[v].emplace_back(u, e);
            }
        }
    }
    int size() const { return M; }

    std::vector<Vertex> que;
    template <class State> void set(State I) {
        assert(int(I.size()) == M);
        backtrack.assign(V, -1);
        vprev.assign(V, -1);
        depth.assign(V, -1);
        root.assign(V, -1);
        que.resize(V);
        int qb = 0, qe = 0;
        for (Vertex i = 0; i < V; i++) {
            if (depth[i] >= 0) continue;
            qb = 0;
            que[qb] = i;
            qe = 1;
            depth[i] = 0;
            while (qb < qe) {
                Vertex now = que[qb++];
                root[now] = i;
                for (auto nxt : to[now]) {
                    if (depth[nxt.first] < 0 and I[nxt.second]) {
                        backtrack[nxt.first] = nxt.second;
                        vprev[nxt.first] = now;
                        depth[nxt.first] = depth[now] + 1;
                        que[qe++] = nxt.first;
                    }
                }
            }
        }
    }

    std::vector<Element> circuit(const Element e) const {
        assert(0 <= e and e < M);
        Vertex s = edges[e].first, t = edges[e].second;
        if (root[s] != root[t]) return {};
        std::vector<Element> ret{e};
        auto step = [&](Vertex &i) { ret.push_back(backtrack[i]), i = vprev[i]; };
        int ddepth = depth[s] - depth[t];
        for (; ddepth > 0; --ddepth) step(s);
        for (; ddepth < 0; ++ddepth) step(t);
        while (s != t) {
            step(s);
            step(t);
        }
        return ret;
    }
};
} // namespace cp
#endif
#ifndef CPG_COMBINATORIAL_OPT_MATROIDS_PARTITION_MATROID_HPP
#define CPG_COMBINATORIAL_OPT_MATROIDS_PARTITION_MATROID_HPP
// hitonanode/cplib-cpp/combinatorial_opt/matroids/partition_matroid.hpp

// Partition matroid (partitional matroid) : direct sum of uniform matroids
namespace cp {
class PartitionMatroid {
    using Element = int;
    int M;
    std::vector<std::vector<Element>> parts;
    std::vector<int> belong, R;
    std::vector<int> cnt;
    std::vector<std::vector<Element>> circuits;

  public:
    // parts: partition of [0, 1, ..., M - 1]
    // R: only R[i] elements from parts[i] can be chosen for each i.
    PartitionMatroid(int M, const std::vector<std::vector<int>> &parts_, const std::vector<int> &R_)
        : M(M), parts(parts_), belong(M, -1), R(R_) {
        assert(parts.size() == R.size());
        for (int i = 0; i < int(parts.size()); i++) {
            for (Element e : parts[i]) belong[e] = i;
        }
        for (Element e = 0; e < M; e++) {
            // assert(belong[e] != -1);
            if (belong[e] == -1) {
                belong[e] = parts.size();
                parts.push_back({e});
                R.push_back(1);
            }
        }
    }
    int size() const { return M; }

    template <class State> void set(const State &I) {
        cnt = R;
        for (int e = 0; e < M; e++) {
            if (I[e]) cnt[belong[e]]--;
        }
        circuits.assign(cnt.size(), {});
        for (int e = 0; e < M; e++) {
            if (I[e] and cnt[belong[e]] == 0) circuits[belong[e]].push_back(e);
        }
    }

    std::vector<Element> circuit(const Element e) const {
        assert(0 <= e and e < M);
        int p = belong[e];
        if (cnt[p] == 0) {
            auto ret = circuits[p];
            ret.push_back(e);
            return ret;
        }
        return {};
    }
};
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
#include <climits>
namespace cp {
// Maximum cardinality first, then minimum cost subject to per-color upper bounds.
struct ColorForest {
    using W = long long;
    struct Result {
        W cost;
        std::vector<int> ids;
        int components;
    };
    explicit ColorForest(int n, int colors) : n(n), groups(colors), limit(colors, 1) {}
    void reset(int n, int colors) { *this = ColorForest(n, colors); }
    void set_limit(int color, int k) {
        assert(k >= 0);
        limit.at(color) = k;
    }
    int add(int u, int v, int color, W cost = 0) {
        int id = edges.size();
        groups.at(color).push_back(id);
        edges.emplace_back(u, v);
        weights.push_back(cost);
        return id;
    }
    Result work() const {
        int m = edges.size();
        GraphicMatroid forest(n, edges);
        PartitionMatroid quota(m, groups, limit);
        std::vector<bool> take(m);
        while (matroid_intersection_augment(forest, quota, take, weights)) {
        }
        __int128 total = 0;
        Result r{0, {}, n};
        for (int i = 0; i < m; i++) if (take[i]) {
            r.ids.push_back(i);
            total += weights[i];
            --r.components;
        }
        assert(LLONG_MIN <= total && total <= LLONG_MAX);
        r.cost = W(total);
        return r;
    }

  private:
    int n;
    std::vector<std::vector<int>> groups;
    std::vector<int> limit;
    std::vector<std::pair<int, int>> edges;
    std::vector<__int128> weights;
};
} // namespace cp
#endif
