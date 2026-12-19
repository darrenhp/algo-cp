#ifndef CPG_TREE_INPUT
#define CPG_TREE_INPUT
#include <iostream>
namespace cp::detail {
template <class Tree> void read_tree(Tree &t, int n, std::istream &in, int base) {
    for (int i = 1; i < n; ++i) {
        int u, v;
        if (!(in >> u >> v)) return;
        t.add(u - base, v - base);
    }
}
} // namespace cp::detail
#endif
