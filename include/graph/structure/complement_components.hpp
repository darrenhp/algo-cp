#ifndef CPG_COMPLEMENT_COMPONENTS
#define CPG_COMPLEMENT_COMPONENTS
#include <cassert>
#include <list>
#include <vector>
// 补图连通块 · O(n + m)
// 在线性时间内枚举原图补图的所有连通分量。
// 顶点从 0 开始编号。
namespace cp {
struct ComplementComponents {
    int n;
    std::vector<std::vector<int>> g;
    void reset(int vertices) { *this = ComplementComponents(vertices); }
    explicit ComplementComponents(int n) : n(n), g(n) {}
    void add(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }
    std::vector<std::vector<int>> work() const {
        std::list<int> unseen;
        for (int i = 0; i < n; i++) unseen.push_back(i);
        std::vector<int> mark(n, -1);
        std::vector<std::vector<int>> res;
        while (!unseen.empty()) {
            res.push_back({unseen.front()});
            unseen.pop_front();
            auto &q = res.back();
            for (int i = 0; i < (int)q.size(); i++) {
                int u = q[i];
                for (int v : g[u]) mark[v] = u;
                for (auto it = unseen.begin(); it != unseen.end();) {
                    if (mark[*it] == u)
                        ++it;
                    else {
                        q.push_back(*it);
                        it = unseen.erase(it);
                    }
                }
            }
        }
        return res;
    }
};
}
#endif
