# CP DP · 动态规划与最优化

[在线学习](https://darrenhp.github.io/cp_dp/) · [独立模板](snippets/) · [对拍](tests/)

按 CF 训练难度组织中文笔记，分档代表学习建议，不代表题目官方评分。已有图论、组合、字符串、博弈、数据结构实现直接链接原库。算法选题参考 [maspypy](https://maspypy.github.io/library/)，接口风格参考 [hitonanode](https://hitonanode.github.io/cplib-cpp/)。本站头文件独立编写。

每个 snippets/*.hpp 可独立复制，或以 C++17 和 -Isnippets 编译。命名空间 cp，整数运算包括差值、罚金乘积和哨兵须在类型范围内。Compro Snippet from File 可直接选择 snippets 目录。

```cpp
#include "knapsack.hpp"
#include <iostream>
int main() {
    cp::Knapsack<long long> bag(10);
    bag.bounded(3, 5, 2);
    bag.once(4, 7);
    std::cout << bag.f[10] << '\n'; // 17
}
```

本地运行 `python3 -m http.server 8000`，打开 http://localhost:8000/ 。用 `c++ -std=c++17 -O2 -Isnippets tests/check.cpp -o /tmp/cp_dp_test && /tmp/cp_dp_test` 运行测试。
