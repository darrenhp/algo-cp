#include "../../../include/greedy/non_adjacent.hpp"
#include <iostream>
#include <vector>
using namespace std;

void solve() {
  int n, k;
  cin >> n >> k;
  vector<long long> a(n);
  for (auto &x : a)
    cin >> x;
  for (int i = 0; i + 1 < n; i++)
    a[i] = a[i + 1] - a[i];
  a.pop_back();
  cout << cp::minMNonAdjacentSum(a, k) << "\n";
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int t = 1;

  while (t--)
    solve();
}
