#ifndef CPG_UNIONFIND_POTENTIALIZED_UNIONFIND_HPP
#define CPG_UNIONFIND_POTENTIALIZED_UNIONFIND_HPP
// 参考并致谢 hitonanode/cplib-cpp/unionfind/potentialized_unionfind.hpp
#include <algorithm>
#include <cassert>
#include <numeric>
#include <utility>
#include <vector>

// 带权并查集 · 均摊 O(α(n))
// 维护形如 f[v] − f[u] = w 的差值约束。
namespace cp {
template <class S> struct PotentializedUnionFind {
    std::vector<int> par, sz;
    std::vector<S> pot;
    void reset(int vertices) { *this = PotentializedUnionFind(vertices); }
    PotentializedUnionFind(int N = 0) : par(N), sz(N, 1), pot(N) { std::ranges::iota(par, 0); }
    int find(int x) {
        if (par[x] != x) {
            int r = find(par[x]);
            pot[x] = pot[x] + pot[par[x]];
            par[x] = r;
        }
        return par[x];
    }
    bool unite(int s, int t, S rel_diff) {
        rel_diff = rel_diff + weight(s) + (-weight(t));
        if ((s = find(s)) == (t = find(t))) return rel_diff == 0;
        if (sz[s] < sz[t]) {
            std::swap(s, t);
            rel_diff = -rel_diff;
        }
        par[t] = s;
        sz[s] += sz[t];
        pot[t] = rel_diff;
        return true;
    }
    S weight(int x) { return find(x), pot[x]; }
    S diff(int s, int t) { return weight(t) + (-weight(s)); } // return f[t] - f[s]
    int count(int x) { return sz[find(x)]; }
    bool same(int s, int t) { return find(s) == find(t); }
};
}
#endif
