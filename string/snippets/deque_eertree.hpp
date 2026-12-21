#pragma once
#include <array>
#include <cassert>
#include <deque>

namespace cp {
// Wang, Yang, Zhu: Double-Ended Palindromic Trees, §5.2.
// 按操作端向内编号，front/back 共用同一套更新。0 为虚根，1 为空串。
template <int Sigma = 26, int Base = 'a'> class DequeEertree {
  struct Node {
    std::array<int, Sigma> next{}, direct{};
    int len = 0, link = 0, depth = 0, hits = 0, children = 0;
  };
  struct Cell {
    int c, surface[2] = {1, 1};
  };
  std::deque<Node> t{2};
  std::deque<Cell> s;
  int active = 0;
  long long total = 0;

  Cell &at(int side, int i) { return s[side ? size()-1-i : i]; }
  int end(int side) const { return s.empty() ? 1 : (side ? s.back() : s.front()).surface[side]; }
  void push(int side, int ch) {
    int c = ch - Base, p = end(side);
    assert(0 <= c && c < Sigma);
    if (t[p].len == size() || at(side, t[p].len).c != c) p = t[p].direct[c];
    if (side) s.push_back({c});
    else s.push_front({c});
    if (!t[p].next[c]) {
      int v = t.size();
      t[p].next[c] = v;
      auto &a = t.emplace_back();
      a.len = t[p].len + 2;
      int u = a.link = p ? t[t[p].direct[c]].next[c] : 1;
      a.depth = 1 + t[u].depth;
      // direct[x] 是内部紧邻字符为 x 的最长真回文边界，找不到则为虚根。
      a.direct = t[u].direct;
      a.direct[at(side, t[u].len).c] = u;
    }
    int v = t[p].next[c], u = t[v].link, j = t[v].len - 1;
    if (!t[v].hits && !t[v].children) ++active, ++t[u].children;
    ++t[v].hits;
    total += t[v].depth;
    at(side, 0).surface[side] = at(side, j).surface[!side] = v;
    if (u > 1) {
      int &old = at(side, t[v].len - t[u].len).surface[side];
      if (old == u) old = 1;
    }
  }
  void pop(int side) {
    assert(size());
    int v = end(side), u = t[v].link, j = t[v].len - 1;
    if (!--t[v].hits && !t[v].children) --active, --t[u].children;
    total -= t[v].depth;
    int &other = at(side, j).surface[!side];
    other = 1;
    if (u > 1) {
      int &old = at(side, t[v].len - t[u].len).surface[side];
      if (t[old].len < t[u].len) old = other = u;
    }
    if (side) s.pop_back();
    else s.pop_front();
  }

public:
  DequeEertree() { t[0].len = -1; }
  int size() const { return s.size(); }
  int distinct() const { return active; }
  long long occurrences() const { return total; }
  int longest_prefix() const { return t[end(0)].len; }
  int longest_suffix() const { return t[end(1)].len; }
  int prefix_count() const { return t[end(0)].depth; }
  int suffix_count() const { return t[end(1)].depth; }
  void push_front(int c) { push(0, c); }
  void push_back(int c) { push(1, c); }
  void pop_front() { pop(0); }
  void pop_back() { pop(1); }
};
} // namespace cp
