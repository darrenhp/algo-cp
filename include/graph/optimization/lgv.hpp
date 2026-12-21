#ifndef CPG_LGV
#define CPG_LGV
#include "../detail/determinant.hpp"
#include <algorithm>
#include <cassert>
#include <vector>
// 不相交路径计数 · O(k(n+m) + k³)
// 在 DAG 上计算 k 组端点之间点不相交路径族的带符号和。
// 顶点从 0 开始编号。
namespace cp {
template <int P = 998244353> struct LGV {
    using W = long long;
    int n;
    std::vector<std::vector<int>> g;
    void reset(int vertices) { *this = LGV(vertices); }
    explicit LGV(int n) : n(n), g(n) {}
    void arc(int u, int v) { g[u].push_back(v); }
    detail::CountMatrix matrix(const std::vector<int> &from, const std::vector<int> &to) const {
        assert(from.size() == to.size());
        int k = from.size();
        std::vector<int> deg(n), ord;
        for (auto &a : g)
            for (int v : a) deg[v]++;
        for (int u = 0; u < n; u++) if (!deg[u]) ord.push_back(u);
        for (int i = 0; i < (int)ord.size(); i++)
            for (int v : g[ord[i]]) if (!--deg[v]) ord.push_back(v);
        assert((int)ord.size() == n);
        std::vector<std::vector<W>> a(k, std::vector<W>(k));
        for (int i = 0; i < k; i++) {
            std::vector<W> dp(n);
            dp[from[i]] = 1;
            for (int u : ord)
                for (int v : g[u]) dp[v] = (dp[v] + dp[u]) % P;
            for (int j = 0; j < k; j++) a[i][j] = dp[to[j]];
        }
        return a;
    }
    W work(const std::vector<int> &from, const std::vector<int> &to) const {
        return detail::determinant<P>(matrix(from, to));
    }
};
}
#endif
