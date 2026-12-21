# CP DP · 动态规划与最优化

[在线学习](https://darrenhp.github.io/algo-cp/dp/) · [独立模板](snippets/) · [对拍](tests/)

按 CF 训练难度组织中文笔记，分档代表学习建议，不代表题目官方评分。已有图论、组合、字符串、博弈、数据结构实现直接链接原库。算法选题参考 [maspypy](https://maspypy.github.io/library/)，接口风格参考 [hitonanode](https://hitonanode.github.io/cplib-cpp/)。本站头文件独立编写。

[讲解页示例 · CF 1175G](https://darrenhp.github.io/algo-cp/dp/#library/86) 支持直接分享和新标签页阅读。左侧目录切换同专题算法，手机上横滑切换，宽屏并排查看推导和源码。返回列表可保留当前筛选和滚动位置。盲练时先显示分步提示，打开完整讲解后再显示专题目录。

每个 `snippets/*.hpp` 可独立复制，用 -Isnippets 添加头文件目录。strict_chain_2d 使用 C++23，其余本地头文件兼容 C++17。命名空间 cp，整数运算包括差值、罚金乘积和哨兵须在类型范围内。Compro Snippet from File 可直接选择 snippets 目录。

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

本地运行 `python3 -m http.server 8000`，打开 http://localhost:8000/ 。运行 `tests/run.sh` 检查目录和题号、头文件独立编译、示例、随机对拍及 ZIP 内容。需要 Node.js、Python 3 与 GCC 或 Clang。离线凸包、平方距离变换、罚金还原与大范围二分使用 GCC / Clang 的 `__int128`。

## 模板与例题覆盖

[模板库](https://darrenhp.github.io/algo-cp/dp/#code)可以按专题和接口检索。算法库中的 153 篇笔记按所附代码分成三类。同一份实现可能关联多篇笔记。

| 入口 | 文件与用途 |
|---|---|
| [本地模板](snippets/) | 65 份独立头文件，适合直接包含或复制。[下载模板 ZIP](https://darrenhp.github.io/algo-cp/dp/cp-dp-snippets.zip) |
| [跨库组件](web/shared.js) | 47 份固定版本的组件。部分提供转移所需的数据结构，具体建模仍需按题意完成 |
| [完整程序](examples/) | 18 份单独编译的 C++17 程序，示例输入与预期输出见 [programs.js](web/programs.js)。[下载例题 ZIP](https://darrenhp.github.io/algo-cp/dp/cp-dp-examples.zip) |

常用模型可以直接从下表选入口。

| 模型 | 头文件 | 注意事项 |
|---|---|---|
| 数位 DP | digit_dp、digit_permutations | 区间统计使用十进制字符串。前者可选数值和，后者按余数统计不同的合法排列 |
| 轮廓线与插头 | domino、plug_cycle | 自动沿较短边扫描。单回路与指定端点 Hamilton 路径要求短边至多 14 |
| 区间合并 | interval_merge、knuth、hu_tucker | 通用切口代价、具有双侧决策界的区间、非负相邻权重分别使用三种接口 |
| 背包 | knapsack、knapsack2d、value_knapsack、dependency_knapsack、weight_knapsack、rollback_knapsack | 分别处理数量与分组、双容量、价值维度、祖先依赖、少数重量、离线回滚 |
| 计数 | lcs_distribution、open_groups、permanent、and_segments、diameter_cuts | T 可用整数或支持所需运算的模整数，计数可能迅速溢出 |
| 还原方案 | lcis、keyboard_layout、set_cover、independent_path、ordered_matching | 前四个返回下标或排列。ordered_matching 只返回最小费用 |

完整程序按原题输入格式运行。没有关联题目的 remove_window 使用第一行 n 和 k，第二行 n 个整数。用以下命令单独运行一题。

```sh
c++ -std=c++17 -O2 examples/cf1542d.cpp -o /tmp/priority
printf '3\n+ 2\n+ 3\n-\n' | /tmp/priority
```

## 组合模板

在[模板库](https://darrenhp.github.io/algo-cp/dp/#code)展开「组合模板」，按 API、题型或文件名查找。选好后会自动加入依赖，合并重复定义和标准头。复制结果可粘贴在全局作用域。命令行复用同一套合并逻辑，Node.js 18+ 无需安装依赖。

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
| 移动窗口分段 | `window_partition<T>` + `OccurrenceCost` | 每层最左最优切点单调，O(kn log n) 次端点移动。相等对数、首末跨度求最小，不同数求最大 |
| 最大值乘段长 | `max_length_partition` + `OfflineCHT` | O(kn log n)，可还原。离线凸包还支持任意编号区间查线、直线只在一段查询内有效 |
| 分段并还原 | `monge_partition<T>` | 完整 Monge 代价，O(kn)，传 cuts 才保存各层决策 |
| 定段数与路径还原 | `monge_k_edges` | 整数 Monge 代价，O(n log P)，罚金范围须覆盖支持斜率，传入 &cuts 可在线性空间还原路径 |
| 离散凸优化 | `aliens_search` | 回调返回费用与最少次数，接口返回原值与支持罚金 |
| 单侧凸或凹卷积 | `minplus`、`maxplus` | 第二列分别为凸、凹，可选传入最优下标数组，O(n+m) |
| 大容量背包 | `SparseKnapsack<W,T>`、`mitm_knapsack` | 允许空选，可恢复物品下标。前沿最坏指数增长，折半法适合 n 较小 |
| 背包 | `Knapsack<T>(W, neg_inf)`、`weight_knapsack` | 前者显式处理恰好装满，后者按不同重量分组求至多容量 |
| 大预算 | `allocate_threshold` | 边际费用整数且不降，返回各项目分配量，不枚举所有单位 |
| 至多 k 个不交子段 | `segment_gains` | O(n log n) 同时返回所有 k 的最优值，允许空选 |

## 树形 DP 的接口选择

| 场景 | 入口 | 输入约定 |
|---|---|---|
| 父券限制子券，原价购买自由 | `coupon_knapsack` | 优惠额是减去的金额。返回每个购买件数的最低费用 |
| 每个点查询所有真后代 | `descendant_dp<T, Bag>` | 传入父数组和父先子后的排列。容器须能默认构造和交换，按不同次序插入得到的查询结果应一致 |
| 带权删点与断边 | `terminal_cut` | 标记点不可删。边价和点价小于零表示禁止，零表示免费 |
| 同一棵树多次给定关键点 | `virtual_separator` | 先对 cp_graph 的 HLD 调用 `work()`。每次查询仅允许删除非关键点，每点代价为 1 |

`coupon_knapsack`、`terminal_cut` 和 `diameter_cuts` 约定根为 0，父编号小于子编号。任意编号的树可参考 CF 1499F 的 DFS 序转换。组合器从固定版本的 `graph/tree/hld` 中提取自包含的 `CPG_HLD` 部分，支持 C++17。

## 跨库组合

[模板组合器](https://darrenhp.github.io/algo-cp/dp/#code)支持 65 份本地头文件和 47 份外部组件。外部模块按需从 GitHub Raw 读取，版本固定在 [web/shared.js](web/shared.js) 列出的 Git 提交。本地 ZIP 只含 cp_dp 的独立实现。外部代码保留原命名空间和许可说明，其中 cp_game 的取分游戏接口使用 `cpgame`。组合文件与同一批独立片段不要重复引入同一翻译单元。

下面三十道 CF、CSES 和 AtCoder 题的完整程序由模板和主函数组合生成，按题面格式从标准输入读入。网页选择题号即可查看样例并下载单文件。命令行也可以用 `node tools/combine.js --recipe cf1175g > main.cpp`。

| 可运行示例 | 命令行键 | 组合内容 |
|---|---|---|
| [AtCoder DP Q](https://darrenhp.github.io/algo-cp/dp/#code?recipe=dpq) | `dpq` | 带权 LIS 与双列遍历（C++23） |
| [CF 960F](https://darrenhp.github.io/algo-cp/dp/#code?recipe=cf960f) | `cf960f` | 按点压缩坐标与递增路径（C++20） |
| [CF 1661F](https://darrenhp.github.io/algo-cp/dp/#code?recipe=cf1661f) | `cf1661f` | 反向预算、整数凸性与阈值分配 |
| [CF 4D](https://darrenhp.github.io/algo-cp/dp/#code?recipe=cf4d) | `cf4d` | 二维偏序链、成员投影与视图（C++23） |
| [CF 311B](https://darrenhp.github.io/algo-cp/dp/#code?recipe=cf311b) | `cf311b` | 等待时间与分层凸包 |
| [CF 660F](https://darrenhp.github.io/algo-cp/dp/#code?recipe=cf660f) | `cf660f` | 加权子段与动态下包络 |
| [CF 1279F](https://darrenhp.github.io/algo-cp/dp/#code?recipe=cf1279f) | `cf1279f` | 等长窗口与 WQS |
| [CF 750E](https://darrenhp.github.io/algo-cp/dp/#code?recipe=cf750e) | `cf750e` | 进度自动机与区间删除（C++20） |
| [CF 1609E](https://darrenhp.github.io/algo-cp/dp/#code?recipe=cf1609e) | `cf1609e` | 禁用子序列与单点修改（C++20） |
| [CF 1252K](https://darrenhp.github.io/algo-cp/dp/#code?recipe=cf1252k) | `cf1252k` | 双变量线性操作与区间翻转（C++20） |
| [CF 718C](https://darrenhp.github.io/algo-cp/dp/#code?recipe=cf718c) | `cf718c` | 递推幂与区间向量和（C++20） |
| [CF 486E](https://darrenhp.github.io/algo-cp/dp/#code?recipe=cf486e) | `cf486e` | LIS 层内分类与必选位置 |
| [CF 650D](https://darrenhp.github.io/algo-cp/dp/#code?recipe=cf650d) | `cf650d` | 独立替换与双向扫描 |
| [CF 568E](https://darrenhp.github.io/algo-cp/dp/#code?recipe=cf568e) | `cf568e` | 有限库存填空与位压缩还原 |
| [CF 10D](https://darrenhp.github.io/algo-cp/dp/#code?recipe=cf10d) | `cf10d` | 最长公共上升子序列 |
| [CF 1525D](https://darrenhp.github.io/algo-cp/dp/#code?recipe=cf1525d) | `cf1525d` | 保序匹配与座位分配 |
| [CSES 2181](https://darrenhp.github.io/algo-cp/dp/#code?recipe=cs2181) | `cs2181` | 细长矩形骨牌覆盖 |
| [AtCoder DP U](https://darrenhp.github.io/algo-cp/dp/#code?recipe=dpu) | `dpu` | 子集配对贡献与最大收益划分 |
| [AtCoder DP O](https://darrenhp.github.io/algo-cp/dp/#code?recipe=dpo) | `dpo` | Gray 码、Ryser 容斥与模整数 |
| [CF 713C](https://darrenhp.github.io/algo-cp/dp/#code?recipe=cf713c) | `cf713c` | 严格递增序列与绝对误差拟合 |
| [ABC 032 D](https://darrenhp.github.io/algo-cp/dp/#code?recipe=abc032d) | `abc032d` | 折半、容量与价值三种背包 |
| [CF 815C](https://darrenhp.github.io/algo-cp/dp/#code?recipe=cf815c) | `cf815c` | 原价购买与树上优惠券 |
| [CF 932F](https://darrenhp.github.io/algo-cp/dp/#code?recipe=cf932f) | `cf932f` | 真后代转移、重链剖分与动态凸包 |
| [CF 613D](https://darrenhp.github.io/algo-cp/dp/#code?recipe=cf613d) | `cf613d` | 虚树与关键点分离 |
| [CF 1499F](https://darrenhp.github.io/algo-cp/dp/#code?recipe=cf1499f) | `cf1499f` | DFS 序、森林直径与模整数 |
| [CF 1175G](https://darrenhp.github.io/algo-cp/dp/#code?recipe=cf1175g) | `cf1175g` | 单调栈与两轮离线凸包 |
| [CF 868F](https://darrenhp.github.io/algo-cp/dp/#code?recipe=cf868f) | `cf868f` | 移动窗口与相等对数 |
| [CF 833B](https://darrenhp.github.io/algo-cp/dp/#code?recipe=cf833b) | `cf833b` | 不同数与最大化比较器 |
| [CF 1527E](https://darrenhp.github.io/algo-cp/dp/#code?recipe=cf1527e) | `cf1527e` | 同值相邻间距与分治 |
| [CF 321E](https://darrenhp.github.io/algo-cp/dp/#code?recipe=cf321e) | `cf321e` | 二维前缀和与 SMAWK |
| [石子合并](https://darrenhp.github.io/algo-cp/dp/#code?recipe=merge) | `merge` | 三次方区间 DP、Knuth 与 Hu–Tucker |
| [网格覆盖与回路](https://darrenhp.github.io/algo-cp/dp/#code?recipe=frontier) | `frontier` | 轮廓线、指定端点路径、单回路与模整数 |
| [数位区间](https://darrenhp.github.io/algo-cp/dp/#code?recipe=digits) | `digits` | 双边界数位 DP 统计数量与数值和 |
| [DP 套 DP](https://darrenhp.github.io/algo-cp/dp/#code?recipe=lcs) | `lcs` | LCS 状态分布与逐串核对 |
| [离线增删背包](https://darrenhp.github.io/algo-cp/dp/#code?recipe=offline) | `offline` | 分层快照与 cp_ds 时间线段树 |
| [斜率优化交叉验证](https://darrenhp.github.io/algo-cp/dp/#code?recipe=frog) | `frog` | 在线 Monge 与 cp_ds 单调凸包 |
| [多棵树的分组预算](https://darrenhp.github.io/algo-cp/dp/#code?recipe=forest) | `forest` | 分组背包与 cp_graph 树上连通背包 |
| [禁串计数](https://darrenhp.github.io/algo-cp/dp/#code?recipe=avoid) | `avoid` | cp_string AC 自动机与 cp_comb 线性递推 |
| [换根与模计数](https://darrenhp.github.io/algo-cp/dp/#code?recipe=reroot) | `reroot` | cp_graph 换根与 cp_comb 模整数 |

```sh
node tools/combine.js rollback_knapsack ds/time_segment_tree > bag.hpp
node tools/combine.js --recipe offline > offline.cpp
c++ -std=c++17 -O2 offline.cpp -o offline && ./offline
```

命令行优先通过 `git show` 读取同级仓库的指定提交，不读取未提交修改。可用 `CP_REPOS` 指定存放各仓库的父目录。本地缺少提交时自动请求 GitHub Raw，设置 `CP_OFFLINE=1` 可关闭网络回退。使用 Node.js 18+。

39 个组合示例中，CF 4D 和 AtCoder DP Q 使用 C++23，分别展示 `std::ranges::iota` 和 `std::views::zip`。CF 960F、750E、1609E、1252K、718C 使用 C++20，其余使用 C++17。以下六个外部模块使用 C++20 位运算接口，选择后组合器会自动提示编译标准。

- `ds/doubling`、`ds/dynamic_bitset`、`ds/fenwick_monoid`、`ds/lazy_segtree`、`ds/segtree`
- `graph/tree/long_chain`

`tests/run.sh` 只运行本库测试。另运行 `node tests/integration/check.js` 可以编译并执行 39 套组合示例，穷举等长窗口覆盖，核对带权 LIS、递增路径、随机分批运输、加权子段、离线背包、虚树分离与子树凸包结果，并用 C++17、C++20 和 C++23 分别编译对应的组合。

## 学习入口

[学习路线](https://darrenhp.github.io/algo-cp/dp/#road) · [训练题单](https://darrenhp.github.io/algo-cp/dp/#practice) · [分段实验](https://darrenhp.github.io/algo-cp/dp/#lab) · [保序回归实验](https://darrenhp.github.io/algo-cp/dp/#fit) · [WQS 实验](https://darrenhp.github.io/algo-cp/dp/#wqs) · [模板库](https://darrenhp.github.io/algo-cp/dp/#code) · [ZIP 下载](https://darrenhp.github.io/algo-cp/dp/cp-dp-snippets.zip)

- 序列、背包与划分见 lis、knapsack、partition。
- 决策单调性见 monotone_minima、knuth、smawk、online_monge。
- 离散凸优化见 aliens、convex_convolution、allocation、unimodal。
- 保序回归见 isotonic 与 isotonic_l1，平方距离变换见 squared_distance，带权区间调度见 weighted_intervals。

训练题单默认按 Codeforces 官方题目评分显示，题名直接打开原题。切换「全平台」按专题建议难度浏览。做题进度与知识点掌握记录分开保存在浏览器。

讲解与例子维护在 web/data.js 和 web/training.js，追加条目可保留原有数字链接。运行 `python3 tools/ratings.py` 从 Codeforces API 更新 web/ratings.js 中的评分快照。

基础模板维护在 `snippets/`，带依赖的模板源码维护在 `modules/`。修改后运行 `python3 tools/build.py` 展开依赖并重建模板与例题两个 ZIP。生成的独立头文件保留模块级保护宏，可交叉包含。发布使用 gh-pages 分支根目录，通过测试后运行 `git push origin main main:gh-pages` 同步两个分支。

## 阅读布局与浏览器检查

大屏按浏览器的 CSS 视口宽度选择与 [cp_graph](https://darrenhp.github.io/algo-cp/graph/) 一致的缩放档位。宽度至少 1550px 且高度至少 740px 时，本地模板和程序的推导、源码分栏显示，正文随页面滚动，源码区可独立滚动。手机和较窄的桌面窗口使用单栏。

启动本地静态服务器后，使用安装了 Playwright 和 Chromium 的 Node.js 环境运行 `node tests/browser.cjs http://127.0.0.1:8000/`。覆盖手机、笔记本、4K 和 5K，包含 2560×1440 两倍像素密度。

## 持续验证

[原 Verify CP DP 配置](.github/workflows/verify.yml) 包含以下检查项目，涉及 GCC、Clang、跨库组合与浏览器布局。扩展对拍比较 WQS 路径、SMAWK、分治、段长乘最大值、不交子段和与相邻合并。下面从种子 123 开始跑 60 秒，第二个参数省略时只复现单个种子。

```sh
clang++ -std=c++17 -O1 -g -Isnippets -fsanitize=address,undefined -fno-sanitize-recover=all tests/stress/differential.cpp -o /tmp/check-dp
/tmp/check-dp 123 60
```

将上面的源文件换成 `tests/stress/allocation.cpp` 可对拍正向与反向预算分配、凸卷积和最左切点。换成 `tests/stress/sequences.cpp` 可以验证 LIS 路径与有序匹配。第一个参数为起始种子，第二个为运行秒数。

## 盲练与复习

[训练题单](https://darrenhp.github.io/algo-cp/dp/#practice) 默认隐藏算法标签。按评分、平台或状态筛选后，点击「随机抽题」从当前结果中选题。盲练时点击「提示」先看状态线索，之后逐步查看算法、转移和边界，也可以直接打开完整讲解。

「待复习」包含看提示完成、看题解完成和待重做。「已做」保留旧版二值记录，不计入独立完成。进度保存在当前浏览器。导出 JSON 包含题目状态和已掌握的笔记，导入仅补充本机缺少的记录，冲突时保留本机状态。

插头 DP 的快速检查可使用 `clang++ -std=c++17 -O2 -Isnippets tests/stress/grids.cpp -o /tmp/check-grid`。不传参数时检查到 3×4 的所有障碍布局和端点组合。传入起始种子与秒数可延长检查，种子 0 至 1048575 对应 4×5 全部布局，之后比较随机网格路径、骨牌覆盖、单回路与矩阵积和式。
