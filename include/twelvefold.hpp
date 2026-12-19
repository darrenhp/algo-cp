#pragma once
#include "modint.hpp"
#include <array>

namespace cp {
// Rows: distinct/distinct, identical/distinct, distinct/identical,
// identical/identical. Columns: unrestricted, injective, surjective.
template <class M = mint> struct Twelvefold {
    using Row = std::array<M,3>;
    using Table = std::array<Row,4>;
    static Table count(int n, int k) {
        if(n < 0 || k < 0) throw std::invalid_argument("negative balls or boxes");
        int d = std::min(n,k);
        std::vector<M> s(d+1), p(n+1); s[0] = p[0] = 1;
        for (int i = 1; i <= n; ++i) {
            for (int j = std::min(i,d); j; --j) s[j] = s[j-1]+s[j]*j;
            s[0] = 0;
        }
        for (int j = 1; j <= d; ++j)
            for (int i = j; i <= n; ++i) p[i] += p[i-j];
        M partitions = 0, onto = k <= n ? s[k] : M(0);
        for (M x : s) partitions += x;
        M inject = n <= k ? M::falling(k,n) : M(0);
        M full = k == 0 ? M(n == 0) : M::choose(n-1,k-1);
        return {{
            {M(k).pow(n),inject,k <= n ? onto*M::falling(k,k) : M(0)},
            {M::H(k,n),M::choose(k,n),full},
            {partitions,M(n<=k),onto},
            {p[n],M(n<=k),k <= n ? p[n-k] : M(0)}
        }};
    }
};
} // namespace cp
