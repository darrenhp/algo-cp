#pragma once
#include "modint.hpp"
#include <utility>

namespace comb {
template <class M = mint> struct Trees {
    using Matrix = std::vector<std::vector<M>>;
    Matrix minor;
    explicit Trees(int n) {
        assert(n >= 1);
        minor.assign(n-1, std::vector<M>(n-1));
    }
    void edge(int i, int j, M w = 1) {
        int last = int(minor.size());
        assert(0 <= i && i <= last && 0 <= j && j <= last);
        if (i != last) minor[i][i] += w;
        if (j != last) minor[j][j] += w;
        if (i != last && j != last) minor[i][j] -= w, minor[j][i] -= w;
    }
    static M det(Matrix a) {
        int n = int(a.size());
        M ans = 1;
        for (int i = 0; i < n; ++i) {
            int j = i;
            while (j < n && !a[j][i]) ++j;
            if (j == n) return 0;
            if (i != j) std::swap(a[i], a[j]), ans = -ans;
            ans *= a[i][i];
            M inv = a[i][i].inv();
            for (int r = i+1; r < n; ++r) {
                M t = a[r][i] * inv;
                for (int c = i; c < n; ++c) a[r][c] -= a[i][c] * t;
            }
        }
        return ans;
    }
    M count() const { return det(minor); }
    static M cayley(int n) { return n == 1 ? M(1) : M(n).pow(n-2); }
    static M degrees(std::vector<int> d) {
        if (d.size() == 1) return d[0] == 0;
        long long sum = 0;
        for (int &v : d) {
            if (v < 1) return 0;
            sum += --v;
        }
        return sum == int(d.size()) - 2 ? M::multinomial(d) : M(0);
    }
    // Count by degree of the last vertex. Interpolate n evaluations at 0..n-1.
    static std::vector<M> degree_distribution(int n, const std::vector<std::pair<int,int>> &edges) {
        assert(n > 0 && n < M::mod());
        std::vector<M> y(n), ans(n), basis{1};
        for (int x = 0; x < n; ++x) {
            Trees g(n);
            for (auto [i,j] : edges) g.edge(i,j,(i == n-1 || j == n-1) ? x : 1);
            y[x] = g.count();
        }
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j <= i; ++j) ans[j] += basis[j]*y[i];
            for (int j = n-1; j > i; --j) y[j] -= y[j-1];
            basis.push_back(0);
            for (int j = i+1; j >= 0; --j)
                basis[j] = ((j ? basis[j-1] : M(0))-i*basis[j])/M(i+1);
        }
        return ans;
    }
};
} // namespace comb
