#ifndef CPG_DSU_ON_TREE
#define CPG_DSU_ON_TREE
#include "../detail/tree_input.hpp"
#include <cassert>
#include <vector>
// 树上启发式合并 · O(n log n) 次增删
// 复用重儿子的统计信息，离线回答所有子树查询。
// 顶点从 0 开始编号。读入函数默认按 1 编号，传 base = 0 可读入从 0 开始的数据。
namespace cp {
struct DSUOnTree {
    int n;
    std::vector<std::vector<int>> g;
    void reset(int vertices) { *this = DSUOnTree(vertices); }
    explicit DSUOnTree(int n) : n(n), g(n) {}
    void read_tree(std::istream &in = std::cin, int base = 1) {
        detail::read_tree(*this, n, in, base);
    }
    void add(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }
    template <class Update, class Answer>
    void work(Update update, Answer answer, int root = 0) const {
        std::vector<int> p(n, -2), sz(n, 1), heavy(n, -1), tin(n), ord, st{root};
        p[root] = -1;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            tin[u] = ord.size();
            ord.push_back(u);
            for (int v : g[u]) if (p[v] == -2) {
                p[v] = u;
                st.push_back(v);
            }
        }
        assert((int)ord.size() == n);
        for (int i = n - 1; i > 0; i--) {
            int u = ord[i], v = p[u];
            sz[v] += sz[u];
            if (heavy[v] < 0 || sz[u] > sz[heavy[v]]) heavy[v] = u;
        }
        auto change = [&](int u, int delta) {
            for (int i = tin[u]; i < tin[u] + sz[u]; i++) update(ord[i], delta);
        };
        struct Task {
            int u;
            bool keep, finish;
        };
        std::vector<Task> tasks{{root, false, false}};
        while (!tasks.empty()) {
            auto [u, keep, finish] = tasks.back();
            tasks.pop_back();
            if (!finish) {
                tasks.push_back({u, keep, true});
                if (heavy[u] >= 0) tasks.push_back({heavy[u], true, false});
                for (int v : g[u])
                    if (p[v] == u && v != heavy[u]) tasks.push_back({v, false, false});
            } else {
                for (int v : g[u]) if (p[v] == u && v != heavy[u]) change(v, 1);
                update(u, 1);
                answer(u);
                if (!keep) change(u, -1);
            }
        }
    }
};
}
#endif
