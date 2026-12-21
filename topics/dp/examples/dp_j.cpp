#include <iomanip>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, cnt[4] = {};
    cin >> n;
    for (int i = 0, x; i < n; ++i) {
        cin >> x;
        ++cnt[x];
    }
    // Iterate the count of three-piece plates outwards. A second layer
    // suffices because all dependencies have the same or one fewer triple.
    using Row = vector<double>;
    vector<Row> f(n + 2, Row(n + 2)), prev = f;
    for (int c = 0; c <= cnt[3]; ++c) {
        f.swap(prev);
        for (int b = 0; b + c <= n; ++b)
            for (int a = 0; a + b + c <= n; ++a) {
                if (!a && !b && !c) continue;
                double x = n;
                if (a) x += a * f[b][a - 1];
                if (b) x += b * f[b - 1][a + 1];
                if (c) x += c * prev[b + 1][a];
                f[b][a] = x / (a + b + c);
            }
    }
    cout << fixed << setprecision(12) << f[cnt[2]][cnt[1]] << '\n';
}
