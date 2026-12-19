#include "snippets/tree/long_chain.hpp"
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    cp::LongChain t(n);
    t.read_tree();
    t.work();
    for (int x : t.dominant_depths()) cout << x << '\n';
}
