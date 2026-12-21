
#ifndef CP_STRING_SAM_HPP
#ifndef CP_STRING_SAM_HPP
#define CP_STRING_SAM_HPP 1
// 由 modules/ 生成。修改组件后运行 node tools/bundle.js --write-sam。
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
#include <tuple>
#include <memory>
#include <optional>

#ifndef CP_STRING_SAM_CORE_HPP
#define CP_STRING_SAM_CORE_HPP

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

#ifndef CP_STRING_SAM_HOOKS_HPP
#define CP_STRING_SAM_HOOKS_HPP

namespace cp {

// 每次拆点依次触发 new_node、clone_node 和两次 set_link。
// 每个节点一个 T，clone 时整体复制 (经典的 "first_pos" 之类就是这种数据)
template <class T> struct sam_node_array {
  std::vector<T> a;
  void new_node(int) { a.emplace_back(); }
  void clone_node(int c, int q) { a[c] = a[q]; }
  void set_link(int, int, int) {}
  T &operator[](int v) { return a[v]; }
  const T &operator[](int v) const { return a[v]; }
};

// 把多个 Hook 串起来，事件依次转发。用 hook.get<I>() 取第 I 个。
template <class... Hs> struct sam_hooks {
  std::tuple<Hs...> hs;
  void new_node(int v) {
    std::apply([&](auto &...h) { (h.new_node(v), ...); }, hs);
  }
  void clone_node(int c, int q) {
    std::apply([&](auto &...h) { (h.clone_node(c, q), ...); }, hs);
  }
  void set_link(int v, int o, int n) {
    std::apply([&](auto &...h) { (h.set_link(v, o, n), ...); }, hs);
  }
  template <std::size_t I> auto &get() { return std::get<I>(hs); }
};

} // namespace cp
#endif // CP_STRING_SAM_HOOKS_HPP

#ifndef CP_STRING_LINK_TREE_HPP
#define CP_STRING_LINK_TREE_HPP

namespace cp {

//  只依赖 (parent 数组, 父在前的拓扑序)，因此对 PAM / AC 自动机的 fail
//  树同样适用。 全程无递归 (链接树深度可达 n，递归 dfs 会爆栈)。
//
//  dfs 序按 "重儿子优先" 的先序给出，所以同时满足:
//    * 子树 v   = tin 区间 [tin[v], tin[v]+sz[v])
//    * 重链     = tin 上连续的一段，深度递增
//  顶点 v 在序列中的位置 tin[v]，位置 i 上的顶点 vtx[i]。
// ============================================================================
struct link_tree {
public:
  std::vector<int> par, topo; // 父亲（根为 -1）、拓扑序（父在前）
  std::vector<int> dep, sz, tin, vtx, heavy, top;

  link_tree() = default;
  template <class AC> static link_tree from_ac(const AC &a) {
    if constexpr (requires { a.built(); a.build(); }) a.build();
    assert((int)a.order.size() == a.size());
    std::vector<int> p(a.size(), -1);
    for (int v = 1; v < a.size(); ++v) p[v] = a.t[v].fail;
    return {std::move(p), a.order};
  }
  template <class PAM> static link_tree from_pam(const PAM &a) {
    std::vector<int> p(a.size(), -1);
    for (int v = 2; v < a.size(); ++v) p[v] = a.t[v].link;
    return from_parent(std::move(p));
  }
  template <class Border> static link_tree from_border(const Border &a) {
    auto p = a.parent; p[0] = -1;
    return from_parent(std::move(p));
  }
  // 仅当父编号先于子编号时使用。森林中所有根的父亲均为 -1。
  static link_tree from_parent(std::vector<int> p) {
    std::vector<int> ord(p.size());
    for (int v = 0; v < (int)p.size(); ++v) {
      assert(-1 <= p[v] && p[v] < v);
      ord[v] = v;
    }
    return {std::move(p), std::move(ord)};
  }
  template <class SAM> explicit link_tree(const SAM &sam) : link_tree(sam.links(), sam.order()) {}
  link_tree(std::vector<int> parent, std::vector<int> topological)
      : par(std::move(parent)), topo(std::move(topological)) {
    int n = (int)par.size();
    assert((int)topo.size() == n);
    sz.assign(n, 1); heavy.assign(n, -1); dep.assign(n, 0);
    tin.assign(n, 0); top.assign(n, 0); vtx.assign(n, 0);
    for (int i = n - 1; i >= 0; i--) { // 子在前: 求 sz、重儿子
      int v = topo[i], p = par[v];
      if (p < 0) continue;
      sz[p] += sz[v];
      if (heavy[p] < 0 || sz[v] > sz[heavy[p]]) heavy[p] = v;
    }
    std::vector<int> nx(n, 0); // nx[v] = 下一个轻儿子应分到的 tin
    int clk = 0;
    for (int v : topo) { // 父在前: 分配 dfs 序
      int p = par[v];
      if (p < 0) {
        tin[v] = clk;
        clk += sz[v];
        top[v] = v;
      } else {
        dep[v] = dep[p] + 1;
        if (heavy[p] == v) {
          tin[v] = tin[p] + 1;
          top[v] = top[p];
        } else {
          tin[v] = nx[p];
          nx[p] += sz[v];
          top[v] = v;
        }
      }
      nx[v] = tin[v] + 1 + (heavy[v] >= 0 ? sz[heavy[v]] : 0);
      vtx[tin[v]] = v;
    }
  }

