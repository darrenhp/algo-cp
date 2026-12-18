#pragma once
#include "modint.hpp"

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
};
} // namespace comb
