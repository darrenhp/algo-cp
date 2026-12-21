#ifndef CPG_TREE_MO
#define CPG_TREE_MO
#include "../detail/mo_paths.hpp"
// 树上莫队 · O(n√q + q log(nq+1) + n)，单次增删 O(1)
// 离线维护静态树路径上的点集或边集，支持不同值计数等非区间合并问题。
// 顶点从 0 开始编号。点路径含两端，询问按加入顺序从 0 编号。
namespace cp {
struct TreeMo : HLD {
    using HLD::HLD;
    using Queries = std::vector<std::pair<int, int>>;
    void reset(int n) { *this = TreeMo(n); }
    template <class Add, class Erase, class Answer>
    void run(const Queries &queries, Add &&insert, Erase &&erase, Answer &&answer,
             bool edges = false) const {
        solve(*this, queries, insert, erase, answer, edges);
    }
    template <class Add, class Erase, class Answer>
    static void solve(const HLD &t, const Queries &queries, Add &&insert, Erase &&erase,
                      Answer &&answer, bool edges = false) {
        detail::mo_paths(t, queries, insert, erase, answer, edges, {}, [](int, const auto &) {});
    }
};
}
#endif
