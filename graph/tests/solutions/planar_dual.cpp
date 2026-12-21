#include "snippets/structure/planar_dual.hpp"
#include <iostream>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    cp::PlanarDual g(n * m);
    vector<cp::PlanarDual::Point> p;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) p.emplace_back(j, -i);
    auto read = [&](int di, int dj) {
        for (int i = 0; i < n - di; i++)
            for (int j = 0; j < m - dj; j++) {
                int w;
                cin >> w;
                int u = i * m + j;
                g.add(u, u + di * m + dj, w);
            }
    };
    read(0, 1);
    read(1, 0);
    read(1, 1);
    if (!g.embed(p)) return 0;
    cout << g.min_cut(0, n * m - 1)->cost << '\n';
}
