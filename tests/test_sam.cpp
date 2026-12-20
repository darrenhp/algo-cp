// 随机对拍: 覆盖 cp 的每个组件。 g++ -std=c++23 -O2 -fsanitize=address,undefined test_sam.cpp
#include <bits/stdc++.h>

#include "sam.hpp"
#include "sam_lct_hook.hpp"
using namespace std;
using namespace cp;

static mt19937 rng(20240607);
int rnd(int l, int r) { return uniform_int_distribution<int>(l, r)(rng); }
string rnd_str(int len, int sigma) {
  string s;
  for (int i = 0; i < len; i++) s += char('a' + rnd(0, sigma - 1));
  return s;
}
#define CHECK(c)                                                         \
  do {                                                                   \
    if (!(c)) {                                                          \
      fprintf(stderr, "CHECK FAILED line %d: %s\n", __LINE__, #c);       \
      exit(1);                                                           \
    }                                                                    \
  } while (0)

int seg_op(int a, int b) { return a + b; }
int seg_e() { return 0; }
using Seg = merge_segtree<int, seg_op, seg_e>;
using TestSAM = suffix_automaton<3, 'a'>;

template <class A>
int walk(const A& sam, const string& w) {
  int p = 0;
  for (char ch : w) {
    p = sam.go(p, ch);
    if (p < 0) return -1;
  }
  return p;
}
int occ_overlap(const string& s, const string& w) {
  int c = 0;
  for (size_t i = 0; i + w.size() <= s.size(); i++)
    if (s.compare(i, w.size(), w) == 0) c++;
  return c;
}

// ---------------------------------------------------------------------------
// A. 广义 SAM 核心 + link_tree + locate + 倍增 + 出现次数 dp + 路径分解
void test_core_and_tree() {
  for (int it = 0; it < 3000; it++) {
    int sigma = rnd(1, 3), k = rnd(1, 4);
    vector<string> ss;
    int total = 0;
    for (int i = 0; i < k; i++) {
      ss.push_back(rnd_str(rnd(1, 16), sigma));
      total += ss.back().size();
    }
    TestSAM sa;
    vector<vector<int>> ids;
    for (auto& s : ss) ids.push_back(sa.insert(s));
    CHECK(sa.size() <= 2 * total + 1);

    set<string> subs;
    for (auto& s : ss)
      for (size_t i = 0; i < s.size(); i++)
        for (size_t j = 1; i + j <= s.size(); j++) subs.insert(s.substr(i, j));
    long long distinct = 0;
    for (int v = 1; v < sa.size(); v++) distinct += sa.len(v) - sa.len(sa.link(v));
    CHECK(distinct == (long long)subs.size());
    for (auto& w : subs) CHECK(walk(sa, w) >= 0);

    // order(): len 升序
    auto ord = sa.order();
    CHECK((int)ord.size() == sa.size() && ord[0] == 0);
    for (size_t i = 1; i < ord.size(); i++) CHECK(sa.len(ord[i - 1]) <= sa.len(ord[i]));

    link_tree T(sa);
    binary_lifting BL(T);

    // 出现次数 = 打标记 + fold_up
    vector<int> cnt(sa.size(), 0);
    for (int i = 0; i < k; i++)
      for (int v : ids[i]) cnt[v]++;
    T.fold_up(cnt, plus<int>());
    for (auto& w : subs) {
      int occ = 0;
      for (auto& s : ss) occ += occ_overlap(s, w);
      CHECK(cnt[walk(sa, w)] == occ);
    }
    // fold_down: 路径上 (len - len[link]) 累加 == len[v]
    vector<long long> d(sa.size());
    for (int v = 0; v < sa.size(); v++) d[v] = v ? sa.len(v) - sa.len(sa.link(v)) : 0;
    T.fold_down(d, plus<long long>());
    for (int v = 0; v < sa.size(); v++) CHECK(d[v] == sa.len(v));

    // locate / 倍增 locate: 每个串每个子串
    for (int i = 0; i < k; i++) {
      int n = ss[i].size();
      for (int l = 0; l < n; l++)
        for (int r = l + 1; r <= n; r++) {
          int want = walk(sa, ss[i].substr(l, r - l));
          CHECK(T.locate(sa, ids[i][r - 1], r - l) == want);
          CHECK(BL.locate(sa, ids[i][r - 1], r - l) == want);
        }
    }

    // 树结构: tin / 子树 / lca / 路径
    int N = sa.size();
    auto anc = [&](int v) {
      vector<int> a;
      for (; v != -1; v = T.par[v]) a.push_back(v);
      return a;
    };
    for (int v = 0; v < N; v++) {
      CHECK(T.vtx[T.tin[v]] == v);
      int child_sum = 0;
      for (int u = 0; u < N; u++)
        if (T.par[u] == v) child_sum += T.sz[u];
      CHECK(T.sz[v] == 1 + child_sum);
      // kth_ancestor
      auto a = anc(v);
      for (int kk = 0; kk <= (int)a.size() + 1; kk++)
        CHECK(BL.kth_ancestor(v, kk) == (kk < (int)a.size() ? a[kk] : -1));
    }
    for (int q = 0; q < 30; q++) {
      int u = rnd(0, N - 1), v = rnd(0, N - 1);
      auto au = anc(u), av = anc(v);
      int want = -1;
      for (int x : au)
        if (find(av.begin(), av.end(), x) != av.end()) {
          want = x;
          break;
        }
      CHECK(T.lca(u, v) == want);
      CHECK(T.is_ancestor(u, v) == (find(av.begin(), av.end(), u) != av.end()));
      CHECK(T.is_ancestor(u, v) == (T.tin[u] <= T.tin[v] && T.tin[v] < T.tout(u)));
      // 路径分解: 每个路径点恰好覆盖一次
      multiset<int> got, exp;
      T.for_each_path(u, v, [&](int l, int r) {
        for (int i = l; i < r; i++) got.insert(T.vtx[i]);
      });
      for (int x : au) {
        exp.insert(x);
        if (x == want) break;
      }
      for (int x : av) {
        if (x == want) break;
        exp.insert(x);
      }
      CHECK(got == exp);
      // 到根路径 (顺序: 自底向上)
      vector<int> seq;
      T.for_each_to_root(u, [&](int l, int r) {
        for (int i = r - 1; i >= l; i--) seq.push_back(T.vtx[i]);
      });
      CHECK(seq == au);
    }
  }
  puts("A  core / link_tree / locate / lifting / dp ........ ok");
}

// ---------------------------------------------------------------------------
// B. match
void test_match() {
  for (int it = 0; it < 3000; it++) {
    int sigma = rnd(1, 3);
    string s = rnd_str(rnd(1, 12), sigma), t = rnd_str(rnd(1, 14), sigma);
    TestSAM sa;
    sa.insert(s);
    auto mp = sa.match(t);
    for (int i = 0; i < (int)t.size(); i++) {
      int best = 0;
      for (int l = 1; l <= i + 1; l++)
        if (s.find(t.substr(i + 1 - l, l)) != string::npos) best = l;
      CHECK(mp[i].second == best);
      CHECK(mp[i].first == (best ? walk(sa, t.substr(i + 1 - best, best)) : 0));
    }
  }
  puts("B  match ............................................ ok");
}

// ---------------------------------------------------------------------------
// C. 可合并线段树 (endpos): 持久化 / 破坏性 / prod / max_right
void test_segtree() {
  for (int it = 0; it < 2000; it++) {
    int sigma = rnd(1, 3);
    string s = rnd_str(rnd(1, 20), sigma);
    int n = s.size();
    TestSAM sa;
    auto ids = sa.insert(s);
    link_tree T(sa);
    Seg segP(n), segD(n);
    vector<int> rp(sa.size(), 0), rd(sa.size(), 0);
    for (int i = 0; i < n; i++) {
      segP.set(rp[ids[i]], i, 1);
      segD.set(rd[ids[i]], i, 1);
    }
    T.fold_up(rp, [&](int x, int y) { return segP.merge(x, y); });
    // 破坏性合并: 并入父亲之后子树作废，所以只能在 "v 的集合刚好完整、尚未并入父亲" 时使用/查询
    for (int i = sa.size() - 1; i >= 0; i--) {
      int v = T.topo[i];
      int brute = 0;
      for (int j = 0; j < n; j++)
        if (T.is_ancestor(v, ids[j])) brute++;
      CHECK(segD.all_prod(rd[v]) == brute);
      int L = rnd(0, n), R = rnd(0, n + 1), brute2 = 0;
      for (int j = 0; j < n; j++)
        if (T.is_ancestor(v, ids[j]) && j >= L && j < R) brute2++;
      CHECK(segD.prod(rd[v], L, R) == brute2);
      if (T.par[v] >= 0) rd[T.par[v]] = segD.merge_destructive(rd[T.par[v]], rd[v]);
    }

    for (int q = 0; q < 40; q++) {
      int a = rnd(0, n - 1), b = rnd(a + 1, n);
      string w = s.substr(a, b - a);
      int v = walk(sa, w);
      int L = rnd(-1, n), R = rnd(0, n + 1);
      // 暴力: 出现位置 [i, i+|w|) 完全落在 [L, R)
      int exp = 0;
      for (int i = 0; i + (int)w.size() <= n; i++)
        if (s.compare(i, w.size(), w) == 0) {
          int e = i + w.size() - 1;
          if (i >= L && e < R) exp++;
        }
      int ql = L + (int)w.size() - 1;  // 结束位置 >= ql
      CHECK(segP.prod(rp[v], ql, R) == exp);
      CHECK(segP.all_prod(rp[v]) == occ_overlap(s, w));
      // max_right: 第一个 >= x 的 endpos
      int x = rnd(0, n);
      int want = n;
      for (int e = max(x, 0); e < n; e++) {
        int i = e - (int)w.size() + 1;
        if (i >= 0 && s.compare(i, w.size(), w) == 0) {
          want = e;
          break;
        }
      }
      CHECK(segP.max_right(rp[v], x, [](int c) { return c == 0; }) == want);
    }
    // 持久化: 合并之后，每个节点自己的集合仍然完整 (其值 == 暴力 endpos 个数)
    for (int v = 1; v < sa.size(); v++) {
      int c = 0;
      for (int i = 0; i < n; i++)
        if (T.is_ancestor(v, ids[i])) c++;
      CHECK(segP.all_prod(rp[v]) == c);
    }
  }
  puts("C  merge_segtree (persistent / destructive / max_right) ok");
}

// ---------------------------------------------------------------------------
// D. Hook: sam_node_array (clone 复制 first_pos) + sam_hooks 组合 + LCT 在线计数
void test_hooks() {
  using H = sam_hooks<sam_node_array<int>, sam_lct_hook>;
  using SAMH = suffix_automaton<3, 'a', H>;
  for (int it = 0; it < 1500; it++) {
    int sigma = rnd(1, 3), k = rnd(1, 3);
    SAMH sa;
    vector<string> ss;
    vector<vector<int>> ids;
    for (int t = 0; t < k; t++) {
      string s = rnd_str(rnd(1, 18), sigma);
      ss.push_back(s);
      vector<int> id;
      int p = 0;
      for (int i = 0; i < (int)s.size(); i++) {
        int before = sa.size();
        p = sa.extend(p, s[i] - 'a');
        id.push_back(p);
        if (p == before) sa.hook.get<0>()[p] = i;  // 新节点: 记录 "首次出现的结束位置"
        sa.hook.get<1>().add_to_root(p, 1);       // 在线: p 到根的路径 +1
        // 在线查询: 随机子串在 "当前所有串 (含 s 的当前前缀)" 中出现次数
        if (rnd(0, 3) == 0) {
          string cur = s.substr(0, i + 1);
          int a = rnd(0, i), b = rnd(a + 1, i + 1);
          string w = cur.substr(a, b - a);
          int v = walk(sa, w);
          CHECK(v >= 0);
          int occ = occ_overlap(cur, w);
          for (int x = 0; x < t; x++) occ += occ_overlap(ss[x], w);
          CHECK(sa.hook.get<1>().value(v) == occ);
        }
      }
      ids.push_back(id);
    }
    // 终态: LCT 的值 == 离线 fold_up 的值
    link_tree T(sa);
    vector<int> cnt(sa.size(), 0);
    for (auto& id : ids)
      for (int v : id) cnt[v]++;
    T.fold_up(cnt, plus<int>());
    for (int v = 0; v < sa.size(); v++) CHECK(sa.hook.get<1>().value(v) == cnt[v]);
    // 终态: node_array 中的 first_pos 只对单串有明确含义，k==1 时核对 (= endpos 最小值)
    if (k == 1) {
      vector<int> mn(sa.size(), INT_MAX);
      for (int i = 0; i < (int)ids[0].size(); i++) mn[ids[0][i]] = min(mn[ids[0][i]], i);
      T.fold_up(mn, [](int a, int b) { return min(a, b); });
      for (int v = 1; v < sa.size(); v++) CHECK(sa.hook.get<0>()[v] == mn[v]);
    }
  }
  puts("D  hooks: node_array / sam_hooks / LCT online ....... ok");
}

// ---------------------------------------------------------------------------
// E. 转移 DAG 上的 dp (模板用法示范): 本质不同子串数 / 第 k 小子串
void test_dag_dp() {
  for (int it = 0; it < 1500; it++) {
    int sigma = rnd(1, 3);
    string s = rnd_str(rnd(1, 14), sigma);
    TestSAM sa;
    sa.insert(s);
    auto ord = sa.order();
    vector<long long> g(sa.size(), 1);  // g[v] = 从 v 出发能走出的 (含空串) 串个数
    for (int i = (int)ord.size() - 1; i >= 0; i--) {
      int v = ord[i];
      for (int c = 0; c < TestSAM::sigma; c++)
        if (sa.next(v, c) >= 0) g[v] += g[sa.next(v, c)];
    }
    set<string> subs;
    for (size_t i = 0; i < s.size(); i++)
      for (size_t j = 1; i + j <= s.size(); j++) subs.insert(s.substr(i, j));
    CHECK(g[0] - 1 == (long long)subs.size());
    // k 小子串
    int kk = 0;
    for (auto& w : subs) {
      ++kk;
      long long rem = kk;
      int p = 0;
      string got;
      while (rem > 0) {
        for (int c = 0; c < TestSAM::sigma; c++) {
          int u = sa.next(p, c);
          if (u < 0) continue;
          if (rem <= g[u]) {
            got += char('a' + c);
            p = u;
            rem--;
            break;
          }
          rem -= g[u];
        }
      }
      CHECK(got == w);
    }
  }
  puts("E  DAG dp (distinct substrings / k-th substring) .... ok");
}

int main() {
  test_core_and_tree();
  test_match();
  test_segtree();
  test_hooks();
  test_dag_dp();
  puts("ALL OK");
}
