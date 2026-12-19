#include "sam.hpp"
#include "suffix_array.hpp"
#include <chrono>
#include <iostream>
#include <random>

// 同一输入，计时覆盖构造、统计不同子串与析构。取五轮中位数。
int main(int argc, char **argv) {
  int n = argc > 1 ? std::stoi(argv[1]) : 200000;
  int sigma = argc > 2 ? std::stoi(argv[2]) : 26;
  if (n < 0 || sigma < 1 || sigma > 26) return 1;
  std::mt19937 rng(42);
  std::string s(n, 'a');
  for (char &c : s) c += rng() % sigma;
  long long expected = -1;
  auto run = [&](const char *name, auto fn) {
    using Clock = std::chrono::steady_clock;
    double ms[5];
    for (auto &t : ms) {
      auto start = Clock::now();
      auto ans = fn();
      t = std::chrono::duration<double, std::milli>(Clock::now() - start).count();
      if (expected == -1) expected = ans;
      if (ans != expected) throw std::logic_error(name);
    }
    std::sort(ms, ms + 5);
    std::cout << name << " " << ms[2] << " ms, distinct=" << expected << '\n';
  };
  run("doubling", [&] { return cp::SuffixArray(s).distinct(); });
  run("SA-IS", [&] { return cp::SuffixArray::sais(s).distinct(); });
  run("SAM-array", [&] {
    samlib::suffix_automaton<> a(n); a.insert(s);
    return a.distinct();
  });
  run("SAM-map", [&] {
    samlib::sparse_suffix_automaton a(n); a.insert(s);
    return a.distinct();
  });
}
