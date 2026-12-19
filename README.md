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

本地运行 `python3 -m http.server 8000`，打开 http://localhost:8000/ 。运行 `tests/run.sh` 检查目录和题号、头文件独立编译、示例、随机对拍及 ZIP 内容。需要 Node.js、Python 3 与 GCC 或 Clang。平方距离变换使用 128 位整数计算交点。

## 学习入口

[学习路线](https://darrenhp.github.io/cp_dp/#road) · [训练题单](https://darrenhp.github.io/cp_dp/#practice) · [分段实验](https://darrenhp.github.io/cp_dp/#lab) · [WQS 实验](https://darrenhp.github.io/cp_dp/#wqs) · [模板库](https://darrenhp.github.io/cp_dp/#code) · [ZIP 下载](https://darrenhp.github.io/cp_dp/cp-dp-snippets.zip)

- 序列、背包与划分见 lis、knapsack、partition。
- 决策单调性见 monotone_minima、knuth、smawk、online_monge。
- 离散凸优化见 aliens、convex_convolution、allocation、unimodal。
- 保序回归见 isotonic 与 isotonic_l1，平方距离变换见 squared_distance，带权区间调度见 weighted_intervals。

训练题单默认按 Codeforces 官方题目评分显示，题名直接打开原题。切换「全平台」按专题建议难度浏览。做题进度与知识点掌握记录分开保存在浏览器。

讲解与例子维护在 web/data.js 和 web/training.js，追加条目可保留原有数字链接。运行 `python3 tools/ratings.py` 从 Codeforces API 更新 web/ratings.js 中的评分快照。

修改模板后在根目录运行 `python3 -m zipfile -c cp-dp-snippets.zip snippets`。发布使用 gh-pages 分支根目录，通过测试后运行 `git push origin main main:gh-pages` 同步两个分支。
