#include "../../../include/greedy/coupons.hpp"
#include <iostream>
#include <vector>
using namespace std;

void solve() {
  int n, k;
  long long budget;
  cin >> n >> k >> budget;
  vector<pair<long long, long long>> a(n);
  for (auto &[p, c] : a)
    cin >> p >> c;
  auto cost = cp::coupons(a, k);
  cout << upper_bound(cost.begin(), cost.end(), budget) - cost.begin() - 1 << "\n";
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int t = 1;

  while (t--)
    solve();
}
