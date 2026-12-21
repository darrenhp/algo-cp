#pragma once
#include "actions.hpp"
#include "treap.hpp"

// CUT begin
namespace cp {
// 默认模 998244353。apply(l,r,a,b) 对每一项执行 ax+b。
// cp::LazyTreap<> t({2, 3});
// t.apply(0, 2, 2, 1);
// t.reverse(0, 2);
// assert(t.sum(0, 1) == 7);
template <int MOD = 998244353> class LazyTreap {
    using A = ModAffineSumAction<MOD>;
    using I = long long;
    ImplicitTreap<A> tree;
    static int norm(I x) { return int((x % MOD + MOD) % MOD); }
    static std::vector<typename A::S> leaves(const std::vector<I> &a) {
        std::vector<typename A::S> v;
        v.reserve(a.size());
        for (I x : a)
            v.push_back(A::leaf(norm(x)));
        return v;
    }

  public:
    LazyTreap() = default;
    explicit LazyTreap(const std::vector<I> &a) : tree(leaves(a)) {}
    int size() const { return tree.size(); }
    void insert(int i, I x) { tree.insert(i, A::leaf(norm(x))); }
    void erase(int i) { tree.erase(i); }
    void set(int i, I x) { tree.set(i, A::leaf(norm(x))); }
    I get(int i) const { return tree.get(i).sum; }
    void apply(int l, int r, I a, I b) { tree.apply(l, r, {norm(a), norm(b)}); }
    void reverse(int l, int r) { tree.reverse(l, r); }
    void move_range(int l, int r, int k) { tree.move_range(l, r, k); }
    I sum(int l, int r) const { return tree.prod(l, r).sum; }
};
} // namespace cp
