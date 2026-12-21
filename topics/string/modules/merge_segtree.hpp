#ifndef CP_STRING_MERGE_SEGTREE_HPP
#define CP_STRING_MERGE_SEGTREE_HPP
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <vector>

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
