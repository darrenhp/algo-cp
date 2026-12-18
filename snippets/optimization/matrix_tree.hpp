#ifndef CPG_MATRIX_TREE
#define CPG_MATRIX_TREE
#include <cassert>
#include <utility>
#include <vector>
namespace cp {
// Weighted undirected spanning tree sum modulo a prime.
template <int P = 998244353> struct MatrixTree {
    using W = long long;
    int n;
    std::vector<std::vector<W>> a;
    explicit MatrixTree(int n) : n(n), a(n, std::vector<W>(n)) {}
    void add(int u, int v, W w = 1) {
        w = (w % P + P) % P;
        for (int x : {u, v}) {
            int y = x == u ? v : u;
            a[x][x] = (a[x][x] + w) % P;
            a[x][y] = (a[x][y] + P - w) % P;
        }
    }
    W work() const {
        auto b = a;
        W ans = 1;
        for (int i = 0; i < n - 1; i++) {
            int k = i;
            while (k < n - 1 && !b[k][i])
                k++;
            if (k == n - 1)
                return 0;
            if (k != i) {
                std::swap(b[k], b[i]);
                ans = P - ans;
            }
            W x = b[i][i], inv = 1;
            ans = ans * x % P;
            for (int t = P - 2; t; t /= 2, x = x * x % P)
                if (t & 1)
                    inv = inv * x % P;
            for (int j = i + 1; j < n - 1; j++) {
                W f = b[j][i] * inv % P;
                for (int l = i; l < n - 1; l++)
                    b[j][l] = (b[j][l] - f * b[i][l] % P + P) % P;
            }
        }
        return ans;
    }
};
} // namespace cp
#endif
