#include "graph/structure/two_sat.hpp"
#include <iostream>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    cp::TwoSat s(m);
    while (n--) {
        char a, b;
        int x, y;
        cin >> a >> x >> b >> y;
        s.clause(x - 1, a == '+', y - 1, b == '+');
    }
    if (!s.work())
        cout << "IMPOSSIBLE";
    else
        for (int x : s.solution) cout << (x ? '+' : '-') << ' ';
    cout << '\n';
}
