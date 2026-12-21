#ifndef CPG_SUBTREE_TYPES
#define CPG_SUBTREE_TYPES
#include <algorithm>
#include <cassert>
#include <map>
#include <vector>
// 有根子树同构分类 · O(n log n)
// 为一棵或多棵树的每个有根子树分配确定性的类型编号。
// 顶点从 0 开始编号。
namespace cp {
struct SubtreeTypes {
    std::map<std::vector<int>, int> types;
    void reset() { types.clear(); }
    std::vector<int> work(const std::vector<std::vector<int>> &g, int root = 0) {
        int n = g.size();
        std::vector<int> par(n, -1), a{root}, id(n);
        for (int i = 0; i < (int)a.size(); i++) {
            int u = a[i];
            for (int v : g[u]) if (v != par[u]) {
                par[v] = u;
                a.push_back(v);
            }
        }
        assert((int)a.size() == n);
        for (int i = n - 1; i >= 0; i--) {
            int u = a[i];
            std::vector<int> children;
            for (int v : g[u]) if (v != par[u]) children.push_back(id[v]);
            std::ranges::sort(children);
            id[u] = types.try_emplace(children, (int)types.size()).first->second;
        }
        return id;
    }
};
}
#endif
