#include "snippets/binary_trie.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int q;
    std::cin >> q;
    cp::BinaryTrie<int> t(30);
    while (q--) {
        int op, x;
        std::cin >> op >> x;
        if (op == 0) {
            if (!t.contains(x)) t.insert(x);
        } else if (op == 1) {
            t.erase(x);
        } else {
            std::cout << t.min_xor(x) << '\n';
        }
    }
}
