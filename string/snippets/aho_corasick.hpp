#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace cp {

template <int Sigma = 26, int Base = 'a'> struct AhoCorasick {
  static constexpr int sigma = Sigma, offset = Base;
  int states() const { return size(); }
  int size() const { return t.size(); }
  void reserve(int n) { assert(n >= 0); t.reserve(n + 1); }
  void clear() { t.clear(); t.emplace_back(); order.clear(); }

  struct Node {
    std::array<int, Sigma> go{};
    int fail = 0;
  };
  mutable std::vector<Node> t{Node{}};
  mutable std::vector<int> order;
  static int code(char ch) {
    int c = static_cast<unsigned char>(ch) - Base;
    assert(0 <= c && c < Sigma);
    return c;
  }
  int insert(std::string_view s) {
    if (built()) throw std::logic_error("AC is frozen after build/query; clear before insert");
    int v = 0;
    for (char ch : s) {
      int c = code(ch);
      if (!t[v].go[c]) {
        t[v].go[c] = t.size();
        t.emplace_back();
      }
      v = t[v].go[c];
    }
    return v;
  }
  // 首次查询冻结字典。直接访问 t[v].fail 或 order 前请显式 build。
  bool built() const { return !order.empty(); }
  void build() const {
    if (!order.empty()) return;
    order.push_back(0);
    for (int i = 0; i < (int)order.size(); ++i) {
      int v = order[i];
      for (int c = 0; c < Sigma; ++c) {
        int &u = t[v].go[c], f = v ? t[t[v].fail].go[c] : 0;
        if (u) {
          t[u].fail = f;
          order.push_back(u);
        } else u = f;
      }
    }
  }
  int step_code(int v, int c) const {
    build();
    assert(0 <= c && c < Sigma);
    return t[v].go[c];
  }
  int step(int v, char ch) const { return step_code(v, code(ch)); }
  // 每读一个字符回调一次，返回末状态，供下一块继续匹配。
  template <class Visit> int scan(std::string_view s, Visit visit, int v = 0) const {
    build();
    assert(0 <= v && v < size());
    for (char ch : s) visit(v = t[v].go[code(ch)]);
    return v;
  }
  std::vector<int> counts(std::string_view s) const {
    std::vector<int> f(size()); f[0] = 1;
    scan(s, [&](int v) { ++f[v]; });
    fold_up(f, [](int a, int b) { return a + b; });
    return f;
  }
  std::vector<std::vector<int>> fail_tree() const {
    build();
    std::vector<std::vector<int>> g(t.size());
    for (int i = 1; i < (int)t.size(); ++i) g[t[i].fail].push_back(i);
    return g;
  }

  // 按 fail 树向父节点汇总，或向子节点继承。
  template <class T, class Op> void fold_up(std::vector<T> &f, Op op) const {
    build();
    assert(f.size() == t.size());
    for (int i = (int)t.size() - 1; i; --i) {
      int v = order[i], p = t[v].fail;
      f[p] = op(f[p], f[v]);
    }
  }
  template <class T, class Op> void fold_down(std::vector<T> &f, Op op) const {
    build();
    assert(f.size() == t.size());
    for (int v : order) if (v) f[v] = op(f[t[v].fail], f[v]);
  }
  // f 是第 0 层。relax(i,v,c,u,from,to) 负责合并，c 为字符编号。
  template <class T, class Relax>
  std::vector<T> layers(int n, std::vector<T> f, T zero, Relax relax) const {
    build();
    assert(n >= 0 && f.size() == t.size());
    std::vector<T> g(f.size());
    for (int i = 0; i < n; ++i) {
      std::ranges::fill(g, zero);
      for (int v : order)
        for (int c = 0; c < Sigma; ++c) {
          int u = t[v].go[c];
          relax(i, v, c, u, f[v], g[u]);
        }
      f.swap(g);
    }
    return f;
  }
  // 统计不含任何禁词的定长串。输入 insert 返回的终点列表。
  int count_avoiding(int n, const std::vector<int> &terminals, int mod = 1000000007) const {
    assert(mod > 0);
    std::vector<int> bad(t.size()), f(t.size());
    for (int v : terminals) {
      assert(0 <= v && v < (int)t.size());
      bad[v] = 1;
    }
    fold_down(bad, [](int a, int b) { return a | b; });
    f[0] = bad[0] ? 0 : 1 % mod;
    f = layers(n, std::move(f), 0, [&](int, int, int, int u, int x, int &y) {
      if (!bad[u]) y = (y + 0LL + x) % mod;
    });
    long long ans = 0;
    for (int x : f) ans = (ans + x) % mod;
    return ans;
  }
};

template <int Sigma = 26, int Base = 'a'> using AC = AhoCorasick<Sigma, Base>;
} // namespace cp
