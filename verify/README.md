# Library Checker 官方数据本地验证

使用 [library-checker-problems 固定版本](https://github.com/yosupo06/library-checker-problems/tree/3fa0e478c1440b8cf2c0c119a49c3bca70b1cfb8) 的生成器和参考解。
[solve.cpp](solve.cpp) 从本库引入头文件，按题名选择输入输出适配器。[run.py](run.py) 对每题生成全部输入，按空白分隔逐项比较输出。各题均为唯一整数序列答案。

| 原题 | 接口 | 通过组数 |
| --- | --- | ---: |
| [Bell Number](https://judge.yosupo.jp/problem/bell_number) | Sequences::bell | 11 |
| [Partition Function](https://judge.yosupo.jp/problem/partition_function) | Sequences::partitions | 11 |
| [Stirling Number of the Second Kind](https://judge.yosupo.jp/problem/stirling_number_of_the_second_kind) | Sequences::stirling2 | 10 |
| [Inv of Formal Power Series](https://judge.yosupo.jp/problem/inv_of_formal_power_series) | FPS::inv | 27 |
| [Convolution](https://judge.yosupo.jp/problem/convolution_mod) | FPS 乘法 | 53 |
| [Bitwise And Convolution](https://judge.yosupo.jp/problem/bitwise_and_convolution) | Sets::convolve | 13 |
| [Bitwise Xor Convolution](https://judge.yosupo.jp/problem/bitwise_xor_convolution) | Sets::convolve | 13 |
| [Sum of Multiplicative Function](https://judge.yosupo.jp/problem/sum_of_multiplicative_function) | Min25::sum | 30 |
| [Sum of Totient Function](https://judge.yosupo.jp/problem/sum_of_totient_function) | Min25::totient | 48 |
| [Counting Primes](https://judge.yosupo.jp/problem/counting_primes) | Arithmetic::prime_count | 31 |
| [Gcd Convolution](https://judge.yosupo.jp/problem/gcd_convolution) | Arithmetic::lattice | 29 |
| [Lcm Convolution](https://judge.yosupo.jp/problem/lcm_convolution) | Arithmetic::lattice | 29 |
| [Sharp P Subset Sum](https://judge.yosupo.jp/problem/sharp_p_subset_sum) | Sequences::subset_sum | 24 |
| [Binomial Coefficient](https://judge.yosupo.jp/problem/binomial_coefficient) | BinomialMod::C | 30 |
| [Number of Subsequences](https://judge.yosupo.jp/problem/number_of_subsequences) | DP::distinct | 16 |
| [Bernoulli Number](https://judge.yosupo.jp/problem/bernoulli_number) | Series::bernoulli | 11 |
| [Composition of Formal Power Series](https://judge.yosupo.jp/problem/composition_of_formal_power_series) | Composition::compose | 27 |
| [Compositional Inverse of Formal Power Series](https://judge.yosupo.jp/problem/compositional_inverse_of_formal_power_series) | Composition::revert | 23 |
| [Convolution Mod 1000000007](https://judge.yosupo.jp/problem/convolution_mod_1000000007) | FPS 乘法 | 48 |
| [Subset Convolution](https://judge.yosupo.jp/problem/subset_convolution) | SetFPS 乘法 | 11 |
| [Exp Of Set Power Series](https://judge.yosupo.jp/problem/exp_of_set_power_series) | SetFPS::exp | 13 |
| [Log Of Set Power Series](https://judge.yosupo.jp/problem/log_of_set_power_series) | SetFPS::log | 12 |
| [Polynomial Composite Set Power Series](https://judge.yosupo.jp/problem/polynomial_composite_set_power_series) | SetFPS::compose | 18 |
| [Power Projection Of Set Power Series](https://judge.yosupo.jp/problem/power_projection_of_set_power_series) | SetFPS::project | 30 |
| [Characteristic Polynomial](https://judge.yosupo.jp/problem/characteristic_polynomial) | Trees::pencil | 28 |
| [Multipoint Evaluation](https://judge.yosupo.jp/problem/multipoint_evaluation) | FPS::eval | 11 |
| [Polynomial Interpolation](https://judge.yosupo.jp/problem/polynomial_interpolation) | FPS::interpolate | 9 |
| [Multipoint Evaluation on Geometric Sequence](https://judge.yosupo.jp/problem/multipoint_evaluation_on_geometric_sequence) | Evaluation::geometric | 25 |

合计 28 题、641 组。记录只说明本地输出与参考解一致，未向 OJ 提交。单个数据文件的本地超时设为 60 秒，没有模拟线上时间和内存限制。

## 复现

从项目根目录执行。官方生成器需要 Python 3 和足够存储全部生成数据的空间。本站验证程序使用 C++23，标准库需要提供 `std::views::zip`。

```sh
git clone https://github.com/yosupo06/library-checker-problems.git ../library-checker-problems
git -C ../library-checker-problems checkout 3fa0e478c1440b8cf2c0c119a49c3bca70b1cfb8
python3 verify/run.py ../library-checker-problems
```

可用 CXX 指定编译器。上游生成器的 colorlog 依赖仅影响日志着色。

只复测指定模块时，在命令末尾添加 --only binomial_coefficient sum_of_multiplicative_function 等原题标识符。复合与复合逆验证使用普通版数据，未包含 Large 版。
