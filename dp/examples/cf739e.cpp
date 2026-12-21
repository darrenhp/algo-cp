#include <algorithm>
#include <functional>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, a, b;
    cin >> n >> a >> b;
    using Real = long double;
    vector<Real> p(n), u(n), gain(n);
    for (auto &x : p) cin >> x;
    for (auto &x : u) cin >> x;
    // Penalize the second resource. Choose the best a first-resource gains.
    auto bound = [&](Real price) {
        Real value = price * b;
        for (int i = 0; i < n; ++i) {
            Real base = max(0.L, u[i] - price);
            value += base;
            gain[i] = p[i] + max(0.L, u[i] * (1 - p[i]) - price) - base;
        }
        if (a && a < n) nth_element(gain.begin(), gain.begin() + a, gain.end(), greater<Real>());
        return accumulate(gain.begin(), gain.begin() + a, value);
    };
    Real l = 0, r = 1;
    for (int t = 0; t < 100; ++t) {
        Real x = (2 * l + r) / 3, y = (l + 2 * r) / 3;
        if (bound(x) < bound(y))
            r = y;
        else
            l = x;
    }
    cout << fixed << setprecision(12) << min({bound(l), bound(0), bound(1)}) << '\n';
}
