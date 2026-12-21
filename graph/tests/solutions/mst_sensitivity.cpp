#include "snippets/optimization/mst_sensitivity.hpp"
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    cp::MSTSensitivity g(n);
    g.read_edges(m);
    auto a = g.work();
    for (auto w : a->force) cout << *w << '\n';
}
