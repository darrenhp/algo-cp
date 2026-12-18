#include "recurrence.hpp"
using namespace comb;

int main() {
    long long n;
    std::cin >> n;
    // 第一个数组是 f(0), f(1)，第二个是 f(n-1), f(n-2) 的系数。
    std::cout << Recurrence<>::nth({1, 1}, {1, 1}, n) << std::endl;
}
