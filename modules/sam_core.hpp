#ifndef CP_STRING_SAM_CORE_HPP
#define CP_STRING_SAM_CORE_HPP
#include <algorithm>
#include <array>
#include <cassert>
#include <concepts>
#include <cstddef>
#include <map>
#include <ranges>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace cp {

struct sam_no_hook {
  void new_node(int) {}
  void clone_node(int, int) {}
  void set_link(int, int, int) {}
};

template <int SIGMA = 26, int OFFSET = 'a', class Hook = sam_no_hook> struct suffix_automaton {
public:
  static constexpr int sigma = SIGMA;
  static constexpr int offset = OFFSET;
  Hook hook; // 在线事件钩子，默认什么都不做

  suffix_automaton() { clear(); }
  explicit suffix_automaton(std::string_view s) { build(s); }
  void build(std::string_view s) {
    clear(); reserve(s.size());
    int p = 0;
    for (char ch : s) p = extend(p, code(ch));
  }
  explicit suffix_automaton(int total_len) {
    clear();
    reserve(total_len);
  }

  void clear() {
    hook = Hook();
    nxt_.clear(); len_.clear(); link_.clear();
    new_node(0); // 根 = 0, link = -1
  }
  void reserve(int total_len) {
    assert(total_len >= 0);
    std::size_t m = 2 * (std::size_t)total_len + 2;
    nxt_.reserve(m); len_.reserve(m); link_.reserve(m);
  }

  // ---- 只读访问 -----------------------------------------------------------
  int states() const { return size(); }
  int step_code(int v, int c) const { return next(v, c); }
  int size() const { return (int)len_.size(); }
  int len(int v) const { return len_[v]; }
  int link(int v) const { return link_[v]; }
  // SIGMA=0 用有序稀疏边，允许任意非负 int 编号。查询不插入。
  int next(int v, int c) const {
    assert(c >= 0 && (!SIGMA || c < SIGMA));
    if constexpr (SIGMA == 0) {
      auto it = nxt_[v].find(c);
      return it == nxt_[v].end() ? -1 : it->second;
    } else return nxt_[v][c];
  }
  int go(int v, char ch) const { return next(v, code(ch)); }
  int find(std::string_view pattern) const {
    int v = 0;
    for (char ch : pattern) {
      int c = code(ch);
      if (c < 0 || (SIGMA && c >= SIGMA)) return -1;
      v = next(v, c);
      if (v < 0) break;
    }
    return v;
  }
  bool contains(std::string_view pattern) const { return find(pattern) >= 0; }
  int longest_common_substring(std::string_view text) const {
    int ans = 0;
    scan(text, [&](int, int l) { ans = std::max(ans, l); });
    return ans;
  }
  // 按字符编号升序枚举，回调返回 false 时提前停止。
  template <class Visit> void visit_edges(int v, Visit visit) const {
    if constexpr (SIGMA == 0) {
      for (auto [c, u] : nxt_[v]) if (!visit(c, u)) break;
    } else {
      for (int c = 0; c < SIGMA; ++c)
        if (nxt_[v][c] != -1 && !visit(c, nxt_[v][c])) break;
    }
  }
  template <class Visit> void for_each_edge(int v, Visit visit) const {
    visit_edges(v, [&](int c, int u) { visit(c, u); return true; });
  }
  const std::vector<int> &lens() const { return len_; }
  const std::vector<int> &links() const { return link_; }
  static int code(char ch) { return static_cast<unsigned char>(ch) - OFFSET; }

  // ---- 构造 ---------------------------------------------------------------
  // 在前缀状态 p 后追加编号 c，新串从根 0 开始。已有转移时可复用或拆点。
  int extend(int p, int c) { return append_(p, c, [](int, int, int) {}); }

private:
  template <class> friend class RollbackSAM;
  template <class Save> int append_(int p, int c, Save save) {
    if (next(p, c) != -1) return split_(p, c, save);
    int cur = new_node(len_[p] + 1);
    for (; p != -1 && next(p, c) == -1; p = link_[p]) {
      save(p, c, -1);
      nxt_[p][c] = cur;
    }
    int f = (p == -1) ? 0 : split_(p, c, save);
    link_[cur] = f;
    hook.set_link(cur, -1, f);
    return cur;
  }
public:
  // char 走字母表映射，int 表示已编码的转移编号。视图只遍历一次。
  template <std::ranges::input_range R>
    requires (std::same_as<std::ranges::range_value_t<R>, char> ||
              std::same_as<std::ranges::range_value_t<R>, int>)
  std::vector<int> insert_range(R &&s) {
    std::vector<int> ids;
    if constexpr (std::ranges::sized_range<R>) ids.reserve(std::ranges::size(s));
    int p = 0;
    for (std::ranges::range_value_t<R> x : s) {
      if constexpr (std::same_as<decltype(x), char>) p = extend(p, code(x));
      else p = extend(p, x);
      ids.push_back(p);
    }
    return ids;
  }
  template <std::size_t N> std::vector<int> insert(const char (&s)[N]) {
    return insert_range(std::string_view(s, N - (s[N-1] == 0)));
  }
  std::vector<int> insert(std::string_view s) { return insert_range(s); }
  std::vector<int> insert(const std::vector<int> &s) { return insert_range(s); }
  template <class V> requires std::ranges::view<std::remove_cvref_t<V>>
  std::vector<int> insert(V &&s) { return insert_range(s); }

  // ---- 通用工具 -----------------------------------------------------------
  // 所有节点按 len 升序 (根在最前)，O(n) 计数排序。
  //   * 升序 = 链接树的 "父在前"  (自顶向下 dp)
  //   * 降序 = 链接树的 "子在前"  (自底向上 dp)；同时也是转移 DAG 的逆拓扑序
  //   (后继在前)
  // 只读视图在改变状态集合后失效。需要独立副本时用 order()。
  const std::vector<int> &order_view() const {
    if (ord.size() == len_.size()) return ord;
    int n = size(), mx = 0;
    for (int l : len_) mx = std::max(mx, l);
    std::vector<int> cnt(mx + 1);
    ord.resize(n);
    for (int l : len_) cnt[l]++;
    for (int i = 1; i <= mx; i++) cnt[i] += cnt[i - 1];
    for (int v = n - 1; v >= 0; v--) ord[--cnt[len_[v]]] = v;
    return ord;
  }
  std::vector<int> order() const { return order_view(); }
  // 长度降序，包含根。
  template <class Visit> void for_each_desc(Visit visit) const {
    for (int v : order_view() | std::views::reverse) visit(v);
  }
  template <class T, class Op> void fold_up(std::vector<T> &f, Op op) const {
    assert((int)f.size() == size());
    for_each_desc([&](int v) {
      if (v) f[link(v)] = op(f[link(v)], f[v]);
    });
  }
  template <class T, class Op> void fold_down(std::vector<T> &f, Op op) const {
    assert((int)f.size() == size());
    for (int v : order_view()) if (v) f[v] = op(f[link(v)], f[v]);
  }
  // 在固定字节字母表内按长度、字典序求最小未出现串。
  std::string shortest_absent() const requires (SIGMA > 0 && OFFSET >= 0 && OFFSET + SIGMA <= 256) {
    std::vector<int> dist(size()), pick(size());
    for_each_desc([&](int v) {
      dist[v] = size() + 1;
      for (int c = 0; c < SIGMA; ++c) {
        int u = next(v, c), d = u < 0 ? 1 : 1 + dist[u];
        if (d < dist[v]) {
          dist[v] = d;
          pick[v] = c;
        }
        if (d == 1) break;
      }
    });
    std::string ans;
    for (int v = 0; v >= 0; v = next(v, pick[v])) ans += char(OFFSET + pick[v]);
    return ans;
  }
  long long distinct() const {
    long long ans = 0;
    for (int v = 1; v < size(); ++v) ans += len(v) - len(link(v));
    return ans;
  }
  // ids 是各串 insert 的返回值拼接。根统计非空前缀总数。
  std::vector<int> counts(const std::vector<int> &ids) const {
    std::vector<int> f(size());
    for (int v : ids) ++f[v];
    fold_up(f, [](int x, int y) { return x + y; });
    return f;
  }
  // 状态和匹配长度必须一起保存，长度可能小于 len(v)。
  using Match = std::pair<int, int>;
  Match advance(Match state, int c) const {
    auto [v, l] = state;
    int u = next(v, c);
    while (v && u == -1) {
      v = link(v); l = len(v);
      u = next(v, c);
    }
    return u == -1 ? Match{0, 0} : Match{u, l + 1};
  }
  template <class Visit> Match scan(std::string_view s, Visit visit, Match state = {}) const {
    for (char ch : s) {
      int c = code(ch);
      state = c < 0 || (SIGMA && c >= SIGMA) ? Match{} : advance(state, c);
      visit(state.first, state.second);
    }
    return state;
  }
  std::vector<Match> match(const std::string &s) const {
    std::vector<Match> res; res.reserve(s.size());
    scan(s, [&](int v, int l) { res.emplace_back(v, l); });
    return res;
  }

  // next 边构成 DAG。按 len 降序计算每个点，访问后继时其答案已就绪。
  // combine(v,c,u,f[v],f[u]) 原地更新 f[v]，c 是从 0 开始的字符编号。
  template <class T, class Combine> void dag_dp(std::vector<T> &f, Combine combine) const {
    assert((int)f.size() == size());
    for_each_desc([&](int v) {
      for_each_edge(v, [&](int c, int u) { combine(v, c, u, f[v], f[u]); });
    });
  }

private:
  static constexpr bool plain = std::is_same_v<Hook, sam_no_hook>;
  using Row = std::conditional_t<SIGMA == 0, std::map<int, int>, std::array<int, SIGMA>>;
  std::vector<Row> nxt_;
  std::vector<int> len_, link_;
  mutable std::vector<int> ord;

  int new_node(int len) {
    ord.clear();
    int v = size();
    nxt_.emplace_back();
    if constexpr (SIGMA != 0) nxt_.back().fill(-1);
    len_.push_back(len);
    link_.push_back(-1);
    hook.new_node(v);
    return v;
  }
  // 前提 next(p, c) != -1。返回 "长度恰为 len[p]+1" 的那个节点 (必要时 clone)。
  template <class Save> int split_(int p, int c, Save save) {
    int q = next(p, c);
    if (len_[p] + 1 == len_[q]) return q;
    int cl = new_node(len_[p] + 1);
    nxt_[cl] = nxt_[q];
    hook.clone_node(cl, q);
    int f = link_[q];
    link_[cl] = f;
    hook.set_link(cl, -1, f);
    save(q, -1, f);
    link_[q] = cl;
    hook.set_link(q, f, cl);
    for (; p != -1 && next(p, c) == q; p = link_[p]) {
      save(p, c, q);
      nxt_[p][c] = cl;
    }
    return cl;
  }
};

using sparse_suffix_automaton = suffix_automaton<0, 0>;
template <int Sigma = 26, int Base = 'a', class Hook = sam_no_hook>
using SuffixAutomaton = suffix_automaton<Sigma, Base, Hook>;
template <int Sigma = 26, int Base = 'a', class Hook = sam_no_hook>
using SAM = suffix_automaton<Sigma, Base, Hook>;

} // namespace cp
#endif // CP_STRING_SAM_CORE_HPP
