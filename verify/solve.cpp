#include "../include/sequences.hpp"
#include "../include/sets.hpp"
#include <string>

using namespace comb;
Poly read(int n) {
    Poly a(n);
    for (auto &x : a) std::cin >> x;
    return a;
}
int main(int argc, char **argv) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    if (argc != 2) return 1;
    std::string task = argv[1];
    int n, m;
    std::cin >> n;
    Poly a;
    if (task == "bell_number") a = Sequences<>::bell(n);
    else if (task == "partition_function") a = Sequences<>::partitions(n);
    else if (task == "stirling_number_of_the_second_kind") a = Sequences<>::stirling2(n);
    else if (task == "inv_of_formal_power_series") a = read(n).inv(n);
    else if (task == "convolution_mod") {
        std::cin >> m;
        a = read(n);
        a = a * read(m);
    } else if (task == "bitwise_and_convolution" || task == "bitwise_xor_convolution") {
        a = read(1 << n);
        a = Sets<>::convolve(a,read(1 << n),task == "bitwise_and_convolution" ? Sets<>::AND : Sets<>::XOR);
    } else return 1;
    for (int i = 0; i < a.len(); ++i) std::cout << a[i] << (i+1 == a.len() ? '\n' : ' ');
}
