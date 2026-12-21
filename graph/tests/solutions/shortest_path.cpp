#include "snippets/paths/shortest_path.hpp"
#include <iostream>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    cp::ShortestPath<> g(n);
    g.read_arcs(m, true, 0);
    g.work(s, t);
    if (!g.reachable(t)) {
        cout << -1 << '\n';
        return 0;
    }
    auto p = g.path(t);
    cout << g.dist[t] << ' ' << p.size() - 1 << '\n';
    for (int i = 1; i < (int)p.size(); i++) cout << p[i - 1] << ' ' << p[i] << '\n';
}
