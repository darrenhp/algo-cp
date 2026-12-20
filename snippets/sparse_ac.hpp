#pragma once
#include <algorithm>
#include <cassert>
#include <functional>
#include <map>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace cp {
// 任意可排序符号。构造后冻结字典，按 fail 继承持久化转移表。
template <class Symbol = int> class SparseAC {
  struct Cell { int l = 0, r = 0; };
  mutable std::vector<Cell> pool{{}};
  std::map<Symbol, int> code;
  template <class R> static const R &view(const R &s) { return s; }
  template <std::size_t N> static std::string_view view(const char (&s)[N]) {
    return {s, N - (s[N - 1] == 0)};
  }
  // 叶子直接存目标状态，只有内部节点占用 pool。
  int set(int v, int l, int r, int i, int to) const {
    if (r - l == 1) return to;
    int u = pool.size(), m = l + (r - l) / 2;
    pool.push_back(pool[v]);
    if (i < m) pool[u].l = set(pool[v].l, l, m, i, to);
    else pool[u].r = set(pool[v].r, m, r, i, to);
    return u;
  }
  int get(int v, int i) const {
    int l = 0, r = code.size();
    while (v && r - l > 1) {
      int m = l + (r - l) / 2;
      if (i < m) {
        v = pool[v].l;
        r = m;
      } else {
        v = pool[v].r;
        l = m;
      }
    }
    return v;
  }

public:
  struct Node {
    std::map<int, int> child;
    int fail = 0, row = 0;
  };
  mutable std::vector<Node> t{Node{}};
  mutable std::vector<int> order;
  int size() const { return t.size(); }
  int alphabet_size() const { return code.size(); }
  void reserve(int n) { assert(n >= 0); t.reserve(n + 1); }
  void clear() { code.clear(); order.clear(); pool.resize(1); t.clear(); t.emplace_back(); }
  template <class Range> int insert(const Range &s) {
    if (built()) throw std::logic_error("AC is frozen after build/query; clear before insert");
    int v = 0;
    for (const auto &x : view(s)) {
      int c = code.try_emplace(x, alphabet_size()).first->second;
      auto [it, fresh] = t[v].child.try_emplace(c, size());
      v = it->second;
      if (fresh) t.emplace_back();
    }
    return v;
  }
  // 首次查询冻结字典。直接访问 t[v].fail 或 order 前请显式 build。
  bool built() const { return !order.empty(); }
  void build() const {
    if (!order.empty()) return;
    order.push_back(0);
    for (int i = 0; i < size(); ++i) {
      int v = order[i], base = v ? t[t[v].fail].row : 0;
      t[v].row = base;
      for (auto [c, u] : t[v].child) {
        t[u].fail = v ? get(base, c) : 0;
        t[v].row = set(t[v].row, 0, alphabet_size(), c, u);
        order.push_back(u);
      }
    }
  }
  int step(int v, const Symbol &x) const {
    build();
    assert(0 <= v && v < size());
    auto it = code.find(x);
    return it == code.end() ? 0 : get(t[v].row, it->second);
  }
  template <class Range, class Visit> int scan(const Range &s, Visit visit, int v = 0) const {
    build();
    assert(0 <= v && v < size());
    for (const auto &x : view(s)) visit(v = step(v, x));
    return v;
  }
  template <class T, class Op> void fold_up(std::vector<T> &f, Op op) const {
    build();
    assert(f.size() == t.size());
    for (int i = size() - 1; i; --i) {
      int v = order[i], p = t[v].fail;
      f[p] = op(f[p], f[v]);
    }
  }
  template <class T, class Op> void fold_down(std::vector<T> &f, Op op) const {
    build();
    assert(f.size() == t.size());
    for (int v : order) if (v) f[v] = op(f[t[v].fail], f[v]);
  }
  template <class Range> std::vector<int> counts(const Range &s) const {
    std::vector<int> f(size()); f[0] = 1;
    scan(s, [&](int v) { ++f[v]; });
    fold_up(f, std::plus<int>());
    return f;
  }
};
} // namespace cp
