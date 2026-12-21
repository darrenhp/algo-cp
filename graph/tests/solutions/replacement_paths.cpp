#include "snippets/paths/replacement_paths.hpp"
#include <iostream>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    cp::ReplacementPaths g(n);
    while (m--) {
        int u, v, w;
        cin >> u >> v >> w;
        g.add(u - 1, v - 1, w);
    }
    auto a = g.work(0, n - 1);
    cout << *max_element(a.dist.begin(), a.dist.end()) << '\n';
}