  int size() const { return (int)par.size(); }
  int tout(int v) const { return tin[v] + sz[v]; } // 子树区间 [tin, tout)

  std::pair<int, int> subtree(int v) const { return {tin[v], tout(v)}; }
  int jump(int v, int k) const {
    assert(k >= 0);
    if (k > dep[v]) return -1;
    while (k > dep[v] - dep[top[v]]) {
      k -= dep[v] - dep[top[v]] + 1;
      v = par[top[v]];
    }
    return vtx[tin[v] - k];
  }
  bool is_ancestor(int u, int v) const { // u 是 v 的祖先 (含自身)
    return tin[u] <= tin[v] && tin[v] < tin[u] + sz[u];
  }
  int lca(int u, int v) const { // 不同树返回 -1
    while (top[u] != top[v]) {
      if (dep[top[u]] > dep[top[v]]) u = par[top[u]];
      else v = par[top[v]];
      if (u < 0 || v < 0) return -1;
    }
    return dep[u] < dep[v] ? u : v;
  }

  // 所有关键点须在 root 子树内。返回先序 (原编号, 虚父原编号)，根的虚父为 -1。
  std::vector<std::pair<int, int>> virtual_tree(std::vector<int> keys, int root = 0) const {
    keys.push_back(root);
    auto cmp = [&](int u, int v) { return tin[u] < tin[v]; };
    std::ranges::sort(keys, cmp);
    int k = keys.size();
    for (int i = 1; i < k; ++i) {
      assert(is_ancestor(root, keys[i - 1]) && is_ancestor(root, keys[i]));
      keys.push_back(lca(keys[i - 1], keys[i]));
    }
    std::ranges::sort(keys, cmp);
    keys.erase(std::unique(keys.begin(), keys.end()), keys.end());
    std::vector<int> stack;
    std::vector<std::pair<int, int>> ans;
    for (int v : keys) {
      while (!stack.empty() && !is_ancestor(stack.back(), v)) stack.pop_back();
      ans.emplace_back(v, stack.empty() ? -1 : stack.back());
      stack.push_back(v);
    }
    return ans;
  }

  // 每组覆盖 root 到所有关键点的路径并（含 root，即便该组为空）。
  std::vector<int> path_union_counts(const std::vector<std::vector<int>> &groups,
                                     int root = 0) const {
    std::vector<int> diff(par.size());
    for (const auto &keys : groups) {
      for (auto [v, p] : virtual_tree(keys, root)) {
        ++diff[v];
        if (p >= 0) --diff[p];
      }
      if (par[root] >= 0) --diff[par[root]];
    }
    for (int i = (int)topo.size() - 1; i >= 0; --i) {
      int v = topo[i];
      if (par[v] >= 0) diff[par[v]] += diff[v];
    }
    return diff;
  }

  // 同一棵树内的顶点路径 u..v 分解成若干 tin 半开区间 f(l, r)。区间顺序不保证
  // (适用于可交换运算)。
  template <class F> void for_each_path(int u, int v, F f) const {
    while (top[u] != top[v]) {
      if (dep[top[u]] < dep[top[v]]) std::swap(u, v);
      f(tin[top[u]], tin[u] + 1);
      u = par[top[u]];
    }
    if (dep[u] > dep[v]) std::swap(u, v);
    f(tin[u], tin[v] + 1);
  }
  // v 到根的路径，f(l, r) 从 v 往根方向依次给出 (自底向上)
  template <class F> void for_each_to_root(int v, F f) const {
    for (; v != -1; v = par[top[v]]) f(tin[top[v]], tin[v] + 1);
  }

