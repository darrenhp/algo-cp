#include "snippets/tree/reroot.hpp"
#include <iostream>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    cp::TreeDist t(n);
    t.read_tree();
    for (auto x : t.work()) cout << x << ' ';
    cout << '\n';
}
