#ifndef CPG_SUBTREE_TYPES
#define CPG_SUBTREE_TYPES
#include <algorithm>
#include <cassert>
#include <map>
#include <vector>
namespace cp {
// Exact canonical ids for rooted subtrees. Reuse the dictionary across trees.
struct SubtreeTypes {
    std::map<std::vector<int>, int> types;
    std::vector<int> work(const std::vector<std::vector<int>> &g, int root = 0) {
        int n = g.size();
        std::vector<int> par(n, -1), a{root}, id(n);
        for (int i = 0; i < (int)a.size(); i++) {
            int u = a[i];
            for (int v : g[u])
                if (v != par[u]) {
                    par[v] = u;
                    a.push_back(v);
                }
        }
        assert((int)a.size() == n);
        for (int i = n - 1; i >= 0; i--) {
            int u = a[i];
            std::vector<int> children;
            for (int v : g[u])
                if (v != par[u])
                    children.push_back(id[v]);
            std::sort(children.begin(), children.end());
            id[u] = types.try_emplace(children, (int)types.size()).first->second;
        }
        return id;
    }
};
} // namespace cp
#endif
