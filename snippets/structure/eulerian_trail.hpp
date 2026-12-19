#ifndef CPG_GRAPH_EULERIAN_TRAIL_HPP
#define CPG_GRAPH_EULERIAN_TRAIL_HPP
// hitonanode/cplib-cpp/graph/eulerian_trail.hpp
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

// CUT begin
// This implementation is based on https://ei1333.github.io/library/graph/others/eulerian-trail.cpp
template <bool directed> struct EulerianTrail {
    using Vertex = int;
    using Edge = int;
    int M;
    std::vector<int> deg;
    std::vector<std::pair<Vertex, Vertex>> edges;
    std::vector<std::vector<std::pair<Vertex, Edge>>> to;
    std::vector<int> used_vertex, used_edge;
    EulerianTrail(int V = 0) : M(0), deg(V, 0), to(V), used_vertex(V) {}
    void arc(int u, int v)
        requires directed
    {
        add_edge(u, v);
    }
    void add(int u, int v)
        requires(!directed)
    {
        add_edge(u, v);
    }
    void reset(int n) { *this = EulerianTrail(n); }
    auto work() { return solve(); }
    std::vector<int> cursor;
    void add_edge(Vertex a, Vertex b) {
        to[a].emplace_back(b, M);
        if (directed) {
            deg[a]++;
            deg[b]--;
        } else {
            to[b].emplace_back(a, M);
            deg[a]++;
            deg[b]++;
        }
        edges.emplace_back(a, b);
        M++;
        used_edge.push_back(0);
    }

    std::vector<std::vector<Edge>> solve() {
        if (directed) {
            if (std::count_if(deg.begin(), deg.end(), [](int x) { return x != 0; })) return {};
        } else {
            if (std::count_if(deg.begin(), deg.end(), [](int x) { return (x & 1) != 0; }))
                return {};
        }
        used_vertex.assign(to.size(), 0);
        used_edge.assign(M, 0);
        cursor.resize(to.size());
        for (int u = 0; u < (int)to.size(); ++u) cursor[u] = to[u].size();
        std::vector<std::vector<Edge>> ret;
        for (int i = 0; i < int(to.size()); i++) {
            if (to[i].empty() or used_vertex[i]) continue;
            ret.emplace_back(go(i));
        }
        return ret;
    }

    std::vector<Edge> go(Vertex s) {
        std::vector<std::pair<Vertex, Edge>> st;
        std::vector<Edge> ord;
        st.emplace_back(s, -1);
        while (!st.empty()) {
            Vertex now = st.back().first;
            used_vertex[now] = true;
            if (!cursor[now]) {
                ord.emplace_back(st.back().second);
                st.pop_back();
            } else {
                auto e = to[now][--cursor[now]];
                if (used_edge[e.second]) continue;
                used_edge[e.second] = true;
                st.emplace_back(e);
            }
        }
        ord.pop_back();
        std::reverse(ord.begin(), ord.end());
        return ord;
    }
};
namespace cp {
using ::EulerianTrail;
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
