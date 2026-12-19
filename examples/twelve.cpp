#include "twelvefold.hpp"
using namespace cp;

int main() {
    int n,k;
    std::cin >> n >> k;
    for (auto row : Twelvefold<>::count(n,k))
        std::cout << row[0] << ' ' << row[1] << ' ' << row[2] << '\n';
}
