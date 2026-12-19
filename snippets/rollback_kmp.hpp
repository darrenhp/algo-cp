#pragma once
#include <array>
#include <cassert>
#include <vector>

namespace cp {
// 每行保存当前模式的完整 DFA 转移，包括接受态。仅回退到当前路径上的前缀。
template <int Sigma = 26, int Base = 'a'> struct RollbackKMP {
  using Row = std::array<int, Sigma>;
  std::vector<Row> go{Row{}};
  std::vector<int> fail{0};
  int size() const { return int(fail.size()) - 1; }
  int checkpoint() const { return size(); }
  int border() const { return fail.back(); }
  int period() const { return size() - border(); }
  int step(int v, int c) const {
    assert(0 <= v && v <= size() && Base <= c && c < Base + Sigma);
    return go[v][c - Base];
  }
  int push(int c) {
    int n = size(), p = step(border(), c);
    go[n][c - Base] = n + 1;
    fail.push_back(p);
    go.push_back(go[p]);
    return p;
  }
  void rollback(int k) {
    assert(0 <= k && k <= size());
    go.resize(k + 1);
    fail.resize(k + 1);
    go[k] = k ? go[border()] : Row{};
  }
  void pop() { rollback(size() - 1); }
};
} // namespace cp
