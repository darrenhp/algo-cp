#include "snippets/structure/failure_connectivity.hpp"
#include <iostream>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, q;
    cin >> n >> m >> q;
    cp::FailureConnectivity g(n);
    while (m--) {
        int u, v;
        cin >> u >> v;
        g.add(u - 1, v - 1);
    }
    g.work();
    while (q--) {
        int a, b, c;
        cin >> a >> b >> c;
        cout << (g.without_vertex(a - 1, b - 1, c - 1) ? "YES" : "NO") << '\n';
    }
}
