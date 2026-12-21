#pragma once
#include "ordered_treap.hpp"

// 版本和排名从 0 开始，kth 要求 k < size(v)，重复键分别计数。
namespace cp {
// 版本 0 是空集。删除不存在的键仍返回新版本号，复用原根。
// cp::PersistentTreap<int> t;
// int a = t.insert(0, 4), b = t.insert(a, 1);
// int c = t.erase(b, 4);
// assert(t.kth(b, 1) == 4 && t.size(c) == 1 && t.rank(a, 4) == 0);
template <class T, class Compare = std::compare_three_way> class PersistentTreap {
    detail::OrderedTree<T, Compare, true> tree;
    std::vector<int> roots{-1};
    int save(int p) {
        roots.push_back(p);
        return versions() - 1;
    }

  public:
    PersistentTreap() : PersistentTreap(std::random_device{}()) {}
    explicit PersistentTreap(std::uint64_t seed, Compare cmp = {}) : tree(seed, std::move(cmp)) {}
    int versions() const { return int(roots.size()); }
    int node_count() const { return tree.nodes(); }
    int fork(int v) { return save(roots.at(v)); }
    int insert(int v, const T &x) { return save(tree.change(roots.at(v), x, 1)); }
    int erase(int v, const T &x) { return save(tree.change(roots.at(v), x, -1)); }
    int size(int v) const { return tree.size(roots.at(v)); }
    int rank(int v, const T &x) const { return tree.rank(roots.at(v), x); }
    int rank_upper(int v, const T &x) const { return tree.rank(roots.at(v), x, true); }
    int count(int v, const T &x) const { return tree.count(roots.at(v), x); }
    T kth(int v, int k) const { return tree.kth(roots.at(v), k); }
    std::optional<T> lower_bound(int v, const T &x) const {
        return tree.bound(roots.at(v), x, false);
    }
    std::optional<T> upper_bound(int v, const T &x) const {
        return tree.bound(roots.at(v), x, true);
    }
};
}
