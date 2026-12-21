#include "chains.hpp"
#include "deadline.hpp"
#include "fuel.hpp"
#include "packing.hpp"
#include <cassert>
#include <climits>
#include <random>
#include <vector>
using namespace std;
using ScheduleJob = pair<long long, long long>;

long long brute(vector<vector<ScheduleJob>> &a, long long time = 0) {
  long long ans = LLONG_MAX;
  for (auto &q : a)
    if (!q.empty()) {
      auto [t, w] = q.back();
      q.pop_back();
      ans = min(ans, (time + t) * w + brute(a, time + t));
      q.emplace_back(t, w);
    }
  return ans == LLONG_MAX ? 0 : ans;
}

int main() {
  mt19937 g(117);
  for (int r = 0; r < 1000; r++) {
    vector<vector<ScheduleJob>> a(3);
    for (int j = 0; j < 8; j++)
      a[g() % 3].emplace_back(1 + g() % 5, g() % 9);
    auto x = cp::chains(a);
    for (auto &q : a)
      reverse(q.begin(), q.end());
    assert(x == brute(a));
    vector<long long> d(7), p(7);
    int cap = 1 + g() % 9;
    const long long inf = 100000;
    vector<long long> cost(cap + 1, inf);
    cost[0] = 0;
    for (int i = 0; i < 7; i++) {
      d[i] = g() % (cap + 1);
      p[i] = g() % 10;
      vector<long long> nxt(cap + 1, inf);
      for (int j = 0; j <= cap; j++)
        for (int k = max<long long>(j, d[i]); k <= cap; k++)
          nxt[k - d[i]] = min(nxt[k - d[i]], cost[j] + (k - j) * p[i]);
      cost = nxt;
    }
    assert(cp::fuelCost(d, p, cap) == cost[0]);
    int k = 1 + g() % 7, t = 0;
    for (;;) {
      int s = 0;
      for (auto x : d)
        s += min<long long>(x, t + 1);
      if (s < (t + 1) * k)
        break;
      t++;
    }
    assert(cp::groups(d, k) == t);
  }
  assert(cp::invest({{2, 3}, {1, 1}, {5, 8}}, 2, 2) == 13);
  assert(cp::unitProfit({{1, 3}, {1, 5}, {2, 2}}) == 7);
  assert(cp::fractional({{2, 6}, {4, 8}}, 4) == 10);
  assert(cp::coins({1, 5, 10}, 18) == 5);
}
