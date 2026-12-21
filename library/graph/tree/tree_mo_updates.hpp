#ifndef CPG_TREE_MO_UPDATES
#define CPG_TREE_MO_UPDATES
#include "../detail/mo_paths.hpp"
// 带修改树上莫队 · n 与操作数同阶、常数增删时 O(n^(5/3))
// 树结构固定，离线处理单点改值与路径上的频率统计。
// 顶点从 0 开始编号。点路径含两端，询问按加入顺序从 0 编号。
namespace cp {
template <class T = int> struct TreeMoUpdates : HLD {
    using HLD::HLD;
    void reset(int n) { *this = TreeMoUpdates(n); }
    void clear_queries() {
        changes.clear();
        queries.clear();
        time.clear();
    }
    void set(int u, T value) { changes.emplace_back(u, std::move(value)); }
    int query(int u, int v) {
        queries.emplace_back(u, v);
        time.push_back(changes.size());
        return (int)queries.size() - 1;
    }
    template <class Add, class Erase, class Answer>
    void run(std::vector<T> values, Add &&insert, Erase &&erase, Answer &&answer,
             bool edges = false) const {
        assert((int)values.size() == n);
        auto edits = changes;
        auto add = [&](int u) { insert(u, std::as_const(values)[u]); };
        auto del = [&](int u) { erase(u, std::as_const(values)[u]); };
        auto change = [&](int i, const auto &active) {
            auto &[u, x] = edits[i];
            if (active[u]) del(u);
            T old = values[u];
            values[u] = x;
            x = std::move(old);
            if (active[u]) add(u);
        };
        detail::mo_paths(*this, queries, add, del, answer, edges, time, change);
    }

  private:
    std::vector<std::pair<int, T>> changes;
    std::vector<std::pair<int, int>> queries;
    std::vector<int> time;
};
}
#endif
