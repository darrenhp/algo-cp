#include "snippets/paths/shortest_dag.hpp"
#include <iostream>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    cp::ShortestDAG g(n);
    g.read_arcs(m);
    g.work(0, n - 1);
    cout << count(g.mandatory.begin(), g.mandatory.end(), true) << '\n';
    for (int i = 0; i < n; i++) if (g.mandatory[i]) cout << i + 1 << ' ';
    cout << '\n';
}
