#ifndef CPG_TREE_CARTESIAN_TREE_HPP
#define CPG_TREE_CARTESIAN_TREE_HPP
// 参考并致谢 hitonanode/cplib-cpp/tree/cartesian_tree.hpp
#include <cassert>
#include <functional>
#include <vector>

// 复杂度 O(n)
// 参考 https://judge.yosupo.jp/problem/cartesian_tree
// 笛卡尔树 · O(n)
// 把区间最值问题变成有序二叉树上的子树问题。
// 输入元素从 0 开始编号。
namespace cp {
template <class T, class Cmp = std::less<T>>
std::vector<int> cartesian_tree(const std::vector<T> &X) {
    const int n = X.size();
    Cmp comp;
    std::vector<int> st(n);
    int sz = 0;

    std::vector<int> par(n, -1);

    for (int i = 0; i < n; ++i) {
        while (sz >= 2 and comp(X[i], X[st[sz - 1]])) {
            par[st[sz - 1]] = comp(X[i], X[st[sz - 2]]) ? st[sz - 2] : i;
            --sz;
        }
        if (sz == 1 and comp(X[i], X[st[sz - 1]])) par[st[--sz]] = i;
        st[sz++] = i;
    }
    for (; sz > 1; --sz) par[st[sz - 1]] = st[sz - 2];
    return par;
};
}
#endif
