#include "snippets/paths/johnson.hpp"
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    cp::Johnson g(n);
    g.read_arcs(m);
    if (!g.work()) {
        cout << -1 << '\n';
        return 0;
    }
    g.each_row([&](int, const auto &p) {
        long long sum = 0;
        for (int j = 0; j < n; j++) {
            long long d = p.reachable(j) ? (long long)p[j] : 1000000000;
            sum += (j + 1) * d;
        }
        cout << sum << '\n';
    });
}
