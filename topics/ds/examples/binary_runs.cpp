#include "snippets/binary_runs.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::string s;
    std::cin >> n >> q >> s;
    cp::BinaryRuns t(s);
    while (q--) {
        int type, l, r;
        std::cin >> type >> l >> r;
        if (type == 1)
            t.flip(l - 1, r);
        else
            std::cout << t.longest(l - 1, r) << '\n';
    }
}
