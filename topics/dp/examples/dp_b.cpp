#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<long long> h(n), d(n, 1LL << 60);
    for (auto &x : h) cin >> x;
    d[0] = 0;
    for (int i = 1; i < n; ++i)
        for (int j = max(0, i - k); j < i; ++j) d[i] = min(d[i], d[j] + abs(h[i] - h[j]));
    cout << d.back() << '\n';
}
