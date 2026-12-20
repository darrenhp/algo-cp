#include "snippets/matching/weighted_bipartite_matching.hpp"
#include <iostream>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    cp::WeightedBipartiteMatching g(150, 150);
    while (n--) {
        int a, b, c;
        cin >> a >> b >> c;
        g.add(a - 1, b - 1, c);
    }
    auto w = g.weights();
    cout << w.size() - 1 << '\n';
    for (int k = 1; k < int(w.size()); ++k) cout << w[k] << '\n';
}
