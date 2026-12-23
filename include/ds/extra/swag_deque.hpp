#pragma once
#include <vector>
#include <cassert>
#include "../monoid.hpp"
// 双端队列的幺半群聚合 · 均摊 O(1)
// 允许非交换运算。删除前队列必须非空，空积返回 M::e()。
namespace cp {
template <class M> class SwagDeque {
    using S = typename M::S;
    struct Node {
        S x, prod;
    };
    std::vector<Node> a, b;
    void balance(bool front) {
        if (!(front ? a : b).empty())
            return;
        assert(size());
        std::vector<S> v;
        for (auto i = a.rbegin(); i != a.rend(); ++i)
            v.push_back(i->x);
        for (auto &u : b)
            v.push_back(u.x);
        a.clear();
        b.clear();
        int m = (v.size() + front) / 2;
        for (int i = m - 1; i >= 0; --i)
            push_front(v[i]);
        for (int i = m; i < int(v.size()); ++i)
            push_back(v[i]);
    }

  public:
    int size() const { return a.size() + b.size(); }
    bool empty() const { return !size(); }
    void push_front(S x) { a.push_back({x, a.empty() ? x : M::op(x, a.back().prod)}); }
    void push_back(S x) { b.push_back({x, b.empty() ? x : M::op(b.back().prod, x)}); }
    void pop_front() {
        balance(true);
        a.pop_back();
    }
    void pop_back() {
        balance(false);
        b.pop_back();
    }
    S fold_all() const {
        return M::op(a.empty() ? M::e() : a.back().prod, b.empty() ? M::e() : b.back().prod);
    }
};
} // namespace cp
