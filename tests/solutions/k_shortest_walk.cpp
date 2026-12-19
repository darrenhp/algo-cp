#include "snippets/paths/k_shortest_walk.hpp"
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, k;
    cin >> n >> m >> k;
    cp::KShortestWalk g(n);
    g.read_arcs(m);
    for (auto d : g.work(0, n - 1, k)) cout << d << ' ';
    cout << '\n';
}
