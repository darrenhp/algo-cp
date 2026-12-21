#include "snippets/paths/shortest_stats.hpp"
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    cp::ShortestStats<> g(n);
    g.read_arcs(m);
    auto a = g.work(0);
    int t = n - 1;
    cout << a[t] << ' ' << a.ways[t] << ' ' << a.min_edges[t] << ' ' << a.max_edges[t] << '\n';
}
