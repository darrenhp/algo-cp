#include "snippets/structure/dominator.hpp"
#include <algorithm>
#include <iostream>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    cp::Dominator g(n);
    while (m--) {
        int u, v;
        cin >> u >> v;
        g.arc(u - 1, v - 1);
    }
    auto a = g.index(0).mandatory(n - 1);
    sort(a.begin(), a.end());
    cout << a.size() << '\n';
    for (int v : a) cout << v + 1 << ' ';
    cout << '\n';
}
