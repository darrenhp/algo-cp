#pragma once
#include <algorithm>
#include <chrono>
#include <random>
#include <stdexcept>
#include <vector>

namespace cp {

using GwWeight = __int128;

struct GwRange {
  int n = 0, first = -1; // 最左的 a[i] <= a[i+2]
  GwWeight head = 0, second = 0, penult = 0, tail = 0, mx = -1;

  explicit GwRange(GwWeight x) : n(1), head(x), tail(x), mx(x) {}

  GwRange() = default;
};

inline GwRange gwJoin(GwRange a, GwRange b) {
  if (!a.n)
    return b;
  if (!b.n)
    return a;
  GwRange c;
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

struct GwNode {
  GwWeight x;
  unsigned long long rank;
  GwRange r;
  GwNode *l = nullptr, *h = nullptr;

  GwNode(GwWeight x, unsigned long long p) : x(x), rank(p), r(x) {}
};

inline GwRange gwInfo(GwNode *t) {
  return t ? t->r : GwRange{};
}

inline GwNode *gwPull(GwNode *t) {
  t->r = gwJoin(gwJoin(gwInfo(t->l), GwRange(t->x)), gwInfo(t->h));
  return t;
}

inline GwNode *gwMerge(GwNode *a, GwNode *b) {
  if (!a || !b)
    return a ? a : b;
  if (a->rank > b->rank) {
    a->h = gwMerge(a->h, b);
    return gwPull(a);
  }
  b->l = gwMerge(a, b->l);
  return gwPull(b);
}

inline void gwSplit(GwNode *t, int k, GwNode *&a, GwNode *&b) {
  if (!t) {
    a = b = nullptr;
    return;
  }
  int n = gwInfo(t->l).n;
  if (k <= n) {
    gwSplit(t->l, k, a, t->l);
    b = gwPull(t);
  } else {
    gwSplit(t->h, k - n - 1, t->h, b);
    a = gwPull(t);
  }
}

// 最后一个 >= x 的位置之后，返回前缀长度。
inline int gwAfter(GwNode *t, GwWeight x) {
  if (!t || t->r.mx < x)
    return 0;
  int n = gwInfo(t->l).n + 1;
  if (gwInfo(t->h).mx >= x)
    return n + gwAfter(t->h, x);
  return t->x >= x ? n : gwAfter(t->l, x);
}

// 非负相邻合并，只求费用。期望 O(n log n)，答案需在 long long 内。
inline long long garsiaWachs(const std::vector<long long> &a) {
  std::mt19937_64 gen(std::chrono::steady_clock::now().time_since_epoch().count());
  std::vector<GwNode> pool;
  pool.reserve(2 * a.size());
  GwNode *t = nullptr;
  for (auto x : a) {
    if (x < 0)
      throw std::invalid_argument("negative leaf");
    pool.emplace_back(x, gen());
    t = gwMerge(t, &pool.back());
  }
  GwWeight cost = 0;
  while (gwInfo(t).n > 1) {
    int i = t->r.first < 0 ? t->r.n - 2 : t->r.first;
    GwNode *left, *pair, *right, *mid;
    gwSplit(t, i, left, right);
    gwSplit(right, 2, pair, right);
    GwWeight x = pair->r.head + pair->r.tail;
    cost += x;
    gwSplit(left, gwAfter(left, x), left, mid);
    pool.emplace_back(x, gen());
    t = gwMerge(gwMerge(left, &pool.back()), gwMerge(mid, right));
  }
  return cost;
}
} // namespace cp
