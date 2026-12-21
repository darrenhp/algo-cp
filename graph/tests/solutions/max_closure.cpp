#include "snippets/flow/max_closure.hpp"
#include <iostream>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    cp::MaxClosure g(n);
    for (int u = 0; u < n; u++) {
        long long cost;
        cin >> cost;
        g.set(u, -cost);
    }
    for (int i = 0, u, v; i < m; i++) {
        long long w;
        cin >> u >> v >> w;
        g.project(w, {u - 1, v - 1});
    }
    cout << g.work().first << '\n';
}
