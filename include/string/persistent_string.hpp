#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <functional>
#include <random>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

// 下标从 0 开始，区间 [l,r) 左闭右开。
namespace cp {
// 版本是带方向的根编号，0 为空。T 为区间 DP，join 满足结合律，id 为双侧单位元。
// lift(char) 返回单字符状态。所有查询均不复制树节点。不要混用不同对象的根。
template <class T, class Lift, class Join = std::plus<T>> class PersistentString {
  struct Node {
    int l, r, n;
    std::uint64_t priority;
    char c;
    T f, b;
  };
  std::vector<Node> t;
  Lift lift;
  Join join;
  std::mt19937_64 rng;

  const Node &node(int v) const { return t[v < 0 ? -v : v]; }
  int left(int v) const { return v < 0 ? -node(v).r : node(v).l; }
  int right(int v) const { return v < 0 ? -node(v).l : node(v).r; }
  const T &value(int v) const { return v < 0 ? node(v).b : node(v).f; }
  void pull(int v) {
    auto &a = t[v];
    T x = lift(a.c);
    a.n = size(a.l) + 1 + size(a.r);
    a.f = join(join(value(a.l), x), value(a.r));
    a.b = join(join(value(-a.r), x), value(-a.l));
  }
  int copy(int v, int l, int r) {
    int u = t.size();
    t.push_back(node(v));
    t[u].l = l; t[u].r = r;
    pull(u);
    return u;
  }
  std::pair<int, int> split(int v, int k) {
    if (!k) return {0, v};
    if (k == size(v)) return {v, 0};
    int a = left(v), b = right(v);
    if (k <= size(a)) {
      auto [x, y] = split(a, k);
      return {x, copy(v, y, b)};
    }
    auto [x, y] = split(b, k - size(a) - 1);
    return {copy(v, a, x), y};
  }
  int merge(int a, int b) {
    if (!a || !b) return a ? a : b;
    if (node(a).priority > node(b).priority) return copy(a, left(a), merge(right(a), b));
    return copy(b, merge(a, left(b)), right(b));
  }
  void write(int v, std::string &s) const {
    if (!v) return;
    write(left(v), s);
    s += node(v).c;
    write(right(v), s);
  }

public:
  PersistentString(T id, Lift lift, Join join = {}, std::uint64_t seed = std::random_device{}())
      : t{{0, 0, 0, 0, 0, id, id}}, lift(lift), join(join), rng(seed) {}
  int size(int root) const { return node(root).n; }
  int nodes() const { return (int)t.size() - 1; }
  void reserve(int count) { assert(count >= 0); t.reserve(count + 1); }

  // 单调栈建笛卡尔树。只修改本次分配的节点，出栈时子树已经完整。
  int build(std::string_view s) {
    std::vector<int> st;
    for (char c : s) {
      int v = t.size(), a = 0;
      auto priority = rng();
      while (!st.empty() && node(st.back()).priority <= priority) {
        a = st.back(); st.pop_back();
        pull(a);
      }
      T x = lift(c);
      t.push_back({a, 0, 1, priority, c, x, x});
      if (!st.empty()) t[st.back()].r = v;
      st.push_back(v);
    }
    for (int v : st | std::views::reverse) pull(v);
    return st.empty() ? 0 : st.front();
  }
  int replace(int v, int l, int r, std::string_view s) {
    assert(0 <= l && l <= r && r <= size(v));
    if (l == r && s.empty()) return v;
    auto [a, b] = split(v, l);
    return merge(merge(a, build(s)), split(b, r - l).second);
  }
  int insert(int v, int i, std::string_view s) { return replace(v, i, i, s); }
  int erase(int v, int l, int r) { return replace(v, l, r, {}); }
  int reverse(int v, int l, int r) {
    assert(0 <= l && l <= r && r <= size(v));
    if (r - l <= 1) return v;
    auto [a, b] = split(v, l);
    auto [x, y] = split(b, r - l);
    return merge(merge(a, -x), y);
  }
  T prod(int v, int l, int r) const {
    assert(0 <= l && l <= r && r <= size(v));
    if (l == r) return value(0);
    if (!l && r == size(v)) return value(v);
    int a = left(v), b = right(v), k = size(a);
    if (r <= k) return prod(a, l, r);
    if (l > k) return prod(b, l - k - 1, r - k - 1);
    return join(join(prod(a, l, k), lift(node(v).c)), prod(b, 0, r - k - 1));
  }
  std::string str(int v) const {
    std::string s; s.reserve(size(v));
    write(v, s);
    return s;
  }
};

// 固定确定型自动机。每段保存从各状态出发的终态及路径权和，合并时依次执行。
template <class DFA, class Weight> auto indexed_string(DFA dfa, Weight weight) {
  using Table = std::vector<std::pair<int, long long>>;
  Table id(dfa.states());
  for (int v = 0; v < dfa.states(); ++v) id[v] = {v, 0};
  auto lift = [dfa = std::move(dfa), weight](char c) {
    Table t(dfa.states());
    for (int v = 0; v < dfa.states(); ++v) {
      int u = dfa.step(v, c);
      t[v] = {u, weight(v, c, u)};
    }
    return t;
  };
  auto join = [](const Table &a, const Table &b) {
    Table t(a.size());
    for (int v = 0; v < (int)a.size(); ++v) {
      auto [u, x] = a[v];
      auto [w, y] = b[u];
      t[v] = {w, x + y};
    }
    return t;
  };
  return PersistentString<Table, decltype(lift), decltype(join)>(id, std::move(lift), join);
}
}
