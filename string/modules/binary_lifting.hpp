#ifndef CP_STRING_BINARY_LIFTING_HPP
#define CP_STRING_BINARY_LIFTING_HPP
#include "link_tree.hpp"
#include <algorithm>
#include <cassert>
#include <vector>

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
