#pragma once
#include "fps.hpp"

namespace cp {
// Bounded Gosper search over a field. Ratio t(k+1)/t(k)=A(k)/B(k).
// Returns (U,V) certifying Delta((U/V)*t)=t. A miss is inconclusive.
template <class M = mint> struct Gosper {
    using F = FPS<M>;
    static std::optional<std::pair<F,F>> solve(F a, F b, int degree, int shift_limit = 0) {
        a.trim(); b.trim();
        if(a.empty() || b.empty() || degree < 0 || shift_limit < 0 ||
           degree >= M::mod() || shift_limit >= M::mod()) throw std::invalid_argument("Gosper: invalid ratio or bounds");
        F c{1};
        for (int h = 0; h <= shift_limit; ++h) {
            F g = a.gcd(b.shift(h));
            if(g.deg() == 0) continue;
            a = a.divmod(g).first;
            b = b.divmod(g.shift(-h)).first;
            for (int i = 1; i <= h; ++i) c *= g.shift(-i);
        }
        // a(k) X(k+1) - b(k-1) X(k) = c(k).
        b = b.shift(-1);
        int cols = degree+1, rows = std::max(c.len(),std::max(a.len(),b.len())+degree);
        std::vector<F> mat(rows,F(cols+1));
        F plus{1};
        for (int j = 0; j < cols; ++j) {
            F f = a*plus-(b<<j);
            for (int i = 0; i < f.len(); ++i) mat[i][j] = f[i];
            plus *= F{1,1};
        }
        for (int i = 0; i < c.len(); ++i) mat[i][cols] = c[i];
        std::vector<int> pivot;
        int r = 0;
        for (int j = 0; j < cols; ++j) {
            int i = r;
            while (i < rows && !mat[i][j]) ++i;
            if(i == rows) continue;
            mat[i].swap(mat[r]); mat[r] /= mat[r][j];
            for (int t = 0; t < rows; ++t) if(t != r && mat[t][j]) mat[t] -= mat[r]*mat[t][j];
            pivot.push_back(j); ++r;
        }
        for (int i = r; i < rows; ++i) if(mat[i][cols]) return std::nullopt;
        F x(cols);
        for (int i = 0; i < r; ++i) x[pivot[i]] = mat[i][cols];
        F u = b*x; u.trim();
        F g = u.gcd(c);
        return std::make_pair(u.divmod(g).first,c.divmod(g).first);
    }
};
} // namespace cp
