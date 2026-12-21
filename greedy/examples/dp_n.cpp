#include "../../../include/greedy/garsia_wachs.hpp"
#include <iostream>
#include <vector>
using namespace std;

void solve() {
  int n;
  cin >> n;
  vector<long long> a(n);
  for (auto &x : a)
    cin >> x;
  cout << cp::garsiaWachs(a) << "\n";
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int t = 1;

  while (t--)
    solve();
}
