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
            auto it = std::ranges::lower_bound(f,v);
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
    // Inverse of rank on permutations of [0,n). O(n^2).
    static std::vector<int> unrank(int n, long long rank) {
        if (n < 0 || n > 20 || rank < 0) throw std::out_of_range("permutation rank");
        std::vector<int> p(n);
        for (int i = 1; i <= n; ++i) {
            p[n-i] = rank % i;
            rank /= i;
        }
        if (rank) throw std::out_of_range("permutation rank");
        for (int i = n - 1; i >= 0; --i)
            for (int j = i + 1; j < n; ++j) p[j] += p[j] >= p[i];
        return p;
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

// Lexicographic k-subsets of [0,n), zero-based. Build O(nk), queries O(n).
class CombinationOrder {
    using U = unsigned long long;
    int n, k;
    std::vector<std::vector<U>> choose;
public:
    CombinationOrder(int n, int k) : n(n), k(k) {
        if (k < 0 || k > n || n > 67) throw std::invalid_argument("combination size");
        choose.assign(n + 1, std::vector<U>(k + 1));
        for (int i = 0; i <= n; ++i) {
            choose[i][0] = 1;
            for (int j = 1; j <= std::min(i, k); ++j)
                choose[i][j] = choose[i-1][j] + choose[i-1][j-1];
        }
    }
    U size() const { return choose[n][k]; }
    U rank(const std::vector<int> &a) const {
        if (int(a.size()) != k) throw std::invalid_argument("combination length");
        U r = 0;
        int lo = 0, left = k;
        for (int x : a) {
            if (x < lo || x >= n) throw std::invalid_argument("combination order");
            r += choose[n-lo][left] - choose[n-x][left];
            lo = x + 1;
            --left;
        }
        return r;
    }
    std::vector<int> unrank(U r) const {
        if (r >= size()) throw std::out_of_range("combination rank");
        std::vector<int> a;
        for (int x = 0, left = k; left; ++x) {
            U count = choose[n-x-1][left-1];
            if (r >= count) r -= count;
            else { a.push_back(x); --left; }
        }
        return a;
    }
};
} // namespace cp
