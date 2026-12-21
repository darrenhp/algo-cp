#include "snippets/flow/mincostflow_nonegativeloop.hpp"
#include <iostream>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, k;
    cin >> n >> m >> k;
    cp::CostFlow<> g(n);
    while (m--) {
        int u, v, cap, cost;
        cin >> u >> v >> cap >> cost;
        g.arc(u - 1, v - 1, cap, cost);
    }
    cout << g.exact(0, n - 1, k).value_or(-1) << '\n';
}
