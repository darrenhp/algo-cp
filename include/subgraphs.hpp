#pragma once
#include <bit>
#include "sets.hpp"
#include "fps.hpp"

namespace cp {
// Simple undirected graph. Arrays indexed by k count objects of size k.
template <class M = mint> class Subgraphs {
    using F = FPS<M>;
    using S = SetFPS<M>;
    int n;
    std::vector<unsigned> adj;
    S independent_masks() const {
        S a(n); a[0] = 1;
        for (unsigned s = 1; s < (1u<<n); ++s) {
            int v = std::countr_zero(s);
            unsigned t = s&(s-1);
            if(!(adj[v]&t)) a[s] = a[t];
        }
        return a;
    }
public:
    explicit Subgraphs(int vertices) : n(vertices) {
        if(n < 0 || n >= 31) throw std::invalid_argument("Subgraphs: invalid vertex count");
        adj.resize(n);
    }
    void edge(int i, int j) {
        if(i < 0 || i >= n || j < 0 || j >= n || i == j) throw std::invalid_argument("expected simple edge");
        adj[i] |= 1u<<j; adj[j] |= 1u<<i;
    }
    F independence() const {
        auto a = independent_masks();
        F r(n+1);
        for (unsigned s = 0; s < (1u<<n); ++s) r[std::popcount(s)] += a[s];
        return r;
    }
    // Matching counts by number of edges, no alternating signs.
    F matchings() const {
        std::vector<M> perfect(1<<n); perfect[0] = 1;
        F r(n/2+1); r[0] = 1;
        for (unsigned s = 1; s < (1u<<n); ++s) {
            int size = std::popcount(s);
            if(size&1) continue;
            unsigned t = s&(s-1), neighbors = adj[std::countr_zero(s)]&t;
            for (unsigned u = neighbors; u; u &= u-1) perfect[s] += perfect[t^(u&-u)];
            r[size/2] += perfect[s];
        }
        return r;
    }
    F matching_polynomial() const {
        F a = matchings(), r(n+1);
        for (int k = 0; k < a.len(); ++k) r[n-2*k] = k&1 ? -a[k] : a[k];
        return r;
    }
    F chromatic() const {
        auto blocks = independent_masks(); blocks[0] = 0;
        auto ways = blocks.partitions();
        F r(n+1), basis{1};
        for (int k = 0; k <= n; ++k) {
            r += basis*ways[k];
            if(k < n) basis *= F{-k,1};
        }
        return r;
    }
    // Each induced vertex set has 2^(internal edge count) spanning subgraphs.
    S connected() const {
        S all(n); all[0] = 1;
        std::vector<M> powers(n+1,1);
        for (int i = 1; i <= n; ++i) powers[i] = powers[i-1]*2;
        for (unsigned s = 1; s < (1u<<n); ++s) {
            unsigned t = s&(s-1), neighbors = adj[std::countr_zero(s)]&t;
            all[s] = all[t]*powers[std::popcount(neighbors)];
        }
        return all.log();
    }
    F components() const { return connected().partitions(); }
};
} // namespace cp