  // 从 v 往根走，返回【最浅】的满足 pred 的祖先。
  // 前提: pred(v) 为真，且沿根方向单调 (真...真 假...假)。  O(log n)
  template <class Pred> int top_most(int v, Pred pred) const {
    assert(pred(v));
    while (true) {
      int t = top[v];
      if (!pred(t)) {                 // 答案在当前重链内部: tin 上二分
        int lo = tin[t], hi = tin[v]; // pred(vtx[lo]) = 假, pred(vtx[hi]) = 真
        while (hi - lo > 1) {
          int mid = (lo + hi) >> 1;
          if (pred(vtx[mid])) hi = mid;
          else lo = mid;
        }
        return vtx[hi];
      }
      int p = par[t];
      if (p < 0 || !pred(p)) return t;
      v = p;
    }
  }
  // SAM 专用: v 的最长串的长为 k 的后缀所在的节点 (要求 1 <= k <= len(v))。
  // 即 "子串 s[l,r) 所在节点" = locate(sam, ids[r-1], r-l)。
  template <class SAM> int locate(const SAM &sam, int v, int k) const {
    return top_most(v, [&](int u) { return sam.len(u) >= k; });
  }

  // ---- 树上 dp 通用骨架 ---------------------------------------------------
  // 自底向上: 按 "子在前" 依次执行  a[par] = op(a[par], a[v])
  //   出现次数:  fold_up(cnt, plus);     endpos 合并: fold_up(rt, [&](int x,int
  //   y){return seg.merge(x,y);})
  template <class T, class F> void fold_up(std::vector<T> &a, F op) const {
    assert((int)a.size() == size());
    for (int i = size() - 1; i >= 0; i--) {
      int v = topo[i], p = par[v];
      if (p >= 0) a[p] = op(a[p], a[v]);
    }
  }
  // 自顶向下: 按 "父在前" 依次执行  a[v] = op(a[par], a[v])   (根到 v
  // 路径上的前缀累积)
  template <class T, class F> void fold_down(std::vector<T> &a, F op) const {
    assert((int)a.size() == size());
    for (int v : topo) {
      int p = par[v];
      if (p >= 0) a[v] = op(a[p], a[v]);
    }
  }
};
using LinkTree = link_tree;

} // namespace cp
#endif // CP_STRING_LINK_TREE_HPP

#ifndef CP_STRING_BINARY_LIFTING_HPP
#define CP_STRING_BINARY_LIFTING_HPP

namespace cp {

struct binary_lifting {
public:
  binary_lifting() : LOG(0) {}
  explicit binary_lifting(const link_tree &t) {
    int n = t.size(), mx = 0;
    for (int d : t.dep) mx = std::max(mx, d);
    LOG = 1;
    while ((1 << LOG) <= mx) LOG++;
    up.assign(LOG, std::vector<int>(n, -1));
    for (int v : t.topo) { // 父在前，up[j-1][·] 已就绪
      up[0][v] = t.par[v];
      for (int j = 1; j < LOG; j++) {
        int u = up[j - 1][v];
        up[j][v] = (u < 0) ? -1 : up[j - 1][u];
      }
    }
  }
  int kth_ancestor(int v, int k) const { // 不存在返回 -1
    if (k >> LOG) return -1;
    for (int j = 0; j < LOG && v >= 0; j++)
      if (k >> j & 1) v = up[j][v];
    return v;
  }
  // 同 link_tree::top_most
  template <class Pred> int top_most(int v, Pred pred) const {
    assert(pred(v));
    for (int j = LOG - 1; j >= 0; j--) {
      int u = up[j][v];
      if (u >= 0 && pred(u)) v = u;
    }
    return v;
  }
  template <class SAM> int locate(const SAM &sam, int v, int k) const {
    return top_most(v, [&](int u) { return sam.len(u) >= k; });
  }

private:
  int LOG;
  std::vector<std::vector<int>> up;
};
using BinaryLifting = binary_lifting;

} // namespace cp
#endif // CP_STRING_BINARY_LIFTING_HPP

