#pragma once
#include <bit>
#include "sets.hpp"
#include "fps.hpp"

// 固定底图上的连通生成子图
namespace cp {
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
    // 以下返回以顶点子集掩码为下标的计数，空集为 0。无向简单图，顶点从 0 开始。
    // 删除最大编号根后，每棵子树恰有一条边接到根。O(n² 2^n)。
    S trees() const {
        S dp(n);
        for (int r = 0; r < n; ++r) {
            S branch(r);
            for (unsigned s = 1; s < (1u<<r); ++s)
                branch[s] = dp[s] * std::popcount(s & adj[r]);
            auto forest = branch.exp();
            for (unsigned s = 0; s < (1u<<r); ++s) dp[s | (1u<<r)] = forest[s];
        }
        return dp;
    }
    // 每个无向简单环计一次，长度至少 3。按最小顶点固定起点，两个方向去重，要求 2 可逆。
    S cycles() const {
        S ans(n);
        M half = M(1)/M(2);
        for (int r = 0; r + 2 < n; ++r) {
            int d = n-r-1;
            std::vector<M> dp((1u<<d)*std::size_t(d));
            unsigned root = adj[r]>>(r+1);
            for (unsigned s = 1; s < (1u<<d); ++s)
                for (unsigned bits = s; bits; bits &= bits-1) {
                    int v = std::countr_zero(bits);
                    unsigned t = s^(1u<<v);
                    M &a = dp[std::size_t(s)*d+v];
                    if (!t) a = (root>>v)&1;
                    for (unsigned b = t & (adj[v+r+1]>>(r+1)); b; b &= b-1)
                        a += dp[std::size_t(t)*d+std::countr_zero(b)];
                    if (t && (root>>v&1)) ans[(2*s+1)<<r] += a*half;
                }
        }
        return ans;
    }
    // 依次剔除割点或桥。O(n³ 2^n)，单点计 1，二点一边无割点但有桥。
    S biconnected() const { return filter_cuts(true); }
    S bridgeless() const { return filter_cuts(false); }
private:
    S filter_cuts(bool vertex) const {
        S ans = connected();
        for (int r = 0; r < n; ++r) {
            unsigned bit = 1u<<r;
            auto expand = [bit](unsigned s) { return s + (s & ~(bit-1)); };
            S rooted(n-1), branches(n-1);
            for (unsigned s = 0; s < (1u<<(n-1)); ++s) {
                unsigned t = expand(s);
                rooted[s] = ans[t|bit];
                // 每条桥仅在较大端点处理一次，减去可独立拆出的桥接分支。
                if (!vertex) branches[s] = -ans[t]*std::popcount(t & adj[r] & (bit-1));
            }
            if (vertex) {
                rooted = rooted.log();
                rooted[0] = 1;
            } else rooted *= branches.exp();
            for (unsigned s = 0; s < (1u<<(n-1)); ++s) ans[expand(s)|bit] = rooted[s];
        }
        return ans;
    }
public:
    F components() const { return connected().partitions(); }
};
}
