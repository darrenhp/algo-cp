#include "subgraphs.hpp"
using namespace cp;

int main() {
    int n,m,q;
    std::cin >> n >> m >> q;
    Subgraphs<> graph(n);
    for (int i = 0, a, b; i < m; ++i) {
        std::cin >> a >> b;
        graph.edge(a,b);
    }
    Poly colors = graph.chromatic();
    while (q--) {
        mint x;
        std::cin >> x;
        std::cout << colors.eval(x) << '\n';
    }
}