#ifndef CP_STRING_MERGE_SEGTREE_HPP
#define CP_STRING_MERGE_SEGTREE_HPP

namespace cp {

//  * 位置范围 [0, n)；根用 int 表示，0 = 空树 (全是 e())。
//  * 每个 "根" 就是一个独立的集合，初始为 0。set/add 会修改 root。
//  * merge(x, y)            : 【持久化】合并，x、y 之后仍可用 (新建节点，O(n
//  log n) 总内存)
//    merge_destructive(x,y) : 破坏性合并，x、y 作废
//    (复用节点，省内存；只关心最终根时用)
//  * op 合并不同区间。add 和两种 merge 遇到同位置时使用 combine_leaf。
//    默认与 op 相同。两者均以 e() 为单位元，缺失位置不会触发 merge 回调。
//  * 注意: 持久化 merge 之后不要再对结果 set/add (会和别的根共享节点)。先全部
//  set，再 merge。
// ============================================================================
template <class S, S (*op)(S, S), S (*e)(), S (*combine_leaf)(S, S) = op>
struct merge_segtree {
public:
  merge_segtree() : merge_segtree(1) {}
  explicit merge_segtree(int n, int reserve_nodes = 0) : n_(n) {
    t_.reserve((std::size_t)reserve_nodes + 1);
    t_.push_back(Node{0, 0, e()});
  }
  int size() const { return n_; }
  int node_count() const { return (int)t_.size() - 1; }

  void set(int &root, int p, S x) { // a[p] = x
    assert(0 <= p && p < n_);
    root = set_(root, 0, n_, p, x, false);
  }
  void add(int &root, int p, S x) { // a[p] = op(a[p], x)
    assert(0 <= p && p < n_);
    root = set_(root, 0, n_, p, x, true);
  }
  S get(int root, int p) const { return prod(root, p, p + 1); }
  S prod(int root, int l, int r) const { // [l, r)，越界自动截断，l>=r 返回 e()
    l = std::max(l, 0);
    r = std::min(r, n_);
    if (l >= r) return e();
    return prod_(root, 0, n_, l, r);
  }
  S all_prod(int root) const { return t_[root].v; }

  int merge(int x, int y) { return merge_(x, y, 0, n_); }
  int merge_destructive(int x, int y) { return mergeD_(x, y, 0, n_); }

  // ACL 语义: 返回 r (l<=r<=n)，使 g(prod(l,r)) 为真，且 r==n 或 g(prod(l,r+1))
  // 为假。要求 g(e()) 为真。
  //   例: S=计数时 "第一个 >= x 的 endpos":  max_right(rt, x, [](int s){ return
  //   s == 0; })  (== n 表示没有)
  template <class G> int max_right(int root, int l, G g) const {
    assert(g(e()));
    if (l >= n_) return n_;
    S acc = e();
    int r = mr_(root, 0, n_, std::max(l, 0), g, acc);
    return r < 0 ? n_ : r;
  }

private:
  struct Node {
    int l, r;
    S v;
  };
  int n_;
  std::vector<Node> t_; // t_[0] = 空节点

