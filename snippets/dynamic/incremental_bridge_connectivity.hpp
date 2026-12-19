#ifndef CPG_GRAPH_INCREMENTAL_BRIDGE_CONNECTIVITY_HPP
#define CPG_GRAPH_INCREMENTAL_BRIDGE_CONNECTIVITY_HPP
// hitonanode/cplib-cpp/graph/incremental_bridge_connectivity.hpp
#ifndef CPG_EI_STRUCTURE_UNION_FIND_UNION_FIND_HPP
#define CPG_EI_STRUCTURE_UNION_FIND_UNION_FIND_HPP
// Adapted from ei1333/library/structure/union-find/union-find.hpp (Unlicense)
#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>
namespace cp {
struct UnionFind {
    std::vector<int> data;

    UnionFind() = default;

    explicit UnionFind(std::size_t sz) : data(sz, -1) {}

    bool unite(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) return false;
        if (data[x] > data[y]) std::swap(x, y);
        data[x] += data[y];
        data[y] = x;
        return true;
    }

    int find(int k) {
        if (data[k] < 0) return (k);
        return data[k] = find(data[k]);
    }

    int size(int k) { return -data[find(k)]; }

    bool same(int x, int y) { return find(x) == find(y); }

    std::vector<std::vector<int>> groups() {
        int n = (int)data.size();
        std::vector<std::vector<int>> ret(n);
        for (int i = 0; i < n; i++) {
            ret[find(i)].emplace_back(i);
        }
        ret.erase(std::remove_if(ret.begin(), ret.end(),
                                 [&](const std::vector<int> &v) { return v.empty(); }),
                  ret.end());
        return ret;
    }
};
} // namespace cp
#endif
#include <cassert>
#include <numeric>
#include <unordered_set>

// CUT begin
// Incremental Bridge-Connectivity
// two-edge-connected components
// Reference: <https://scrapbox.io/data-structures/Incremental_Bridge-Connectivity>
//            <https://ei1333.github.io/library/graph/connected-components/incremental-bridge-connectivity.cpp>
namespace cp {
struct IncrementalBridgeConnectivity {
    int V;
    int nb_bridge;
    UnionFind con, bicon;
    std::vector<int> bbf;

    int _bicon_par(int x) { return bbf[x] == -1 ? -1 : bicon.find(bbf[x]); }
    int _lca(int x, int y) {
        std::unordered_set<int> us;
        while (true) {
            if (x != -1) {
                if (!us.insert(x).second) {
                    return x;
                }
                x = _bicon_par(x);
            }
            std::swap(x, y);
        }
    }
    void _compress(int now, int lca) {
        while (bicon.find(now) != bicon.find(lca)) {
            int nxt = _bicon_par(now);
            bbf[now] = bbf[lca];
            bicon.unite(now, lca);
            now = nxt;
            nb_bridge--;
        }
    }

    void reset(int vertices) { *this = IncrementalBridgeConnectivity(vertices); }
    IncrementalBridgeConnectivity(int v = 0) : V(v), nb_bridge(0), con(v), bicon(v), bbf(v, -1) {}

    void add(int u, int v) { add_edge(u, v); }
    void add_edge(int u, int v) {
        assert(u >= 0 and u < V);
        assert(v >= 0 and v < V);
        u = bicon.find(u);
        v = bicon.find(v);
        if (con.find(u) == con.find(v)) {
            int lca = _lca(u, v);
            _compress(u, lca);
            _compress(v, lca);
        } else {
            if (con.size(u) > con.size(v)) std::swap(u, v);
            for (int now = u, pre = v; now != -1;) {
                int nxt = _bicon_par(now);
                bbf[now] = pre;
                pre = now;
                now = nxt;
            }
            con.unite(u, v);
            nb_bridge++;
        }
    }
    int count_bridge() const { return nb_bridge; }
    bool two_edge_connected(int x, int y) { return bicon.same(x, y); }
    int find(int x) { return bicon.find(x); }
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
