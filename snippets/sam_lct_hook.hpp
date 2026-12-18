#ifndef SAMLIB_LCT_HOOK_HPP
#define SAMLIB_LCT_HOOK_HPP 1

// ============================================================================
//  sam_lct_hook —— 用 LCT 在线维护后缀链接树 (配合 samlib::suffix_automaton 的
//  Hook)
//
//  功能: 路径加 (节点 -> 根)、单点查询。
//  典型用途: 在线维护 |endpos(v)|:
//      每追加一个前缀节点 last:   add_to_root(last, +1)
//      任意时刻查询子串出现次数:  value(state_of_substring)
//
//  扩展方法: 想维护别的东西 (路径 max、子树信息、换根...) 就改这个 LCT，
//  SAM 一侧完全不用动 —— 只要保证 new_node / clone_node / set_link
//  三个事件被正确处理:
//     new_node(v)           : 建一个孤立点
//     clone_node(c, q)      : c 的点权 = q 的点权 (clone 的 endpos 初始与 q
//     相同) set_link(v, old, nw)  : old != -1 则先 cut(v 与旧父亲)，再 link(v
//     -> nw)
//  这里的 LCT 不需要 makeroot (树是有根的)，所以没有翻转标记。
// ============================================================================

#include <cassert>
#include <vector>

namespace samlib {

struct sam_lct_hook {
  struct Node {
    int ch[2] = {0, 0};
    int fa = 0;
    long long val = 0, tag = 0;
  };
  std::vector<Node> t; // 下标 = SAM 节点编号 + 1；t[0] 为空节点
  std::vector<int> stk;

  sam_lct_hook() : t(1) {}

  // ---- Hook 接口 ----------------------------------------------------------
  void new_node(int v) {
    t.emplace_back();
    assert((int)t.size() == v + 2);
  }
  void clone_node(int c, int q) { t[c + 1].val = value(q); }
  void set_link(int v, int old_p, int new_p) {
    if (old_p != -1)
      cut_(v + 1);
    link_(v + 1, new_p + 1);
  }

  // ---- 对外操作 -----------------------------------------------------------
  void add_to_root(int v, long long d) { // v 到根路径上所有点权 += d
    int x = v + 1;
    access_(x);
    splay_(x);
    apply_(x, d);
  }
  long long value(int v) { // 点权
    int x = v + 1;
    splay_(x);
    return t[x].val;
  }

private:
  bool is_root_(int x) const {
    int f = t[x].fa;
    return t[f].ch[0] != x && t[f].ch[1] != x;
  }
  void apply_(int x, long long d) {
    if (!x)
      return;
    t[x].val += d;
    t[x].tag += d;
  }
  void push_(int x) {
    if (t[x].tag) {
      apply_(t[x].ch[0], t[x].tag);
      apply_(t[x].ch[1], t[x].tag);
      t[x].tag = 0;
    }
  }
  void rotate_(int x) {
    int y = t[x].fa, z = t[y].fa, k = (t[y].ch[1] == x);
    if (!is_root_(y))
      t[z].ch[t[z].ch[1] == y] = x;
    t[x].fa = z;
    t[y].ch[k] = t[x].ch[k ^ 1];
    if (t[x].ch[k ^ 1])
      t[t[x].ch[k ^ 1]].fa = y;
    t[x].ch[k ^ 1] = y;
    t[y].fa = x;
  }
  void splay_(int x) {
    stk.clear();
    for (int y = x;; y = t[y].fa) {
      stk.push_back(y);
      if (is_root_(y))
        break;
    }
    while (!stk.empty()) {
      push_(stk.back());
      stk.pop_back();
    }
    while (!is_root_(x)) {
      int y = t[x].fa, z = t[y].fa;
      if (!is_root_(y))
        rotate_(((t[y].ch[0] == x) ^ (t[z].ch[0] == y)) ? x : y);
      rotate_(x);
    }
  }
  void access_(int x) {
    for (int y = 0; x; y = x, x = t[x].fa) {
      splay_(x);
      t[x].ch[1] = y;
    }
  }
  void link_(int x, int p) { // x 是它所在树的根
    splay_(x);
    t[x].fa = p;
  }
  void cut_(int x) { // 断开 x 与父亲的边
    access_(x);
    splay_(x);
    int l = t[x].ch[0];
    t[l].fa = 0;
    t[x].ch[0] = 0;
  }
};

} // namespace samlib

#endif // SAMLIB_LCT_HOOK_HPP
