#include "snippets/flow/maxflow.hpp"
#include <iostream>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    cp::Dinic<> g(n);
    while (m--) {
        int u, v;
        long long cap;
        cin >> u >> v >> cap;
        g.arc(u - 1, v - 1, cap);
    }
    cout << g.flow(0, n - 1) << '\n';
}
