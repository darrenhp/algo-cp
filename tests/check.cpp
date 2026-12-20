#include "basics.hpp"
#include "cache.hpp"
#include "coupons.hpp"
#include "garsia_wachs.hpp"
#include "intervals.hpp"
#include "marginal.hpp"
#include "non_adjacent.hpp"
#include "order.hpp"
#include "overlap.hpp"
#include "rollback.hpp"
#include "snow.hpp"
#include <cassert>
#include <climits>
#include <iostream>
#include <map>
#include <numeric>
#include <random>
using namespace std;
using namespace cp;
using V = vector<i64>;
const i64 inf = 1LL << 55;
int bits(int x) { return __builtin_popcount(x); }
mt19937 rng(4382);
int rnd(int n) { return rng() % n; }
// 最左非零位置的所有合法操作
int shovel(V a, int type, int k = 0) {
  static map<tuple<V, int, int>, int> memo;
  auto key = make_tuple(a, type, k);
  if (memo.count(key))
    return memo[key];
  int n = a.size(), ans = 100;
  for (int i = 0; i < n; i++)
    if (a[i]) {
      for (int s = type == 1 ? 0 : i; s <= (type == 1 ? n - 1 : i); s++)
        for (int d = 1; d <= (type == 2 ? 2 : 1); ++d) {
          V b = a;
          for (int j = 0; j < (k ? k : n) && (type == 1 || s + j * d < n);
               j++) {
            int u = (s + j * d) % n;
            if (!b[u])
              break;
            b[u]--;
            if (b[i] != a[i])
              ans = min(ans, 1 + shovel(b, type, k));
          }
        }
      return memo[key] = ans;
    }
  return 0;
}
i64 mergeOracle(V a) {
  int n = a.size();
  if (!n)
    return 0;
  vector<V> d(n, V(n));
  for (int r = 1; r < n; r++)
    for (int l = r - 1; l >= 0; l--) {
      d[l][r] = inf;
      for (int i = l; i < r; i++)
        d[l][r] = min(d[l][r], d[l][i] + d[i + 1][r]);
      d[l][r] += accumulate(a.begin() + l, a.begin() + r + 1, 0LL);
    }
  return d[0][n - 1];
}
i64 tradeOracle(const V &a, int i = 0, int stock = 0) {
  if (i == (int)a.size())
    return stock ? -inf : 0;
  auto best = max(tradeOracle(a, i + 1, stock),
                  tradeOracle(a, i + 1, stock + 1) - a[i]);
  if (stock)
    best = max(best, tradeOracle(a, i + 1, stock - 1) + a[i]);
  return best;
}
void stress(int n) {
  V a(n), b(n);
  vector<Job> jobs;
  for (int i = 0; i < n; i++) {
    a[i] = rnd(12);
    b[i] = rnd(12);
    jobs.emplace_back(a[i], min(a[i], b[i]));
  }
  assert(garsiaWachs(a) == mergeOracle(a));
  assert(trading(a) == tradeOracle(a));
  int k = rnd(n + 1), l = rnd(k + 1), m = rnd((n + 1) / 2 + 1);
  auto price = coupons(jobs, k);
  V best(n + 1, inf);
  for (auto &x : a)
    x -= 5;
  for (auto &x : b)
    x -= 5;
  i64 low = inf, high = -inf, cy = -inf, atMost = 0, two = -inf;
  int drinks = 0;
  for (int s = 0; s < (1 << n); ++s) {
    i64 sum = 0, cost = 0;
    bool ok = true;
    V diff;
    for (int i = 0; i < n; i++)
      if (s >> i & 1) {
        sum += a[i];
        ok &= sum >= 0;
        cost += jobs[i].first;
        diff.push_back(jobs[i].second - jobs[i].first);
      }
    if (ok)
      drinks = max(drinks, bits(s));
    sort(diff.begin(), diff.end());
    cost = accumulate(diff.begin(), diff.begin() + min(k, bits(s)), cost);
    best[bits(s)] = min(best[bits(s)], cost);
    if (!(s & (s << 1))) {
      if (bits(s) <= m)
        atMost = max(atMost, sum);
      if (bits(s) == m) {
        low = min(low, sum);
        high = max(high, sum);
        if (n < 2 || !(s & 1) || !(s >> (n - 1)))
          cy = max(cy, sum);
      }
    }
    if (bits(s) == k)
      for (int t = 0; t < (1 << n); t++)
        if (bits(t) == k && bits(t & s) >= l) {
          i64 val = sum;
          for (int i = 0; i < n; i++)
            if (t >> i & 1)
              val += b[i];
          two = max(two, val);
        }
  }
  assert(price == best);
  assert(potions(a) == drinks);
  assert(minMNonAdjacentSum(a, m) == low);
  assert(maxMNonAdjacentSum(a, m) == high);
  assert(plantLine(a, m) == atMost);
  if (cy != -inf)
    assert(plantCycle(a, m) == cy);
  assert(overlap(a, b, k, l) == two);
}
void schedule(int n) {
  vector<Job> a;
  vector<int> p;
  for (int i = 0; i < n; i++) {
    a.emplace_back(1 + rnd(8), rnd(10));
    p.push_back(i);
  }
  auto calc = [&](vector<int> order) {
    i64 t = 0, end = 0, w = 0, need = 0, bal = 0;
    for (int i : order) {
      auto [x, y] = a[i];
      t += x;
      end = max(end, t) + y;
      w += t * y;
      need = max(need, x - bal);
      bal += y - x;
    }
    return V{end, w, need};
  };
  V best(3, inf);
  int cnt = 0;
  do {
    auto v = calc(p);
    for (int i = 0; i < 3; i++)
      best[i] = min(best[i], v[i]);
    int t = 0;
    for (int i = 0; i < n; ++i) {
      t += a[p[i]].first;
      if (t > a[p[i]].second)
        break;
      cnt = max(cnt, i + 1);
    }
  } while (next_permutation(p.begin(), p.end()));
  assert(repair(a) == cnt);
  assert(calc(johnson(a))[0] == best[0]);
  assert(calc(smith(a))[1] == best[1]);
  assert(capital(a) == best[2]);
}
int main() {
  for (int i = 0; i < 16384; i++) {
    V a(7);
    int v = i;
    for (auto &x : a) {
      x = v % 4;
      v /= 4;
    }
    assert(snowLine(a) == shovel(a, 0));
    assert(snowRing(a) == shovel(a, 1));
    assert(snowLimited(a, 3) == shovel(a, 0, 3));
    if (snowJump(a) != shovel(a, 2)) {
      for (auto x : a)
        cerr << x;
      cerr << " got " << snowJump(a) << " want " << shovel(a, 2) << endl;
      return 1;
    }
  }
  for (int i = 0; i < 5000; i++)
    stress(rnd(10));
  for (int i = 0; i < 200; i++)
    schedule(1 + rnd(7));
  assert(minMNonAdjacentSum({LLONG_MIN, LLONG_MAX}, 1) == LLONG_MIN);
  assert(maxMNonAdjacentSum({LLONG_MIN}, 1) == LLONG_MIN);
  assert(garsiaWachs(V(65536, 1)) == 65536 * 16);
  assert(stab({{1, 2}, {2, 4}, {5, 5}}) == V({2, 5}));
  assert(cover({{0, 2}, {2, 4}}, 0, 4) == 2 && cover({}, 1, 2) == -1);
  assert(rooms({{0, 2}, {2, 4}}) == 1);
  assert(allocate({{1, 3}, {1, 1}}, {1, 2}) == 2);
  assert(refuel(10, 3, {{3, 2}, {2, 7}}) == 1);
  assert(boats({1, 2, 3}, 3) == 2 && missingSum({1, 2, 5}) == 4);
  assert(smallest({3, 2, 1, 5}, 2) == V({1, 5}));
  assert(splitLoad({1, 4, 2, 3}, 2) == 5 && consecutive({2, 5, 4}) == 2);
  assert(maxAnd({7, 6, 8}, 2) == 6 && huffman({1, 2, 3, 4}, 3) == 13);
  assert(belady({1, 2, 3, 2, 1}, 2) == 4);
  assert(marginal({{5, 2}, {4, 3}}, 3) == 12 &&
         team({{2, 3}, {5, 2}, {1, 5}}, 2) == 14);
  cout << "All checks passed\n";
}
