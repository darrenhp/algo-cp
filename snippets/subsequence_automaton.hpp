#pragma once
#include <array>
#include <cassert>
#include <string>
#include <vector>
template <int Sigma = 26, int Offset = 'a'> struct subsequence_automaton {
public:
  subsequence_automaton() : subsequence_automaton(std::string{}) {}

  // 针对 std::string 的构造函数
  explicit subsequence_automaton(const std::string &s) { build(s); }

  // 针对任意整型/字符型 vector 的构造函数
  template <class T> explicit subsequence_automaton(const std::vector<T> &s) {
    build(s);
  }

  // 构建自动机: 时间复杂度 O(N * Sigma), 空间复杂度 O(N * Sigma)
  template <class Container> void build(const Container &s) {
    _n = static_cast<int>(s.size());
    _nxt.assign(_n + 1, std::array<int, Sigma>{});
    _nxt[_n].fill(_n + 1); // _n + 1 表示失配状态 (Dead State)

    for (int i = _n - 1; i >= 0; --i) {
      _nxt[i] = _nxt[i + 1];
      int c = static_cast<int>(s[i]) - Offset;
      assert(0 <= c && c < Sigma);
      _nxt[i][c] = i + 1;
    }
  }

  // 状态转移查询: 当前在状态 u (0 <= u <= n)，读入字符 c 后的下一个状态
  // 状态 0 为初始状态；状态 i (1 <= i <= n) 对应原序列下标 i - 1 的字符
  // 若无法匹配，返回 _n + 1
  int next(int u, int c) const {
    assert(0 <= u && u <= _n + 1);
    int idx = c - Offset;
    assert(0 <= idx && idx < Sigma);
    if (u > _n)
      return _n + 1;
    return _nxt[u][idx];
  }

  // 判定序列 t 是否为原序列的子序列: 时间复杂度 O(|t|)
  template <class Container> bool is_subsequence(const Container &t) const {
    int u = 0;
    for (const auto &ch : t) {
      u = next(u, ch);
      if (u > _n)
        return false;
    }
    return true;
  }

  // 获取某状态的所有出边数组 (常用于自动机 DP)
  const std::array<int, Sigma> &transitions(int u) const {
    assert(0 <= u && u <= _n);
    return _nxt[u];
  }

  // 返回原序列长度
  int size() const { return _n; }

  // 每种下一字符只选最早一次出现。返回不同子序列数，默认不计空串。
  int distinct_count(int mod = 1000000007, bool include_empty = false) const {
    assert(mod > 0);
    std::vector<int> f(_n + 2);
    for (int i = _n; i >= 0; --i) {
      long long x = 1;
      for (int u : _nxt[i])
        x = (x + f[u]) % mod;
      f[i] = x % mod;
    }
    return (f[0] + 0LL + mod - !include_empty) % mod;
  }

private:
  int _n;
  std::vector<std::array<int, Sigma>> _nxt;
};
