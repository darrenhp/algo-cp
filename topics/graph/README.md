# CP Graph · cp_graph

面向 Codeforces 2100 → 3000 训练的 GNU C++23 图论模板库。当前有 103 个公开模板，覆盖 8 个专题。

- **[在线网站](https://darrenhp.github.io/algo-cp/graph/)**　[训练路线](https://darrenhp.github.io/algo-cp/graph/#road) · [下载最新版](https://darrenhp.github.io/algo-cp/templates.zip)
- **[专题工具](https://darrenhp.github.io/algo-cp/#/extra/graph)**　按 `Ctrl/⌘ K` 或 `/` 搜索，支持 `CF786B`、`cp::HLD::rooted_subtree()` 或 `染色数 2800` 等组合查询。可按 CF 参考分段筛选、复制、下载、收藏和训练打卡。收藏与进度只存在当前浏览器，移动文件后可能需要重新记录。
- **[算法清单与训练路线](ROADMAP.md)**　从 800 到 3500 的专题索引。清单也列出尚未实现的方向，实际可用代码见 [snippets](../../include/graph/)。
- **[测试](tests/random.cpp)**　示例取自网站目录，另有固定种子的随机对拍。

## 网站阅读方式

- [算法库](https://darrenhp.github.io/algo-cp/graph/) 按专题分组。[动态树](https://darrenhp.github.io/algo-cp/graph/#map/8) 示例展示同专题目录、推导、边界条件、建模建议和代码面板。点击文件名切换到完整源码。
- [模板库](https://darrenhp.github.io/algo-cp/graph/#templates) 可以直接复制。[训练题单](https://darrenhp.github.io/algo-cp/graph/#road) 支持按掌握情况筛选。题目链接用于练习相关技巧，部分要求额外建模、恢复方案或修改输入输出。
- 详情页同时支持位置编号和文件名，例如 `#map/8` 与 `#link_cut`。长期分享推荐使用文件名。页面沿用 [CP String](https://darrenhp.github.io/algo-cp/string/#map/8) 的三栏布局，在 5K 超宽屏放大控件，窄屏可用“代码示例”跳转。

## 快速上手

模板页的“复制可运行示例”会同时复制源码和带断言的 main，可直接编译运行。提交题目时需自行添加输入输出逻辑。

将需要的头文件完整粘贴到 main 前，或从仓库根目录包含对应文件。使用 `-std=gnu++23` 或 `-std=c++23` 编译。部分模板使用 `std::ranges::iota`、`std::ranges::contains` 和 `std::views::zip`，需要标准库也支持这些接口。如果评测环境只提供 C++20，可以使用 [v0.22.0](https://github.com/darrenhp/algo-cp/tree/b74f97cfe93794327ae026b68cd3a6bf0115693e)。

```cpp
#include "graph/core/graph.hpp"
#include "graph/tree/hld.hpp"
int main() {
    cp::Graph g(4);
    g.add(0, 1, 3);       // 无向边
    g.arc(1, 2, 5);       // 有向边
    auto p = g.dijkstra(0);
    assert(p.dist[2] == 8 && p.path(3).empty());

    cp::TreeSum t(3);     // 传入第二个参数 true 可切到边权模式
    t.add(0, 1);
    t.add(1, 2);
    t.work();
    t.apply_path(0, 2, 4);
    assert(t.prod_subtree(1) == 8);
}
```

- 所有模板统一放在 `cp` 命名空间。默认从 0 编号，区间左闭右开。树模板要求非空连通树，先建边再预处理。手动处理 1-based 输入时在读入处减一，read_tree 默认已转换。
- `Graph` 提供统一边编号、邻接遍历、BFS、0-1 BFS、多源 Dijkstra、路径还原、拓扑排序和 Kruskal。专用结构保留自己的边类型和 API，使用时可直接复制模板页示例。
- `HLD::path` 按 u 到 v 的顺序调用回调，第三个参数表示该段需反向读取。`TreeSum` 用双树状数组实现区间加和，无初值的 work 会将点权清零。非交换运算可直接使用 LazyHLD，支持方向敏感的聚合与懒标记。
- `Reroot::work` 用前后缀排除儿子，合并运算须满足结合律并提供单位元。`TreeDist` 已封装加权距离和，使用 set（兼容 setWeight）、add、work、ans。
- SCC、Lowlink、两种 Dinic、树直径和 RMQ LCA 已使用显式栈。其他递归算法仍需注意栈空间。注意最短路 INF、总容量、费用乘积以及矩阵运算的整数范围。

## 一份源码，两种用法

- 平时修改 [图论源码](../../include/graph/)，在项目根目录用 `-Iinclude` 编译。共享实现位于 [detail](../../include/graph/detail/)。
- 比赛时从网页复制或使用 Compro，按相对路径引入依赖。
- 网站每页的“调用示例”列出一条经过编译的使用路径。入口和方法顺序来自 [api.txt](web/api.txt)，示例源码来自 [catalog.txt](web/catalog.txt)。箭头表示这段示例中的调用顺序，按题意选取需要的操作即可。

### 一次建图，分别求解

```cpp
#include <graph/core/graph.hpp>
#include <graph/structure/strongly_connected_components.hpp>
#include <graph/flow/maxflow.hpp>
#include <graph/flow/maxflow_pushrelabel.hpp>
#include <graph/flow/scaling_dinic.hpp>

int main() {
    cp::Graph g(3);
    g.arc(0, 1, 7);
    g.arc(1, 2, 4);
    auto s = g.directed<cp::SCC>();
    int count = s.work();
    auto f = g.directed<cp::Dinic<>>();
    auto value = f.flow(0, 2);
    assert(count == 3 && value == 4);
}
```

`directed<T>()` 用于纯有向图，`undirected<T>()` 用于纯无向图。目标需支持用点数构造，以及相应的 `arc` 或 `add`。转换按输入顺序重放每条边，保留重边和自环的输入顺序。目标只接受两个参数时忽略权值，接受三个参数时将边权传给第三个参数。注意目标的权值类型、容量范围和图结构前提。

每个目标对象独立持有数据，构造时间为建图代价，额外空间取决于目标类型。求流修改自己的残量网络。只求一次时可直接构造求解器来节省内存。把例子中的 `Dinic<>` 换成 `PushRelabel<>` 或 `DinicCapacityScaling<>` 即可复用同一段求最大流的代码。这三种实现共用限流、清空流量、取边和最小割接口。

### 模板审查与按需合并 · v0.19

在 Compro 中仍可分别插入 `include/graph/` 下的文件。若几份模板经常一起使用，可以按文件名生成一个独立头文件。组合器对依赖去重。第三方许可集中记录在根目录。

```sh
python3 tools/shared.py --bundle hld lazy_hld link_cut > tree_pack.hpp
python3 tools/audit.py
python3 tools/audit.py --tsv > graph_templates.tsv
```

网站详情页可查看独立模板行数，展开后可跳转到各依赖的模块源码。审查表按独立文件行数排序，列出入口、示例调用顺序、重用语句、模块行数、独立文件行数、字节数、依赖和题解验证状态。调用顺序来自网站示例，未穷举全部可用方法。

| 审查项 | v0.18 | v0.19 |
| --- | ---: | ---: |
| 拟阵交独立文件 | 654 行 | 251 行 |
| 颜色配额森林 | 709 行 | 304 行 |
| 二分图边染色 | 632 行 | 391 行 |
| 103 个独立文件合计 | 23,262 行 | 22,046 行 |
| 多测重跑示例 | 91 | 92 |

用上述命令按需合并多个模板。示例、随机测试和压力测试均使用根目录下的源码。

**调用与迁移**

- `Graph::undirected<T>()` 会在编译时拒绝仅支持有向边的 `Dominator`、`KShortestWalk`、`DifferenceConstraints`、`EulerCount<P>` 与 `EulerPath<true>`。这些模板原来的 `add` 仍只添加单向弧。纯有向图用 `directed<T>()`，需要双向弧时显式添加两个方向。
- `AuxiliaryTree::clear()` 保留原树与 LCA 预处理，O(n) 清空活跃点。换树调用 `reset(adj,root)`。建树和图割的翻转约束染色改为迭代遍历。
- `GraphCut<>` 是 `SubmodularOptimizationViaGraphCut<>` 的短名。`penalize_same(u,v,w)` 对相同取值收费，`penalize_different(u,v,w)` 对不同取值收费。求解后先检查 `solved`。
- `BipartiteEdgeColoring::colors()` 返回每条输入边的颜色，`work()` 仍返回颜色分组。原内部辅助类 `ColoringEulerTrail` 已移除。闭合回路分解请直接包含 `structure/eulerian_trail.hpp` 并使用 `EulerianTrail<false>`。
- 拟阵交直接比较费用和路径长度，整数费用用 128 位累计。显式交换图依然适合小规模。使用最短路或二分图覆盖的代码请显式包含各自模板，两者已从拟阵交与边染色的依赖中移除。

[专项验证](tests/design.cpp) 对照静态虚树与动态激活序列、枚举布尔代价、检查极端权值，并在 20 万点长链上验证动态虚树与图割约束。二分图边染色的完整题解会检查每条边的颜色及所有端点冲突。

### 平面图对偶、仙人掌独立集与树上卷积 · v0.18

```cpp
#include <graph/structure/planar_dual.hpp>
#include <graph/structure/cactus.hpp>
#include <graph/tree/tree_convolution.hpp>

int main() {
    cp::PlanarDual g(3);
    g.add(0, 1, 2);
    g.add(1, 2, 3);
    g.add(2, 0, 4);
    if (!g.embed({{0, 0}, {1, 0}, {0, 1}})) return 1;
    auto cut = g.min_cut(0, 2);
    assert(cut && cut->cost == 6 && cut->ids.size() == 2);

    cp::Cactus c(4);
    c.add(0, 1);
    c.add(1, 2);
    c.add(2, 0);
    c.add(1, 3);
    if (!c.work()) return 1;
    auto best = c.independent_set({2, 6, 3, 5});
    assert(best.weight == 8 && best.vertices.size() == 2);

    cp::TreeConvolution t(3);
    t.add(0, 1);
    t.add(1, 2);
    auto a = t.work({1, 2, 4}, {0, 1, 3});
    assert((a == std::vector<int>{14, 5, 5}));
}
```

**平面图**要求连通、无向、无自环、非负容量。已知嵌入时，传给 `work(order)` 的每行是该点逆时针排列的入射边号，可以处理平行边。也可用 `embed(points)` 传入无交叉直线绘图的 int 坐标，要求同点出发的射线方向互异，调用方负责保证没有边相交或穿过其他顶点。两种入口都会检查连通性和欧拉公式。

- `faces()` 包含外面，`sides(id)` 按输入方向返回左右面号，桥的两侧相同。`boundary(f)` 按遍历顺序返回边号，桥会出现两次。
- `min_cut(s,t)` 要求两个不同顶点。若它们在当前嵌入下不共面，返回空 optional。同面时返回割值和原图边号，割值须能用 long long 表示。每次调用重新拆面和求最短路，耗时 O((n+m) log(m+2))。

**仙人掌独立集**用点权数组，允许负数和空集。建图时的边权只影响距离。一次 `work()` 后可更换点权重复调用 `independent_set`，每次 O(n+m)。方案按原顶点编号返回，总权值须在 long long 范围内。

**树上距离卷积**用 `value[v]` 乘 `kernel[dist(u,v)]`，对所有 v 求和，按顶点 u 返回模 998244353 的结果。上例中点 0 的结果为 1×0 + 2×1 + 4×3 = 14。核缺失的项视为零，核为空时返回全零。非空无权树至多 2²² 个点，时间 O(n log² n)，额外空间 O(n)。与精确计数的 `DistanceHistogram` 共享[重心分组和 NTT](../../include/graph/detail/distance_split.hpp)。

[专项测试](tests/dual_tree.cpp) 对照所有源汇划分、独立集枚举和逐点 BFS，另检查删边后是否断开、平行边的嵌入顺序和长链栈安全。

### 多条路线与单边故障 · v0.17

| 题目要求 | 模板 | 输入和边界 |
| --- | --- | --- |
| 允许经过同一点多次 | `KShortestWalk` | 有向图，使用 `arc`，旧接口 `add` 仍表示有向边。长度小于 LLONG_MAX/4 |
| 顶点不能重复 | `KShortestPath` | `arc` 加有向边，`add` 加无向边。长度小于 LLONG_MAX。Yen 最多跑 O(kn) 次 Dijkstra，适合小图 |
| 逐条删除一条边后重新求最短路 | `ReplacementPaths` | 无向图，使用 `add`。每次只删除指定边，LLONG_MAX 表示不可达，有限答案须小于该值 |

三者均要求非负边权。两个 K 短路模板用 `work(s,t,k)` 获取长度数组，用 `index(s,t,k)` 获取独立快照。按边号序列区分路线，等长时不保证字典序。排名从 0 开始，先检查 `dist.size()`，不足 k 条时只返回实际存在的路线。起终点相同且 k 为正时，空路径排在第一位。

```cpp
#include <graph/paths/k_shortest_path.hpp>
#include <graph/paths/k_shortest_walk.hpp>
#include <graph/paths/replacement_paths.hpp>

int main() {
    cp::KShortestWalk w(3);
    w.arc(0, 1, 2);
    w.arc(1, 1, 3);
    w.arc(1, 2, 1);
    auto a = w.index(0, 2, 4);
    assert(a[1] == 6 && (a.edge_path(1) == std::vector<int>{0, 1, 2}));

    cp::KShortestPath p(3);
    p.add(1, 0, 2);
    p.arc(1, 2, 1);
    p.arc(0, 2, 5);
    auto b = p.index(0, 2, 4);
    assert(b.dist.size() == 2 && (b.path(0) == std::vector<int>{0, 1, 2}));

    cp::ReplacementPaths g(3);
    int id = g.add(0, 2, 1);
    g.add(0, 1, 2);
    g.add(1, 2, 3);
    auto r = g.work(0, 2);
    assert(r.original == 1 && r.reachable(id) && r[id] == 5);
    assert((r.edge_path(id) == std::vector<int>{1, 2}));
}
```

- 已有 `cp::Graph` 可用 `g.undirected<cp::ReplacementPaths>()`，保留输入编号。两次 Dijkstra 后扫描绕行区间，总时间 O((n+m) log(m+2))，空间 O(n+m)。按删除边号查距离 O(1)，还原时间与输出长度成正比。不可达时点、边序列均为空。
- Eppstein 的 `index` 只保存最短路树和每条结果的最后一次偏离，按需展开路线。Yen 的旧接口 `cp::k_shortest_path(g,s,t,k)` 继续接受 `AdjGraph<T>`，返回长度与边序列的配对。
- [路径专项对拍](tests/path_enumeration.cpp) 枚举简单路径、用多次出堆法核对游走，并用逐边删除后的最短路核对距离与绕行方案。

### 结构查询、森林与路径计数 · v0.16

```cpp
#include <graph/structure/cactus.hpp>
#include <graph/structure/dominator.hpp>
#include <graph/optimization/color_forest.hpp>
#include <graph/optimization/matrix_tree.hpp>

int main() {
    cp::Cactus g(4);
    g.add(0, 1, 4);
    g.add(1, 2, 2);
    g.add(2, 0, 1);
    g.add(1, 3, 5);
    if (!g.work()) return 1;
    assert(g.dist(0, 3) == 8 && g.cycles(0, 3) == 1);

    cp::Dominator d(4);
    d.arc(0, 1);
    d.arc(1, 2);
    auto idx = d.index(0);
    assert(idx.dominates(1, 2) && idx.mandatory(3).empty());

    cp::MatrixTree<> t(3);
    t.arc(1, 0, 2);
    t.arc(2, 0, 3);
    t.arc(2, 1, 5);
    assert(t.work(0) == 16 && t.forest({0, 1}) == 8);

    cp::ColorForest f(3, 2);
    f.add(0, 1, 0, 1);
    f.add(1, 2, 0, 2);
    f.add(0, 2, 1, 5);
    auto r = f.work();
    assert(r.components == 1 && r.cost == 6);
}
```

- `Cactus` 要求非负边权，拒绝自环、不连通和一边多环。两条平行边可构成二元环。建树 O(n+m)，查询 O(log n)。经过 k 个环时有 2 的 k 次幂条按边区分的简单路径，其中最短的可能只有一条。
- `Dominator::work(root)` 仍返回直接支配点。需要反复查询时用 `index(root)` 建快照，O(1) 判断支配，按从根到终点的顺序列举必经点，包含两端。修改原图后重新建索引。
- `MatrixTree` 的 `add` 表示无向边，`arc` 表示有向边，沿弧走向根。每棵树的贡献为边权之积。`forest(roots)` 指定互异的根，每个分量恰有一个根。
- `EulerCount::trail(s,t)` 按有向边的编号序列计数。闭合时首边自由，固定首边用 `work(s)`。`LGV::matrix(from,to)` 返回路径数矩阵，`work` 返回带符号的行列式。三个计数模板共用[素数模行列式](../../include/graph/detail/determinant.hpp)。
- `ColorForest(n,c)` 默认每种颜色最多选一条边。`set_limit(color,k)` 修改上限。先最大化边数，再最小化费用，`ids` 保存输入编号。显式交换图最坏需要 O(m²) 空间，有负权时用 Bellman–Ford，适合小规模建模。

[专项对拍](tests/counting.cpp) 用枚举简单路径、选边子集和欧拉边序列核验结果，另用 20 万点长链检查仙人掌建树。

### 线性指派与前 k 优枚举

单次求解只需 [linear_sum_assignment.hpp](../../include/graph/matching/linear_sum_assignment.hpp)。最小费用和最大收益均接受完整矩形矩阵，覆盖较小侧。返回的 `mate[i]` 始终按原行号索引，值为匹配的列号或 -1。两组对偶变量分别按原行、原列排列。

```cpp
std::vector<std::vector<long long>> a = {{1, 2, 3}, {2, 3, 1}};
auto [cost, mate, f, g] = cp::assignment::solve(a);
auto best = cp::assignment::maximize(a);
assert(cost == 2 && best.opt == 6);
```

两个入口都支持显式传入 `(n, m, a)`，适用于行数为零但仍需指定列数的情形。时间 O(nm min(n,m))，额外空间 O(n+m)。最小化时每条边满足 `f[i] + g[j] <= a[i][j]`，最大化时不等号反向。整数中间量拓宽到 128 位，答案和对偶变量仍需在输入类型范围内。

需要取多个方案时改用 [k_best_assignment.hpp](../../include/graph/matching/k_best_assignment.hpp)。它已包含单次指派。旧的 `cp::best_assignments<T>(n, m, a, inf)` 也移到这个头文件。矩阵默认完整，旧参数 `inf` 仅为保留构造方式，传入的矩阵元素均作为真实费用。

```cpp
cp::KBestAssignment q(a);
while (!q.finished()) {
    auto r = q.yield();
    // r.opt 按非降序输出，同费用的不同方案分别返回
}
```

较小侧有 r 个点，较大侧有 c 个点。每次出堆后按首个变化的行分支，每个分支只修复一条匹配。一次 `yield()` 最坏 O(r c² + r log Q)，Q 为候选队列长度。后续方案的对偶变量属于各自的约束子问题。方案总数可能达到阶乘级，实战中取够 k 个就停止。[枚举对拍](tests/assignment.cpp) 同时检查横向、纵向、空矩阵和多解。

### 带权二分图匹配

稠密图使用 `cp::KM km(n, m)`，稀疏图使用 `cp::WeightedBipartiteMatching g(n, m)`。左右点分别从 0 编号。负权、零权和重边都可以直接加入，缺边不调用 `add`。两种模板都支持加边后重算和 `reset(n, m)`。

| 目标 | KM | 稀疏带权匹配 | 返回规则 |
| --- | --- | --- | --- |
| 只最大化总权 | `km.max_weight()` | `g.work()` | 允许空匹配。KM 不输出非正权边 |
| 方阵完美匹配，矩形覆盖较小侧 | `km.perfect()` 或旧接口 `km.work()` | `g.work(std::min(n, m))` | 无解返回 `std::nullopt` |
| 先最大化匹配数，再最大化总权 | `km.max_cardinality()` | `g.max_cardinality()` | 可能必须选负权边 |
| 恰好选 k 条边 | — | `g.work(k)` | 无解返回 `std::nullopt` |
| 求每个匹配数的最大总权 | — | `g.weights()` | 下标从 0 到最大可行匹配数 |

```cpp
#include <graph/matching/kuhn_munkres.hpp>

int main() {
    cp::KM km(2); // 等价于 cp::KuhnMunkres km(2, 2)
    km.add(0, 0, 10);
    auto a = km.max_weight();
    assert(a.weight == 10 && a.match_l[1] == -1);
    assert(!km.perfect()); // 右点 1 无邻居，不可直接调用 value()

    km.add(1, 1, -5);
    auto b = km.perfect();
    assert(b && b->weight == 5);
    auto c = km.max_cardinality();
    assert(c.size() == 2 && c.weight == 5);
    assert(km.max_weight().weight == 10); // 允许少选时仍然只取第一条边
}
```

结果中的 `weight` 是原始总权，`size()` 是匹配数，`ids` 是从 0 开始的原边编号。`match_l[u]` 和 `match_r[v]` 存对侧点号，未配对为 -1。题目要求从 1 编号、未匹配输出 0 时，直接输出 `match_l[u] + 1`。权值和返回的总权用 long long，中间计算用 128 位整数。总权超出 long long 范围时抛出 `std::overflow_error`。

KM 始终保留每对点之间权值最大的真实边，同权取最早加入的边。允许少选时，内部用零分补齐矩阵，输出时清除虚拟配对。`max_cardinality()` 给每条真实边加上 `min(n,m) × 2⁶⁴` 的奖励，足以让匹配数优先于一切权值差。顶标满足 `lx[u] + ly[v] >= w + bonus`，匹配边取等。其余模式的 `bonus` 为 0。

[穷举测试](tests/edge_quota.cpp) 的 `--exhaustive` 模式覆盖全部 19,683 种 3 × 3 输入，每个位置可缺边、权值为 −1 或权值为 2。测试逐项核对三种目标的最优值、双向配对、原边编号和顶标。

[洛谷 P6577](https://www.luogu.com.cn/problem/P6577) 按右侧点号输出匹配，见 [KM 题解](tests/solutions/kuhn_munkres.cpp)。[AtCoder ABC247 G](https://atcoder.jp/contests/abc247/tasks/abc247_g) 要求每个可行人数的答案，见 [稀疏带权匹配题解](tests/solutions/weighted_bipartite_matching.cpp)。

### 指定流量、配额匹配和边权动态树 · v0.15

| 目标 | 调用 | 结果 |
| --- | --- | --- |
| 无源汇上下界循环流 | `g.feasible()` | 返回 bool，成功后可读各弧流量 |
| 上下界非负流值范围 | `g.min_flow(s,t)` 和 `g.flow(s,t)` | 分别从头求最小值、最大值，无解返回 −1 |
| 指定上下界流量 | `g.exact(s,t,k)` | 返回 bool，成功后用 `g.get_edge(i).flow` 读取方案 |
| 无负环最小费用流 | `CostFlow<>::exact(s,t,k)` | 从零求解，返回 {是否可行, 费用}，无解清空流量。原有 `flow` 仍会继续增广 |
| 带供需、上下界和费用 | `BFlow<>::exact(s,t,k)` | 本次在原有供需上额外运输 k，返回 {是否可行, 费用}。成功后用 `f[i]` 还原 |

每次重新求解都会覆盖上一次的方案。需要同时保留多个方案时，先复制 `edges()` 或 `f`。上下界流的容量类型应为有符号整数，累计下界收支和总需求也需在类型范围内。

```cpp
#include <graph/matching/quota_matching.hpp>
#include <graph/dynamic/edge_link_cut.hpp>

int main() {
    cp::QuotaMatching g(1, 2);
    g.set_left(0, 1, 2);
    g.add(0, 0, 4);
    g.add(0, 1, -3);
    auto a = g.work();  // 满足配额，最小化总费用
    auto b = g.work(2); // 额外要求恰选 2 条
    assert(a && a->cost == -3 && a->ids.front() == 1);
    assert(b && b->cost == 1);

    cp::EdgeLinkCut<cp::RangeAddMax> t(3);
    int e = t.link(0, 1, -7);
    t.link(1, 2, -3);
    t.apply_path(0, 2, 1);
    assert(t.prod_path(2, 0) == -2);
    t.cut(e);
    assert(!t.same(0, 2));
}
```

- 配额匹配两侧分别从 0 编号，每点默认选 0 到 1 条边。每条报价最多选一次，重边有独立编号。费用都为正时，仅给上限可能得到空集。
- 边权动态树的 `link` 成功时从 0 开始编号，成环返回 −1。编号 0 有效，请用 `id >= 0` 判断。删边后直到 reset 都不会复用旧号。路径操作前保证两点连通。`dist` 按边计数，`jump` 返回原顶点，`prod_path` 只聚合边权。
- [专项测试](tests/edge_quota.cpp) 枚举所有候选边子集，并对照朴素森林检查连边、断边、修改和查询。

### 直接求割集与项目收益 · v0.14

```cpp
#include <graph/flow/vertex_cut.hpp>
#include <graph/flow/weighted_bipartite_cover.hpp>

int main() {
    cp::VertexCut g(4);
    g.add(0, 1);
    g.arc(1, 2);
    g.arc(2, 3);
    auto cut = g.work(0, 3, {0, 7, 2, 0});
    assert(cut && cut->cost == 2 && cut->vertices.front() == 2);

    cp::WeightedBipartiteCover b(1, 2);
    b.add(0, 0);
    b.add(0, 1);
    auto r = b.work({8}, {3, 2});
    assert(r.cost == 5 && r.independent.first.front() == 0);

    cp::MaxClosure c(2);
    c.set(0, -3);
    c.set(1, -2);
    int id = c.project(9, {0, 1});
    auto [profit, picked] = c.work();
    assert(profit == 4 && picked.back() == id);
}
```

- `VertexCut` 默认删点费用为 1，支持 `set(u,w)`。源汇不能删，存在直达边时返回 `std::nullopt`。已经断开时最小费用为 0。零费用点也可能出现在方案里。
- `WeightedBipartiteCover` 的两侧分别从 0 编号。点覆盖 `cover` 与独立集 `independent` 互补，两者均按左右部返回一对数组。
- 以上两个模型要求费用非负。`MaxClosure` 接受有符号权值，`project` 创建收益点并登记全部依赖，返回的新编号可继续作为依赖。三个模型内部使用 128 位容量，返回的各项权值需落在 long long 范围内。

[专项对拍](tests/models.cpp) 枚举小图的删除集合与覆盖集合，同时核对最优值和方案。树上操作则对照朴素数组逐步检查。

### 从原图直接做缩点、可达性和布尔约束 · v0.13

```cpp
#include <graph/core/graph.hpp>
#include <graph/structure/two_sat.hpp>

int main() {
    cp::Graph g(4);
    g.arc(0, 1);
    g.arc(1, 0);
    g.arc(0, 2);
    g.arc(1, 2);
    g.arc(2, 3);
    auto s = g.scc();
    auto dp = s.sum(std::vector<int>{3, 5, 2, 4});
    auto weight = dp;
    for (int u = 0; u < s.count(); ++u)
        for (int v : s.dag()[u]) dp[v] = std::max(dp[v], dp[u] + weight[v]);
    assert(dp[s[3]] == 14 && s.dag()[s[0]].size() == 1);
    auto ok = s.reachable({{0, 3}, {3, 0}, {0, 1}});
    assert(ok[0] && !ok[1] && ok[2]);

    cp::TwoSat sat(4);
    sat.at_most_one({0, 1, 2});
    sat.force(1);
    sat.imply(1, true, 3, false);
    bool feasible = sat.work();
    assert(feasible && sat.solution[1] && !sat.solution[3]);
}
```

- 只需分量编号时，使用 `cp::SCC g(n)`、`g.read_arcs(m)`、`g.work()`，再读 `g[u]`。默认输入为从 1 编号的无权有向边。已建好 SCC 的代码可用 `g.condense()` 复用编号。
- `Graph::scc()` 直接扫描现有邻接表，保留一份反向邻接表用于第二趟遍历。无向边按双向弧处理。返回的分组、编号和缩点图独立持有数据，原图加边后须重新求解。
- `s[u]` 用原点号取分量号，`groups()[c]` 取分量内原点。跨分量边从小号到大号，`sources()` 和 `sinks()` 返回分量号。`dag()` 丢弃自环、重数和边权。若需按原边累加容量，用 `s[u]` 和 `s[v]` 映射原边端点。
- `reachable(qs)` 接受原点号，按输入顺序返回 0 或 1。同分量直接判真，逆拓扑方向直接判假。剩余询问中不同起点与终点数的较小值为 d，只需 ⌈d/64⌉ 轮传播。确定无环的 AdjGraph 仍可用 `offline_dag_reachability`。
- `equal(x,y)` 要求两变量相等，`different(x,y)` 要求恰好一个为真。`at_most_one(vars)` 使用 O(k) 条蕴含边，按列表出现次数计数。无解时 `solution` 为空，`conflict` 是与自身否定同分量的原变量。使用 `cp::TwoSat` 时引入 `graph/structure/two_sat.hpp`。
- [组合测试](tests/condensation.cpp) 用传递闭包验证批量可达性和增量成环时刻，枚举匹配核对 DM 分块，枚举真值表核对约束，并测试 10 万个变量的互斥组。

### 一份边表做生成树分析 · v0.9

`solve_undirected<T>()` 直接把 Graph 的边表以常量引用传给下列算法，返回值独立持有结果。每次调用独立排序，单题只需包含要用的头文件。单独粘贴时也可用 `T g(n);`、`g.read_edges(m);`、`auto a = g.work();`。默认每行按 u、v、w 读入，从 1 编号，零基输入用 `read_edges(m,0)`。

| 题目需要 | 入口 | 图不连通时 |
| --- | --- | --- |
| 最小权与边号 | `g.mst()` | 最小生成森林 |
| 判断边必选、可选或不可选 | `MSTClassification` | 按最小生成森林分类 |
| 强制或禁止每条边、还原交换方案 | `MSTSensitivity` | 空 optional |
| 不同边集的次优树、严格次小树 | `SecondMST` | 空 optional |
| 最小生成树数量模素数 P | `MSTCount<P>` | 0 |

```cpp
#include <graph/core/graph.hpp>
#include <graph/optimization/mst_sensitivity.hpp>
#include <graph/optimization/mst_classification.hpp>
#include <graph/optimization/mst_count.hpp>
#include <graph/tree/hld.hpp>

int main() {
    cp::Graph g(3);
    g.add(0, 1, 1);
    g.add(1, 2, 2);
    g.add(0, 2, 2);
    auto a = g.solve_undirected<cp::MSTSensitivity>();
    assert(a && a->ban[0] == 4 && a->force[2] == 3);
    auto role = g.solve_undirected<cp::MSTClassification>();
    assert(role[0] == cp::MSTClassification::Required);
    assert(g.solve_undirected<cp::MSTCount<>>() == 2);
    auto t = g.subgraph(a->ids).edge_tree<cp::TreeSum>();
    assert(t.prod_path(0, 2) == 3);
}
```

- 相同权重按原边号升序选取。旧版依赖同权时具体选边顺序的代码需要留意。`subgraph(ids)` 保留所有点，新图边 j 对应原边 `ids[j]`。上例连通才可以接树剖。
- `force[i]` 与 `ban[i]` 均为可选的总权。自环无法强选，桥无法禁用。对基准树中的边 i，`partner[i]` 是禁用它时加入的边。对树外边 i，它是强制加入 i 时移除的边。无解记 −1。所有返回权值须在 long long 范围内。
- 分类和计数共享同权分批缩点。计数只对含环的同权连通块构造矩阵，块大小 k 的消元需要 O(k³) 时间、O(k²) 空间。模数必须为素数，计数为 0 也可能是模数整除。
- [生成树对拍](tests/spanning.cpp) 在 1600 组小图上枚举所有最大秩森林，检查逐边约束、交换后的完整边集、计数、分类、次小权值以及交给树剖后的边权。长链和星形压力测试额外加入一条非树边。

### 树上操作共用一份实现

[TreeRanges](../../include/graph/detail/tree_ranges.hpp) 负责定根、路径方向、边模式排除 LCA、子树边界和点编号映射。[TreeSum](../../include/graph/tree/hld.hpp) 用双树状数组，[LazyHLD](../../include/graph/tree/lazy_hld.hpp) 用双向聚合的懒标记线段树。下面的调用可在两种实现间切换。

```cpp
#include <graph/tree/hld.hpp>
#include <graph/tree/lazy_hld.hpp>

int main() {
    using Tree = cp::TreeSum; // 也可用 cp::LazyHLD<cp::RangeAddSum>
    Tree t(3);
    t.add(0, 1);
    t.add(1, 2);
    t.work({1, 2, 3});
    t.apply_path(0, 2, 4);
    t.set(1, 8);
    assert(t.prod_subtree(1) == 15 && t.get(0) == 5);
    assert(t.prod_subtree(1, 2) == 13); // 临时以 2 为根，子树包含 1 和 0
    t.apply_subtree(1, 2, 3);           // 给这两点各加 3
    assert(t.prod_subtree(1) == 18);    // 仍然按原根查询
    assert(t.lca(0, 1, 2) == 1);
}
```

`work(a,root)` 按原点序读取初值。边模式的根位置固定为单位元，禁止给根设边权。传入单个初值时用 `work({value})`，指定根时用 `work(root)`。[组合测试](tests/composition.cpp) 对照枚举割、朴素路径和子树，覆盖三种最大流、换根、单点覆盖、仿射标记合成和非交换路径拼接。

临时换根时，统一使用 `prod_subtree(u, root)`、`apply_subtree(u, root, tag)` 和 `lca(u, v, root)`。每次操作 O(log n)，原有剖分与定根保持不变。若 u 就是临时根，取整棵树。若 u 是临时根的真祖先，排除通往临时根的那棵儿子子树。其余情况取原子树。边模式仅保留两个端点都在子树里的边。

`HLD::rooted_subtree(u, root, callback, edges)` 按原 DFS 序回调至多两个非空区间 `[l, r)`。字符串等非交换聚合也按这个顺序拼接。[换根对拍](tests/tree_modes.cpp) 逐个枚举临时根，用重新定根的朴素父子关系核对结果。

### 共用路径操作预设 · v0.14

`cp::LazyHLD<Ops>` 和 `cp::PathLinkCut<Ops>` 共用下表。默认初值为 0，点值、极值和非模运算的中间结果需在 long long 范围内。

| 路径修改 | 求和 | 最小值 | 最大值 |
| --- | --- | --- | --- |
| 加 x | `RangeAddSum` | `RangeAddMin` | `RangeAddMax` |
| 赋值 x | `RangeAssignSum` | `RangeAssignMin` | `RangeAssignMax` |

模意义下求和用 `cp::RangeAffineSum<998244353>`。`t.apply_path(u,v,{a,b})` 把每个点的 x 改为 ax+b。赋值用 `{0,b}`，加法用 `{1,b}`。初值和负数标记自动取模。边模式的空路径返回聚合单位元，最大值为 LLONG_MIN，最小值为 LLONG_MAX。

### 同一棵树切换静态和动态实现

```cpp
#include <graph/core/graph.hpp>
#include <graph/tree/hld.hpp>
#include <graph/dynamic/link_cut.hpp>

int main() {
    cp::Graph g(3);
    g.add(0, 1, 7);
    g.add(1, 2, 9);
    std::vector<long long> a{1, 2, 3};
    auto t = g.tree<cp::TreeSum>(a); // 需要动态连边时换成 cp::LinkCut
    t.apply_path(0, 2, 4);
    assert(t.prod_path(0, 2) == 18);
    assert(t.dist(0, 2) == 2 && t.jump(2, 0, 1) == 1);
    auto e = g.edge_tree<cp::TreeSum>(2);
    assert(e.prod_path(0, 2) == 16);
}
```

`tree<T>(a,root)` 按点号装入初值，也适用于 `TreeDist` 和 `DynamicMWIS`。`edge_tree<T>(root)` 将原边权放到较深端点，支持 `TreeSum` 和 `LazyHLD<RangeAddSum>`。各对象独立，修改互不影响。

`LinkCut` 查路径前需保证连通。`work(a)` 线性替换全部点权，`work()` 清零，两者都保留连边。清空森林用 `reset(n)`。普通对象的 `get` 均摊 O(log n)，const 对象的只读查询最坏 O(n)。

### 动态树、换边与修改回放 · v0.12

所有公开类型和算法均在 `cp` 中，公共实现可在 `cp::detail` 中找到。旧版通过别名暴露的全局定义也已迁入。原来写 `cp::SCC`、`cp::Dinic<>` 或 `cp::LinkCut` 的代码不需要改动。直接使用全局 `DirectedGraphSCC`、`mf_graph`、`lowlink` 等名字的代码请改用 `cp::SCC`、`cp::Dinic`、`cp::Lowlink`。头文件在全局作用域粘贴一次即可，无需再手动包一层 namespace。

| 任务 | 模板和操作 | 限制 |
| --- | --- | --- |
| 在线加边、最小生成森林 | `IncrementalMST::add`、`cost`、`contains`、`max_edge` | 只加不删。自环和未入选的边照常编号，等权优先先加入的边 |
| 离线增删与判连通 | `ExpiryConnectivity(n,q)`，用 `add(l,r,u,v)` 记录生效区间 | 需要事先知道删除时刻。查询分量大小请用 `OfflineConnectivity` |
| 维护有方向的动态路径 | `PathLinkCut<Ops>`，与 `LazyHLD<Ops>` 共用操作定义 | `link` 后仍需保持森林，路径查询要求端点连通 |
| 静态树上穿插改值和路径询问 | `TreeMoUpdates<T>` 记录 `set` 和 `query`，最后 `run` | 离线处理。修改点值或边值，不能改变树形 |

```cpp
#include <graph/dynamic/incremental_mst.hpp>
#include <graph/dynamic/expiry_connectivity.hpp>
#include <graph/tree/tree_mo_updates.hpp>

int main() {
    cp::IncrementalMST f(3);
    int old = f.add(0, 1, 7);
    f.add(1, 2, 4);
    f.add(0, 2, 2);
    assert(!f.contains(old) && f.cost() == 6);

    cp::ExpiryConnectivity g(3, 4);
    g.add(0, 2, 0, 1);
    g.add(1, 4, 1, 2);
    g.work([](int time, const auto &d) { assert(d.same(0, 2) == (time == 1)); });

    cp::TreeMoUpdates<> t(2);
    t.add(0, 1);
    t.work();
    t.query(0, 1);
    t.set(0, 5);
    t.query(0, 1);
    int sum = 0;
    t.run({1, 2}, [&](int, int x) { sum += x; }, [&](int, int x) { sum -= x; },
          [&](int i) { assert(sum == (i ? 7 : 3)); });
}
```

- `LinkCut` 是 `PathLinkCut<RangeAddSum>` 的别名。自定义聚合至少提供 `S`、`identity()`、`merge(a,b)`。要支持懒标记，另提供 `F`、`apply(f,value,len)` 和 `compose(newer,older)`。标记须对正反两个方向的合并都可分配。内部节点的 lazy 现在是可选标记，请通过公开接口修改值。
- 两种生成森林共用路径换边逻辑。增量 MST 取路径最重边，按删除时刻维护的最大生成森林取路径最早到期的边。LCT 内部复用边节点，外部边号不变。`cost()` 的结果应在 long long 范围内。`ids()` 按输入顺序扫描，耗时 O(m)。
- 两个离线连通性模板的区间均为左闭右开，回调参数只在当前时刻有效。带修改莫队按原询问号回填，支持同一份初值重复回放。`clear_queries()` 保留树，清空修改和查询。边模式传入较深端点编号。
- [动态结构对拍](tests/dynamic_modes.cpp) 覆盖正反向路径拼接、覆盖标记、按原边号核对 Kruskal、对照可撤销并查集及改值前后的路径点集与边集。

### 长链剖分、树上莫队与边分治 · v0.11

三种模板支持 `read_tree()` 读无权树、`work(root)` 换根或重建，也可以直接从无向树 `g.tree<T>(root)` 构造。带权树使用 `EdgeDecomposition::add(u,v,w)` 或从 Graph 导入。长链和树上莫队只需要树的拓扑。

| 用途 | 入口 | 预处理与查询 |
| --- | --- | --- |
| 每棵子树中最常见的相对深度 | `t.dominant_depths()` | 建链和全树统计均为 O(n) |
| 大量 k 级祖先 | `t.up(u,k)` | 首次有效非零查询按需建表，O(n log n) 时间和空间，随后 O(1) |
| 静态路径上的频率、种类数 | `TreeMo::solve(h,qs,add,erase,answer)` | 复用现有 HLD，按原询问编号回填答案 |
| 统计满足条件的无序点对 | `t.for_each_split(visit)` | 遍历 O(n log n)，另计回调开销 |

```cpp
#include <graph/core/graph.hpp>
#include <graph/tree/long_chain.hpp>
#include <graph/tree/tree_mo.hpp>
#include <graph/tree/edge_decomposition.hpp>

int main() {
    cp::Graph g(4);
    g.add(0, 1, 2);
    g.add(1, 2, 3);
    g.add(1, 3, 5);
    auto t = g.tree<cp::LongChain>();
    assert(t.dominant_depths()[0] == 2 && t.up(3, 2) == 0);

    auto h = g.tree<cp::HLD>();
    cp::TreeMo::Queries qs{{2, 3}, {1, 1}};
    int active = 0;
    std::vector<int> ans(qs.size());
    cp::TreeMo::solve(h, qs, [&](int) { ++active; }, [&](int) { --active; },
                      [&](int i) { ans[i] = active; }, true);
    assert(ans[0] == 2 && ans[1] == 0 && active == 0);

    auto e = g.tree<cp::EdgeDecomposition>();
    long long total = 0;
    e.for_each_split([&](const auto &a, const auto &b) {
        for (auto x : a) total += x.dist * (long long)b.size();
        for (auto y : b) total += y.dist * (long long)a.size();
    });
    assert(total == 30);
}
```

- HLD 和 LongChain 共用 `subtree(u)`、`is_ancestor(u,v)` 和 `in/rev`。子树对应左闭右开区间。两者各自选择优先访问的儿子，跨对象传点时请使用原点号。
- 莫队的三个回调分别接收加入的点、移除的点和当前询问编号。初始集合应为空，结束时也会清空。最后一个参数默认为 false，统计路径上的点。传 true 时用较深端点代表边，根永不进入集合。同一棵树可以多次运行。
- 边分治两侧只包含原顶点。对左右两项 x、y，`x.dist + y.dist` 是带权路径长，`x.hops + y.hops` 是原树边数，两者都已计入切边。列表仅在回调期间有效。注意 long long 的累加范围。
- [随机对拍](tests/tree_modes.cpp) 对 400 棵随机树换根重建，检查全部点对的路径集合、跨边配对次数、负边权距离及子树统计。另用 20 万点链检查全部跳跃距离。

### 路径查询与统计 · v0.10

结果对象统一使用 `p[v]`、`p.reachable(v)`、`p.path(v)` 和 `p.edge_path(v)`。原来的 `p.dist[v]` 仍可使用。下表中的图均以 0 为第一个点号。

| 场景 | 调用 | 注意事项 |
| --- | --- | --- |
| 可达状态按需展开 | `h.dijkstra(s, expand)` | 非负权。可传多个起点 |
| 转移权值只有 0 或 1 | `h.bfs01(s, expand)` | 缺省边权为 1 |
| 公式给出点对代价 | `h.dense(s, cost)` | 无边返回 `h.INF`，O(n²) 时间、O(n) 空间 |
| 已有非负权 Graph | `cp::ShortestStats<>::solve(g,s)` | 直接读取邻接表，计数区分平行边 |
| 含负权有向图，多次查不同起点 | `auto j = g.directed<cp::Johnson>();` | 先检查 `j.work()`，加边后重新预处理 |

```cpp
#include <graph/core/graph.hpp>
#include <graph/paths/shortest_stats.hpp>
#include <graph/paths/johnson.hpp>

int main() {
    cp::Graph g(3);
    g.arc(0, 1, 0);
    g.arc(1, 1, 0);
    g.arc(1, 2, 5);
    auto a = cp::ShortestStats<>::solve(g, 0);
    assert(a.infinite[2] && a.min_edges[2] == 2);

    cp::ImplicitGraph h(4);
    auto p = h.bfs01(0, [](int u, auto emit) {
        if (u < 3) emit(u + 1, u % 2, u);
    });
    assert(p[3] == 1 && p.edge_path(3).size() == 3);

    g.arc(2, 0, -4);
    auto j = g.directed<cp::Johnson>();
    if (j.work()) assert(j.from(2)[1] == -4);
}
```

- 隐式图在点出队并确定距离时同步调用 `expand(u,emit)`，用 `emit(v,w,id)` 报告一条转移。省略 id 时对应的边号为 −1。普通图和隐式图的有限距离都需小于 INF。
- `ShortestStats<Mod>` 统计允许重复走点和边的最短走法。无穷多时 `ways` 和 `max_edges` 为 −1，仍能用 `path` 取边数最少的最短路。不可达时 `ways` 为 0、两种边数均为 −1。模意义的 0 也可能代表有解。
- Johnson 在全图检查负环。失败时 `negative_cycle()` 返回按行走顺序排列的原边号。成功后按需用 `from(s)`，或用 `each_row` 逐行消费临时结果，不要在回调结束后保留对该行的引用。距离为 `__int128`，输出前确认可达且值可表示。
- [对拍程序](tests/path_modes.cpp) 用 Floyd 核对距离，逐边验证负环和路径，以固定边数的 DP 检查零权环、计数和边数范围。

### 最短路还原与 v0.6 迁移

`Graph`、`ShortestPath<>`、`ShortestDAG` 和 `KShortestWalk` 共用 `read_arcs(m,weighted,base,in)`，默认从标准输入读带权有向边，起始编号为 1。内部点号和边号都从 0 开始。

- 非负权图用 `auto p = g.dijkstra_to(std::vector<int>{t1,t2});`。一次求所有点到最近终点的距离。`p.path(v)` 和 `p.edge_path(v)` 都从 v 沿原图方向走，空边序列需结合 `p.reachable(v)` 判断。
- `ShortestPath::work(s)` 现在返回 bool。返回 false 表示有可达负环，所有结果作废。`work(s,t)` 允许提前停止，仅查询 t。负权松弛的中间结果须在权值类型范围内，有限距离要小于 INF。
- `ShortestPath` 的 `tos` 元素改为 `Arc{to,id,w}`。还原方案优先使用 `path(v)`、`edge_path(v)`。一次 `add` 的两条反向弧共用输入边号，平行边各有独立编号。
- [路径对拍](tests/routes.cpp) 用 Floyd 核对距离，按原边号重算路径代价，枚举小图最短路核对必经点和必经边。树上操作在三种实现间交叉验证。

### 多测、重复求解与方案恢复

每页的“多测”使用该页示例中的参数。换题组时把示例规模换成新输入规模，重置后重新加边。树链剖分的点权或边权模式保持不变。部分页面的重置对象是算法的输入容器，例如离线 LCA 的 `AdjGraph`。纯函数直接传入下一组输入，构造即求解的算法换图时重新构造对象。

| 任务 | 推荐调用 | 状态与结果 |
| --- | --- | --- |
| 多组不同的图 | `reset(n)` | 清除旧图和结果。两侧独立编号的二分图使用 `reset(left,right)` |
| 普通最大流 | `flow(s,t,limit)` | 从现有残量网络继续增广，返回本次新增流量。省略 limit 时尽量跑满 |
| 重新跑同一组容量 | `clear_flow()` | 保留原边编号和容量，清零流量。换源汇也应先清零 |
| 还原最大流 | `get_edge(id)`、`edges()`、`min_cut(s)` | 按输入顺序读端点、容量和实际流量。只有跑满后残量可达集才是最小割源侧 |
| 最小费用流 | `CostFlow::flow(s,t,k)` | 返回本次新增流量与费用。支持 `clear_flow()`，重跑前需保证网络无负环 |
| 上下界最大流 | `BoundedFlow::flow(s,t)` | 每次按原约束完整重算。返回 −1 表示无非负可行流，成功后读取 `get_edge(i).flow` |
| 带供需的费用流 | `BFlow::work()` | 每次按原供需完整重算。成功后 `f[i]` 为第 i 条输入弧的真实流量，失败会清空旧方案 |
| 匹配方案 | `work()` 后 `pairs()` | 一般图和统一编号二分图按小编号在前输出。BipartiteFlow 的点对保持左右独立编号，`cover()` 保持独立编号，`min_vertex_cover()` 对右侧编号加左侧大小 |

三种普通最大流实现可以直接使用下面的调用流程。令 `limit` 为 2，先预留一次小流量，再求剩余流量，最后从原始容量重新计算。

```cpp
#include <graph/flow/maxflow.hpp>
int main() {
    cp::Dinic<> g(3);
    int id = g.arc(0, 1, 8);
    g.arc(1, 2, 5);
    auto first = g.flow(0, 2, 2);
    auto more = g.flow(0, 2);
    assert(first == 2 && more == 3);
    assert(g.get_edge(id).flow == 5 && g.min_cut(0)[1]);
    g.clear_flow();
    auto total = g.flow(0, 2);
    assert(total == first + more);
}
```

### 匹配与图分解 · v0.8

左右两侧各从 0 编号时用 `BipartiteFlow`。仅求大小用 `matching_size()`，输出匹配用 `work()`。两者都能在加边或删边后沿用剩余匹配。以下图中左点 0 和 1 都只能去右点 0。

```cpp
#include <graph/matching/bipartite_cover.hpp>

int main() {
    cp::BipartiteFlow g(3, 2);
    g.add(0, 0);
    g.add(1, 0);
    g.add(2, 1);
    auto [l, r] = g.cover();
    auto [x, y] = g.hall_witness();
    assert(l.size() + r.size() == 2);
    assert(x.size() == 2 && y.size() == 1);
}
```

`hall_witness()` 返回左点集 X 和它的完整邻居集 N(X)，大小差恰好是左侧未匹配点数。满左匹配时两个集合都为空。输入只给统一点号时用 `BipartiteMatching`，先检查 `work() != -1` 再取覆盖或独立集。两个入口与 `DAGPathCover` 共用非递归增广实现。旧代码若直接访问内部的 used、vv、alive 或 time_stamp，需要改用公开接口。

对静态图做一次 DFS 后，可以把结果用于多个查询。包含 `cp/structure/extended_block_cut_trees.hpp` 和 `cp/structure/failure_connectivity.hpp` 后即可运行下例。

```cpp
#include <graph/structure/extended_block_cut_trees.hpp>
#include <graph/structure/failure_connectivity.hpp>

int main() {
    cp::Lowlink g(3);
    int e = g.add(0, 1);
    g.add(0, 1);
    g.add(1, 2);
    auto bridges = g.bridge_forest();
    cp::BlockCutTree b(g);
    cp::FailureConnectivity f(std::move(g));
    assert(bridges.size() == 1 && b.is_articulation_point(1));
    assert(f.without_edge(0, 2, e) && !f.without_vertex(0, 2, 1));
}
```

构造时传入已完成的 Lowlink 会复用编号。传左值会复制整图，最后一次使用可传 `std::move(g)`。两种结构也支持 `Graph::undirected<T>()` 后调用 `work()`。圆方树忽略自环，孤立点配一个方点。方点顺序可能随版本变化，请用 `block_of[id]` 查全局编号。每次失效询问都基于原图，删除操作不累积。

[方案测试](tests/certificates.cpp) 穷举小规模二分图与 1024 张固定拓扑序的五点 DAG，检查最优值和具体方案。随机多重图逐个删点或删边后用 BFS 验证全部点对，另测 20 万点链上的圆方树和左右各 20 万点的长增广路。

### 从 v0.5 迁移

- `BipartiteMatching::work()` 每次返回完整最大匹配数。加边后会重新染色。带权一般图匹配也支持加边后重算。
- `EulerianTrail` 和树宽二分解保留输入。Lowlink 允许加边后重算，每个自环单独成块，重边按输入编号区分。
- `BFlow` 的供需和边约束与求解工作区分开保存。依赖旧内部字段的代码需要调整。容量缩放的 `arc` 现在也为自环分配编号，`BipartiteFlow::erase_edge` 返回是否删除成功。

### 从 v0.4 迁移

网站示例统一从 `cp::` 调用，普通无向边用 `add`，有向弧用 `arc`，批量预处理或求解用 `work`。流使用 `flow`，动态森林使用 `link/cut`，并查集使用 `unite`，纯函数保留算法名。区间建图、离线时间区间和二分图两侧的编号规则见对应页面。

保留了旧版多数公开调用名。依赖传递包含的代码需显式引入自己使用的头文件，例如使用 TreeSum 要包含 hld.hpp。TreeSum 和 LazyHLD 现为类型别名，以前直接访问内部数组、操作底层树状数组或前置声明这两个结构体的代码需要调整。TwoSat 的 `work()` 现在求可满足性，需要原始 SCC 数量时调用 `component_count()`。

## 接口选择与复用

| 使用场景 | 入口 | 约定 |
| --- | --- | --- |
| 通用加权图 | `cp::Graph` | `add` 无向，`arc` 有向。路径结果可调用 `reachable`、`path`、`edge_path` |
| 算法专用邻接表 | `cp::AdjGraph<T>` | 新增移植算法已内嵌此类型，支持 `add` 和 `arc`。边包含 `from/to/cost/idx`，不要与 `Graph::Arc` 混用 |
| 加法树链剖分 | `cp::TreeSum` | 双树状数组，线性建树，支持直接传入初值 |
| 泛型树链剖分 | `cp::LazyHLD<Ops>` | `work(values,root)` 按原顶点编号建树。接入自定义算子时参考 `RangeAddSum`，先旧后新合成标记 |
| 离线批量修改 | `cp::TreeDifference` | `values()` 返回当前所有点或边值的快照。边权记在深端 |
| 动态最近标记点 | `cp::NearestMarked` | 非负树边。重复 work 清空全部标记 |
| 流与匹配 | 见各自示例 | 最大流与费用流修改残量网络。MinCostFlow 重复调用返回当轮增量，禁止负环。带权带花树可加边后重新 work |

## VS Code · Compro Snippet from File

在设置中将 `compro-snippet-from-file.snippetDirectory` 指向本仓库的 **snippets 绝对路径**。若已有常用目录，可把 snippets 复制到该目录下作为一个子目录，保留原设置。扩展只读取文件内容，各模板已展开本地依赖并加头文件保护。

```json
{
  "compro-snippet-from-file.snippetDirectory": "/Users/darrenhp/github.com/darrenhp/cp_graph/snippets",
  "compro-snippet-from-file.snippetExtensions": ["hpp"]
}
```

重新打开 VS Code，运行 `compro-snippet-from-file: Insert snippet`。在全局作用域插入，按文件名检索，如 `dynamic/link_cut.hpp`。不要在插入前定义 `#define int long long` 等会改写标准头的宏。

## 目录

| 专题 | 主要内容 |
| --- | --- |
| [core](../../include/graph/core/) | Graph |
| [paths](../../include/graph/paths/) | 多策略最短路、过定点最小环、区间建图、k 短游走与简单路径、逐边删除后的替代路径、差分约束、最短路必经点边、补图距离、Johnson、隐式图、最短路统计、有向图批量可达性 |
| [tree](../../include/graph/tree/) | 长链剖分、重链剖分、边分治、树上莫队与带修改莫队、静态与动态虚树、换根、树上距离和、点分治、最近标记点、笛卡尔树、启发式合并、静态 Top Tree、懒标记 HLD、树上差分、同构、树上背包、直径、Prüfer、LCA、距离直方图、树上距离卷积 |
| [structure](../../include/graph/structure/) | 静态与增量 SCC、2-SAT、割点桥与双连通分量、圆方树、静态仙人掌与独立集、平面图对偶、支配树、欧拉路径与回路、三四元环、函数图、三边连通、树宽二、弦图、补图连通性 |
| [dynamic](../../include/graph/dynamic/) | 泛型 LCT、边权 LCT、增量 MST、动态最大权独立集 DP、离线动态连通性、增量桥 |
| [flow](../../include/graph/flow/) | Dinic、HLPP、费用流、上下界、b-flow、容量缩放、最大权闭合子图、最小点割、二分图最小权点覆盖、次模图割、Stoer–Wagner、Gomory–Hu |
| [matching](../../include/graph/matching/) | Hopcroft–Karp、无权与带权带花树、KM、稀疏带权匹配、矩形指派、前 k 优指派、配额匹配、DM 分解、二分图边染色、最小点覆盖、DAG 路径覆盖 |
| [optimization](../../include/graph/optimization/) | 重构树、曼哈顿 MST 候选边、最小树形图、矩阵树、斯坦纳树、拟阵交、颜色配额森林、团、独立集、Borůvka、严格次小生成树、MST 边分类与替换、最小生成树计数、色数、BEST、LGV、TSP |

历史连通性与差值约束分别使用数据结构专题的 [部分可持久化并查集](../../include/ds/partial_unionfind.hpp) 和 [带权并查集](../../include/ds/weighted_dsu.hpp)。有向图按插边顺序求首次成环时刻，使用 `cp::SCC::incremental(edges)`。时刻从 0 开始，自环和始终未成环的边返回边数。

## 接口和题解验收

构建时对 95 个带重置语句的示例运行两轮，保留原对象并在中间执行网站显示的重置语句。[重复求解与方案验证](tests/reuse.cpp) 覆盖动态增删二分图边、加边后重求带权匹配、逐边枚举上下界与费用、删边删点判桥和割点。还以 20 万点长链验证 Lowlink、容量缩放最大流、带权树直径和 RMQ LCA。

[接口测试](tests/interface.cpp) 用 concepts 检查调用签名，运行时覆盖多测重置、0/1 起点输入、同一张图转多种树结构、换根和边权模式。另有 1000 组随机有向图，用传递闭包核对强连通分量与环，用枚举割核对 Dinic 限流、续流和最小割。

| 操作 | 统一调用 |
| --- | --- |
| 多测重置 | 单规模模板用 `reset(n)`，按时间区间建图的两种连通性模板用 `reset(n,q)` |
| 读树 | `read_tree()` 读 n−1 条从 1 编号的无权边。输入从 0 编号时用 `read_tree(cin, 0)` |
| 一树多用 | 无向树建在 `cp::Graph g` 上，分别包含目标头文件后用 `g.tree<cp::HLD>(root)` 或 `g.tree<cp::TreeDist>()`。HLD 距离按边数，TreeDist 保留边长 |
| 点值与路径和 | `TreeSum`、`LazyHLD<RangeAddSum>` 和 `LinkCut` 共用 `set`、`get`、`add_value`、`apply_path`、`prod_path`、`dist`、`jump` |
| 有向边 | `SCC::arc(u,v)`、`Dinic<>::arc(u,v,cap)`、`CostFlow<>::arc(u,v,cap,cost)` |

[三十九份完整题解](tests/solutions/) 覆盖 Graph、HLD、换根、点分治与点分树、SCC、最大流、费用流、LCT、最短路还原、最短路必经点、删点连通性、MST 强制选边与边分类、分层最短路、最短路统计、Johnson、长链剖分、树上莫队、边分治、增量 MST、按到期时间维护连通性、带修改树上莫队、一般有向图可达性、2-SAT、最小点割、最大权闭合子图、路径最大值、边权动态树、配额匹配、静态仙人掌、支配树、替代路径、k 短游走、平面图同面最小割、树上距离直方图和二分图边染色。详情页切至“实战题解”即可复制含模板的完整程序。验收会原样展开第一行 include，脱离仓库头文件编译，逐份运行 32 组固定种子的小图对拍及两组压力测试。Johnson 按题目上限使用 3000 点，每组计算全部起点。树上莫队每组使用 4 万点和 10 万次询问，带修改树上莫队使用 10 万点和 10 万次操作。可达性每组 5 万点和 10 万个询问，2-SAT 每组 10 万变量和 10 万子句。最小点割用 100 点，最大权闭合子图用 1000 个原始点。配额匹配使用 200 × 200 费用矩阵，分别让对角线、首列报价偏低。仙人掌使用 1 万点串联或共点三角形，支配树使用 10 万点长链或多路汇合图。替代路径使用 1000 点，k 短游走使用 10 万点有向环或等长并行路线。平面图使用 1000 × 1000 三角网格。二分图边染色使用 10 万条独立边或星形边。其余程序使用 20 万点。最大流的宽图改用源汇间 n−2 条两边路径。动态结构的大图只做少量操作，测得的峰值不代表所有更新序列的内存上界。

`python3 tools/quality.py` 在 macOS 或 Linux 上复验，依赖系统 /usr/bin/time，Linux 需要 GNU time。加 `--record` 才会更新本地实测数据，再运行 `python3 tools/build.py` 发布到离线页。源码、题解或验收脚本改变后，构建会隐藏过期记录。数据包含启动与输入输出，未向 OJ 提交。

在仓库根目录构建并启动统一网站后，可用 Chrome 和 playwright-core 运行 `node scripts/test_site.cjs`。

## 精简排版

短判断、简单循环和筛选条件尽量在 100 列内写完。相邻同类型容器可合并声明和初始化，如 `std::vector<int> mate(nr, -1), mate_inv(nc, -1);`。嵌套循环分行，多分支分行，同一个条件下的多个操作用花括号分开写。网站示例在目录中用 `\n` 保存换行，`\\` 保存反斜杠，`\p` 保存竖线。使用 clang-format 23 和 `python3 tools/compact.py` 格式化并同步模板，条件取反和变量合并由人工检查。

## 构建与测试

使用 Python 3.9+ 标准库和支持 C++23 的 GCC。macOS 上的系统 g++ 通常是 Apple Clang，本机可用 `CXX=g++-16`。网站生成无需 Node 或网络。

```sh
python3 tools/build.py                      # 检查模板目录
CXX=g++-16 python3 tools/build.py --test     # 合并全部示例，并执行随机对拍
CXX=g++-16 python3 tools/build.py --standalone  # 另逐个构建并运行 103 份示例
```

修改根目录 `include/graph/` 后，从项目根目录运行 `python3 scripts/build.py`。

新增算法时在 `web/api.txt` 登记文件名、cp 入口、示例调用顺序、输入、结果和多测重置语句。没有重置语句时最后一栏写作 `-`。无成员调用时顺序写作 `-`。在 `web/ideas.txt` 添加“文件名、思路与推导、建模与实现”三个字段，使用竖线分隔。为保留编号链接，目录新条目追加在末尾。在 `web/catalog.txt` 添加一行，字段依次为文件名（不含扩展名）、中文名、英文名、建议分数、复杂度或算法说明、描述、注意事项、可运行的 main 函数体、练习题标识。字段用竖线分隔，示例内的逻辑或可写作 `or`。练习题标识可留空，多道题用英文逗号分隔。支持 Library Checker 问题名、`cf/786/B`、`luogu/P4719`、`at/abc220/abc220_f`、`cses/1160`、`aoj/GRL_2_B` 与 `yuki/1615`。参考分数是训练建议。

### 最小染色数

`cp::chromatic_number(g)` 接受简单无向图的邻接矩阵。令 I 为全图独立集总数，含空集。k 个独立集覆盖全图的有序方案数最多为 Iᵏ。一旦互素模数的乘积超过该上界，所有余数为零就等价于不存在方案。实现只需比较位数，无需存下完整乘积。空图返回 0。空间为 O(2ⁿ)，位掩码支持 n ≤ 30，实际使用时还要考虑内存。

### 最大独立集

```cpp
cp::MaximumIndependentSet<> g(3);
g.add(0, 1);
g.add(1, 2);
int best = g.work();
auto chosen = g.vertices();  // {0, 2}
```

传邻接表构造会直接求解。默认容量 64，更多点可写 `cp::MaximumIndependentSet<128>`，最坏时间仍是指数级。重边只计一次，自环忽略。重复 `work()` 会重新求解，`reset(n)` 清空图。旧整数接口复用同一套搜索，结果掩码改成无符号 64 位。原先的搜索栈、候选掩码和内部 DFS 函数已移除。

[穷举检查](tests/exhaustive/independent_set.cpp) 遍历 0 到 7 个点的全部简单无向图，比较最大大小和选点合法性。另有 63、64、65、96、128 个点的边界测试。

### 随机对拍与复现

默认测试保留各自的固定种子。执行 `python3 tools/stress.py --sanitize --seed 42` 可用相同种子运行所有随机测试，开启 AddressSanitizer 和 UndefinedBehaviorSanitizer。失败后加 `--suite random` 可单独重跑 `tests/random.cpp`。也可以给已编译的测试程序传入环境变量 `CP_GRAPH_SEED=42`。

加 `--until 2027-01-01T08:00:00+08:00` 可运行到指定时间，每轮种子加一。`--interval 30` 表示每轮间隔 30 秒。每次启动只编译一次，修改源码后需要重新启动对拍。

## 来源

基础接口参考 [hitonanode/cplib-cpp](https://hitonanode.github.io/cplib-cpp/)、[maspypy/library](https://maspypy.github.io/library/) 和本地 reroot、tree_dist、hld_with_seg 的使用习惯。拓展阅读见 [OI Wiki 图论](https://oi-wiki.org/graph/)。

带有 `hitonanode/cplib-cpp/` 注释的片段使用 [30eca5d](https://github.com/hitonanode/cplib-cpp/tree/30eca5de7eb8e520cd13d5d7fd23d9edaeebe60e) 的 MIT 授权代码。根目录集中保留[许可证](../../THIRD_PARTY_NOTICES.md)。调整包括展开依赖、头文件保护、图割改用内嵌最大流、最小树形图增加可行标志，以及费用流在有负边的非 DAG 上使用 Bellman–Ford 初始化。上游注释中的验证链接对应上游版本。本仓库测试在本地运行，未逐题向在线评测提交。


新增算法还改编自 [ei1333/library](https://github.com/ei1333/library/tree/5b877b0)（Unlicense）与 [tko919/library](https://github.com/tko919/library/tree/718014e)（CC0 1.0，带权一般图匹配）。相关文件保留来源注释，调整包括命名空间、消除本地宏依赖、空输入及重复构建处理。
# cp_greedy
