#pragma once
#include <algorithm>
#include <chrono>
#include <random>
#include <stdexcept>
#include <vector>
namespace cp {
namespace gw {
using W = __int128;
struct Range {
  int n = 0, first = -1; // 最左的 a[i] <= a[i+2]
  W head = 0, second = 0, penult = 0, tail = 0, mx = -1;
  explicit Range(W x) : n(1), head(x), tail(x), mx(x) {}
  Range() = default;
};
inline Range join(Range a, Range b) {
  if (!a.n)
    return b;
  if (!b.n)
    return a;
  Range c;
  c.n = a.n + b.n;
  c.mx = std::max(a.mx, b.mx);
  c.head = a.head;
  c.tail = b.tail;
  c.second = a.n >= 2 ? a.second : b.head;
  c.penult = b.n >= 2 ? b.penult : a.tail;
  if (a.first >= 0)
    c.first = a.first;
  else if (a.n >= 2 && a.penult <= b.head)
    c.first = a.n - 2;
  else if (b.n >= 2 && a.tail <= b.second)
    c.first = a.n - 1;
  else if (b.first >= 0)
    c.first = a.n + b.first;
  return c;
}
struct Node {
  W x;
  unsigned long long rank;
  Range r;
  Node *l = nullptr, *h = nullptr;
  Node(W x, unsigned long long p) : x(x), rank(p), r(x) {}
};
inline Range info(Node *t) { return t ? t->r : Range{}; }
inline Node *pull(Node *t) {
  t->r = join(join(info(t->l), Range(t->x)), info(t->h));
  return t;
}
inline Node *merge(Node *a, Node *b) {
  if (!a || !b)
    return a ? a : b;
  if (a->rank > b->rank) {
    a->h = merge(a->h, b);
    return pull(a);
  }
  b->l = merge(a, b->l);
  return pull(b);
}
inline void split(Node *t, int k, Node *&a, Node *&b) {
  if (!t) {
    a = b = nullptr;
    return;
  }
  int n = info(t->l).n;
  if (k <= n) {
    split(t->l, k, a, t->l);
    b = pull(t);
  } else {
    split(t->h, k - n - 1, t->h, b);
    a = pull(t);
  }
}
// 最后一个 >= x 的位置之后，返回前缀长度。
inline int after(Node *t, W x) {
  if (!t || t->r.mx < x)
    return 0;
  int n = info(t->l).n + 1;
  if (info(t->h).mx >= x)
    return n + after(t->h, x);
  return t->x >= x ? n : after(t->l, x);
}
} // namespace gw
// 非负相邻合并，只求费用。期望 O(n log n)，答案需在 long long 内。
inline long long garsiaWachs(const std::vector<long long> &a) {
  using namespace gw;
  std::mt19937_64 gen(
      std::chrono::steady_clock::now().time_since_epoch().count());
  std::vector<Node> pool;
  pool.reserve(2 * a.size());
  Node *t = nullptr;
  for (auto x : a) {
    if (x < 0)
      throw std::invalid_argument("negative leaf");
    pool.emplace_back(x, gen());
    t = merge(t, &pool.back());
  }
  W cost = 0;
  while (info(t).n > 1) {
    int i = t->r.first < 0 ? t->r.n - 2 : t->r.first;
    Node *left, *pair, *right, *mid;
    split(t, i, left, right);
    split(right, 2, pair, right);
    W x = pair->r.head + pair->r.tail;
    cost += x;
    split(left, after(left, x), left, mid);
    pool.emplace_back(x, gen());
    t = merge(merge(left, &pool.back()), merge(mid, right));
  }
  return cost;
}
} // namespace cp
