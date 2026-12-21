#pragma once
#include <array>
#include <cassert>
#include <concepts>
#include <ranges>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

namespace cp {
template <int Sigma = 26, int Offset = 'a'> struct subsequence_automaton {
public:
  subsequence_automaton() : subsequence_automaton(std::string{}) {}

  template <std::size_t N> explicit subsequence_automaton(const char (&s)[N]) { build(s); }
  explicit subsequence_automaton(std::string_view s) { build(s); }

  // 针对任意整型/字符型 vector 的构造函数
  template <class T> explicit subsequence_automaton(const std::vector<T> &s) { build(s); }

  static int symbol(char x) { return static_cast<unsigned char>(x); }
  template <class T> static int symbol(T x) { return static_cast<int>(x); }
  template <std::size_t N> void build(const char (&s)[N]) {
    build(std::string_view(s, N - (s[N - 1] == 0)));
  }
  // 构建自动机: 时间复杂度 O(N * Sigma), 空间复杂度 O(N * Sigma)
  template <class Container> void build(const Container &s) {
    _n = static_cast<int>(s.size());
    _nxt.assign(_n + 1, std::array<int, Sigma>{});
    _nxt[_n].fill(_n + 1); // _n + 1 表示失配状态 (Dead State)

    for (int i = _n - 1; i >= 0; --i) {
      _nxt[i] = _nxt[i + 1];
      int c = symbol(s[i]) - Offset;
      assert(0 <= c && c < Sigma);
      _nxt[i][c] = i + 1;
    }
  }

  // 状态转移查询: 当前在状态 u (0 <= u <= n)，读入字符 c 后的下一个状态
  // 状态 0 为初始状态；状态 i (1 <= i <= n) 对应原序列下标 i - 1 的字符
  // 若无法匹配，返回 _n + 1
  template <class T> int next(int u, T c) const {
    assert(0 <= u && u <= _n + 1);
    int idx = symbol(c) - Offset;
    assert(0 <= idx && idx < Sigma);
    if (u > _n) return _n + 1;
    return _nxt[u][idx];
  }

  // 判定序列 t 是否为原序列的子序列: 时间复杂度 O(|t|)
  template <std::size_t N> bool is_subsequence(const char (&s)[N]) const {
    return is_subsequence(std::string_view(s, N - (s[N - 1] == 0)));
  }
  template <std::ranges::input_range R>
    requires (!std::is_array_v<std::remove_reference_t<R>> || !std::same_as<std::ranges::range_value_t<R>, char>)
  bool is_subsequence(R &&t) const {
    int u = 0;
    for (const auto &ch : t) {
      u = next(u, ch);
      if (u > _n) return false;
    }
    return true;
  }

  // 获取某状态的所有出边数组 (常用于自动机 DP)
  const std::array<int, Sigma> &transitions(int u) const {
    assert(0 <= u && u <= _n);
    return _nxt[u];
  }

  // 返回原序列长度
  static constexpr int sigma = Sigma, offset = Offset;
  int states() const { return _n + 1; } // 不含死状态
  int step_code(int v, int c) const {
    assert(0 <= v && v <= _n && 0 <= c && c < Sigma);
    return _nxt[v][c];
  }
  int size() const { return _n; }

  // f[0..n] 由调用者初始化。每种字符只走最早可用位置，跳过死状态。
  template <class T, class Merge> void dag_dp(std::vector<T> &f, Merge merge) const {
    assert((int)f.size() == _n + 1);
    for (int v = _n; v >= 0; --v)
      for (int c = 0; c < Sigma; ++c) {
        int u = _nxt[v][c];
        if (u <= _n) merge(v, c, u, f[v], f[u]);
      }
  }
  int distinct_count(int mod = 1000000007, bool include_empty = false) const {
    assert(mod > 0);
    std::vector<int> f(_n + 1, 1 % mod);
    dag_dp(f, [mod](int, int, int, int &x, int y) { x = (x + 0LL + y) % mod; });
    return (f[0] + 0LL + mod - !include_empty) % mod;
  }

private:
  int _n;
  std::vector<std::array<int, Sigma>> _nxt;
};

template <int Sigma = 26, int Base = 'a'> using SubsequenceAutomaton = subsequence_automaton<Sigma, Base>;
template <int Sigma = 26, int Base = 'a'> using Subseq = subsequence_automaton<Sigma, Base>;
} // namespace cp
