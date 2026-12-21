#include "snippets/optimization/mst_classification.hpp"
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    cp::MSTClassification g(n);
    g.read_edges(m);
    for (auto role : g.work())
        cout << (role == g.Required ? "any" : role == g.Optional ? "at least one" : "none") << '\n';
}
