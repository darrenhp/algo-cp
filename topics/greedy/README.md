# CP Greedy · 贪心算法库

[在线学习](https://darrenhp.github.io/algo-cp/greedy/) · [独立模板](../../include/greedy/) · [模板 ZIP](cp-greedy-snippets.zip) · [例题与依赖 ZIP](cp-greedy-examples.zip) · [测试](tests/)

中文竞赛贪心讲义与 C++23 模板。共 72 篇讲解、44 道关联题、24 份独立头文件、12 个例题程序。按解题的核心步骤归类，重点讲局部选择、交换、反悔和收缩。图论、动态规划、字符串和通用数据结构各自的核心算法留在对应工程。

## 使用网站

直接用浏览器打开根目录下的 `index.html`，或运行 `python3 -m http.server 8000` 后访问 [本地首页](http://localhost:8000/)。网站无运行时依赖，启用 GitHub Pages 时可使用仓库根目录。

- [算法库](https://darrenhp.github.io/algo-cp/greedy/#library) 支持专题、分段、题号和接口检索。按 `/` 聚焦搜索，勾选掌握后可过滤已读条目。进度存在当前浏览器。
- [证明方法](https://darrenhp.github.io/algo-cp/greedy/#theory) 从交换、领先、下界、反悔、延迟决策、极端元素、按位试探、增广和次模性九个角度辨别贪心，并附反例。
- [训练题单](https://darrenhp.github.io/algo-cp/greedy/#practice) 先显示题号，按需展开提示和手算例子。关联题有时需要适配端点、输入或询问规模，详见各篇说明。
- [推演实验](https://darrenhp.github.io/algo-cp/greedy/#lab/valley) 支持修改数列、单步回退和跳到结尾。可对比非相邻选取、Garsia–Wachs、环上铲雪、买低卖高、有限油箱、进位预算和彩色线性基。
- [模板库](https://darrenhp.github.io/algo-cp/greedy/#code) 支持单文件复制、下载和勾选合并。合并按头文件粒度，去重标准库头。
- [学习路线](https://darrenhp.github.io/algo-cp/greedy/#guide) 按建议分段给出训练顺序与参考资料。

## 分段和重点

分数是参考 Codeforces 难度的学习建议，不代表关联题的官方评分。同一模型可以跨档。已有 2100 左右经验时可先做第三档盲练，再尝试不看代码重建后两档的证明。

| 建议分段 | 篇数 | 训练重点 |
| --- | ---: | --- |
| ≤ 1400 | 7 | 双指针、找零、分数背包、可表示前缀、字典序、中位数、固定 1 的个数 |
| 1400–1900 | 14 | 区间四件套、截止时间、Smith 法则、容量二分、独立置位、Huffman、序列铲雪、停站 |
| 1900–2300 | 26 | 反悔、Johnson 法则、进位预算、按位集中、有限油箱、极端元素、拟阵反例 |
| 2300–2600 | 16 | 优惠券转移、非相邻选取、环与限长铲雪、限购、配对分组、基本回路、交换图 |
| 2600–3000+ | 9 | Garsia–Wachs、密度块、双列配额、跳跃铲雪、对偶拟阵、多态体、拟阵交与并 |

## 重点专题

- [拟阵与增广](https://darrenhp.github.io/algo-cp/greedy/#read/checkMatroid) 从枚举增广反例开始，学习划分、线性、层叠和对偶拟阵，再看 [无权拟阵交](https://darrenhp.github.io/algo-cp/greedy/#read/matroidIntersection)、[带权拟阵交](https://darrenhp.github.io/algo-cp/greedy/#read/weightedIntersection) 和 [拟阵并](https://darrenhp.github.io/algo-cp/greedy/#read/matroidUnion)。通用判定器按完整集合重新计算，适合小规模建模。带权接口返回每个规模的最优选择。
- [按位贪心](https://darrenhp.github.io/algo-cp/greedy/#read/andByIncrements) 区分独立置位、加一进位、异或界、按位集中、配对和分段。B 表示处理的位数。CF1903D1 每次查询独立运行，不包含 D2 的多询问预处理。
- [有限油箱与工厂采购](https://darrenhp.github.io/algo-cp/greedy/#read/fuelCost) 在上午采购后检查容量，下午扣除需求。以下接口按题面条件选择。

| 约束与目标 | 接口 |
| --- | --- |
| 每天不限购，最小费用 | `fuelCost(demands, prices, T)`，单调双端队列 |
| 同一模型，预先找下一处低价 | `fuelCostLookahead(demands, prices, T)` |
| 有初始油量且仅指定位置有站 | `roadFuel(goal, cap, initial, stations)` |
| 仓容有限且每日限购 | `inventoryCost(prices, demands, supply, T)` |
| 有限油箱，满箱出发，每站能加满，最少停站 | `fuelStops(dist, cap)` 返回站号列表 |
| 无限油箱，每站固定补给，最少停站 | `refuel(goal, fuel, stations)` 返回次数 |

## C++23

头文件可单独复制或用 `-I../../include/greedy` 直接包含，仅使用单层命名空间 `cp`。排序和投影使用标准库 ranges，部分顺序遍历使用 views。支持 GCC 和 Clang，部分运算使用 `__int128`。默认下标从零开始，调用者应确保中间计算和返回值不超出相应整数范围。

```cpp
#include "non_adjacent.hpp"
#include "garsia_wachs.hpp"
#include <cassert>
int main() {
    assert(cp::minMNonAdjacentSum({4,1,3,2,6}, 2) == 3);
    assert(cp::maxMNonAdjacentSum({5,11,5}, 2) == 10);
    assert(cp::plantLine({5,11,5}, 2) == 11);
    assert(cp::plantCycle({8,1,2,9}, 2) == 10);
    assert(cp::garsiaWachs({3,2,4,1}) == 20);
}
```

- [非相邻选取](../../include/greedy/non_adjacent.hpp) 用栈收缩谷底，边界不参与加减。恰选接口对不可行的 M 抛出 `std::invalid_argument`，用 `nth_element` 求前 M 项，平均线性。至多版本允许空集。
- [Garsia–Wachs](../../include/greedy/garsia_wachs.hpp) 用隐式 Treap 求非负相邻合并最小费用，期望 O(n log n)，不恢复合并方案。
- [铲雪](../../include/greedy/snow.hpp) 提供链、环、限长单次询问和步长为 1 或 2 的操作。限长接口没有处理 P8182 大量询问所需的加速。
- [例题](examples/) 提供 P1484、P1792、P3045、P3620、P5470、P6631、P1016、P2209、CF865D、CF1903D1、AtCoder DP N 和自定义彩色线性基。下载例题 ZIP 后保留相对目录。例如运行以下命令。

```sh
c++ -std=c++23 -O2 examples/p3620.cpp -o /tmp/backup
printf '4 2\n1 6 7 12\n' | /tmp/backup  # 10
```

## 维护与验证

在 [课程数据](web/lessons.txt) 中按行维护接口、分档、专题、标题、头文件名、复杂度、问题、提示、推导、样例、边界和题号。扩展证明和原题适配在 [app.js](web/app.js)。改动课程或源码后运行 `python3 tools/build.py` 重建 `web/data.js` 和两个 ZIP。

运行 `tests/run.sh` 检查头文件独立编译、样例和差分测试。可用 `CXX=clang++` 指定编译器。测试包括小规模区间合并、子集枚举、排列枚举及 16,384 组铲雪穷举、4,000 组采购与调度对拍、按位枚举、逐规模带权拟阵交及无权最优性证书验证。浏览器测试需 Playwright 与 Chromium，运行 `node tests/browser.cjs`。本地对拍不代表已在各在线评测平台提交。

## 参考

- [ATSTNG 的拟阵交教程](https://codeforces.com/blog/entry/69287) 介绍独立性判定、彩色线性基与无权增广。带权增广参考 [Bonn 组合优化讲义](https://www.or.uni-bonn.de/~held/combo/1415/lecturenotes/CombOpt.pdf)。
- [资源分配中的贪心](https://doi.org/10.1287/opre.34.6.909) 讨论多态体的最优性条件。

- [stripe_python《十二重铲雪法》](https://www.luogu.com.cn/article/g8tpeakq) 提供变式和练习。基环树部分原作者已注明反例，本库未实现该方法。
- [AlgoWiki Tricks](https://www.algowiki.cn/competitions?tab=tricks) 选取 #104、#105、#152、#173、#198、#219 的思路。#219 标题为最大化，所示升序选取代码对应最小和，两个方向在本库分别测试。
- [Garsia–Wachs 算法](https://en.wikipedia.org/wiki/Garsia%E2%80%93Wachs_algorithm) 用于相邻合并的重排定理和费用阶段。
- 工程组织参考 [CP DP](https://github.com/darrenhp/algo-cp/tree/main/topics/dp) 与 [CP Comb](https://github.com/darrenhp/algo-cp/tree/main/topics/comb)。
