#pragma once
#include <bit>
#include "trees.hpp"
#include <random>
#include <numeric>

namespace cp {
template <class M = mint> struct GraphCount {
    using Edges = std::vector<std::pair<int,int>>;
    using Matrix = typename Trees<M>::Matrix;
    // Directed in-arborescences toward root, parallel edges are distinct.
    static M rooted(int n, const Edges &e, int root) {
        Trees<M> tree(n,root);
        for (auto [u,v] : e) tree.arc(u,v);
        return Trees<M>::det(std::move(tree.minor));
    }
    // Count cyclic Euler tours on active vertices, with a specified first edge.
    static M best(int n, const Edges &e) {
        if(e.empty()) return 1;
        std::vector<int> out(n), in(n), id(n); for (auto [u,v] : e) ++out[u], ++in[v];
        if(in != out) return 0;
        int m = 0;
        M r = 1;
        for (int i = 0; i < n; ++i) if(out[i]) {
            id[i] = m++;
            if(out[i]-1 >= M::mod()) return 0;
            r *= M::fac(out[i]-1);
        }
        Trees<M> tree(m,id[e.front().first]);
        for (auto [u,v] : e) tree.arc(id[u],id[v]);
        return r*Trees<M>::det(std::move(tree.minor));
    }
    // A distinguished t -> s edge closes the trail, even when s == t.
    static M trails(int n, const Edges &e, int s, int t) {
        assert(0 <= s && s < n && 0 <= t && t < n);
        Edges closed; closed.reserve(e.size()+1);
        closed.emplace_back(t,s);
        closed.insert(closed.end(),e.begin(),e.end());
        return best(n,closed);
    }
    // Randomized one-sided test for general graph perfect matching.
    static bool tutte(int n, const Edges &e, unsigned seed = std::random_device{}()) {
        if(n%2) return false;
        std::mt19937 rng(seed);
        std::uniform_int_distribution<int> dist(0,M::mod()-1);
        Matrix a(n,std::vector<M>(n));
        for (auto [u,v] : e) if(u != v) {
            M x = dist(rng);
            a[u][v] += x;
            a[v][u] -= x;
        }
        return bool(Trees<M>::det(a));
    }
    // Binary cycle space, including the empty subgraph.
    static M even(int n, const Edges &edges) {
        std::vector<int> p(n,-1);
        auto find = [&](auto &&self, int u) -> int {
            return p[u] < 0 ? u : p[u] = self(self,p[u]);
        };
        M r = 1;
        for (auto [u,v] : edges) {
            u = find(find,u); v = find(find,v);
            if(u == v) r += r;
            else {
                if(p[u] > p[v]) std::swap(u,v);
                p[u] += p[v]; p[v] = u;
            }
        }
        return r;
    }
    // Tutte polynomial at (x,y) for a matroid on n elements.
    template <class Rank> static M tutte_value(int n, Rank rank, M x, M y) {
        assert(n >= 0 && n < 31);
        int r = rank((1<<n)-1);
        M ans = 0;
        for (int s = 0; s < (1<<n); ++s) {
            int t = rank(s);
            ans += (x-1).pow(r-t)*(y-1).pow(std::popcount(unsigned(s))-t);
        }
        return ans;
    }
};
} // namespace cp
