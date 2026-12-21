#include "../../../include/greedy/non_adjacent.hpp"
#include <iostream>
#include <vector>
using namespace std;

void solve() {
  int n, k;
  cin >> n >> k;
  if (k > n / 2) {
    cout << "Error!\n";
    return;
  }
  vector<long long> a(n);
  for (auto &x : a)
    cin >> x;
  cout << cp::plantCycle(a, k) << "\n";
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int t = 1;

  while (t--)
    solve();
}