  int new_node() {
    t_.push_back(Node{0, 0, e()});
    return (int)t_.size() - 1;
  }
  // 注意: 递归里绝不持有 t_ 元素的引用 (push_back 会使其失效)，一律传下标/值
  int set_(int rt, int L, int R, int p, const S &x, bool acc) {
    if (!rt) rt = new_node();
    if (R - L == 1) {
      t_[rt].v = acc ? combine_leaf(t_[rt].v, x) : x;
      return rt;
    }
    int M = (L + R) >> 1;
    if (p < M) {
      int c = set_(t_[rt].l, L, M, p, x, acc);
      t_[rt].l = c;
    } else {
      int c = set_(t_[rt].r, M, R, p, x, acc);
      t_[rt].r = c;
    }
    t_[rt].v = op(t_[t_[rt].l].v, t_[t_[rt].r].v);
    return rt;
  }
  S prod_(int rt, int L, int R, int l, int r) const {
    if (!rt || r <= L || R <= l) return e();
    if (l <= L && R <= r) return t_[rt].v;
    int M = (L + R) >> 1;
    return op(prod_(t_[rt].l, L, M, l, r), prod_(t_[rt].r, M, R, l, r));
  }
  int merge_(int x, int y, int L, int R) {
    if (!x || !y) return x | y;
    int z = new_node();
    if (R - L == 1) {
      t_[z].v = combine_leaf(t_[x].v, t_[y].v);
      return z;
    }
    int M = (L + R) >> 1;
    int a = merge_(t_[x].l, t_[y].l, L, M);
    int b = merge_(t_[x].r, t_[y].r, M, R);
    t_[z].l = a;
    t_[z].r = b;
    t_[z].v = op(t_[a].v, t_[b].v);
    return z;
  }
  int mergeD_(int x, int y, int L, int R) {
    if (!x || !y) return x | y;
    if (R - L == 1) {
      t_[x].v = combine_leaf(t_[x].v, t_[y].v);
      return x;
    }
    int M = (L + R) >> 1;
    int a = mergeD_(t_[x].l, t_[y].l, L, M);
    t_[x].l = a;
    int b = mergeD_(t_[x].r, t_[y].r, M, R);
    t_[x].r = b;
    t_[x].v = op(t_[t_[x].l].v, t_[t_[x].r].v);
    return x;
  }
  template <class G> int mr_(int rt, int L, int R, int l, const G &g, S &acc) const {
    if (!rt || R <= l) return -1; // 空树全是 e()，且 g(acc) 为真，不可能失败
    if (l <= L) {
      S nx = op(acc, t_[rt].v);
      if (g(nx)) {
        acc = nx;
        return -1;
      }
      if (R - L == 1) return L;
    }
    int M = (L + R) >> 1;
    int res = mr_(t_[rt].l, L, M, l, g, acc);
    if (res >= 0) return res;
    return mr_(t_[rt].r, M, R, l, g, acc);
  }
};

// endpos 计数的常用配置。合并后共享子树，禁止在共享根上原地 set 或 add。
inline int count_sum(int x, int y) { return x + y; }
inline int count_zero() { return 0; }
using endpos_tree = merge_segtree<int, count_sum, count_zero>;
template <class S, S (*op)(S, S), S (*e)(), S (*leaf)(S, S) = op>
using MergeSegTree = merge_segtree<S, op, e, leaf>;

} // namespace cp
#endif // CP_STRING_MERGE_SEGTREE_HPP

#ifndef CP_STRING_SUBSTRING_ORDER_HPP
#define CP_STRING_SUBSTRING_ORDER_HPP

namespace cp {

// 静态字典序索引。引用的 SAM 必须保持存活且不再修改。
// 默认按不同子串计数；传入所有前缀编号时按出现次数计数。
template <class SAM> struct substring_order {
  const SAM &sam;
  std::vector<long long> weight, ways;
  explicit substring_order(const SAM &a) : sam(a), weight(a.size(), 1) {
    weight[0] = 0;
    build();
  }
  substring_order(const SAM &a, const std::vector<int> &ids) : sam(a), weight(a.size()) {
    auto cnt = a.counts(ids);
    weight.assign(cnt.begin(), cnt.end());
    weight[0] = 0;
    build();
  }
  long long size() const { return ways[0]; }
  // k 从 1 开始；越界返回空串。适用于字符型字母表。
  std::string kth(long long k) const {
    std::string ans;
    walk(k, [&](int c) { ans += char(SAM::offset + c); });
    return ans;
  }
  std::vector<int> kth_codes(long long k) const {
    std::vector<int> ans;
    walk(k, [&](int c) { ans.push_back(c); });
    return ans;
  }

private:
  template <class Emit> void walk(long long k, Emit emit) const {
    if (k < 1 || k > size()) return;
    int v = 0;
    while (k > weight[v]) {
      k -= weight[v];
      sam.visit_edges(v, [&](int c, int u) {
        if (k > ways[u]) {
          k -= ways[u];
          return true;
        }
        emit(c); v = u;
        return false;
      });
    }
  }
  void build() {
    ways = weight;
    sam.dag_dp(ways, [](int, int, int, long long &x, long long y) { x += y; });
  }
};

} // namespace cp
#endif // CP_STRING_SUBSTRING_ORDER_HPP

#ifndef CP_STRING_SAM_INDEX_HPP
#define CP_STRING_SAM_INDEX_HPP

