#ifndef CP_STRING_PRODUCT_DP_HPP
#define CP_STRING_PRODUCT_DP_HPP
#include <type_traits>
#include <vector>

namespace cp {
// 左自动机必须是 DAG，右自动机允许有环。两侧使用相同的零起字符编号。
// init(v,q) 为停在 (v,q) 的初值，merge(v,q,c,u,p,cur,next) 从 (u,p) 转移。
template <class DAG, class DFA, class Init, class Merge>
auto product_dp(const DAG &a, const DFA &b, Init init, Merge merge) {
  static_assert(DAG::sigma == DFA::sigma && DAG::offset == DFA::offset && DAG::sigma > 0,
                "product_dp requires matching dense alphabets");
  using T = std::decay_t<decltype(init(0, 0))>;
  using Row = std::vector<T>;
  std::vector<Row> f(a.states());
  for (int v = 0; v < a.states(); ++v) {
    f[v].reserve(b.states());
    for (int q = 0; q < b.states(); ++q) f[v].push_back(init(v, q));
  }
  a.dag_dp(f, [&](int v, int c, int u, Row &cur, const Row &next) {
    for (int q = 0; q < b.states(); ++q) {
      int p = b.step_code(q, c);
      if (0 <= p && p < b.states()) merge(v, q, c, u, p, cur[q], next[p]);
    }
  });
  return f;
}
} // namespace cp
#endif
