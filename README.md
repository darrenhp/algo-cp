# CP DP · 动态规划与最优化

[在线学习](https://darrenhp.github.io/cp_dp/) · [独立模板](snippets/) · [对拍](tests/)

按 CF 训练难度组织中文笔记，分档代表学习建议，不代表题目官方评分。已有图论、组合、字符串、博弈、数据结构实现直接链接原库。算法选题参考 [maspypy](https://maspypy.github.io/library/)，接口风格参考 [hitonanode](https://hitonanode.github.io/cplib-cpp/)。本站头文件独立编写。

每个 `snippets/*.hpp` 可独立复制，或以 C++17 和 -Isnippets 编译。命名空间 cp，整数运算包括差值、罚金乘积和哨兵须在类型范围内。Compro Snippet from File 可直接选择 snippets 目录。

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

本地运行 `python3 -m http.server 8000`，打开 http://localhost:8000/ 。运行 `tests/run.sh` 检查目录和题号、头文件独立编译、示例、随机对拍及 ZIP 内容。需要 Node.js、Python 3 与 GCC 或 Clang。平方距离变换、罚金还原与大范围二分使用 GCC / Clang 的 `__int128`。

## 组合模板

在[模板库](https://darrenhp.github.io/cp_dp/#code)展开「组合模板」，按 API、题型或文件名查找。选好后会自动加入依赖，合并重复定义和标准头。复制结果可粘贴在全局作用域。命令行复用同一套合并逻辑，Node.js 18+ 无需安装依赖。

```sh
node tools/combine.js monge_check monge_partition monge_k_edges > solve.hpp
node tools/combine.js --comments weight_knapsack knapsack > bag.hpp
```

下例用同一个代价函数检查 Monge 性质，分别求带切点的解与只求值的解。约定 `cost(j,i)` 表示半开区间 [j,i)，端点为 0 到 n。检查器适合小样例，比赛中应另行证明适用条件。

```cpp
#include "solve.hpp"
#include <cassert>
int main() {
    auto w = [](int j, int i) { return 1LL*(i-j)*(i-j); };
    assert(!cp::monge_violation(7, w));
    std::vector<int> cuts;
    auto a = cp::monge_partition<long long>(7, 3, w, &cuts);
    auto b = cp::monge_k_edges(7, 3, w, -50, 50);
    assert(a == 17 && a == b);
    assert((cuts == std::vector<int>{0, 2, 4, 7}));
}
```

| 需求 | 接口 | 条件与返回值 |
|---|---|---|
| 分治 / SMAWK | `monotone_argmin`、`smawk_argmin` | 比较器 `better(row,x,y)` 中 x > y，严格更优返回 true。分别要求最左决策单调、全单调 |
| 在线转移 | `larsch(n,value,commit)` | 调用 `value(j,i)` 时 j 已就绪，按 i 从小到大执行 `commit(i,j)`，O(n) 次求值 |
| 分段并还原 | `monge_partition<T>` | 完整 Monge 代价，O(kn)，传 cuts 才保存各层决策 |
| 只求定段数最优值 | `monge_k_edges` | 整数 Monge 代价，O(n log P)，罚金范围须覆盖支持斜率 |
| 离散凸优化 | `aliens_search` | 回调返回费用与最少次数，接口返回原值与支持罚金 |
| 单侧凸或凹卷积 | `minplus`、`maxplus` | 第二列分别为凸、凹，可选传入最优下标数组，O(n+m) |
| 背包 | `Knapsack<T>(W, neg_inf)`、`weight_knapsack` | 前者显式处理恰好装满，后者按不同重量分组求至多容量 |
| 大预算 | `allocate_threshold` | 边际费用整数且不降，返回各项目分配量，不枚举所有单位 |
| 至多 k 个不交子段 | `segment_gains` | O(n log n) 同时返回所有 k 的最优值，允许空选 |

组合器覆盖本库独立头文件。其他 cp_* 仓库沿用其自身接口，专题页面链接原实现。组合器导出的单文件已去掉内部保护宏，编译一个翻译单元时只引入该组合一次，避免再包含同一批独立片段。

## 学习入口

[学习路线](https://darrenhp.github.io/cp_dp/#road) · [训练题单](https://darrenhp.github.io/cp_dp/#practice) · [分段实验](https://darrenhp.github.io/cp_dp/#lab) · [WQS 实验](https://darrenhp.github.io/cp_dp/#wqs) · [模板库](https://darrenhp.github.io/cp_dp/#code) · [ZIP 下载](https://darrenhp.github.io/cp_dp/cp-dp-snippets.zip)

- 序列、背包与划分见 lis、knapsack、partition。
- 决策单调性见 monotone_minima、knuth、smawk、online_monge。
- 离散凸优化见 aliens、convex_convolution、allocation、unimodal。
- 保序回归见 isotonic 与 isotonic_l1，平方距离变换见 squared_distance，带权区间调度见 weighted_intervals。

训练题单默认按 Codeforces 官方题目评分显示，题名直接打开原题。切换「全平台」按专题建议难度浏览。做题进度与知识点掌握记录分开保存在浏览器。

讲解与例子维护在 web/data.js 和 web/training.js，追加条目可保留原有数字链接。运行 `python3 tools/ratings.py` 从 Codeforces API 更新 web/ratings.js 中的评分快照。

基础模板维护在 `snippets/`，带依赖的模板源码维护在 `modules/`。修改后运行 `python3 tools/build.py` 展开依赖并重建 ZIP。生成的独立头文件保留模块级保护宏，可交叉包含。发布使用 gh-pages 分支根目录，通过测试后运行 `git push origin main main:gh-pages` 同步两个分支。