namespace cp {
// 单文本静态索引。副本共享只读文本及按需构造的索引，不借用外部字符串。
template <int Sigma = 26, int Base = 'a'> class SAMIndex {
  using Core = SAM<Sigma, Base>;
  struct Stat { int count = 0, first = -1, last = -1; };
  struct Data {
    Core sam;
    std::vector<int> ids;
    std::vector<Stat> stat;
    std::optional<LinkTree> tree;
    std::optional<substring_order<Core>> lex;
    long long distinct;
    explicit Data(std::string_view s) : sam((int)s.size()), ids(sam.insert(s)), distinct(sam.distinct()) {}
  };
  std::shared_ptr<Data> d;

  // 状态按结束位置聚合。对外返回起点，必须减去实际模式长度而非 len(v)。
  Stat lookup(std::string_view s) const {
    if (s.empty()) return {size() + 1, 0, size()};
    int v = d->sam.find(s);
    if (v < 0) return {};
    prepare_positions();
    auto a = d->stat[v];
    a.first -= int(s.size()) - 1;
    a.last -= int(s.size()) - 1;
    return a;
  }

public:
  explicit SAMIndex(std::string_view s) : d(std::make_shared<Data>(s)) {}
  int size() const { return d->ids.size(); }
  const Core &core() const { return d->sam; }
  const std::vector<int> &prefix_states() const { return d->ids; }
  bool contains(std::string_view s) const { return core().contains(s); }
  long long distinct_substrings() const { return d->distinct; }
  int longest_common_substring(std::string_view s) const { return core().longest_common_substring(s); }

  void prepare_positions() const {
    if (!d->stat.empty()) return;
    d->stat.resize(core().size());
    for (int i = 0; i < size(); ++i) d->stat[d->ids[i]] = {1, i, i};
    core().fold_up(d->stat, [](Stat a, Stat b) {
      if (!a.count) return b;
      if (!b.count) return a;
      return Stat{a.count + b.count, std::min(a.first, b.first), std::max(a.last, b.last)};
    });
  }
  int count(std::string_view s) const { return lookup(s).count; }
  int first_pos(std::string_view s) const { return lookup(s).first; }
  int last_pos(std::string_view s) const { return lookup(s).last; }

  const LinkTree &tree() const {
    if (!d->tree) d->tree.emplace(core());
    return *d->tree;
  }
  int locate(int l, int r) const {
    assert(0 <= l && l <= r && r <= size());
    return l == r ? 0 : tree().locate(core(), d->ids[r - 1], r - l);
  }
  // 不同非空子串按字典序从 1 编号，越界返回空串。
  std::string kth_substring(long long k) const {
    if (!d->lex) d->lex.emplace(core());
    return d->lex->kth(k);
  }
};

// 将真实前缀按 link 树先序排列，子树内的结束位置形成一个连续区间。
// Matrix 传 cp::WaveletMatrix。区间半开，模式非空，k 从 0 开始。
template <class Matrix, int Sigma = 26, int Base = 'a'> class SAMRange {
  SAMIndex<Sigma, Base> index;
  std::vector<int> pref;
  Matrix mat;
  std::vector<int> ends() {
    const auto &tree = index.tree();
    std::vector<int> pos(tree.size(), -1), a;
    a.reserve(index.size());
    for (int i = 0; i < index.size(); ++i) pos[index.prefix_states()[i]] = i;
    pref.resize(tree.size() + 1);
    for (int v : tree.vtx) {
      if (pos[v] >= 0) a.push_back(pos[v]);
      pref[tree.tin[v] + 1] = a.size();
    }
    return a;
  }
  std::pair<int, int> interval(int l, int r, int L, int R) const {
    assert(0 <= l && l < r && r <= index.size());
    assert(0 <= L && L <= R && R <= index.size());
    if (R - L < r - l) return {0, 0};
    int v = index.locate(l, r);
    const auto &tree = index.tree();
    int i = tree.tin[v];
    return {pref[i], pref[i + tree.sz[v]]};
  }

public:
  explicit SAMRange(const SAMIndex<Sigma, Base> &s) : index(s), mat(ends()) {}
  int count(int l, int r, int L, int R) const {
    auto [a, b] = interval(l, r, L, R);
    return a == b ? 0 : mat.range_freq(a, b, L + (r - l) - 1, R);
  }
  int kth_occurrence(int l, int r, int L, int R, int k) const {
    auto [a, b] = interval(l, r, L, R);
    if (k < 0 || k >= b - a) return -1;
    int skip = mat.count_less(a, b, L + (r - l) - 1);
    if (k >= b - a - skip) return -1;
    int end = mat.kth(a, b, skip + k);
    return end < R ? end - (r - l) + 1 : -1;
  }
};
} // namespace cp
#endif

