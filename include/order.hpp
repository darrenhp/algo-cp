#pragma once
#include "modint.hpp"

namespace cp {
struct Order {
    // Maximum matching, left adjacency lists, right vertices [0,m).
    static int matching(const std::vector<std::vector<int>> &g, int m) {
        std::vector<int> match(m,-1), seen(m,-1);
        int ans = 0;
        for (int i = 0; i < int(g.size()); ++i) {
            auto aug = [&](auto &&self, int u) -> bool {
                for (int v : g[u]) if(seen[v] != i) {
                    seen[v] = i;
                    if(match[v] < 0 || self(self,match[v])) {
                        match[v] = u;
                        return true;
                    }
                }
                return false;
            };
            ans += aug(aug,i);
        }
        return ans;
    }
    // All strict comparabilities are required, not just covers.
    static int width(const std::vector<std::vector<int>> &less) {
        int n = int(less.size());
        return n-matching(less,n);
    }
    static int lis(const std::vector<int> &a) {
        std::vector<int> f;
        for (int v : a) {
            auto it = std::lower_bound(f.begin(),f.end(),v);
            if(it == f.end()) f.push_back(v);
            else *it = v;
        }
        return int(f.size());
    }
    static long long rank(const std::vector<int> &p) {
        int n = int(p.size());
        assert(n <= 20);
        long long r = 0;
        for (int i = 0; i < n; ++i) {
            r *= n-i;
            for (int j = i+1; j < n; ++j) r += p[j] < p[i];
        }
        return r;
    }
    // Invert zeta on a poset. lower[i] contains every strict predecessor once.
    template <class T> static std::vector<T> invert(
        const std::vector<std::vector<int>> &lower, std::vector<T> sums) {
        for (int i = 0; i < int(sums.size()); ++i) {
            for (int j : lower[i]) {
                assert(j < i);
                sums[i] -= sums[j];
            }
        }
        return sums;
    }
};
} // namespace cp
