#ifndef CPG_PRUFER
#define CPG_PRUFER
#include <cassert>
#include <functional>
#include <queue>
#include <utility>
#include <vector>

namespace cp {
// Labels [0,n). Always remove the smallest available leaf. n >= 2.
struct Prufer {
    using Heap = std::priority_queue<int, std::vector<int>, std::greater<int>>;
    using Edges = std::vector<std::pair<int, int>>;
    static std::vector<int> encode(int n, const Edges &edges) {
        assert(n >= 2 && (int)edges.size() == n - 1);
        std::vector<int> degree(n), neighbor(n), code;
        for (auto [u, v] : edges) {
            ++degree[u];
            ++degree[v];
            neighbor[u] ^= v;
            neighbor[v] ^= u;
        }
        Heap leaves;
        for (int u = 0; u < n; u++)
            if (degree[u] == 1)
                leaves.push(u);
        for (int i = 0; i < n - 2; i++) {
            assert(!leaves.empty());
            int u = leaves.top();
            leaves.pop();
            int v = neighbor[u];
            code.push_back(v);
            neighbor[v] ^= u;
            if (--degree[v] == 1)
                leaves.push(v);
        }
        return code;
    }
    static Edges decode(const std::vector<int> &code) {
        int n = code.size() + 2;
        std::vector<int> degree(n, 1);
        for (int v : code) {
            assert(v >= 0 && v < n);
            ++degree[v];
        }
        Heap leaves;
        for (int u = 0; u < n; u++)
            if (degree[u] == 1)
                leaves.push(u);
        Edges edges;
        for (int v : code) {
            edges.emplace_back(leaves.top(), v);
            leaves.pop();
            if (--degree[v] == 1)
                leaves.push(v);
        }
        int u = leaves.top();
        leaves.pop();
        edges.emplace_back(u, leaves.top());
        return edges;
    }
};
} // namespace cp
#endif
