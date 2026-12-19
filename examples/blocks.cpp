#include "sets.hpp"
using namespace cp;

// Weight of all partitions into exactly r unordered nonempty blocks.
int main() {
    int k, r;
    std::cin >> k >> r;
    SetFPS<> block(k); for (auto &x : block) std::cin >> x;
    block[0] = 0;
    if(r < 0 || r > k) {
        std::cout << 0 << '\n';
        return 0;
    }
    std::cout << block.partitions()[r] << '\n';
}
