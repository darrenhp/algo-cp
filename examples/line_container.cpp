#include "snippets/line_container.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    cp::LineContainer t;
    auto add = [&] {
        long long a, b;
        std::cin >> a >> b;
        t.add_line(a, b);
    };
    while (n--)
        add();
    while (q--) {
        int op;
        std::cin >> op;
        if (!op)
            add();
        else {
            long long x;
            std::cin >> x;
            std::cout << static_cast<long long>(t.get(x)) << '\n';
        }
    }
}
