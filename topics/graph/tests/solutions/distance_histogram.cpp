#include "snippets/tree/distance_histogram.hpp"
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    cp::DistanceHistogram t(n);
    t.read_tree(cin, 0);
    auto a = t.work();
    for (int d = 1; d < n; d++) cout << a[d] << ' ';
    cout << '\n';
}
