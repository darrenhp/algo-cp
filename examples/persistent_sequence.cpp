#include "snippets/persistent_sequence.hpp"
#include "snippets/actions.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    using A = cp::ModAffineSumAction<>;
    std::vector<A::S> a(n);
    for (auto &v : a) {
        int x;
        std::cin >> x;
        v = A::leaf(x);
    }
    cp::PersistentSequence<A> t(a);
    while (q--) {
        int op, l, r;
        std::cin >> op >> l;
        if (op == 1) {
            t.erase(l);
            continue;
        }
        std::cin >> r;
        if (op == 0) t.insert(l, A::leaf(r));
        if (op == 2) t.reverse(l, r);
        if (op == 3) {
            int b, c;
            std::cin >> b >> c;
            t.apply(l, r, {b, c});
        }
        if (op == 4) std::cout << t.prod(l, r).sum << '\n';
    }
}
