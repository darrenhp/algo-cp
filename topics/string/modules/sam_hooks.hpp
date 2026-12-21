#ifndef CP_STRING_SAM_HOOKS_HPP
#define CP_STRING_SAM_HOOKS_HPP
#include <cstddef>
#include <tuple>
#include <vector>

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
