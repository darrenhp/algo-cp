#pragma once
#include <algorithm>
#include <cassert>
#include <vector>

namespace cp {
// 用原串的后缀排名构造标准 Lyndon 森林，不需要哨兵。孩子编号小于父节点。
struct LyndonTree {
  struct Node {
    int l, r, left = -1, right = -1, parent = -1;
    bool leaf() const { return left < 0; }
  };
  std::vector<Node> t;
  std::vector<int> roots, longest;
  explicit LyndonTree(const std::vector<int> &rank) : longest(rank.size()) {
    int n = rank.size();
    t.reserve(2 * rank.size());
    for (int i = n - 1; i >= 0; --i) {
      int v = t.size();
      t.push_back({i, i+1});
      while (!roots.empty() && rank[i] < rank[t[roots.back()].l]) {
        int u = roots.back(), p = t.size();
        roots.pop_back();
        t[v].parent = t[u].parent = p;
        t.push_back({i, t[u].r, v, u});
        v = p;
      }
      roots.push_back(longest[i] = v);
    }
    std::reverse(roots.begin(), roots.end());
  }
  int size() const { return t.size(); }
  int length(int i) const {
    assert(0 <= i && i < (int)longest.size());
    return t[longest[i]].r - i;
  }
  template <class T, class Leaf, class Join>
  std::vector<T> fold(Leaf leaf, Join join) const {
    std::vector<T> f;
    f.reserve(t.size());
    for (auto &v : t) f.push_back(v.leaf() ? leaf(v.l) : join(v, f[v.left], f[v.right]));
    return f;
  }
};
} // namespace cp
