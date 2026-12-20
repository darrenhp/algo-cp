#ifndef CPG_TREE_CONVOLUTION
#define CPG_TREE_CONVOLUTION
#include "../detail/distance_split.hpp"
#include <algorithm>
namespace cp {
// ans[u] = sum_v value[v] * kernel[dist(u,v)] modulo 998244353.
struct TreeConvolution : detail::DistanceSplit {
    using DistanceSplit::DistanceSplit;
    void reset(int n) { *this = TreeConvolution(n); }
    std::vector<int> work(const std::vector<int> &value, const std::vector<int> &kernel) const {
        assert((int)value.size() == n);
        std::vector<int> ans(n), f(n), k(n);
        auto norm = [](int x) { return (x % P + P) % P; };
        for (int i = 0; i < n; i++) f[i] = norm(value[i]);
        for (int i = 0; i < std::min(n, (int)kernel.size()); i++) k[i] = norm(kernel[i]);
        groups([&](const Group &a, int start, int h, int sign) {
            h = std::min(h, int(kernel.size()) - 1);
            if (h < 0) return;
            std::vector<int> b(h + 1);
            for (int i = start; i < (int)a.size(); i++) {
                auto [u, d] = a[i];
                if (d <= h) b[d] = (b[d] + f[u]) % P;
            }
            if (h <= 32) {
                std::vector<int> c(h + 1);
                for (int i = 0; i <= h; i++)
                    for (int j = 0; j <= h && i + j < n; j++)
                        c[i] = (c[i] + W(b[j]) * k[i + j]) % P;
                b.swap(c);
            } else {
                // Reverse the depth sums. Only coefficients h..2h are needed.
                // A cyclic convolution of length > 2h wraps solely below h.
                int m = 1;
                while (m <= 2 * h) m *= 2;
                std::ranges::reverse(b);
                b.resize(m);
                std::vector<int> c(m);
                std::copy_n(k.begin(), std::min(n, 2 * h + 1), c.begin());
                ntt(b, P, false);
                ntt(c, P, false);
                for (int i = 0; i < m; i++) b[i] = W(b[i]) * c[i] % P;
                ntt(b, P, true);
                for (int i = 0; i <= h; i++) b[i] = b[h + i];
            }
            for (int i = start; i < (int)a.size(); i++) {
                auto [u, d] = a[i];
                if (d <= h) ans[u] = (ans[u] + W(P) + sign * b[d]) % P;
            }
        });
        return ans;
    }
};
} // namespace cp
#endif
