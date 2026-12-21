#include "exchange.hpp"
#include "duel.hpp"
#include <cassert>
#include <random>
using namespace std;

int main() {
  mt19937 g(488);
  for (int r = 0; r < 500; r++) {
    int n = 2 + g() % 6;
    vector<int> a(n), b(n);
    vector<pair<long long, long long>> q;
    for (int i = 0; i < n; i++) {
      a[i] = 1 + g() % 5;
      b[i] = 1 + g() % 5;
      q.emplace_back(a[i], b[i]);
    }
    int ans = cp::horseRace(a, b), best = -n;
    sort(b.begin(), b.end());
    do {
      int s = 0;
      for (int i = 0; i < n; i++)
        s += (a[i] > b[i]) - (a[i] < b[i]);
      best = max(best, s);
    } while (next_permutation(b.begin(), b.end()));
    assert(best == ans);
    auto p = cp::kingOrder(q);
    auto cost = [&]() {
      long long val = 0, mul = 6;
      for (int i : p) {
        val = max(val, mul / q[i].second);
        mul *= q[i].first;
      }
      return val;
    };
    auto val = cost();
    sort(p.begin(), p.end());
    do {
      assert(val <= cost());
    } while (next_permutation(p.begin(), p.end()));
    cp::Duel d(a);
    deque<int> line(a.begin(), a.end());
    for (int i = 1; i <= 50; i++) {
      int x = line[0], y = line[1];
      assert(d.at(i) == make_pair(x, y));
      line.pop_front();
      line.front() = max(x, y);
      line.push_back(min(x, y));
    }
  }
  assert(cp::balancedHeaps({0, 0, 9}) == 2);
  assert(cp::balancedHeaps({0, 0, 0, 81}) == 0);
}
