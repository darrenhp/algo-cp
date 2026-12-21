#include "../../../include/greedy/overlap.hpp"
#include <iostream>
#include <vector>
using namespace std;

void solve() {
  int n, k, l;
  cin >> n >> k >> l;
  vector<long long> a(n);
  for (auto &x : a)
    cin >> x;
  vector<long long> b(n);
  for (auto &x : b)
    cin >> x;
  cout << cp::overlap(a, b, k, l) << "\n";
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int t = 1;
  cin >> t;
  while (t--)
    solve();
}
