#include "snippets/persistent_queue.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int q;
    std::cin >> q;
    cp::persistent_queue<int> queue;
    while (q--) {
        int op, t;
        std::cin >> op >> t;
        if (op == 0) {
            int x;
            std::cin >> x;
            queue.push(t + 1, x);
        } else {
            std::cout << queue.pop(t + 1).second << '\n';
        }
    }
}
