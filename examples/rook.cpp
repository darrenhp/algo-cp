#include "structures.hpp"
using namespace comb;

int main() {
    int n, k;
    std::cin >> n >> k;
    std::vector<unsigned> board(n);
    for (auto &row : board) std::cin >> row;
    std::cout << Structures<>::hits(board, k) << std::endl;
}
