#ifndef CPG_FOUR_CYCLES
#define CPG_FOUR_CYCLES
#include <cassert>
#include <tuple>
#include <vector>
// 四元环计数 · O(n + m√m)
// 统计简单无向图中不同的长度四环，允许有弦。
// 顶点从 0 开始编号。
namespace cp {
struct FourCycles {
    int n;
    std::vector<std::vector<int>> g;
    void reset(int vertices) { *this = FourCycles(vertices); }
    explicit FourCycles(int n) : n(n), g(n) {}
    void add(int u, int v) {
        assert(u != v);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    long long work() const {
        auto lower = [&](int a, int b) {
            return std::make_tuple(g[a].size(), a) < std::make_tuple(g[b].size(), b);
        };
        long long ans = 0;
        std::vector<int> last(n, -1), count(n);
        for (int u = 0; u < n; u++)
            for (int v : g[u]) if (lower(v, u)) {
                for (int w : g[v]) if (lower(w, u)) {
                    if (last[w] != u) {
                        last[w] = u;
                        count[w] = 0;
                    }
                    ans += count[w]++;
                }
            }
        return ans;
    }
    // 简单无向图中的四点团数。按度数和编号定向，每个团只从最小两点计一次。
    // 最大出度 O(√m)，时间 O(n+m²)，空间 O(n+m)。参考并致谢 maspypy/library/graph/count_K4.hpp。
    long long count_k4() const {
        std::vector<std::vector<int>> out(n);
        for (int u = 0; u < n; ++u)
            for (int v : g[u])
                if (std::make_tuple(g[u].size(), u) < std::make_tuple(g[v].size(), v))
                    out[u].push_back(v);
        long long ans = 0;
        std::vector<int> first(n, -1), both(n, -1);
        for (int u = 0; u < n; ++u) {
            for (int v : out[u])
                first[v] = u;
            for (int v : out[u]) {
                for (int w : out[v])
                    if (first[w] == u)
                        both[w] = v;
                for (int w : out[v])
                    if (both[w] == v)
                        for (int x : out[w])
                            ans += both[x] == v;
                for (int w : out[v])
                    both[w] = -1;
            }
        }
        return ans;
    }
};
}
#endif