#ifndef CP_STRING_SAM_LCS_HPP
#define CP_STRING_SAM_LCS_HPP

namespace cp {
// 选最短串建 SAM。每个串各做一次匹配与逆序传播，总时间 O(总长度)，固定字母表。
template <int Sigma = 26, int Base = 'a'>
std::string longest_common_substring(const std::vector<std::string> &words) {
  if (words.empty()) return {};
  auto it = std::ranges::min_element(words, {}, &std::string::size);
  if (it->empty()) return {};
  if (words.size() == 1) return *it;
  SAM<Sigma, Base> sam((int)it->size());
  auto ids = sam.insert(*it), best = sam.lens();
  const auto &ord = sam.order_view();
  auto desc = ord | std::views::drop(1) | std::views::reverse;
  std::vector<int> cur(sam.size());
  for (auto j = words.begin(); j != words.end(); ++j) if (j != it) {
    std::ranges::fill(cur, 0);
    sam.scan(*j, [&](int v, int len) { cur[v] = std::max(cur[v], len); });
    for (int v : desc) {
      int p = sam.link(v);
      cur[p] = std::max(cur[p], std::min(cur[v], sam.len(p)));
      best[v] = std::min(best[v], cur[v]);
    }
  }
  // 前缀终点向父亲传播一个代表结束位置，克隆节点也会得到位置。
  std::vector<int> end(sam.size(), -1);
  for (int i = 0; i < (int)ids.size(); ++i) end[ids[i]] = i;
  int ans = 0;
  for (int v : desc) {
    int p = sam.link(v);
    end[p] = end[v];
    if (best[v] > best[ans]) ans = v;
  }
  return it->substr(end[ans] + 1 - best[ans], best[ans]);
}
} // namespace cp
#endif

#ifndef CP_STRING_PRODUCT_DP_HPP
#define CP_STRING_PRODUCT_DP_HPP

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
#endif // CP_STRING_SAM_HPP

#endif
#include <cassert>
#include <string>
#include <utility>
#include <vector>

namespace cp {
// 仅索引文档，不把查询源串加入广义 SAM。编号和区间均从零开始。
template <class SAM = cp::suffix_automaton<>> class DocumentIndex {
public:
  struct Hit {
    int id = -1, count = 0;
  };

private:
  static Hit empty() { return {}; }
  static Hit better(Hit a, Hit b) {
    if (a.count != b.count) return a.count > b.count ? a : b;
    return a.id < b.id ? a : b;
  }
  static Hit accumulate(Hit a, Hit b) {
    if (!a.count) return b;
    if (!b.count) return a;
    assert(a.id == b.id);
    return {a.id, a.count + b.count};
  }
  using Seg = cp::merge_segtree<Hit, better, empty, accumulate>;
  SAM sam;
  cp::link_tree tree;
  Seg seg;
  std::vector<int> root;
  std::vector<typename SAM::Match> matches;

public:
  explicit DocumentIndex(const std::vector<std::string> &docs) : seg(docs.size()) {
    int total = 0;
    for (const auto &s : docs) total += s.size();
    sam.reserve(total);
    for (int i = 0; i < (int)docs.size(); ++i) {
      auto ids = sam.insert(docs[i]);
      root.resize(sam.size());
      for (int v : ids) seg.add(root[v], i, Hit{i, 1});
    }
    tree = cp::link_tree(sam);
    root.resize(sam.size());
    tree.fold_up(root, [&](int a, int b) { return seg.merge(a, b); });
  }
  int size() const { return seg.size(); }
  // 可反复更换查询源串。仅保留每个位置匹配到的状态和长度。
  void scan(const std::string &s) { matches = sam.match(s); }

  // 查询源串 [l,r) 在文档 [L,R) 中出现最多的文档。平局取最小编号。
  Hit query(int l, int r, int L, int R) const {
    assert(0 <= l && l < r && r <= (int)matches.size());
    assert(0 <= L && L < R && R <= size());
    auto [v, len] = matches[r - 1];
    if (len < r - l) return {L, 0};
    int u = tree.locate(sam, v, r - l);
    Hit best = seg.prod(root[u], L, R);
    return best.count ? best : Hit{L, 0};
  }
};
} // namespace cp
