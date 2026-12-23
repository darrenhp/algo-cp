#pragma once
#include "../ordered_treap.hpp"
#include "../treap.hpp"
// 有序映射与键区间聚合 · 期望 O(log n)
// 键唯一，set 覆盖已有键。键区间与下标区间均为 [l,r)，排名从 0 开始。仅带作用的 Rule 支持 apply。
namespace cp {
template <class K, class Rule, class Compare = std::compare_three_way> class FoldMap {
    using S = typename Rule::S;
    OrderedTreap<K, Compare> keys;
    ImplicitTreap<Rule> values;

  public:
    int size() const { return keys.size(); }
    int rank(const K &x) const { return keys.rank(x); }
    K key(int i) const { return keys.kth(i); }
    bool contains(const K &x) const { return keys.count(x); }
    void set(const K &x, S v) {
        int i = rank(x);
        if (contains(x))
            values.set(i, v);
        else {
            keys.insert(x);
            values.insert(i, v);
        }
    }
    bool erase(const K &x) {
        int i = rank(x);
        if (!keys.erase(x))
            return false;
        values.erase(i);
        return true;
    }
    S prod_index(int l, int r) const { return values.prod(l, r); }
    S prod(const K &l, const K &r) const { return prod_index(rank(l), rank(r)); }
    void apply_index(int l, int r, auto f)
        requires requires { typename Rule::F; }
    {
        values.apply(l, r, f);
    }
    void apply(const K &l, const K &r, auto f)
        requires requires { typename Rule::F; }
    {
        apply_index(rank(l), rank(r), f);
    }
};
} // namespace cp
