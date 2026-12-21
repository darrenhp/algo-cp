#include "snippets/paths/implicit_graph.hpp"
#include <iostream>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<pair<int, int>>> adj(n);
    while (m--) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u - 1].emplace_back(v - 1, w);
    }
    cp::ImplicitGraph g(2 * n);
    auto p = g.dijkstra(0, [&](int x, auto emit) {
        for (auto [v, w] : adj[x % n]) {
            emit(v + (x < n ? 0 : n), w);
            if (x < n) emit(v + n, w / 2);
        }
    });
    cout << p[2 * n - 1] << '\n';
}
