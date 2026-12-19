#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    long long x;
    cin >> n >> x;
    long long before = 0, inside = 0, after = 0, best = 0;
    for (int i = 0; i < n; ++i) {
        long long v;
        cin >> v;
        after = max(after, inside) + v;
        inside = max({0LL, before, inside}) + x * v;
        before = max(0LL, before) + v;
        best = max({best, before, inside, after});
    }
    cout << best << '\n';
}
