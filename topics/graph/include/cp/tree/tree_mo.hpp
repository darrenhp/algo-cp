#ifndef CPG_TREE_MO
#define CPG_TREE_MO
#include "../detail/mo_paths.hpp"
namespace cp {
// Static paths. In edge mode an active vertex represents the edge to its parent.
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
} // namespace cp
#endif
