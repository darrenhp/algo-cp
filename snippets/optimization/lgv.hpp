#ifndef CPG_LGV
#define CPG_LGV
#include <algorithm>
#include <cassert>
#include <vector>
namespace cp {
// Signed sum of vertex-disjoint path systems on a DAG, modulo prime P.
template <int P = 998244353> struct LGV {
    using W = long long;
    int n;
    std::vector<std::vector<int>> g;
    explicit LGV(int n) : n(n), g(n) {}
    void arc(int u, int v) { g[u].push_back(v); }
    W work(const std::vector<int> &from, const std::vector<int> &to) const {
        assert(from.size() == to.size());
        int k = from.size();
        std::vector<int> deg(n), ord;
        for (auto &a : g)
            for (int v : a)
                deg[v]++;
        for (int u = 0; u < n; u++)
            if (!deg[u])
                ord.push_back(u);
        for (int i = 0; i < (int)ord.size(); i++)
            for (int v : g[ord[i]])
                if (!--deg[v])
                    ord.push_back(v);
        assert((int)ord.size() == n);
        std::vector<std::vector<W>> a(k, std::vector<W>(k));
        for (int i = 0; i < k; i++) {
            std::vector<W> dp(n);
            dp[from[i]] = 1;
            for (int u : ord)
                for (int v : g[u])
                    dp[v] = (dp[v] + dp[u]) % P;
            for (int j = 0; j < k; j++)
                a[i][j] = dp[to[j]];
        }
        W ans = 1;
        for (int i = 0; i < k; i++) {
            int j = i;
            while (j < k && !a[j][i])
                ++j;
            if (j == k)
                return 0;
            if (j != i) {
                a[j].swap(a[i]);
                ans = P - ans;
            }
            W x = a[i][i], inv = 1;
            ans = ans * x % P;
            for (int b = P - 2; b; b >>= 1, x = x * x % P)
                if (b & 1)
                    inv = inv * x % P;
            for (int r = i + 1; r < k; r++) {
                W f = a[r][i] * inv % P;
                for (int c = i; c < k; c++)
                    a[r][c] = (a[r][c] + P - f * a[i][c] % P) % P;
            }
        }
        return ans;
    }
};
} // namespace cp
#endif
