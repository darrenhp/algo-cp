#include "snippets/core/graph.hpp"
#include <iostream>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    cp::Graph g(n);
    g.read_arcs(m);
    auto paths = g.dijkstra(0);
    for (auto d : paths.dist) cout << d << ' ';
    cout << '\n';
}
