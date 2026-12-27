# maspypy / library 功能对照

最新复用方案、补充接口和适用限制见[三库功能复核](cross-review.md)。下文保留此前的比较基线。

[上游目录](https://maspypy.github.io/library/)与 [c9340f6](https://github.com/maspypy/library/tree/c9340f6b9056442217d0e6234f438db230bbd332) 的 877 个头文件路径一致。本次以 algo-cp 的 [58092c9](https://github.com/darrenhp/algo-cp/tree/58092c9/include) 为基线，检查 534 个本地头文件（含 502 个公开模板）和 923 条讲解。排除上游测试目录的 952 个 C++ 文件，比赛工程与维护脚本也不计入头文件总数。

**读表方式**　按上游头文件计数。一个模板可能覆盖多个上游变体，一项算法也可能拆成多个头文件。例如 Splay 占六行。不能用行数直接推算缺少的算法数或完成率。

- **未定位**表示没有找到对应的独立模板或现成接口。右侧如有链接，指向可复用的基础组件。
- **相关**表示本地可组合、仅处理部分场景，或尚不足以判断等价。没有逐项验证性能、常数、输入限制和 API 兼容性。
- **已有**表示找到核心用途对应的本地入口。上游旧版、同用途的不同实现可共用一个入口。
- **单列**包括通用容器、起始模板及若干小工具，未计入明确缺口。**未评估**的 9 项仅保留分组计数，不作实现建议。

这是静态筛查。以文件路径、类名、函数签名、讲解和示例做初筛，对重点项再读两侧源码。未逐个运行上游测试。

本次有 164 个文件未定位到独立入口，293 个仅定位到相关能力，383 个已有核心用途对应的实现，另有 28 个单列、9 个未评估。可直接查阅[各目录统计](#各目录统计)与[逐项索引](#逐项索引)。

## 本轮进展

第六批对余下 22 条补充了 18 条新增或扩展入口，4 条按结果复用。基线的 164 条中累计 158 条新增或扩展、6 条复用。详见[两库补齐与复用表](template-coverage.md)。此处只统计是否有对应功能，不保证上游 API、性能和扩展接口完全一致。

前两批新增或扩展 37 个讲解入口，涉及上游 68 个路径，其中 65 个在基线中未定位。下表保留最初的判断和目录统计，右栏标记“本轮新增”的链接指向当前实现。多个变体共用接口，覆盖范围以示例和复杂度说明为准。

- 隐式 Splay 复用序列规则。DAG 传递约简与最大权反链共用可达位集。树上小波矩阵复用重链剖分。
- 多元 FPS 支持二维截断运算。区间最近点对需要 O(n²) 预处理，Frobenius 标准形适合小矩阵。它们与上游的性能边界可能不同。
- 第二批在 `ShortestPath` 上复用邻接表，增加按类别取前两名的多源最短路。在 `Sets` 上增加在线子集变换和 OR 卷积，在 `Order` 上增加循环分解和排列开根。
- 竞赛图可以从入度数组直接划分强连通分量。找有向三角形需要完整的竞赛图，任意二元关系的非传递三元组仍单列。
- 长方体并体积按输入选择截面算法。共用三轴下界时复用在线矩形并，一般情形逐层重算截面，最坏 O(n² log n)。

### 第三批补充

本批用 **25 个讲解入口** 对应原先未定位的 **33 条上游路径**。另复核出一条已有实现，点双连通图计数可直接用 [Series::blocks](https://darrenhp.github.io/algo-cp/#/poly/block-egf)。基线的 164 条未定位路径中，三批共补充 98 条，另有 1 条复核确认，剩余 65 条尚未标注对应入口。下表仍保留基线分类，右栏可搜索“第三批”或“复核已有”。

- 数据结构与字符串涵盖连通块作用、单调性修复、预算扣减、有序表选择、前缀后缀、批量 LCS 和无 Border 计数。有序矩阵按行有序处理。全前缀后缀使用 O(n log n) 时间与空间。
- 图论与构造涵盖隐式图、区间相交、偶环、网格路径、凸费用流与拼图。凸费用按给定的边际价格段展开。必经点简单路径按总点数做子集 DP，限 24 点。有向环公共点逐一检验首个环的顶点。拼图返回可行移动序列，不保证最短。
- 组合与多项式涵盖 RSK 双向转换、无桥连通图与强连通有向图计数、Karatsuba、根的复合和与积、二元复合逆。二元复合逆只反演 x，输入每个 xⁱ 的系数关于 y 的次数不超过 i，一次项系数须为非零常数。

另增[经典数列速查](https://darrenhp.github.io/algo-cp/#/comb/sequence-index)、[斐波那契性质](https://darrenhp.github.io/algo-cp/#/comb/fibonacci)和[组合数恒等式速查](https://darrenhp.github.io/algo-cp/#/comb/binomial-index)，不计入上游路径数。

### 第四批补充

本批用 **23 个讲解入口** 对应原先未定位的 **28 条上游路径**。右栏的“第四批”可直接跳到头文件和站内示例。

| 场景 | 入口与适用条件 |
|---|---|
| 置换、集合与区间 | [异或区间积](https://darrenhp.github.io/algo-cp/#/ds/xor_sparse_table) 保持非交换顺序。[集合包含区间加](https://darrenhp.github.io/algo-cp/#/ds/subset_interval) 要求可加减的类型，随机选基影响用时。 |
| 图的结构与计数 | [完全图分解](https://darrenhp.github.io/algo-cp/#/graph/complete_decomposition) 支持路径、环、完美匹配。[短路径计数](https://darrenhp.github.io/algo-cp/#/graph/short_paths_count) 按起点统计 3 至 5 个顶点的简单路径。[非传递三元组](https://darrenhp.github.io/algo-cp/#/graph/induced_path3) 输入无向简单图。 |
| 线性代数 | [二元域与布尔矩阵](https://darrenhp.github.io/algo-cp/#/linear/binary_operations) 共用位集矩阵头文件，整数转置限 64×64。[列子集秩](https://darrenhp.github.io/algo-cp/#/linear/column_ranks) 使用精确域，最多 25 列。 |
| 模运算 | [线性模函数](https://darrenhp.github.io/algo-cp/#/number/linear_residue) 用取整和二分，单次 O(log² m)，未覆盖最值分段输出。[模子集和](https://darrenhp.github.io/algo-cp/#/number/modular_subset_sum) 用循环位移做 0/1 背包，时间 O(n⌈m/64⌉ + m)，可还原下标。[批量 LCM](https://darrenhp.github.io/algo-cp/#/comb/all_lcm) 依赖值域筛表。 |
| 组合与多项式 | [简单排列](https://darrenhp.github.io/algo-cp/#/comb/permutation_series) 只统计长度至少 4 的情形。[指定异或和](https://darrenhp.github.io/algo-cp/#/comb/xor_sequence_count) 按单个长度查询。[级数连乘](https://darrenhp.github.io/algo-cp/#/poly/series_products) 支持等比缩放、前后缀分界求和。 |

[回归测试](../scripts/test_supplements.cpp) 覆盖至多 6 个顶点的所有无向简单图、长度至多 8 的排列、全部五张牌组合，以及矩阵、模运算和集合操作的随机对拍。

### 第五批补充

新增或扩展 11 个讲解入口，对应基线中未定位的 14 条上游路径。另复核确认[二分图路径博弈](https://darrenhp.github.io/algo-cp/#/game/bipartite-path)已有多重容量版本。表中“第五批”指向本地实现和站内示例。

- [线性模函数](https://darrenhp.github.io/algo-cp/#/number/residue_records) 在原有首次命中接口上增加前缀最值等差段，时间 O(log³ m)。[标准多米诺杨表](https://darrenhp.github.io/algo-cp/#/comb/domino_tableaux) 复用钩长公式。
- [EGZ 构造](https://darrenhp.github.io/algo-cp/#/number/egz) 用模子集和恢复下标，最坏 O(n²)。[限分母分数](https://darrenhp.github.io/algo-cp/#/number/farey_index) 先筛至 N，适合可分配 O(N) 空间的情形。
- [游走生成函数](https://darrenhp.github.io/algo-cp/#/graph/walk_series) 用前 2n 步恢复递推，环和树均为 O(n²)，适合中小图。点对和最小斜率采用 O(n+m) 的下凸链归并。延长最短路额外使用差分约束恢复边长，一维束搜索只保证返回访问过的最佳候选。

[回归测试](../scripts/test_series_paths.cpp) 包括取整路径的非交换拼接、限分母分数的全部排名与选择、小图边长方案验证和矩形面积并两种接口与网格暴力的交叉检查。

## 基线审查时的优先项

| 优先级 | 建议归属 | 功能与边界 | 可复用的本地代码 |
|---|---|---|---|
| 1 | 数据结构 → 有序集合与序列 | [序列 Splay](https://maspypy.github.io/library/ds/splaytree/splaytree.hpp)。按排名分裂、拼接、翻转、区间作用，复用正反向聚合规则。六个上游变体可以共用一个核心 | [隐式 Treap](../include/ds/treap.hpp)、[LCT](../include/graph/dynamic/link_cut.hpp) |
| 1 | 数据结构 → 离线与分块 | [离线集合交](https://maspypy.github.io/library/ds/offline_query/offline_set_intersection.hpp)。一次登记多组集合，查询两组交集大小。与莫队的移动区间接口不同 | [动态位集](../include/ds/dynamic_bitset.hpp) |
| 1 | 图论 → 树上算法 | [树上小波矩阵](https://maspypy.github.io/library/graph/ds/tree_wavelet_matrix.hpp)。先补点权路径、子树第 k 小和频数，再区分边权以及带权求和 | [HLD](../include/graph/tree/hld.hpp)、[小波矩阵](../include/ds/wavelet_matrix.hpp) |
| 1 | 图论 → 点分治 | [距离区间拆分](https://maspypy.github.io/library/graph/ds/contour_query_range.hpp)与[动态距离和](https://maspypy.github.io/library/graph/ds/distance_sum.hpp)。前者要明确距离 0，后者区分单点到集合与集合内两两距离 | [点分治](../include/graph/tree/centroid_decomposition.hpp)、[静态 Top Tree](../include/graph/tree/static_top_tree.hpp) |
| 1 | 字符串 → 反构与校验 | 由 [Z 数组](https://maspypy.github.io/library/string/inverse_z_algorithm.hpp)、[后缀数组](https://maspypy.github.io/library/string/inverse_suffix_array.hpp)、[回文半径](https://maspypy.github.io/library/string/inverse_manacher.hpp) 反构。分别说明无解条件、字母表和半径定义 | [Z](../include/string/z_function.hpp)、[SA](../include/string/suffix_array.hpp)、[Manacher](../include/string/manacher.hpp) 可作回代验证 |
| 2 | 图论 → 结构与匹配 | [度序列判定和构造](https://maspypy.github.io/library/graph/degree_sequence.hpp)、[双极定向](https://maspypy.github.io/library/graph/st_numbering.hpp)、[稳定室友](https://maspypy.github.io/library/graph/stable_roommates.hpp)、[按偏好等级匹配](https://maspypy.github.io/library/flow/rank_maximal_bipartite_matching.hpp) | 先给已有的 [Gale–Shapley](../include/game/surreal_tree_duels_bargaining.hpp) 增加图论入口 |
| 2 | 线性代数 | [低秩更新](https://maspypy.github.io/library/linalg/matrix_lowrank_update.hpp)、[Frobenius 标准形](https://maspypy.github.io/library/linalg/frobenius.hpp)、伴随矩阵 | [矩阵](../include/linear/matrix.hpp)、[特征多项式](../include/linear/hessenberg.hpp) |
| 2 | 多项式与生成函数 | 优先补逐项输入的 [指数](https://maspypy.github.io/library/poly/online/online_exp.hpp)、求逆、对数，再补二维 FPS 和部分分式。集合函数可另设“在线变换”二级分类 | [在线卷积](../include/comb/online.hpp)、[多元级数](../include/comb/multivariate.hpp)、[集合函数](../include/comb/sets.hpp) |
| 2 | 计算几何 | [区间最近点对](https://maspypy.github.io/library/geo/range_closest_pair_query.hpp)、[三角形内点计数](https://maspypy.github.io/library/geo/count_points_in_triangles.hpp)、凸多边形边 Voronoi 图 | [静态最近点对](../include/geometry/closest_pair.hpp)、[方向判定](../include/geometry/point2d.hpp) |
| 3 | 其他 → 对拍工具 | 随机树与图、合法括号序列、Monge 矩阵、简单多边形的生成器。固定随机种子方便重现 | [随机工具](../include/misc/contest_random.hpp) |

## 可以避免的重复开发

- **莫队**已有普通、带修、回滚、树上、带修树上和 Hilbert 序六篇[集中讲解](https://darrenhp.github.io/algo-cp/#/ds/category/莫队)。上游将主循环单独列出，没必要再建两个模板。
- **可并堆**已有[普通版和懒标记版](../include/ds/meldable_heap.hpp)。普通版与[上游](https://github.com/maspypy/library/blob/c9340f6b9056442217d0e6234f438db230bbd332/ds/meldable_heap.hpp)的克隆顺序和左偏维护相近。当前实现用数组下标与比较器。仅凭这些相似点无法确认直接派生关系。
- **字符串**已有[编辑距离](../include/string/sequence_dp.hpp)、[最小循环表示](../include/string/lyndon.hpp)和[多串 SAM](../include/string/modules/sam_core.hpp)。多串输入可从根分次插入，需另行核实直接接收 Trie 的需求。
- **计算几何**已有[凸包分层](../include/geometry/dynamic_hull.hpp)、[凸多边形最大内切圆](../include/geometry/halfplane.hpp)和[曼哈顿最近邻](../include/geometry/manhattan.hpp)。
- **图论**已有[增量 SCC](../include/graph/structure/strongly_connected_components.hpp)、[哈密顿回路](../include/graph/optimization/hamilton.hpp)及[整数变量图割](../include/graph/flow/submodular_optimization_via_graph_cut.hpp)。建议先补用法示例。

## 各目录统计

| 上游目录 | 未定位 | 相关 | 已有 | 单列 | 未评估 | 合计 |
|---|---:|---:|---:|---:|---:|---:|
| [数据结构](#group-ds) | 20 | 44 | 65 | 7 | 0 | 136 |
| [幺半群与作用](#group-alg) | 3 | 35 | 23 | 2 | 0 | 63 |
| [图与树](#group-graph) | 28 | 57 | 75 | 0 | 0 | 160 |
| [网络流与匹配](#group-flow) | 4 | 7 | 9 | 0 | 0 | 20 |
| [字符串](#group-string) | 11 | 13 | 22 | 1 | 0 | 47 |
| [多项式与生成函数](#group-poly) | 18 | 35 | 31 | 2 | 0 | 86 |
| [线性代数](#group-linalg) | 8 | 9 | 22 | 0 | 0 | 39 |
| [平面几何](#group-geo) | 6 | 5 | 30 | 0 | 0 | 41 |
| [空间几何](#group-geo3d) | 0 | 0 | 2 | 0 | 0 | 2 |
| [凸优化与 Monge](#group-convex) | 3 | 15 | 13 | 0 | 0 | 31 |
| [序列与组合](#group-seq) | 10 | 14 | 18 | 2 | 0 | 44 |
| [集合幂级数与位运算](#group-setfunc) | 6 | 3 | 14 | 0 | 0 | 23 |
| [模运算](#group-mod) | 11 | 17 | 11 | 1 | 3 | 43 |
| [数论](#group-nt) | 10 | 17 | 16 | 0 | 6 | 49 |
| [背包](#group-knapsack) | 0 | 3 | 4 | 0 | 0 | 7 |
| [拟阵](#group-matroid) | 0 | 0 | 4 | 0 | 0 | 4 |
| [博弈](#group-game) | 1 | 0 | 4 | 0 | 0 | 5 |
| [枚举](#group-enumerate) | 2 | 7 | 4 | 2 | 0 | 15 |
| [大整数](#group-bigint) | 1 | 1 | 1 | 0 | 0 | 3 |
| [启发式](#group-heuristic) | 1 | 0 | 0 | 0 | 0 | 1 |
| [随机生成](#group-random) | 5 | 2 | 3 | 0 | 0 | 10 |
| [其他工具与算法](#group-other) | 15 | 6 | 5 | 9 | 0 | 35 |
| [日期](#group-datetime) | 1 | 0 | 0 | 0 | 0 | 1 |
| [模板骨架](#group-template) | 0 | 3 | 7 | 0 | 0 | 10 |
| [起始模板](#group-my_template) | 0 | 0 | 0 | 1 | 0 | 1 |
| [新多项式基础](#group-new_poly) | 0 | 0 | 0 | 1 | 0 | 1 |
| **合计** | 164 | 293 | 383 | 28 | 9 | 877 |

## 逐项索引

每组按未定位、相关、已有、单列排序。上游链接打开原说明，本地链接打开当前仓库源码。

<a id="group-ds"></a>
### 数据结构 · `ds`

| 上游头文件 | 基线 | 本地入口或说明 |
|---|---|---|
| [`binary_trie_compressed.hpp`](https://maspypy.github.io/library/ds/binary_trie_compressed.hpp) | 未定位 | 本轮新增 [压缩 01 Trie](../include/ds/extra/compressed_trie.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/compressed_trie) |
| [`incremental_rectangle_union.hpp`](https://maspypy.github.io/library/ds/incremental_rectangle_union.hpp) | 未定位 | 本轮新增 [共用原点的在线矩形并](../include/ds/extra/incremental_rectangle_union.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/incremental_rectangle_union) |
| [`kdtree/dual_kdtree_monoid.hpp`](https://maspypy.github.io/library/ds/kdtree/dual_kdtree_monoid.hpp) | 未定位 | 本轮新增 [KD 树矩形作用与聚合](../include/ds/extra/kd_range.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/kd_range) |
| [`kdtree/kdtree_acted_monoid.hpp`](https://maspypy.github.io/library/ds/kdtree/kdtree_acted_monoid.hpp) | 未定位 | 本轮新增 [KD 树矩形作用与聚合](../include/ds/extra/kd_range.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/kd_range) |
| [`kdtree/kdtree_monoid.hpp`](https://maspypy.github.io/library/ds/kdtree/kdtree_monoid.hpp) | 未定位 | 本轮新增 [KD 树矩形作用与聚合](../include/ds/extra/kd_range.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/kd_range) |
| [`offline_query/coefficient_query_2d.hpp`](https://maspypy.github.io/library/ds/offline_query/coefficient_query_2d.hpp) | 未定位 | 本轮新增 [二维系数离线查询](../include/ds/extra/coefficient_query_2d.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/coefficient_query_2d) |
| [`offline_query/offline_set_intersection.hpp`](https://maspypy.github.io/library/ds/offline_query/offline_set_intersection.hpp) | 未定位 | 本轮新增 [离线集合交大小](../include/ds/extra/offline_set_intersection.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/offline_set_intersection) |
| [`segtree/dual_segtree_2d_dense.hpp`](https://maspypy.github.io/library/ds/segtree/dual_segtree_2d_dense.hpp) | 未定位 | 本轮新增 [二维对偶线段树](../include/ds/extra/dual_segtree_2d.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/dual_segtree_2d) |
| [`segtree/dynamic_dual_segtree.hpp`](https://maspypy.github.io/library/ds/segtree/dynamic_dual_segtree.hpp) | 未定位 | 本轮新增 [动态开点对偶线段树](../include/ds/extra/dynamic_dual.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/dynamic_dual) |
| [`segtree/greedy_subtract_segtree.hpp`](https://maspypy.github.io/library/ds/segtree/greedy_subtract_segtree.hpp) | 未定位 | 第三批 [预算贪心扣减线段树](../include/ds/extra/greedy_subtract.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/greedy_subtract) |
| [`segtree/range_add_make_decreasing.hpp`](https://maspypy.github.io/library/ds/segtree/range_add_make_decreasing.hpp) | 未定位 | 第三批 [区间加与单调性修复](../include/ds/extra/monotone_repair.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/monotone_repair) |
| [`segtree/range_add_make_increasing.hpp`](https://maspypy.github.io/library/ds/segtree/range_add_make_increasing.hpp) | 未定位 | 第三批 [区间加与单调性修复](../include/ds/extra/monotone_repair.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/monotone_repair) |
| [`sparse_table/xor_disjoint_sparse_table.hpp`](https://maspypy.github.io/library/ds/sparse_table/xor_disjoint_sparse_table.hpp) | 未定位 | 第四批 [下标异或置换的静态区间积](../include/ds/extra/xor_sparse_table.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/xor_sparse_table) |
| [`splaytree/splaytree.hpp`](https://maspypy.github.io/library/ds/splaytree/splaytree.hpp) | 未定位 | 本轮新增 [隐式 Splay 与序列操作](../include/ds/extra/splay.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/splay) |
| [`splaytree/splaytree_acted_monoid.hpp`](https://maspypy.github.io/library/ds/splaytree/splaytree_acted_monoid.hpp) | 未定位 | 本轮新增 [隐式 Splay 与序列操作](../include/ds/extra/splay.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/splay) |
| [`splaytree/splaytree_acted_set.hpp`](https://maspypy.github.io/library/ds/splaytree/splaytree_acted_set.hpp) | 未定位 | 本轮新增 [隐式 Splay 与序列操作](../include/ds/extra/splay.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/splay) |
| [`splaytree/splaytree_basic.hpp`](https://maspypy.github.io/library/ds/splaytree/splaytree_basic.hpp) | 未定位 | 本轮新增 [隐式 Splay 与序列操作](../include/ds/extra/splay.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/splay) |
| [`splaytree/splaytree_commutative_monoid.hpp`](https://maspypy.github.io/library/ds/splaytree/splaytree_commutative_monoid.hpp) | 未定位 | 本轮新增 [隐式 Splay 与序列操作](../include/ds/extra/splay.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/splay) |
| [`splaytree/splaytree_monoid.hpp`](https://maspypy.github.io/library/ds/splaytree/splaytree_monoid.hpp) | 未定位 | 本轮新增 [隐式 Splay 与序列操作](../include/ds/extra/splay.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/splay) |
| [`unionfind/dual_unionfind.hpp`](https://maspypy.github.io/library/ds/unionfind/dual_unionfind.hpp) | 未定位 | 第三批 [连通块整体作用与单点查询](../include/ds/extra/dual_unionfind.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/dual_unionfind) |
| [`bit_vector.hpp`](https://maspypy.github.io/library/ds/bit_vector.hpp) | 相关 | [`ds/wavelet_matrix`](../include/ds/wavelet_matrix.hpp) |
| [`csr.hpp`](https://maspypy.github.io/library/ds/csr.hpp) | 相关 | [`graph/core/graph`](../include/graph/core/graph.hpp) |
| [`cumsum_2d.hpp`](https://maspypy.github.io/library/ds/cumsum_2d.hpp) | 相关 | [`ds/bit2d`](../include/ds/bit2d.hpp) |
| [`decremental_fastset.hpp`](https://maspypy.github.io/library/ds/decremental_fastset.hpp) | 相关 | [`ds/fast_set`](../include/ds/fast_set.hpp) · 只删除集合的专用优化 |
| [`double_ended_queue.hpp`](https://maspypy.github.io/library/ds/double_ended_queue.hpp) | 相关 | [`ds/ordered_treap`](../include/ds/ordered_treap.hpp) |
| [`double_ended_queue_const_add.hpp`](https://maspypy.github.io/library/ds/double_ended_queue_const_add.hpp) | 相关 | [`ds/ordered_treap`](../include/ds/ordered_treap.hpp) |
| [`hashset.hpp`](https://maspypy.github.io/library/ds/hashset.hpp) | 相关 | [`ds/extra/pbds`](../include/ds/extra/pbds.hpp) |
| [`my_multiset.hpp`](https://maspypy.github.io/library/ds/my_multiset.hpp) | 相关 | [`ds/ordered_treap`](../include/ds/ordered_treap.hpp) |
| [`point_set_range_sum_sqrt.hpp`](https://maspypy.github.io/library/ds/point_set_range_sum_sqrt.hpp) | 相关 | [`ds/blocks`](../include/ds/blocks.hpp) |
| [`power_query.hpp`](https://maspypy.github.io/library/ds/power_query.hpp) | 相关 | [`number/integer_tools`](../include/number/integer_tools.hpp) |
| [`range_max_change.hpp`](https://maspypy.github.io/library/ds/range_max_change.hpp) | 相关 | [`ds/monotone_queue`](../include/ds/monotone_queue.hpp) · 右端点逐步推进时，报告最值或 MEX 发生改变的区间 |
| [`range_mex_change.hpp`](https://maspypy.github.io/library/ds/range_mex_change.hpp) | 相关 | [`ds/range_mex`](../include/ds/range_mex.hpp) · 右端点逐步推进时，报告最值或 MEX 发生改变的区间 |
| [`range_min_change.hpp`](https://maspypy.github.io/library/ds/range_min_change.hpp) | 相关 | [`ds/monotone_queue`](../include/ds/monotone_queue.hpp) · 右端点逐步推进时，报告最值或 MEX 发生改变的区间 |
| [`removable_queue.hpp`](https://maspypy.github.io/library/ds/removable_queue.hpp) | 相关 | [`ds/meldable_heap`](../include/ds/meldable_heap.hpp) |
| [`slide_split_sum.hpp`](https://maspypy.github.io/library/ds/slide_split_sum.hpp) | 相关 | [`ds/top_k`](../include/ds/top_k.hpp) · 已有最小 k 项和，另一侧需用总和相减 |
| [`static_range_product_group.hpp`](https://maspypy.github.io/library/ds/static_range_product_group.hpp) | 相关 | [`ds/disjoint_sparse_table`](../include/ds/disjoint_sparse_table.hpp) |
| [`sum_over_bit_positions.hpp`](https://maspypy.github.io/library/ds/sum_over_bit_positions.hpp) | 相关 | [`ds/dynamic_bitset`](../include/ds/dynamic_bitset.hpp) |
| [`to_small_key.hpp`](https://maspypy.github.io/library/ds/to_small_key.hpp) | 相关 | [`ds/compress`](../include/ds/compress.hpp) |
| [`fenwicktree/dual_fenwicktree.hpp`](https://maspypy.github.io/library/ds/fenwicktree/dual_fenwicktree.hpp) | 相关 | [`ds/range_fenwick`](../include/ds/range_fenwick.hpp) |
| [`fenwicktree/dual_fenwicktree_2d.hpp`](https://maspypy.github.io/library/ds/fenwicktree/dual_fenwicktree_2d.hpp) | 相关 | [`ds/bit2d`](../include/ds/bit2d.hpp) |
| [`fenwicktree/fenwicktree_01.hpp`](https://maspypy.github.io/library/ds/fenwicktree/fenwicktree_01.hpp) | 相关 | [`ds/fenwick`](../include/ds/fenwick.hpp) |
| [`fenwicktree/fenwicktree_2d.hpp`](https://maspypy.github.io/library/ds/fenwicktree/fenwicktree_2d.hpp) | 相关 | [`ds/bit2d`](../include/ds/bit2d.hpp) |
| [`monotone/prefix_add_append_get_max.hpp`](https://maspypy.github.io/library/ds/monotone/prefix_add_append_get_max.hpp) | 相关 | [`ds/lazy_segtree`](../include/ds/lazy_segtree.hpp) |
| [`offline_query/add_remove_query.hpp`](https://maspypy.github.io/library/ds/offline_query/add_remove_query.hpp) | 相关 | [`ds/time_segment_tree`](../include/ds/time_segment_tree.hpp) |
| [`offline_query/rectangle_add_point_sum.hpp`](https://maspypy.github.io/library/ds/offline_query/rectangle_add_point_sum.hpp) | 相关 | [`ds/rectangle_add_sum`](../include/ds/rectangle_add_sum.hpp) |
| [`offline_query/static_monoid_products.hpp`](https://maspypy.github.io/library/ds/offline_query/static_monoid_products.hpp) | 相关 | [`ds/disjoint_sparse_table`](../include/ds/disjoint_sparse_table.hpp) · 已有静态区间积，缺离线回调版的左右拆分 |
| [`piecewise_constant/piecewise_constant_acted.hpp`](https://maspypy.github.io/library/ds/piecewise_constant/piecewise_constant_acted.hpp) | 相关 | [`ds/odt`](../include/ds/odt.hpp) · 分段常值函数的作用与最值查询 |
| [`piecewise_constant/piecewise_constant_acted_RMQ.hpp`](https://maspypy.github.io/library/ds/piecewise_constant/piecewise_constant_acted_RMQ.hpp) | 相关 | [`ds/odt`](../include/ds/odt.hpp) · 分段常值函数的作用与最值查询 |
| [`randomized_bst/rbst_acted_set.hpp`](https://maspypy.github.io/library/ds/randomized_bst/rbst_acted_set.hpp) | 相关 | [`ds/treap`](../include/ds/treap.hpp) |
| [`rmq/range_add_range_maxidx.hpp`](https://maspypy.github.io/library/ds/rmq/range_add_range_maxidx.hpp) | 相关 | [`ds/actions`](../include/ds/actions.hpp) · 区间加后查询最值及下标 |
| [`rmq/range_add_range_minidx.hpp`](https://maspypy.github.io/library/ds/rmq/range_add_range_minidx.hpp) | 相关 | [`ds/actions`](../include/ds/actions.hpp) · 区间加后查询最值及下标 |
| [`rmq/suffix_max.hpp`](https://maspypy.github.io/library/ds/rmq/suffix_max.hpp) | 相关 | [`ds/monotone_queue`](../include/ds/monotone_queue.hpp) |
| [`rmq/suffix_min.hpp`](https://maspypy.github.io/library/ds/rmq/suffix_min.hpp) | 相关 | [`ds/monotone_queue`](../include/ds/monotone_queue.hpp) |
| [`segtree/beats_kinetic.hpp`](https://maspypy.github.io/library/ds/segtree/beats_kinetic.hpp) | 相关 | [`ds/kinetic`](../include/ds/kinetic.hpp) · 当前维护随时间变化的直线，未对齐线性更新 Beats |
| [`segtree/beats_multiset_chmin.hpp`](https://maspypy.github.io/library/ds/segtree/beats_multiset_chmin.hpp) | 相关 | [`ds/beats`](../include/ds/beats.hpp) · 多重集合约束的专用 Beats 节点 |
| [`segtree/dynamic_lazy_segtree_sparse.hpp`](https://maspypy.github.io/library/ds/segtree/dynamic_lazy_segtree_sparse.hpp) | 相关 | [`ds/dynamic_lazy_segtree`](../include/ds/dynamic_lazy_segtree.hpp) |
| [`segtree/dynamic_segtree_sparse.hpp`](https://maspypy.github.io/library/ds/segtree/dynamic_segtree_sparse.hpp) | 相关 | [`ds/dynamic_segtree`](../include/ds/dynamic_segtree.hpp) |
| [`segtree/prefix_max_segtree.hpp`](https://maspypy.github.io/library/ds/segtree/prefix_max_segtree.hpp) | 相关 | [`ds/segtree`](../include/ds/segtree.hpp) |
| [`segtree/segtree_2d.hpp`](https://maspypy.github.io/library/ds/segtree/segtree_2d.hpp) | 相关 | [`ds/extra/range_tree_monoid`](../include/ds/extra/range_tree_monoid.hpp) · 本库同坐标覆盖，上游可按点分别修改 |
| [`segtree/segtree_2d_dense.hpp`](https://maspypy.github.io/library/ds/segtree/segtree_2d_dense.hpp) | 相关 | [`ds/dynamic_segtree_2d`](../include/ds/dynamic_segtree_2d.hpp) |
| [`sparse_table/sparse_table_on_segtree.hpp`](https://maspypy.github.io/library/ds/sparse_table/sparse_table_on_segtree.hpp) | 相关 | [`ds/extra/sparse_table_2d`](../include/ds/extra/sparse_table_2d.hpp) · 线段树嵌套 ST 表，与普通二维 ST 表有别 |
| [`unionfind/dynamic_unionfind.hpp`](https://maspypy.github.io/library/ds/unionfind/dynamic_unionfind.hpp) | 相关 | [`ds/unionfind`](../include/ds/unionfind.hpp) · 稀疏标识符或按需建点的并查集 |
| [`wavelet_matrix/wavelet_matrix_2d_range.hpp`](https://maspypy.github.io/library/ds/wavelet_matrix/wavelet_matrix_2d_range.hpp) | 相关 | [`ds/wavelet_matrix`](../include/ds/wavelet_matrix.hpp) · 本库提供坐标压缩和分层回调，聚合结构由调用方维护 |
| [`weight_balanced_tree/wbt_acted_monoid.hpp`](https://maspypy.github.io/library/ds/weight_balanced_tree/wbt_acted_monoid.hpp) | 相关 | [`ds/weight_balanced_tree`](../include/ds/weight_balanced_tree.hpp) · 已有基本版本化序列，待核对区间作用 |
| [`binary_trie.hpp`](https://maspypy.github.io/library/ds/binary_trie.hpp) | 已有 | [`ds/binary_trie`](../include/ds/binary_trie.hpp) |
| [`bit_array.hpp`](https://maspypy.github.io/library/ds/bit_array.hpp) | 已有 | [`ds/dynamic_bitset`](../include/ds/dynamic_bitset.hpp) |
| [`doubling.hpp`](https://maspypy.github.io/library/ds/doubling.hpp) | 已有 | [`ds/binary_lifting`](../include/ds/binary_lifting.hpp) |
| [`fastset.hpp`](https://maspypy.github.io/library/ds/fastset.hpp) | 已有 | [`ds/fast_set`](../include/ds/fast_set.hpp) |
| [`hashmap.hpp`](https://maspypy.github.io/library/ds/hashmap.hpp) | 已有 | [`ds/extra/pbds`](../include/ds/extra/pbds.hpp) |
| [`index_compression.hpp`](https://maspypy.github.io/library/ds/index_compression.hpp) | 已有 | [`ds/compress`](../include/ds/compress.hpp) |
| [`intervals.hpp`](https://maspypy.github.io/library/ds/intervals.hpp) | 已有 | [`ds/odt`](../include/ds/odt.hpp) |
| [`meldable_heap.hpp`](https://maspypy.github.io/library/ds/meldable_heap.hpp) | 已有 | [`ds/meldable_heap`](../include/ds/meldable_heap.hpp) · 普通左偏堆流程相近，懒标记版本的语义不同 |
| [`pbds.hpp`](https://maspypy.github.io/library/ds/pbds.hpp) | 已有 | [`ds/extra/pbds`](../include/ds/extra/pbds.hpp) |
| [`range_add_range_sum.hpp`](https://maspypy.github.io/library/ds/range_add_range_sum.hpp) | 已有 | [`ds/range_fenwick`](../include/ds/range_fenwick.hpp) |
| [`rectangle_union.hpp`](https://maspypy.github.io/library/ds/rectangle_union.hpp) | 已有 | [`ds/rectangle_union`](../include/ds/rectangle_union.hpp) |
| [`rollback_array.hpp`](https://maspypy.github.io/library/ds/rollback_array.hpp) | 已有 | [`ds/rollback_array`](../include/ds/rollback_array.hpp) |
| [`sliding_window_aggregation.hpp`](https://maspypy.github.io/library/ds/sliding_window_aggregation.hpp) | 已有 | [`ds/swag`](../include/ds/swag.hpp) |
| [`sortable_array.hpp`](https://maspypy.github.io/library/ds/sortable_array.hpp) | 已有 | [`ds/sortable_segtree`](../include/ds/sortable_segtree.hpp) |
| [`sqrt_tree.hpp`](https://maspypy.github.io/library/ds/sqrt_tree.hpp) | 已有 | [`ds/sqrt_tree`](../include/ds/sqrt_tree.hpp) |
| [`static_range_frequency.hpp`](https://maspypy.github.io/library/ds/static_range_frequency.hpp) | 已有 | [`ds/wavelet_matrix`](../include/ds/wavelet_matrix.hpp) |
| [`static_range_product.hpp`](https://maspypy.github.io/library/ds/static_range_product.hpp) | 已有 | [`ds/disjoint_sparse_table`](../include/ds/disjoint_sparse_table.hpp) |
| [`fenwicktree/fenwicktree.hpp`](https://maspypy.github.io/library/ds/fenwicktree/fenwicktree.hpp) | 已有 | [`ds/fenwick`](../include/ds/fenwick.hpp) |
| [`fenwicktree/fenwicktree_2d_dense.hpp`](https://maspypy.github.io/library/ds/fenwicktree/fenwicktree_2d_dense.hpp) | 已有 | [`ds/bit2d`](../include/ds/bit2d.hpp) |
| [`fenwicktree/fenwicktree_range_add.hpp`](https://maspypy.github.io/library/ds/fenwicktree/fenwicktree_range_add.hpp) | 已有 | [`ds/range_fenwick`](../include/ds/range_fenwick.hpp) |
| [`kdtree/kdtree.hpp`](https://maspypy.github.io/library/ds/kdtree/kdtree.hpp) | 已有 | [`ds/kd_tree`](../include/ds/kd_tree.hpp) |
| [`offline_query/mo.hpp`](https://maspypy.github.io/library/ds/offline_query/mo.hpp) | 已有 | [`ds/mo`](../include/ds/mo.hpp) · 普通、带修、回滚莫队均在数据结构的莫队分类 |
| [`offline_query/mo_3d.hpp`](https://maspypy.github.io/library/ds/offline_query/mo_3d.hpp) | 已有 | [`ds/mo_updates`](../include/ds/mo_updates.hpp) · 普通、带修、回滚莫队均在数据结构的莫队分类 |
| [`offline_query/parallel_binary_search.hpp`](https://maspypy.github.io/library/ds/offline_query/parallel_binary_search.hpp) | 已有 | [`ds/parallel_first_true`](../include/ds/parallel_first_true.hpp) |
| [`offline_query/point_add_rectangle_sum.hpp`](https://maspypy.github.io/library/ds/offline_query/point_add_rectangle_sum.hpp) | 已有 | [`ds/range_tree`](../include/ds/range_tree.hpp) · 可提前登记坐标并在线更新、查询 |
| [`offline_query/range_xor_basis_query.hpp`](https://maspypy.github.io/library/ds/offline_query/range_xor_basis_query.hpp) | 已有 | [`ds/range_xor_basis`](../include/ds/range_xor_basis.hpp) |
| [`offline_query/rectangle_add_rectangle_sum.hpp`](https://maspypy.github.io/library/ds/offline_query/rectangle_add_rectangle_sum.hpp) | 已有 | [`ds/rectangle_add_sum`](../include/ds/rectangle_add_sum.hpp) |
| [`offline_query/rollback_mo.hpp`](https://maspypy.github.io/library/ds/offline_query/rollback_mo.hpp) | 已有 | [`ds/rollback_mo`](../include/ds/rollback_mo.hpp) · 普通、带修、回滚莫队均在数据结构的莫队分类 |
| [`piecewise_constant/piecewise_constant.hpp`](https://maspypy.github.io/library/ds/piecewise_constant/piecewise_constant.hpp) | 已有 | [`ds/odt`](../include/ds/odt.hpp) |
| [`piecewise_constant/piecewise_constant_basic.hpp`](https://maspypy.github.io/library/ds/piecewise_constant/piecewise_constant_basic.hpp) | 已有 | [`ds/odt`](../include/ds/odt.hpp) |
| [`randomized_bst/rbst.hpp`](https://maspypy.github.io/library/ds/randomized_bst/rbst.hpp) | 已有 | [`ds/treap`](../include/ds/treap.hpp) |
| [`randomized_bst/rbst_acted_monoid.hpp`](https://maspypy.github.io/library/ds/randomized_bst/rbst_acted_monoid.hpp) | 已有 | [`ds/treap`](../include/ds/treap.hpp) |
| [`randomized_bst/rbst_commutative_monoid.hpp`](https://maspypy.github.io/library/ds/randomized_bst/rbst_commutative_monoid.hpp) | 已有 | [`ds/treap`](../include/ds/treap.hpp) |
| [`randomized_bst/rbst_monoid.hpp`](https://maspypy.github.io/library/ds/randomized_bst/rbst_monoid.hpp) | 已有 | [`ds/treap`](../include/ds/treap.hpp) |
| [`rmq/range_add_range_max.hpp`](https://maspypy.github.io/library/ds/rmq/range_add_range_max.hpp) | 已有 | [`ds/actions`](../include/ds/actions.hpp) |
| [`rmq/range_add_range_min.hpp`](https://maspypy.github.io/library/ds/rmq/range_add_range_min.hpp) | 已有 | [`ds/actions`](../include/ds/actions.hpp) |
| [`rmq/static_rmq.hpp`](https://maspypy.github.io/library/ds/rmq/static_rmq.hpp) | 已有 | [`ds/sparse_table`](../include/ds/sparse_table.hpp) |
| [`segtree/beats_summax_chmin.hpp`](https://maspypy.github.io/library/ds/segtree/beats_summax_chmin.hpp) | 已有 | [`ds/beats`](../include/ds/beats.hpp) |
| [`segtree/beats_summin_chmax.hpp`](https://maspypy.github.io/library/ds/segtree/beats_summin_chmax.hpp) | 已有 | [`ds/beats`](../include/ds/beats.hpp) |
| [`segtree/beats_summinmax_chminchmax.hpp`](https://maspypy.github.io/library/ds/segtree/beats_summinmax_chminchmax.hpp) | 已有 | [`ds/beats`](../include/ds/beats.hpp) |
| [`segtree/dual_segtree.hpp`](https://maspypy.github.io/library/ds/segtree/dual_segtree.hpp) | 已有 | [`ds/dual_segtree`](../include/ds/dual_segtree.hpp) |
| [`segtree/dynamic_lazy_segtree.hpp`](https://maspypy.github.io/library/ds/segtree/dynamic_lazy_segtree.hpp) | 已有 | [`ds/dynamic_lazy_segtree`](../include/ds/dynamic_lazy_segtree.hpp) |
| [`segtree/dynamic_segtree.hpp`](https://maspypy.github.io/library/ds/segtree/dynamic_segtree.hpp) | 已有 | [`ds/dynamic_segtree`](../include/ds/dynamic_segtree.hpp) |
| [`segtree/lazy_segtree.hpp`](https://maspypy.github.io/library/ds/segtree/lazy_segtree.hpp) | 已有 | [`ds/lazy_segtree`](../include/ds/lazy_segtree.hpp) |
| [`segtree/range_assignment_segtree.hpp`](https://maspypy.github.io/library/ds/segtree/range_assignment_segtree.hpp) | 已有 | [`ds/range_assign_prod`](../include/ds/range_assign_prod.hpp) |
| [`segtree/range_max.hpp`](https://maspypy.github.io/library/ds/segtree/range_max.hpp) | 已有 | [`ds/segtree`](../include/ds/segtree.hpp) |
| [`segtree/range_min.hpp`](https://maspypy.github.io/library/ds/segtree/range_min.hpp) | 已有 | [`ds/segtree`](../include/ds/segtree.hpp) |
| [`segtree/range_minmax.hpp`](https://maspypy.github.io/library/ds/segtree/range_minmax.hpp) | 已有 | [`ds/segtree`](../include/ds/segtree.hpp) |
| [`segtree/rollback_lazy_segtree.hpp`](https://maspypy.github.io/library/ds/segtree/rollback_lazy_segtree.hpp) | 已有 | [`ds/rollback_lazy_segtree`](../include/ds/rollback_lazy_segtree.hpp) |
| [`segtree/segtree.hpp`](https://maspypy.github.io/library/ds/segtree/segtree.hpp) | 已有 | [`ds/segtree`](../include/ds/segtree.hpp) |
| [`segtree/segtree_beats.hpp`](https://maspypy.github.io/library/ds/segtree/segtree_beats.hpp) | 已有 | [`ds/beats`](../include/ds/beats.hpp) |
| [`segtree/sortable_segtree.hpp`](https://maspypy.github.io/library/ds/segtree/sortable_segtree.hpp) | 已有 | [`ds/sortable_segtree`](../include/ds/sortable_segtree.hpp) |
| [`segtree/xor_segtree.hpp`](https://maspypy.github.io/library/ds/segtree/xor_segtree.hpp) | 已有 | [`ds/xor_segtree`](../include/ds/xor_segtree.hpp) |
| [`sparse_table/disjoint_sparse_table.hpp`](https://maspypy.github.io/library/ds/sparse_table/disjoint_sparse_table.hpp) | 已有 | [`ds/disjoint_sparse_table`](../include/ds/disjoint_sparse_table.hpp) |
| [`sparse_table/sparse_table.hpp`](https://maspypy.github.io/library/ds/sparse_table/sparse_table.hpp) | 已有 | [`ds/sparse_table`](../include/ds/sparse_table.hpp) |
| [`unionfind/parallel_unionfind.hpp`](https://maspypy.github.io/library/ds/unionfind/parallel_unionfind.hpp) | 已有 | [`ds/range_parallel_unionfind`](../include/ds/range_parallel_unionfind.hpp) |
| [`unionfind/potentialized_unionfind.hpp`](https://maspypy.github.io/library/ds/unionfind/potentialized_unionfind.hpp) | 已有 | [`ds/weighted_dsu`](../include/ds/weighted_dsu.hpp) |
| [`unionfind/rollback_potentialized_unionfind.hpp`](https://maspypy.github.io/library/ds/unionfind/rollback_potentialized_unionfind.hpp) | 已有 | [`ds/rollback_weighted_dsu`](../include/ds/rollback_weighted_dsu.hpp) |
| [`unionfind/rollback_unionfind.hpp`](https://maspypy.github.io/library/ds/unionfind/rollback_unionfind.hpp) | 已有 | [`ds/undo_unionfind`](../include/ds/undo_unionfind.hpp) |
| [`unionfind/unionfind.hpp`](https://maspypy.github.io/library/ds/unionfind/unionfind.hpp) | 已有 | [`ds/unionfind`](../include/ds/unionfind.hpp) |
| [`wavelet_matrix/wavelet_matrix.hpp`](https://maspypy.github.io/library/ds/wavelet_matrix/wavelet_matrix.hpp) | 已有 | [`ds/wavelet_matrix`](../include/ds/wavelet_matrix.hpp) |
| [`wavelet_matrix/wavelet_matrix_old.hpp`](https://maspypy.github.io/library/ds/wavelet_matrix/wavelet_matrix_old.hpp) | 已有 | [`ds/wavelet_matrix`](../include/ds/wavelet_matrix.hpp) |
| [`weight_balanced_tree/wbt_base.hpp`](https://maspypy.github.io/library/ds/weight_balanced_tree/wbt_base.hpp) | 已有 | [`ds/weight_balanced_tree`](../include/ds/weight_balanced_tree.hpp) |
| [`weight_balanced_tree/wbt_basic.hpp`](https://maspypy.github.io/library/ds/weight_balanced_tree/wbt_basic.hpp) | 已有 | [`ds/weight_balanced_tree`](../include/ds/weight_balanced_tree.hpp) |
| [`weight_balanced_tree/wbt_monoid.hpp`](https://maspypy.github.io/library/ds/weight_balanced_tree/wbt_monoid.hpp) | 已有 | [`ds/weight_balanced_tree`](../include/ds/weight_balanced_tree.hpp) |
| [`dummy_data_structure.hpp`](https://maspypy.github.io/library/ds/dummy_data_structure.hpp) | 单列 | 通用工具或骨架 |
| [`dynamic_array.hpp`](https://maspypy.github.io/library/ds/dynamic_array.hpp) | 单列 | 通用工具或骨架 |
| [`my_deque.hpp`](https://maspypy.github.io/library/ds/my_deque.hpp) | 单列 | 通用工具或骨架 |
| [`node_pool.hpp`](https://maspypy.github.io/library/ds/node_pool.hpp) | 单列 | 通用工具或骨架 |
| [`offset_vector.hpp`](https://maspypy.github.io/library/ds/offset_vector.hpp) | 单列 | 通用工具或骨架 |
| [`prefix_sum.hpp`](https://maspypy.github.io/library/ds/prefix_sum.hpp) | 单列 | 通用工具或骨架 |
| [`static_vector.hpp`](https://maspypy.github.io/library/ds/static_vector.hpp) | 单列 | 通用工具或骨架 |

<a id="group-alg"></a>
### 幺半群与作用 · `alg`

| 上游头文件 | 基线 | 本地入口或说明 |
|---|---|---|
| [`monoid/add_divide.hpp`](https://maspypy.github.io/library/alg/monoid/add_divide.hpp) | 未定位 | 本轮新增 [按位运算、整除与二面体群的函数复合](../include/ds/extra/function_monoid.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/function_monoid) |
| [`monoid/bitwise_function.hpp`](https://maspypy.github.io/library/alg/monoid/bitwise_function.hpp) | 未定位 | 本轮新增 [按位运算、整除与二面体群的函数复合](../include/ds/extra/function_monoid.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/function_monoid) |
| [`monoid/dihedral.hpp`](https://maspypy.github.io/library/alg/monoid/dihedral.hpp) | 未定位 | 本轮新增 [按位运算、整除与二面体群的函数复合](../include/ds/extra/function_monoid.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/function_monoid) |
| [`acted_monoid/cntsum_add.hpp`](https://maspypy.github.io/library/alg/acted_monoid/cntsum_add.hpp) | 相关 | [`ds/actions`](../include/ds/actions.hpp) · 计数与加权和可复用 AffineSumAction，需自己设定叶子权重 |
| [`acted_monoid/cntsum_affine.hpp`](https://maspypy.github.io/library/alg/acted_monoid/cntsum_affine.hpp) | 相关 | [`ds/actions`](../include/ds/actions.hpp) · 计数与加权和可复用 AffineSumAction，需自己设定叶子权重 |
| [`acted_monoid/max_max.hpp`](https://maspypy.github.io/library/alg/acted_monoid/max_max.hpp) | 相关 | [`ds/beats`](../include/ds/beats.hpp) |
| [`acted_monoid/max_min.hpp`](https://maspypy.github.io/library/alg/acted_monoid/max_min.hpp) | 相关 | [`ds/beats`](../include/ds/beats.hpp) |
| [`acted_monoid/maxidx_add.hpp`](https://maspypy.github.io/library/alg/acted_monoid/maxidx_add.hpp) | 相关 | [`ds/actions`](../include/ds/actions.hpp) · 还需要最值对应的下标和并列规则 |
| [`acted_monoid/min_max.hpp`](https://maspypy.github.io/library/alg/acted_monoid/min_max.hpp) | 相关 | [`ds/beats`](../include/ds/beats.hpp) |
| [`acted_monoid/min_min.hpp`](https://maspypy.github.io/library/alg/acted_monoid/min_min.hpp) | 相关 | [`ds/beats`](../include/ds/beats.hpp) |
| [`acted_monoid/minidx_add.hpp`](https://maspypy.github.io/library/alg/acted_monoid/minidx_add.hpp) | 相关 | [`ds/actions`](../include/ds/actions.hpp) · 还需要最值对应的下标和并列规则 |
| [`acted_monoid/summax_add.hpp`](https://maspypy.github.io/library/alg/acted_monoid/summax_add.hpp) | 相关 | [`ds/actions`](../include/ds/actions.hpp) · 需补同时维护和与最值的作用封装 |
| [`acted_monoid/summax_assign.hpp`](https://maspypy.github.io/library/alg/acted_monoid/summax_assign.hpp) | 相关 | [`ds/actions`](../include/ds/actions.hpp) · 需补同时维护和与最值的作用封装 |
| [`acted_monoid/summin_add.hpp`](https://maspypy.github.io/library/alg/acted_monoid/summin_add.hpp) | 相关 | [`ds/actions`](../include/ds/actions.hpp) · 需补同时维护和与最值的作用封装 |
| [`acted_monoid/summin_assign.hpp`](https://maspypy.github.io/library/alg/acted_monoid/summin_assign.hpp) | 相关 | [`ds/actions`](../include/ds/actions.hpp) · 需补同时维护和与最值的作用封装 |
| [`acted_set/affine.hpp`](https://maspypy.github.io/library/alg/acted_set/affine.hpp) | 相关 | [`ds/dual_segtree`](../include/ds/dual_segtree.hpp) |
| [`acted_set/from_monoid.hpp`](https://maspypy.github.io/library/alg/acted_set/from_monoid.hpp) | 相关 | [`ds/dual_segtree`](../include/ds/dual_segtree.hpp) |
| [`monoid/add_array.hpp`](https://maspypy.github.io/library/alg/monoid/add_array.hpp) | 相关 | [`ds/monoid`](../include/ds/monoid.hpp) · ProductMonoid 可组合，未找到逐元素固定数组版本 |
| [`monoid/add_chmax.hpp`](https://maspypy.github.io/library/alg/monoid/add_chmax.hpp) | 相关 | [`ds/beats`](../include/ds/beats.hpp) |
| [`monoid/add_chmin.hpp`](https://maspypy.github.io/library/alg/monoid/add_chmin.hpp) | 相关 | [`ds/beats`](../include/ds/beats.hpp) |
| [`monoid/add_chmin_chmax.hpp`](https://maspypy.github.io/library/alg/monoid/add_chmin_chmax.hpp) | 相关 | [`ds/beats`](../include/ds/beats.hpp) |
| [`monoid/add_chmin_chmax_with_cost.hpp`](https://maspypy.github.io/library/alg/monoid/add_chmin_chmax_with_cost.hpp) | 相关 | [`ds/history_beats`](../include/ds/history_beats.hpp) |
| [`monoid/add_pair.hpp`](https://maspypy.github.io/library/alg/monoid/add_pair.hpp) | 相关 | [`ds/monoid`](../include/ds/monoid.hpp) · ProductMonoid 可组合，未找到逐元素固定数组版本 |
| [`monoid/and.hpp`](https://maspypy.github.io/library/alg/monoid/and.hpp) | 相关 | [`ds/monoid`](../include/ds/monoid.hpp) |
| [`monoid/arithmetic_expression.hpp`](https://maspypy.github.io/library/alg/monoid/arithmetic_expression.hpp) | 相关 | [`string/extra/expression`](../include/string/extra/expression.hpp) · 已有表达式解析，缺可动态拼接的表达式幺半群 |
| [`monoid/assign.hpp`](https://maspypy.github.io/library/alg/monoid/assign.hpp) | 相关 | [`ds/monoid`](../include/ds/monoid.hpp) |
| [`monoid/diameter.hpp`](https://maspypy.github.io/library/alg/monoid/diameter.hpp) | 相关 | [`graph/tree/tree_diameter`](../include/graph/tree/tree_diameter.hpp) · 树上点集合合并时维护直径端点 |
| [`monoid/lcm.hpp`](https://maspypy.github.io/library/alg/monoid/lcm.hpp) | 相关 | [`ds/monoid`](../include/ds/monoid.hpp) |
| [`monoid/max2.hpp`](https://maspypy.github.io/library/alg/monoid/max2.hpp) | 相关 | [`ds/monoid`](../include/ds/monoid.hpp) · 次大值、次小值及其类别信息 |
| [`monoid/maxidx.hpp`](https://maspypy.github.io/library/alg/monoid/maxidx.hpp) | 相关 | [`ds/monoid`](../include/ds/monoid.hpp) · 最值与下标、并列处理 |
| [`monoid/min2.hpp`](https://maspypy.github.io/library/alg/monoid/min2.hpp) | 相关 | [`ds/monoid`](../include/ds/monoid.hpp) · 次大值、次小值及其类别信息 |
| [`monoid/minidx.hpp`](https://maspypy.github.io/library/alg/monoid/minidx.hpp) | 相关 | [`ds/monoid`](../include/ds/monoid.hpp) · 最值与下标、并列处理 |
| [`monoid/monoid_for_floor_sum.hpp`](https://maspypy.github.io/library/alg/monoid/monoid_for_floor_sum.hpp) | 相关 | [`number/floor_sum`](../include/number/floor_sum.hpp) · 类欧几里得算法中的幺半群积 |
| [`monoid/monoid_for_floor_sum_pq.hpp`](https://maspypy.github.io/library/alg/monoid/monoid_for_floor_sum_pq.hpp) | 相关 | [`number/floor_sum`](../include/number/floor_sum.hpp) · 类欧几里得算法中的幺半群积 |
| [`monoid/mul.hpp`](https://maspypy.github.io/library/alg/monoid/mul.hpp) | 相关 | [`ds/monoid`](../include/ds/monoid.hpp) |
| [`monoid/or.hpp`](https://maspypy.github.io/library/alg/monoid/or.hpp) | 相关 | [`ds/monoid`](../include/ds/monoid.hpp) |
| [`monoid/summax.hpp`](https://maspypy.github.io/library/alg/monoid/summax.hpp) | 相关 | [`ds/monoid`](../include/ds/monoid.hpp) |
| [`monoid/summin.hpp`](https://maspypy.github.io/library/alg/monoid/summin.hpp) | 相关 | [`ds/monoid`](../include/ds/monoid.hpp) |
| [`acted_monoid/max_add.hpp`](https://maspypy.github.io/library/alg/acted_monoid/max_add.hpp) | 已有 | [`ds/actions`](../include/ds/actions.hpp) · 区间加、赋值和最值可共用 AffineMinMaxAction |
| [`acted_monoid/max_assign.hpp`](https://maspypy.github.io/library/alg/acted_monoid/max_assign.hpp) | 已有 | [`ds/actions`](../include/ds/actions.hpp) · 区间加、赋值和最值可共用 AffineMinMaxAction |
| [`acted_monoid/min_add.hpp`](https://maspypy.github.io/library/alg/acted_monoid/min_add.hpp) | 已有 | [`ds/actions`](../include/ds/actions.hpp) · 区间加、赋值和最值可共用 AffineMinMaxAction |
| [`acted_monoid/min_assign.hpp`](https://maspypy.github.io/library/alg/acted_monoid/min_assign.hpp) | 已有 | [`ds/actions`](../include/ds/actions.hpp) · 区间加、赋值和最值可共用 AffineMinMaxAction |
| [`acted_monoid/minmax_add.hpp`](https://maspypy.github.io/library/alg/acted_monoid/minmax_add.hpp) | 已有 | [`ds/actions`](../include/ds/actions.hpp) · 区间加、赋值和最值可共用 AffineMinMaxAction |
| [`acted_monoid/minmincnt_add.hpp`](https://maspypy.github.io/library/alg/acted_monoid/minmincnt_add.hpp) | 已有 | [`ds/actions`](../include/ds/actions.hpp) |
| [`acted_monoid/sum_add.hpp`](https://maspypy.github.io/library/alg/acted_monoid/sum_add.hpp) | 已有 | [`ds/actions`](../include/ds/actions.hpp) |
| [`acted_monoid/sum_affine.hpp`](https://maspypy.github.io/library/alg/acted_monoid/sum_affine.hpp) | 已有 | [`ds/actions`](../include/ds/actions.hpp) |
| [`acted_monoid/sum_assign.hpp`](https://maspypy.github.io/library/alg/acted_monoid/sum_assign.hpp) | 已有 | [`ds/actions`](../include/ds/actions.hpp) |
| [`acted_monoid/sum_mul.hpp`](https://maspypy.github.io/library/alg/acted_monoid/sum_mul.hpp) | 已有 | [`ds/actions`](../include/ds/actions.hpp) · 仿射标记取零偏移即可乘 |
| [`monoid_pow.hpp`](https://maspypy.github.io/library/alg/monoid_pow.hpp) | 已有 | [`number/integer_tools`](../include/number/integer_tools.hpp) |
| [`monoid/add.hpp`](https://maspypy.github.io/library/alg/monoid/add.hpp) | 已有 | [`ds/monoid`](../include/ds/monoid.hpp) |
| [`monoid/affine.hpp`](https://maspypy.github.io/library/alg/monoid/affine.hpp) | 已有 | [`ds/monoid`](../include/ds/monoid.hpp) |
| [`monoid/gcd.hpp`](https://maspypy.github.io/library/alg/monoid/gcd.hpp) | 已有 | [`ds/monoid`](../include/ds/monoid.hpp) |
| [`monoid/max.hpp`](https://maspypy.github.io/library/alg/monoid/max.hpp) | 已有 | [`ds/monoid`](../include/ds/monoid.hpp) |
| [`monoid/maxplus_matrix.hpp`](https://maspypy.github.io/library/alg/monoid/maxplus_matrix.hpp) | 已有 | [`ds/tropical_matrix`](../include/ds/tropical_matrix.hpp) |
| [`monoid/min.hpp`](https://maspypy.github.io/library/alg/monoid/min.hpp) | 已有 | [`ds/monoid`](../include/ds/monoid.hpp) |
| [`monoid/minmax.hpp`](https://maspypy.github.io/library/alg/monoid/minmax.hpp) | 已有 | [`ds/monoid`](../include/ds/monoid.hpp) |
| [`monoid/minmincnt.hpp`](https://maspypy.github.io/library/alg/monoid/minmincnt.hpp) | 已有 | [`ds/actions`](../include/ds/actions.hpp) |
| [`monoid/minplus_matrix.hpp`](https://maspypy.github.io/library/alg/monoid/minplus_matrix.hpp) | 已有 | [`ds/tropical_matrix`](../include/ds/tropical_matrix.hpp) |
| [`monoid/monoid_reverse.hpp`](https://maspypy.github.io/library/alg/monoid/monoid_reverse.hpp) | 已有 | [`ds/monoid`](../include/ds/monoid.hpp) |
| [`monoid/rolling_hash.hpp`](https://maspypy.github.io/library/alg/monoid/rolling_hash.hpp) | 已有 | [`ds/string_hash_monoid`](../include/ds/string_hash_monoid.hpp) · StringHashMonoid 同时保存正反两个方向 |
| [`monoid/xor.hpp`](https://maspypy.github.io/library/alg/monoid/xor.hpp) | 已有 | [`ds/monoid`](../include/ds/monoid.hpp) |
| [`default_prod.hpp`](https://maspypy.github.io/library/alg/default_prod.hpp) | 单列 | 通用工具或骨架 |
| [`monoid/dummy.hpp`](https://maspypy.github.io/library/alg/monoid/dummy.hpp) | 单列 | 通用工具或骨架 |

<a id="group-graph"></a>
### 图与树 · `graph`

| 上游头文件 | 基线 | 本地入口或说明 |
|---|---|---|
| [`all_cycle_common_vertices.hpp`](https://maspypy.github.io/library/graph/all_cycle_common_vertices.hpp) | 未定位 | 第三批 [所有有向环的公共顶点](../include/graph/cycle_vertices.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/cycle_vertices) |
| [`annulus_walk_generating_function.hpp`](https://maspypy.github.io/library/graph/annulus_walk_generating_function.hpp) | 未定位 | 第五批 [环、树与稀疏图的游走生成函数](../include/graph/walk_series.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/walk_series) |
| [`bracket_graph.hpp`](https://maspypy.github.io/library/graph/bracket_graph.hpp) | 未定位 | 第四批 [括号序列的嵌套树](../include/graph/bracket_tree.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/bracket_tree) |
| [`decompose_complete.hpp`](https://maspypy.github.io/library/graph/decompose_complete.hpp) | 未定位 | 第四批 [完全图的路径、环与匹配分解](../include/graph/complete_decomposition.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/complete_decomposition) |
| [`degree_sequence.hpp`](https://maspypy.github.io/library/graph/degree_sequence.hpp) | 未定位 | 本轮新增 [度序列判定与简单图构造](../include/graph/degree_sequence.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/degree_sequence) |
| [`find_even_cycle.hpp`](https://maspypy.github.io/library/graph/find_even_cycle.hpp) | 未定位 | 第三批 [寻找并还原无向偶环](../include/graph/even_cycle.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/even_cycle) |
| [`find_nontransitive_triple.hpp`](https://maspypy.github.io/library/graph/find_nontransitive_triple.hpp) | 未定位 | 第四批 [无向图的非传递三元组](../include/graph/induced_path3.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/induced_path3) |
| [`find_path_through_specified.hpp`](https://maspypy.github.io/library/graph/find_path_through_specified.hpp) | 未定位 | 第三批 [经过指定点集的最短简单路径](../include/graph/required_path.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/required_path) |
| [`grid_hamiltonian_path.hpp`](https://maspypy.github.io/library/graph/grid_hamiltonian_path.hpp) | 未定位 | 第三批 [矩形网格哈密顿路径构造](../include/graph/grid_hamiltonian.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/grid_hamiltonian) |
| [`maximum_weighted_antichain.hpp`](https://maspypy.github.io/library/graph/maximum_weighted_antichain.hpp) | 未定位 | 本轮新增 [最大权反链与方案还原](../include/graph/weighted_antichain.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/weighted_antichain) |
| [`scc_tournament_by_indegrees.hpp`](https://maspypy.github.io/library/graph/scc_tournament_by_indegrees.hpp) | 未定位 | 本轮新增 [竞赛图、入度分量与有向三角形](../include/graph/tournament.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/tournament) |
| [`st_numbering.hpp`](https://maspypy.github.io/library/graph/st_numbering.hpp) | 未定位 | 本轮新增 [双极定向与 st 编号](../include/graph/st_numbering.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/st_numbering) |
| [`stable_roommates.hpp`](https://maspypy.github.io/library/graph/stable_roommates.hpp) | 未定位 | 本轮新增 [稳定室友配对](../include/graph/stable_roommates.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/stable_roommates) |
| [`tournament.hpp`](https://maspypy.github.io/library/graph/tournament.hpp) | 未定位 | 本轮新增 [竞赛图、入度分量与有向三角形](../include/graph/tournament.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/tournament) |
| [`tree_walk_generating_function.hpp`](https://maspypy.github.io/library/graph/tree_walk_generating_function.hpp) | 未定位 | 第五批 [环、树与稀疏图的游走生成函数](../include/graph/walk_series.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/walk_series) |
| [`bitset/transitive_reduction.hpp`](https://maspypy.github.io/library/graph/bitset/transitive_reduction.hpp) | 未定位 | 本轮新增 [有向无环图传递闭包与约简](../include/graph/dag_closure.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/dag_closure) |
| [`blackbox/interval_graph_unionfind.hpp`](https://maspypy.github.io/library/graph/blackbox/interval_graph_unionfind.hpp) | 未定位 | 第三批 [区间相交图的连通分量](../include/graph/interval_components.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/interval_components) |
| [`blackbox/scc.hpp`](https://maspypy.github.io/library/graph/blackbox/scc.hpp) | 未定位 | 第三批 [隐式图拓扑排序与强连通分量](../include/graph/implicit_order.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/implicit_order) |
| [`blackbox/toposort.hpp`](https://maspypy.github.io/library/graph/blackbox/toposort.hpp) | 未定位 | 第三批 [隐式图拓扑排序与强连通分量](../include/graph/implicit_order.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/implicit_order) |
| [`count/count_P3_P4_P5.hpp`](https://maspypy.github.io/library/graph/count/count_P3_P4_P5.hpp) | 未定位 | 第四批 [逐点统计短简单路径与三四元环](../include/graph/short_paths_count.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/short_paths_count) |
| [`count/count_labeled_biconnected.hpp`](https://maspypy.github.io/library/graph/count/count_labeled_biconnected.hpp) | 未定位 | 复核已有 [Series::blocks](../include/comb/series.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/poly/block-egf) |
| [`count/count_labeled_bridgeless.hpp`](https://maspypy.github.io/library/graph/count/count_labeled_bridgeless.hpp) | 未定位 | 第三批 [无桥连通图与强连通有向图计数](../include/comb/series.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/comb/connected_variants) |
| [`count/count_labeled_strong_digraph.hpp`](https://maspypy.github.io/library/graph/count/count_labeled_strong_digraph.hpp) | 未定位 | 第三批 [无桥连通图与强连通有向图计数](../include/comb/series.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/comb/connected_variants) |
| [`ds/contour_query_range.hpp`](https://maspypy.github.io/library/graph/ds/contour_query_range.hpp) | 未定位 | 本轮新增 [点分治距离区间与动态距离和](../include/graph/contour_tree.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/contour_tree) |
| [`ds/distance_sum.hpp`](https://maspypy.github.io/library/graph/ds/distance_sum.hpp) | 未定位 | 本轮新增 [点分治距离区间与动态距离和](../include/graph/contour_tree.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/contour_tree) |
| [`ds/incremental_centroid.hpp`](https://maspypy.github.io/library/graph/ds/incremental_centroid.hpp) | 未定位 | 本轮新增 [动态点权重心](../include/graph/weighted_centroid.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/weighted_centroid) |
| [`ds/tree_wavelet_matrix.hpp`](https://maspypy.github.io/library/graph/ds/tree_wavelet_matrix.hpp) | 未定位 | 本轮新增 [树上小波矩阵](../include/graph/tree_wavelet.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/tree_wavelet) |
| [`shortest_path/top2_dijkstra.hpp`](https://maspypy.github.io/library/graph/shortest_path/top2_dijkstra.hpp) | 未定位 | 本轮新增 [多源最短路与不同类别的前两名](../include/graph/paths/shortest_path.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/nearest_two) |
| [`bipartite_balanced_edge_coloring.hpp`](https://maspypy.github.io/library/graph/bipartite_balanced_edge_coloring.hpp) | 相关 | [`graph/matching/edge_coloring`](../include/graph/matching/edge_coloring.hpp) |
| [`bipartite_vertex_coloring.hpp`](https://maspypy.github.io/library/graph/bipartite_vertex_coloring.hpp) | 相关 | [`graph/matching/bipartite_matching`](../include/graph/matching/bipartite_matching.hpp) |
| [`bipartite_vertex_coloring_ng1.hpp`](https://maspypy.github.io/library/graph/bipartite_vertex_coloring_ng1.hpp) | 相关 | [`graph/matching/bipartite_matching`](../include/graph/matching/bipartite_matching.hpp) |
| [`characteristic_poly_of_tree_adjacency_matrix.hpp`](https://maspypy.github.io/library/graph/characteristic_poly_of_tree_adjacency_matrix.hpp) | 相关 | [`linear/hessenberg`](../include/linear/hessenberg.hpp) · 树邻接矩阵特征多项式的专用算法 |
| [`count_matching_on_tree.hpp`](https://maspypy.github.io/library/graph/count_matching_on_tree.hpp) | 相关 | [`comb/subgraphs`](../include/comb/subgraphs.hpp) · 树匹配计数的专用算法 |
| [`find_cycle.hpp`](https://maspypy.github.io/library/graph/find_cycle.hpp) | 相关 | [`graph/paths/shortest_cycle`](../include/graph/paths/shortest_cycle.hpp) |
| [`find_odd_cycle.hpp`](https://maspypy.github.io/library/graph/find_odd_cycle.hpp) | 相关 | [`graph/matching/bipartite_matching`](../include/graph/matching/bipartite_matching.hpp) |
| [`find_vertex_cover.hpp`](https://maspypy.github.io/library/graph/find_vertex_cover.hpp) | 相关 | [`graph/matching/bipartite_cover`](../include/graph/matching/bipartite_cover.hpp) |
| [`maximum_antichain.hpp`](https://maspypy.github.io/library/graph/maximum_antichain.hpp) | 相关 | 本轮新增 [最大权反链与方案还原](../include/graph/weighted_antichain.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/weighted_antichain) |
| [`maximum_matching_between_vertex_edge.hpp`](https://maspypy.github.io/library/graph/maximum_matching_between_vertex_edge.hpp) | 相关 | [`graph/matching/blossom`](../include/graph/matching/blossom.hpp) · 点边关联匹配与线图匹配专用算法 |
| [`maximum_matching_of_line_graph.hpp`](https://maspypy.github.io/library/graph/maximum_matching_of_line_graph.hpp) | 相关 | [`graph/matching/blossom`](../include/graph/matching/blossom.hpp) · 点边关联匹配与线图匹配专用算法 |
| [`minimum_cost_cycle.hpp`](https://maspypy.github.io/library/graph/minimum_cost_cycle.hpp) | 相关 | [`graph/paths/shortest_cycle`](../include/graph/paths/shortest_cycle.hpp) · 已有过指定点最小环，全图需枚举起点 |
| [`optimal_product_on_tree.hpp`](https://maspypy.github.io/library/graph/optimal_product_on_tree.hpp) | 相关 | [`greedy/extra/tree_pop_order`](../include/greedy/extra/tree_pop_order.hpp) |
| [`outerplanar.hpp`](https://maspypy.github.io/library/graph/outerplanar.hpp) | 相关 | [`graph/structure/planar_dual`](../include/graph/structure/planar_dual.hpp) |
| [`path_cycle_decomposition.hpp`](https://maspypy.github.io/library/graph/path_cycle_decomposition.hpp) | 相关 | [`graph/tree_walk`](../include/graph/tree_walk.hpp) |
| [`planar_graph.hpp`](https://maspypy.github.io/library/graph/planar_graph.hpp) | 相关 | [`graph/structure/planar_dual`](../include/graph/structure/planar_dual.hpp) |
| [`restore_euler_tour.hpp`](https://maspypy.github.io/library/graph/restore_euler_tour.hpp) | 相关 | [`graph/tree_walk`](../include/graph/tree_walk.hpp) |
| [`reverse_graph.hpp`](https://maspypy.github.io/library/graph/reverse_graph.hpp) | 相关 | [`graph/core/graph`](../include/graph/core/graph.hpp) |
| [`series_parallel.hpp`](https://maspypy.github.io/library/graph/series_parallel.hpp) | 相关 | [`graph/structure/treewidth_two`](../include/graph/structure/treewidth_two.hpp) |
| [`to_directed_tree.hpp`](https://maspypy.github.io/library/graph/to_directed_tree.hpp) | 相关 | [`graph/tree_walk`](../include/graph/tree_walk.hpp) |
| [`tree_center.hpp`](https://maspypy.github.io/library/graph/tree_center.hpp) | 相关 | [`graph/tree/tree_diameter`](../include/graph/tree/tree_diameter.hpp) |
| [`unicyclic_graph.hpp`](https://maspypy.github.io/library/graph/unicyclic_graph.hpp) | 相关 | [`graph/structure/cactus`](../include/graph/structure/cactus.hpp) |
| [`vs_to_es.hpp`](https://maspypy.github.io/library/graph/vs_to_es.hpp) | 相关 | [`graph/core/graph`](../include/graph/core/graph.hpp) |
| [`bitset/bfs_bitset.hpp`](https://maspypy.github.io/library/graph/bitset/bfs_bitset.hpp) | 相关 | [`graph/paths/dag_reachability`](../include/graph/paths/dag_reachability.hpp) · 位集 BFS，按层求无权距离 |
| [`bitset/transitive_closure.hpp`](https://maspypy.github.io/library/graph/bitset/transitive_closure.hpp) | 相关 | 本轮新增 [有向无环图传递闭包与约简](../include/graph/dag_closure.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/dag_closure) |
| [`blackbox/bfs.hpp`](https://maspypy.github.io/library/graph/blackbox/bfs.hpp) | 相关 | [`graph/paths/implicit_graph`](../include/graph/paths/implicit_graph.hpp) |
| [`blackbox/unionfind.hpp`](https://maspypy.github.io/library/graph/blackbox/unionfind.hpp) | 相关 | [`ds/unionfind`](../include/ds/unionfind.hpp) |
| [`count/count_C3_C4.hpp`](https://maspypy.github.io/library/graph/count/count_C3_C4.hpp) | 相关 | [`graph/structure/four_cycles`](../include/graph/structure/four_cycles.hpp) · 上游返回逐点的三环、四环计数 |
| [`count/count_K4.hpp`](https://maspypy.github.io/library/graph/count/count_K4.hpp) | 相关 | [`graph/optimization/enumerate_cliques`](../include/graph/optimization/enumerate_cliques.hpp) |
| [`count/count_biconnected_subgraph.hpp`](https://maspypy.github.io/library/graph/count/count_biconnected_subgraph.hpp) | 相关 | [`comb/subgraphs`](../include/comb/subgraphs.hpp) |
| [`count/count_bridgeless_subgraph.hpp`](https://maspypy.github.io/library/graph/count/count_bridgeless_subgraph.hpp) | 相关 | [`comb/subgraphs`](../include/comb/subgraphs.hpp) |
| [`count/count_connected_intervals.hpp`](https://maspypy.github.io/library/graph/count/count_connected_intervals.hpp) | 相关 | [`ds/extra/permutation_tree`](../include/ds/extra/permutation_tree.hpp) |
| [`count/count_cycle.hpp`](https://maspypy.github.io/library/graph/count/count_cycle.hpp) | 相关 | [`comb/subgraphs`](../include/comb/subgraphs.hpp) |
| [`count/count_labeled_dag.hpp`](https://maspypy.github.io/library/graph/count/count_labeled_dag.hpp) | 相关 | [`comb/graph_count`](../include/comb/graph_count.hpp) |
| [`count/count_labeled_eulerian.hpp`](https://maspypy.github.io/library/graph/count/count_labeled_eulerian.hpp) | 相关 | [`comb/graph_count`](../include/comb/graph_count.hpp) |
| [`count/count_labeled_undirected.hpp`](https://maspypy.github.io/library/graph/count/count_labeled_undirected.hpp) | 相关 | [`comb/series`](../include/comb/series.hpp) |
| [`count/count_labeled_unicyclic.hpp`](https://maspypy.github.io/library/graph/count/count_labeled_unicyclic.hpp) | 相关 | [`comb/trees`](../include/comb/trees.hpp) |
| [`count/count_tree_subgraph.hpp`](https://maspypy.github.io/library/graph/count/count_tree_subgraph.hpp) | 相关 | [`comb/trees`](../include/comb/trees.hpp) |
| [`ds/bfs_numbering.hpp`](https://maspypy.github.io/library/graph/ds/bfs_numbering.hpp) | 相关 | [`graph/tree_walk`](../include/graph/tree_walk.hpp) |
| [`ds/dual_tree_monoid.hpp`](https://maspypy.github.io/library/graph/ds/dual_tree_monoid.hpp) | 相关 | [`graph/tree/lazy_hld`](../include/graph/tree/lazy_hld.hpp) |
| [`ds/dynamic_rerooting_tree_dp.hpp`](https://maspypy.github.io/library/graph/ds/dynamic_rerooting_tree_dp.hpp) | 相关 | [`graph/tree/static_top_tree`](../include/graph/tree/static_top_tree.hpp) · 静态 Top Tree 支持固定树动态 DP，待补通用动态换根接口 |
| [`ds/dynamic_tree_dp.hpp`](https://maspypy.github.io/library/graph/ds/dynamic_tree_dp.hpp) | 相关 | [`graph/tree/static_top_tree`](../include/graph/tree/static_top_tree.hpp) · 静态 Top Tree 支持固定树动态 DP，待补通用动态换根接口 |
| [`ds/fundamental_cut.hpp`](https://maspypy.github.io/library/graph/ds/fundamental_cut.hpp) | 相关 | [`graph/optimization/mst_sensitivity`](../include/graph/optimization/mst_sensitivity.hpp) |
| [`ds/grid_decremental_connectivity.hpp`](https://maspypy.github.io/library/graph/ds/grid_decremental_connectivity.hpp) | 相关 | [`graph/dynamic/offline_connectivity`](../include/graph/dynamic/offline_connectivity.hpp) · 网格逐点删除下的连通性 |
| [`ds/lazy_tree_monoid.hpp`](https://maspypy.github.io/library/graph/ds/lazy_tree_monoid.hpp) | 相关 | [`graph/tree/lazy_hld`](../include/graph/tree/lazy_hld.hpp) |
| [`ds/lct_node_commutative_monoid.hpp`](https://maspypy.github.io/library/graph/ds/lct_node_commutative_monoid.hpp) | 相关 | [`graph/dynamic/link_cut`](../include/graph/dynamic/link_cut.hpp) |
| [`ds/range_edge_connected_component_query.hpp`](https://maspypy.github.io/library/graph/ds/range_edge_connected_component_query.hpp) | 相关 | [`graph/dynamic/offline_connectivity`](../include/graph/dynamic/offline_connectivity.hpp) · 按边编号区间查询连通块 |
| [`ds/rolling_hash_on_tree.hpp`](https://maspypy.github.io/library/graph/ds/rolling_hash_on_tree.hpp) | 相关 | [`ds/string_hash_monoid`](../include/ds/string_hash_monoid.hpp) · [`graph/tree/hld`](../include/graph/tree/hld.hpp) · 有点权双向哈希讲解，边权及树上 LCP 需要额外适配 |
| [`ds/static_tree_monoid.hpp`](https://maspypy.github.io/library/graph/ds/static_tree_monoid.hpp) | 相关 | [`graph/tree/hld`](../include/graph/tree/hld.hpp) · 已有 HLD 与线段树组合，缺部分开箱即用的树上聚合接口 |
| [`ds/tree_abeliangroup.hpp`](https://maspypy.github.io/library/graph/ds/tree_abeliangroup.hpp) | 相关 | [`graph/tree/hld`](../include/graph/tree/hld.hpp) · 已有 HLD 与线段树组合，缺部分开箱即用的树上聚合接口 |
| [`ds/tree_monoid.hpp`](https://maspypy.github.io/library/graph/ds/tree_monoid.hpp) | 相关 | [`graph/tree/hld`](../include/graph/tree/hld.hpp) · 已有 HLD 与线段树组合，缺部分开箱即用的树上聚合接口 |
| [`shortest_path/goldberg_radzik.hpp`](https://maspypy.github.io/library/graph/shortest_path/goldberg_radzik.hpp) | 相关 | [`graph/paths/shortest_path`](../include/graph/paths/shortest_path.hpp) |
| [`shortest_path/grid_bfs.hpp`](https://maspypy.github.io/library/graph/shortest_path/grid_bfs.hpp) | 相关 | [`graph/grid_graph`](../include/graph/grid_graph.hpp) |
| [`tree_dp/O_NK_rerooting_tree_dp.hpp`](https://maspypy.github.io/library/graph/tree_dp/O_NK_rerooting_tree_dp.hpp) | 相关 | [`graph/tree/reroot`](../include/graph/tree/reroot.hpp) |
| [`tree_dp/subtree_depth_sum.hpp`](https://maspypy.github.io/library/graph/tree_dp/subtree_depth_sum.hpp) | 相关 | [`graph/tree/reroot`](../include/graph/tree/reroot.hpp) |
| [`tree_dp/subtree_diameter.hpp`](https://maspypy.github.io/library/graph/tree_dp/subtree_diameter.hpp) | 相关 | [`graph/tree/reroot`](../include/graph/tree/reroot.hpp) |
| [`tree_dp/subtree_hash.hpp`](https://maspypy.github.io/library/graph/tree_dp/subtree_hash.hpp) | 相关 | [`graph/tree/subtree_types`](../include/graph/tree/subtree_types.hpp) |
| [`base.hpp`](https://maspypy.github.io/library/graph/base.hpp) | 已有 | [`graph/core/graph`](../include/graph/core/graph.hpp) |
| [`bipartite_edge_coloring.hpp`](https://maspypy.github.io/library/graph/bipartite_edge_coloring.hpp) | 已有 | [`graph/matching/edge_coloring`](../include/graph/matching/edge_coloring.hpp) |
| [`block_cut.hpp`](https://maspypy.github.io/library/graph/block_cut.hpp) | 已有 | [`graph/structure/extended_block_cut_trees`](../include/graph/structure/extended_block_cut_trees.hpp) |
| [`cactus.hpp`](https://maspypy.github.io/library/graph/cactus.hpp) | 已有 | [`graph/structure/cactus`](../include/graph/structure/cactus.hpp) |
| [`centroid_decomposition.hpp`](https://maspypy.github.io/library/graph/centroid_decomposition.hpp) | 已有 | [`graph/tree/centroid_decomposition`](../include/graph/tree/centroid_decomposition.hpp) |
| [`centroid_decomposition_old.hpp`](https://maspypy.github.io/library/graph/centroid_decomposition_old.hpp) | 已有 | [`graph/tree/centroid_decomposition`](../include/graph/tree/centroid_decomposition.hpp) |
| [`chromatic.hpp`](https://maspypy.github.io/library/graph/chromatic.hpp) | 已有 | [`graph/optimization/chromatic_number`](../include/graph/optimization/chromatic_number.hpp) |
| [`compress_tree.hpp`](https://maspypy.github.io/library/graph/compress_tree.hpp) | 已有 | [`graph/tree/auxiliary_tree`](../include/graph/tree/auxiliary_tree.hpp) |
| [`dag_path_cover.hpp`](https://maspypy.github.io/library/graph/dag_path_cover.hpp) | 已有 | [`graph/matching/dag_path_cover`](../include/graph/matching/dag_path_cover.hpp) |
| [`directed_mst.hpp`](https://maspypy.github.io/library/graph/directed_mst.hpp) | 已有 | [`graph/optimization/directed_mst`](../include/graph/optimization/directed_mst.hpp) |
| [`dominator_tree.hpp`](https://maspypy.github.io/library/graph/dominator_tree.hpp) | 已有 | [`graph/structure/dominator`](../include/graph/structure/dominator.hpp) |
| [`euler_walk.hpp`](https://maspypy.github.io/library/graph/euler_walk.hpp) | 已有 | [`graph/structure/euler_path`](../include/graph/structure/euler_path.hpp) |
| [`fast_lca.hpp`](https://maspypy.github.io/library/graph/fast_lca.hpp) | 已有 | [`graph/tree/lca_rmq`](../include/graph/tree/lca_rmq.hpp) |
| [`find_C4.hpp`](https://maspypy.github.io/library/graph/find_C4.hpp) | 已有 | [`graph/structure/four_cycles`](../include/graph/structure/four_cycles.hpp) |
| [`find_centroid.hpp`](https://maspypy.github.io/library/graph/find_centroid.hpp) | 已有 | [`graph/tree/centroid_decomposition`](../include/graph/tree/centroid_decomposition.hpp) |
| [`functional_graph.hpp`](https://maspypy.github.io/library/graph/functional_graph.hpp) | 已有 | [`graph/structure/functional_graph`](../include/graph/structure/functional_graph.hpp) |
| [`incremental_scc.hpp`](https://maspypy.github.io/library/graph/incremental_scc.hpp) | 已有 | [`graph/structure/strongly_connected_components`](../include/graph/structure/strongly_connected_components.hpp) |
| [`is_cactus.hpp`](https://maspypy.github.io/library/graph/is_cactus.hpp) | 已有 | [`graph/structure/cactus`](../include/graph/structure/cactus.hpp) |
| [`maximum_independent_set.hpp`](https://maspypy.github.io/library/graph/maximum_independent_set.hpp) | 已有 | [`graph/optimization/maximum_independent_set`](../include/graph/optimization/maximum_independent_set.hpp) |
| [`maximum_independent_set_weighted.hpp`](https://maspypy.github.io/library/graph/maximum_independent_set_weighted.hpp) | 已有 | [`graph/weighted_independent_set`](../include/graph/weighted_independent_set.hpp) |
| [`maximum_matching.hpp`](https://maspypy.github.io/library/graph/maximum_matching.hpp) | 已有 | [`graph/matching/blossom`](../include/graph/matching/blossom.hpp) · 复用一般图匹配，未分别移植各版本 |
| [`maximum_matching_ai.hpp`](https://maspypy.github.io/library/graph/maximum_matching_ai.hpp) | 已有 | [`graph/matching/blossom`](../include/graph/matching/blossom.hpp) · 复用一般图匹配，未分别移植各版本 |
| [`maximum_matching_size.hpp`](https://maspypy.github.io/library/graph/maximum_matching_size.hpp) | 已有 | [`graph/matching/blossom`](../include/graph/matching/blossom.hpp) · 复用一般图匹配，未分别移植各版本 |
| [`maximum_weighted_matching_ai.hpp`](https://maspypy.github.io/library/graph/maximum_weighted_matching_ai.hpp) | 已有 | [`graph/matching/weighted_blossom`](../include/graph/matching/weighted_blossom.hpp) |
| [`minimum_hamiltonian_cycle.hpp`](https://maspypy.github.io/library/graph/minimum_hamiltonian_cycle.hpp) | 已有 | [`graph/optimization/hamilton`](../include/graph/optimization/hamilton.hpp) · work(s,s) 可求回路 |
| [`minimum_spanning_tree.hpp`](https://maspypy.github.io/library/graph/minimum_spanning_tree.hpp) | 已有 | [`graph/core/graph`](../include/graph/core/graph.hpp) |
| [`prufer_code.hpp`](https://maspypy.github.io/library/graph/prufer_code.hpp) | 已有 | [`graph/tree/prufer`](../include/graph/tree/prufer.hpp) |
| [`range_to_range_graph.hpp`](https://maspypy.github.io/library/graph/range_to_range_graph.hpp) | 已有 | [`graph/paths/segment_edge_shortest_path`](../include/graph/paths/segment_edge_shortest_path.hpp) |
| [`reachability.hpp`](https://maspypy.github.io/library/graph/reachability.hpp) | 已有 | [`graph/paths/dag_reachability`](../include/graph/paths/dag_reachability.hpp) |
| [`stable_matching.hpp`](https://maspypy.github.io/library/graph/stable_matching.hpp) | 已有 | [`game/surreal_tree_duels_bargaining`](../include/game/surreal_tree_duels_bargaining.hpp) · Gale–Shapley 已在博弈论综合头文件中 |
| [`steiner_tree.hpp`](https://maspypy.github.io/library/graph/steiner_tree.hpp) | 已有 | [`graph/optimization/minimum_steiner_tree`](../include/graph/optimization/minimum_steiner_tree.hpp) |
| [`strongly_connected_component.hpp`](https://maspypy.github.io/library/graph/strongly_connected_component.hpp) | 已有 | [`graph/structure/strongly_connected_components`](../include/graph/structure/strongly_connected_components.hpp) |
| [`toposort.hpp`](https://maspypy.github.io/library/graph/toposort.hpp) | 已有 | [`graph/paths/dag_reachability`](../include/graph/paths/dag_reachability.hpp) |
| [`tree.hpp`](https://maspypy.github.io/library/graph/tree.hpp) | 已有 | [`graph/tree/hld`](../include/graph/tree/hld.hpp) |
| [`tree_all_distances.hpp`](https://maspypy.github.io/library/graph/tree_all_distances.hpp) | 已有 | [`graph/tree/distance_histogram`](../include/graph/tree/distance_histogram.hpp) |
| [`tree_diameter.hpp`](https://maspypy.github.io/library/graph/tree_diameter.hpp) | 已有 | [`graph/tree/tree_diameter`](../include/graph/tree/tree_diameter.hpp) |
| [`tree_of_unionfind.hpp`](https://maspypy.github.io/library/graph/tree_of_unionfind.hpp) | 已有 | [`graph/optimization/kruskal_tree`](../include/graph/optimization/kruskal_tree.hpp) |
| [`tutte_polynomial.hpp`](https://maspypy.github.io/library/graph/tutte_polynomial.hpp) | 已有 | [`comb/graph_count`](../include/comb/graph_count.hpp) |
| [`two_edge_component.hpp`](https://maspypy.github.io/library/graph/two_edge_component.hpp) | 已有 | [`graph/structure/lowlink`](../include/graph/structure/lowlink.hpp) |
| [`twosat.hpp`](https://maspypy.github.io/library/graph/twosat.hpp) | 已有 | [`graph/structure/two_sat`](../include/graph/structure/two_sat.hpp) |
| [`bitset/scc_bitset.hpp`](https://maspypy.github.io/library/graph/bitset/scc_bitset.hpp) | 已有 | [`graph/bitset_scc`](../include/graph/bitset_scc.hpp) |
| [`blackbox/complement_graph_bfs.hpp`](https://maspypy.github.io/library/graph/blackbox/complement_graph_bfs.hpp) | 已有 | [`graph/paths/complement_path`](../include/graph/paths/complement_path.hpp) |
| [`blackbox/complement_graph_distance.hpp`](https://maspypy.github.io/library/graph/blackbox/complement_graph_distance.hpp) | 已有 | [`graph/paths/complement_path`](../include/graph/paths/complement_path.hpp) |
| [`blackbox/complement_graph_unionfind.hpp`](https://maspypy.github.io/library/graph/blackbox/complement_graph_unionfind.hpp) | 已有 | [`graph/structure/complement_components`](../include/graph/structure/complement_components.hpp) |
| [`blackbox/mst.hpp`](https://maspypy.github.io/library/graph/blackbox/mst.hpp) | 已有 | [`graph/optimization/boruvka`](../include/graph/optimization/boruvka.hpp) |
| [`count/BEST.hpp`](https://maspypy.github.io/library/graph/count/BEST.hpp) | 已有 | [`graph/optimization/euler_count`](../include/graph/optimization/euler_count.hpp) |
| [`count/count_clique.hpp`](https://maspypy.github.io/library/graph/count/count_clique.hpp) | 已有 | [`graph/optimization/enumerate_cliques`](../include/graph/optimization/enumerate_cliques.hpp) |
| [`count/count_connected_subgraph.hpp`](https://maspypy.github.io/library/graph/count/count_connected_subgraph.hpp) | 已有 | [`comb/subgraphs`](../include/comb/subgraphs.hpp) |
| [`count/count_independent_set.hpp`](https://maspypy.github.io/library/graph/count/count_independent_set.hpp) | 已有 | [`comb/subgraphs`](../include/comb/subgraphs.hpp) |
| [`count/count_labeled_bipartite.hpp`](https://maspypy.github.io/library/graph/count/count_labeled_bipartite.hpp) | 已有 | [`comb/series`](../include/comb/series.hpp) |
| [`count/count_labeled_connected.hpp`](https://maspypy.github.io/library/graph/count/count_labeled_connected.hpp) | 已有 | [`comb/series`](../include/comb/series.hpp) |
| [`count/count_labeled_forest.hpp`](https://maspypy.github.io/library/graph/count/count_labeled_forest.hpp) | 已有 | [`comb/series`](../include/comb/series.hpp) |
| [`count/count_labeled_strong_tournament.hpp`](https://maspypy.github.io/library/graph/count/count_labeled_strong_tournament.hpp) | 已有 | [`comb/series`](../include/comb/series.hpp) |
| [`count/count_labeled_tree.hpp`](https://maspypy.github.io/library/graph/count/count_labeled_tree.hpp) | 已有 | [`comb/trees`](../include/comb/trees.hpp) |
| [`count/count_spanning_tree.hpp`](https://maspypy.github.io/library/graph/count/count_spanning_tree.hpp) | 已有 | [`comb/trees`](../include/comb/trees.hpp) |
| [`count/count_tree_by_root_degree.hpp`](https://maspypy.github.io/library/graph/count/count_tree_by_root_degree.hpp) | 已有 | [`comb/trees`](../include/comb/trees.hpp) |
| [`count/count_unlabeled_tree.hpp`](https://maspypy.github.io/library/graph/count/count_unlabeled_tree.hpp) | 已有 | [`comb/structures`](../include/comb/structures.hpp) |
| [`ds/incremental_bridge_connectivity.hpp`](https://maspypy.github.io/library/graph/ds/incremental_bridge_connectivity.hpp) | 已有 | [`graph/dynamic/incremental_bridge_connectivity`](../include/graph/dynamic/incremental_bridge_connectivity.hpp) |
| [`ds/lct_node_base.hpp`](https://maspypy.github.io/library/graph/ds/lct_node_base.hpp) | 已有 | [`graph/dynamic/link_cut`](../include/graph/dynamic/link_cut.hpp) |
| [`ds/lct_node_monoid.hpp`](https://maspypy.github.io/library/graph/ds/lct_node_monoid.hpp) | 已有 | [`graph/dynamic/link_cut`](../include/graph/dynamic/link_cut.hpp) |
| [`ds/link_cut_tree.hpp`](https://maspypy.github.io/library/graph/ds/link_cut_tree.hpp) | 已有 | [`graph/dynamic/link_cut`](../include/graph/dynamic/link_cut.hpp) |
| [`ds/mo_on_tree.hpp`](https://maspypy.github.io/library/graph/ds/mo_on_tree.hpp) | 已有 | [`graph/tree/tree_mo`](../include/graph/tree/tree_mo.hpp) · 本库另有带修树上莫队 |
| [`ds/remove_one_edge_connectivity.hpp`](https://maspypy.github.io/library/graph/ds/remove_one_edge_connectivity.hpp) | 已有 | [`graph/structure/failure_connectivity`](../include/graph/structure/failure_connectivity.hpp) |
| [`ds/remove_one_vertex_connectivity.hpp`](https://maspypy.github.io/library/graph/ds/remove_one_vertex_connectivity.hpp) | 已有 | [`graph/structure/failure_connectivity`](../include/graph/structure/failure_connectivity.hpp) |
| [`ds/static_toptree.hpp`](https://maspypy.github.io/library/graph/ds/static_toptree.hpp) | 已有 | [`graph/tree/static_top_tree`](../include/graph/tree/static_top_tree.hpp) |
| [`shortest_path/K_shortest_path.hpp`](https://maspypy.github.io/library/graph/shortest_path/K_shortest_path.hpp) | 已有 | [`graph/paths/k_shortest_path`](../include/graph/paths/k_shortest_path.hpp) |
| [`shortest_path/K_shortest_walk.hpp`](https://maspypy.github.io/library/graph/shortest_path/K_shortest_walk.hpp) | 已有 | [`graph/paths/k_shortest_walk`](../include/graph/paths/k_shortest_walk.hpp) |
| [`shortest_path/bellman_ford.hpp`](https://maspypy.github.io/library/graph/shortest_path/bellman_ford.hpp) | 已有 | [`graph/paths/shortest_path`](../include/graph/paths/shortest_path.hpp) |
| [`shortest_path/bfs_01.hpp`](https://maspypy.github.io/library/graph/shortest_path/bfs_01.hpp) | 已有 | [`graph/paths/shortest_path`](../include/graph/paths/shortest_path.hpp) |
| [`shortest_path/dial.hpp`](https://maspypy.github.io/library/graph/shortest_path/dial.hpp) | 已有 | [`graph/paths/shortest_path`](../include/graph/paths/shortest_path.hpp) |
| [`shortest_path/dijkstra.hpp`](https://maspypy.github.io/library/graph/shortest_path/dijkstra.hpp) | 已有 | [`graph/paths/shortest_path`](../include/graph/paths/shortest_path.hpp) |
| [`shortest_path/nonzero_group_product_shortest_path.hpp`](https://maspypy.github.io/library/graph/shortest_path/nonzero_group_product_shortest_path.hpp) | 已有 | [`graph/nonzero_path`](../include/graph/nonzero_path.hpp) |
| [`shortest_path/restore_path.hpp`](https://maspypy.github.io/library/graph/shortest_path/restore_path.hpp) | 已有 | [`graph/paths/shortest_path`](../include/graph/paths/shortest_path.hpp) |
| [`shortest_path/warshall_floyd.hpp`](https://maspypy.github.io/library/graph/shortest_path/warshall_floyd.hpp) | 已有 | [`graph/paths/shortest_path`](../include/graph/paths/shortest_path.hpp) |
| [`tree_dp/rerooting_dp.hpp`](https://maspypy.github.io/library/graph/tree_dp/rerooting_dp.hpp) | 已有 | [`graph/tree/reroot`](../include/graph/tree/reroot.hpp) |

<a id="group-flow"></a>
### 网络流与匹配 · `flow`

| 上游头文件 | 基线 | 本地入口或说明 |
|---|---|---|
| [`convex_min_cost_flow.hpp`](https://maspypy.github.io/library/flow/convex_min_cost_flow.hpp) | 未定位 | 第三批 [分段凸费用流](../include/graph/flow/mincostflow_nonegativeloop.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/convex_flow) |
| [`dynamic_mcf_on_line.hpp`](https://maspypy.github.io/library/flow/dynamic_mcf_on_line.hpp) | 未定位 | 复用 [直线源汇增删与最小费用环流](../include/graph/flow/b-flow.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/line_terminals) |
| [`longest_shortest_path.hpp`](https://maspypy.github.io/library/flow/longest_shortest_path.hpp) | 未定位 | 第五批 [延长最短路的最小费用与方案](../include/graph/flow/lengthen_shortest_path.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/lengthen_shortest_path) |
| [`rank_maximal_bipartite_matching.hpp`](https://maspypy.github.io/library/flow/rank_maximal_bipartite_matching.hpp) | 未定位 | 本轮新增 [按偏好等级最大化匹配](../include/graph/rank_maximal.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/rank_maximal) |
| [`bipartite_matching_dense.hpp`](https://maspypy.github.io/library/flow/bipartite_matching_dense.hpp) | 相关 | [`graph/matching/bipartite_matching`](../include/graph/matching/bipartite_matching.hpp) · 稠密二分图的位集匹配 |
| [`cyclic_b_flow.hpp`](https://maspypy.github.io/library/flow/cyclic_b_flow.hpp) | 相关 | [`graph/flow/b-flow`](../include/graph/flow/b-flow.hpp) |
| [`dual_mcf.hpp`](https://maspypy.github.io/library/flow/dual_mcf.hpp) | 相关 | [`graph/flow/mincostflow_nonegativeloop`](../include/graph/flow/mincostflow_nonegativeloop.hpp) |
| [`incremental_maxflow.hpp`](https://maspypy.github.io/library/flow/incremental_maxflow.hpp) | 相关 | [`graph/flow/maxflow`](../include/graph/flow/maxflow.hpp) · 需核对加边或修改容量后的增量求流约定 |
| [`min_cost_matching_on_line.hpp`](https://maspypy.github.io/library/flow/min_cost_matching_on_line.hpp) | 相关 | [`dp/ordered_matching`](../include/dp/ordered_matching.hpp) · 直线上带数量的最小费用匹配 |
| [`path_matching.hpp`](https://maspypy.github.io/library/flow/path_matching.hpp) | 相关 | [`dp/independent_path`](../include/dp/independent_path.hpp) |
| [`unbalanced_transportation.hpp`](https://maspypy.github.io/library/flow/unbalanced_transportation.hpp) | 相关 | [`graph/network_simplex`](../include/graph/network_simplex.hpp) |
| [`binary_optimization.hpp`](https://maspypy.github.io/library/flow/binary_optimization.hpp) | 已有 | [`graph/flow/submodular_optimization_via_graph_cut`](../include/graph/flow/submodular_optimization_via_graph_cut.hpp) |
| [`bipartite_matching.hpp`](https://maspypy.github.io/library/flow/bipartite_matching.hpp) | 已有 | [`graph/matching/bipartite_matching`](../include/graph/matching/bipartite_matching.hpp) |
| [`gomory_hu_tree.hpp`](https://maspypy.github.io/library/flow/gomory_hu_tree.hpp) | 已有 | [`graph/flow/gomory_hu`](../include/graph/flow/gomory_hu.hpp) |
| [`hungarian.hpp`](https://maspypy.github.io/library/flow/hungarian.hpp) | 已有 | [`graph/matching/kuhn_munkres`](../include/graph/matching/kuhn_munkres.hpp) |
| [`k_ary_optimization.hpp`](https://maspypy.github.io/library/flow/k_ary_optimization.hpp) | 已有 | [`graph/flow/submodular_optimization_via_graph_cut`](../include/graph/flow/submodular_optimization_via_graph_cut.hpp) · 可用图割的有界整数变量建模 |
| [`maxflow.hpp`](https://maspypy.github.io/library/flow/maxflow.hpp) | 已有 | [`graph/flow/maxflow`](../include/graph/flow/maxflow.hpp) |
| [`maxflow_with_lower_bound.hpp`](https://maspypy.github.io/library/flow/maxflow_with_lower_bound.hpp) | 已有 | [`graph/flow/maxflow_lowerbound`](../include/graph/flow/maxflow_lowerbound.hpp) |
| [`min_cost_b_flow.hpp`](https://maspypy.github.io/library/flow/min_cost_b_flow.hpp) | 已有 | [`graph/network_simplex`](../include/graph/network_simplex.hpp) |
| [`min_cost_flow.hpp`](https://maspypy.github.io/library/flow/min_cost_flow.hpp) | 已有 | [`graph/flow/mincostflow_nonegativeloop`](../include/graph/flow/mincostflow_nonegativeloop.hpp) |

<a id="group-string"></a>
### 字符串 · `string`

| 上游头文件 | 基线 | 本地入口或说明 |
|---|---|---|
| [`count_unbordered_string.hpp`](https://maspypy.github.io/library/string/count_unbordered_string.hpp) | 未定位 | 第三批 [无非空真 Border 的字符串计数](../include/string/extra/unbordered.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/string/unbordered) |
| [`deque_rolling_hash.hpp`](https://maspypy.github.io/library/string/deque_rolling_hash.hpp) | 未定位 | 本轮新增 [双端滚动哈希](../include/string/extra/deque_hash.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/string/deque_hash) |
| [`inverse_manacher.hpp`](https://maspypy.github.io/library/string/inverse_manacher.hpp) | 未定位 | 本轮新增 [Z、后缀数组与回文半径反构](../include/string/extra/inverse_string.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/string/inverse_string) |
| [`inverse_suffix_array.hpp`](https://maspypy.github.io/library/string/inverse_suffix_array.hpp) | 未定位 | 本轮新增 [Z、后缀数组与回文半径反构](../include/string/extra/inverse_string.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/string/inverse_string) |
| [`inverse_z_algorithm.hpp`](https://maspypy.github.io/library/string/inverse_z_algorithm.hpp) | 未定位 | 本轮新增 [Z、后缀数组与回文半径反构](../include/string/extra/inverse_string.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/string/inverse_string) |
| [`lex_max_suffix_for_all_prefix.hpp`](https://maspypy.github.io/library/string/lex_max_suffix_for_all_prefix.hpp) | 未定位 | 第三批 [所有前缀的最小、最大与非支配后缀](../include/string/extra/prefix_suffix.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/string/prefix_suffix) |
| [`lex_min_suffix_for_all_prefix.hpp`](https://maspypy.github.io/library/string/lex_min_suffix_for_all_prefix.hpp) | 未定位 | 第三批 [所有前缀的最小、最大与非支配后缀](../include/string/extra/prefix_suffix.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/string/prefix_suffix) |
| [`non_dominated_suffix.hpp`](https://maspypy.github.io/library/string/non_dominated_suffix.hpp) | 未定位 | 第三批 [所有前缀的最小、最大与非支配后缀](../include/string/extra/prefix_suffix.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/string/prefix_suffix) |
| [`online_z_algorithm.hpp`](https://maspypy.github.io/library/string/online_z_algorithm.hpp) | 未定位 | 本轮新增 [在线 Z 函数](../include/string/extra/online_z.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/string/online_z) |
| [`prefix_substring_LCS.hpp`](https://maspypy.github.io/library/string/prefix_substring_LCS.hpp) | 未定位 | 第三批 [前缀与子串的批量 LCS](../include/string/extra/prefix_substring_lcs.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/string/prefix_substring_lcs) |
| [`substring_abundant_string.hpp`](https://maspypy.github.io/library/string/substring_abundant_string.hpp) | 未定位 | 本批新增或扩展 [不同子串数最大的二进制串](../include/string/extra/abundant_binary.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/string/abundant_binary) |
| [`aho_corasick_for_general_trie.hpp`](https://maspypy.github.io/library/string/aho_corasick_for_general_trie.hpp) | 相关 | [`string/aho_corasick`](../include/string/aho_corasick.hpp) |
| [`all_pairs_lcp.hpp`](https://maspypy.github.io/library/string/all_pairs_lcp.hpp) | 相关 | [`string/suffix_stats`](../include/string/suffix_stats.hpp) · 本库可统计后缀对 LCP 总和，未确认支持多串逐对查询 |
| [`basic_substring_structure.hpp`](https://maspypy.github.io/library/string/basic_substring_structure.hpp) | 相关 | [`string/substring_index`](../include/string/substring_index.hpp) · Basic Substring Structure 专用结构 |
| [`enumerate_occurrences.hpp`](https://maspypy.github.io/library/string/enumerate_occurrences.hpp) | 相关 | [`string/substring_index`](../include/string/substring_index.hpp) · 批量枚举多个模式的有序出现位置 |
| [`generalized_suffix_automaton.hpp`](https://maspypy.github.io/library/string/generalized_suffix_automaton.hpp) | 相关 | [`string/modules/sam_core`](../include/string/modules/sam_core.hpp) · 本库可从根分次插入多串，未对齐 Trie 直接建图的复杂度 |
| [`many_string_compare.hpp`](https://maspypy.github.io/library/string/many_string_compare.hpp) | 相关 | [`string/suffix_array`](../include/string/suffix_array.hpp) |
| [`periods.hpp`](https://maspypy.github.io/library/string/periods.hpp) | 相关 | [`string/border_tree`](../include/string/border_tree.hpp) · [`string/z_function`](../include/string/z_function.hpp) · 可从 border 或 Z 数组得到周期，缺全部周期的独立封装 |
| [`rolling_hash_field.hpp`](https://maspypy.github.io/library/string/rolling_hash_field.hpp) | 相关 | [`string/extra/multi_hash`](../include/string/extra/multi_hash.hpp) |
| [`sort_substrings.hpp`](https://maspypy.github.io/library/string/sort_substrings.hpp) | 相关 | [`string/suffix_array`](../include/string/suffix_array.hpp) |
| [`substring_shortest_border.hpp`](https://maspypy.github.io/library/string/substring_shortest_border.hpp) | 相关 | [`string/border_tree`](../include/string/border_tree.hpp) · 求各子串的最短 border |
| [`suffix_lcp_change.hpp`](https://maspypy.github.io/library/string/suffix_lcp_change.hpp) | 相关 | [`string/suffix_array`](../include/string/suffix_array.hpp) · 按后缀排名报告 LCP 变化 |
| [`trie_map.hpp`](https://maspypy.github.io/library/string/trie_map.hpp) | 相关 | [`string/sparse_ac`](../include/string/sparse_ac.hpp) |
| [`wildcard_pattern_matching.hpp`](https://maspypy.github.io/library/string/wildcard_pattern_matching.hpp) | 相关 | [`string/hamming_ntt`](../include/string/hamming_ntt.hpp) · 本库 Hamming 接口只处理模式一侧的通配符 |
| [`count_subsequence.hpp`](https://maspypy.github.io/library/string/count_subsequence.hpp) | 已有 | [`string/counting_dp`](../include/string/counting_dp.hpp) |
| [`double_ended_palindromic_tree.hpp`](https://maspypy.github.io/library/string/double_ended_palindromic_tree.hpp) | 已有 | [`string/deque_eertree`](../include/string/deque_eertree.hpp) |
| [`edit_distance.hpp`](https://maspypy.github.io/library/string/edit_distance.hpp) | 已有 | [`string/sequence_dp`](../include/string/sequence_dp.hpp) |
| [`find_runs.hpp`](https://maspypy.github.io/library/string/find_runs.hpp) | 已有 | [`string/runs`](../include/string/runs.hpp) |
| [`is_subsequence.hpp`](https://maspypy.github.io/library/string/is_subsequence.hpp) | 已有 | [`string/subsequence_automaton`](../include/string/subsequence_automaton.hpp) |
| [`is_substring.hpp`](https://maspypy.github.io/library/string/is_substring.hpp) | 已有 | [`string/sam`](../include/string/sam.hpp) |
| [`kmp.hpp`](https://maspypy.github.io/library/string/kmp.hpp) | 已有 | [`string/kmp`](../include/string/kmp.hpp) |
| [`longest_common_subsequence.hpp`](https://maspypy.github.io/library/string/longest_common_subsequence.hpp) | 已有 | [`string/bitset_lcs`](../include/string/bitset_lcs.hpp) |
| [`longest_common_substring.hpp`](https://maspypy.github.io/library/string/longest_common_substring.hpp) | 已有 | [`string/modules/sam_core`](../include/string/modules/sam_core.hpp) |
| [`lyndon.hpp`](https://maspypy.github.io/library/string/lyndon.hpp) | 已有 | [`string/lyndon`](../include/string/lyndon.hpp) |
| [`manacher.hpp`](https://maspypy.github.io/library/string/manacher.hpp) | 已有 | [`string/manacher`](../include/string/manacher.hpp) |
| [`minimum_cyclic_shift.hpp`](https://maspypy.github.io/library/string/minimum_cyclic_shift.hpp) | 已有 | [`string/lyndon`](../include/string/lyndon.hpp) |
| [`palindrome_decomposition_dp.hpp`](https://maspypy.github.io/library/string/palindrome_decomposition_dp.hpp) | 已有 | [`string/palindrome_dp`](../include/string/palindrome_dp.hpp) |
| [`palindromic_tree.hpp`](https://maspypy.github.io/library/string/palindromic_tree.hpp) | 已有 | [`string/eertree`](../include/string/eertree.hpp) |
| [`rolling_hash.hpp`](https://maspypy.github.io/library/string/rolling_hash.hpp) | 已有 | [`string/rolling_hash`](../include/string/rolling_hash.hpp) |
| [`rolling_hash_2d.hpp`](https://maspypy.github.io/library/string/rolling_hash_2d.hpp) | 已有 | [`string/rolling_hash_2d`](../include/string/rolling_hash_2d.hpp) |
| [`run_length.hpp`](https://maspypy.github.io/library/string/run_length.hpp) | 已有 | [`string/rle`](../include/string/rle.hpp) |
| [`suffix_array.hpp`](https://maspypy.github.io/library/string/suffix_array.hpp) | 已有 | [`string/suffix_array`](../include/string/suffix_array.hpp) |
| [`suffix_automaton.hpp`](https://maspypy.github.io/library/string/suffix_automaton.hpp) | 已有 | [`string/sam`](../include/string/sam.hpp) |
| [`suffix_tree.hpp`](https://maspypy.github.io/library/string/suffix_tree.hpp) | 已有 | [`string/suffix_tree`](../include/string/suffix_tree.hpp) |
| [`trie.hpp`](https://maspypy.github.io/library/string/trie.hpp) | 已有 | [`string/trie`](../include/string/trie.hpp) |
| [`z_algorithm.hpp`](https://maspypy.github.io/library/string/z_algorithm.hpp) | 已有 | [`string/z_function`](../include/string/z_function.hpp) |
| [`split.hpp`](https://maspypy.github.io/library/string/split.hpp) | 单列 | 通用工具或骨架 |

<a id="group-poly"></a>
### 多项式与生成函数 · `poly`

| 上游头文件 | 基线 | 本地入口或说明 |
|---|---|---|
| [`2d/compositional_inverse_2d.hpp`](https://maspypy.github.io/library/poly/2d/compositional_inverse_2d.hpp) | 未定位 | 第三批 [二元形式幂级数复合逆](../include/comb/extra/revert_2d.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/poly/revert_2d) |
| [`2d/fps_exp_2d.hpp`](https://maspypy.github.io/library/poly/2d/fps_exp_2d.hpp) | 未定位 | 本轮新增 [多元截断形式幂级数](../include/comb/multivariate.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/poly/multivariate_fps) |
| [`2d/fps_log_2d.hpp`](https://maspypy.github.io/library/poly/2d/fps_log_2d.hpp) | 未定位 | 本轮新增 [多元截断形式幂级数](../include/comb/multivariate.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/poly/multivariate_fps) |
| [`2d/fps_pow_1_2d.hpp`](https://maspypy.github.io/library/poly/2d/fps_pow_1_2d.hpp) | 未定位 | 本轮新增 [多元截断形式幂级数](../include/comb/multivariate.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/poly/multivariate_fps) |
| [`2d/fps_pow_2d.hpp`](https://maspypy.github.io/library/poly/2d/fps_pow_2d.hpp) | 未定位 | 本轮新增 [多元截断形式幂级数](../include/comb/multivariate.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/poly/multivariate_fps) |
| [`composed_product.hpp`](https://maspypy.github.io/library/poly/composed_product.hpp) | 未定位 | 第三批 [多项式根的复合和与复合积](../include/comb/extra/composed_roots.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/poly/composed_roots) |
| [`composed_sum.hpp`](https://maspypy.github.io/library/poly/composed_sum.hpp) | 未定位 | 第三批 [多项式根的复合和与复合积](../include/comb/extra/composed_roots.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/poly/composed_roots) |
| [`convolution_karatsuba.hpp`](https://maspypy.github.io/library/poly/convolution_karatsuba.hpp) | 未定位 | 第三批 [Karatsuba 分治卷积](../include/comb/extra/karatsuba.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/poly/karatsuba) |
| [`find_roots_of_polynomial.hpp`](https://maspypy.github.io/library/poly/find_roots_of_polynomial.hpp) | 未定位 | 本批新增或扩展 [质数域多项式求根](../include/comb/fps.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/poly/root_candidates) |
| [`partial_frac_decomposition_1.hpp`](https://maspypy.github.io/library/poly/partial_frac_decomposition_1.hpp) | 未定位 | 本轮新增 [部分分式分解](../include/comb/extra/partial_fractions.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/poly/partial_fractions) |
| [`product_of_f_rk_x.hpp`](https://maspypy.github.io/library/poly/product_of_f_rk_x.hpp) | 未定位 | 第四批 [等比缩放连乘与前后缀积之和](../include/comb/extra/series_products.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/poly/series_products) |
| [`simd_ntt.hpp`](https://maspypy.github.io/library/poly/simd_ntt.hpp) | 未定位 | 复用 [快速数论变换 NTT](../include/comb/ntt.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/poly/ntt) |
| [`sum_of_prefix_suffix_products.hpp`](https://maspypy.github.io/library/poly/sum_of_prefix_suffix_products.hpp) | 未定位 | 第四批 [等比缩放连乘与前后缀积之和](../include/comb/extra/series_products.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/poly/series_products) |
| [`online/online_division.hpp`](https://maspypy.github.io/library/poly/online/online_division.hpp) | 未定位 | 本轮新增 [在线形式幂级数运算](../include/comb/extra/online_fps.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/poly/online_fps) |
| [`online/online_exp.hpp`](https://maspypy.github.io/library/poly/online/online_exp.hpp) | 未定位 | 本轮新增 [在线形式幂级数运算](../include/comb/extra/online_fps.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/poly/online_fps) |
| [`online/online_inv.hpp`](https://maspypy.github.io/library/poly/online/online_inv.hpp) | 未定位 | 本轮新增 [在线形式幂级数运算](../include/comb/extra/online_fps.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/poly/online_fps) |
| [`online/online_log.hpp`](https://maspypy.github.io/library/poly/online/online_log.hpp) | 未定位 | 本轮新增 [在线形式幂级数运算](../include/comb/extra/online_fps.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/poly/online_fps) |
| [`online/online_pow.hpp`](https://maspypy.github.io/library/poly/online/online_pow.hpp) | 未定位 | 本轮新增 [在线形式幂级数运算](../include/comb/extra/online_fps.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/poly/online_fps) |
| [`2d/convolution2d.hpp`](https://maspypy.github.io/library/poly/2d/convolution2d.hpp) | 相关 | [`comb/extra/translation`](../include/comb/extra/translation.hpp) · 平移转移与一般二维卷积的输出边界不同 |
| [`composition_f_1_minus_ex.hpp`](https://maspypy.github.io/library/poly/composition_f_1_minus_ex.hpp) | 相关 | [`comb/composition`](../include/comb/composition.hpp) · 已有通用复合，缺特殊内函数的优化接口 |
| [`composition_f_a_plus_bx.hpp`](https://maspypy.github.io/library/poly/composition_f_a_plus_bx.hpp) | 相关 | [`comb/composition`](../include/comb/composition.hpp) · 已有通用复合，缺特殊内函数的优化接口 |
| [`composition_f_a_plus_bx_div_c_plus_dx.hpp`](https://maspypy.github.io/library/poly/composition_f_a_plus_bx_div_c_plus_dx.hpp) | 相关 | [`comb/composition`](../include/comb/composition.hpp) · 已有通用复合，缺特殊内函数的优化接口 |
| [`composition_f_ex.hpp`](https://maspypy.github.io/library/poly/composition_f_ex.hpp) | 相关 | [`comb/composition`](../include/comb/composition.hpp) · 已有通用复合，缺特殊内函数的优化接口 |
| [`composition_f_ex_minus_1.hpp`](https://maspypy.github.io/library/poly/composition_f_ex_minus_1.hpp) | 相关 | [`comb/composition`](../include/comb/composition.hpp) · 已有通用复合，缺特殊内函数的优化接口 |
| [`composition_f_log_1_minus_x.hpp`](https://maspypy.github.io/library/poly/composition_f_log_1_minus_x.hpp) | 相关 | [`comb/composition`](../include/comb/composition.hpp) · 已有通用复合，缺特殊内函数的优化接口 |
| [`composition_f_x_plus_1x.hpp`](https://maspypy.github.io/library/poly/composition_f_x_plus_1x.hpp) | 相关 | [`comb/composition`](../include/comb/composition.hpp) · 已有通用复合，缺特殊内函数的优化接口 |
| [`convolution_huge.hpp`](https://maspypy.github.io/library/poly/convolution_huge.hpp) | 相关 | [`comb/ntt`](../include/comb/ntt.hpp) |
| [`convolution_leq.hpp`](https://maspypy.github.io/library/poly/convolution_leq.hpp) | 相关 | [`comb/convolution`](../include/comb/convolution.hpp) |
| [`convolution_mod_2.hpp`](https://maspypy.github.io/library/poly/convolution_mod_2.hpp) | 相关 | [`comb/convolution`](../include/comb/convolution.hpp) |
| [`convolution_naive.hpp`](https://maspypy.github.io/library/poly/convolution_naive.hpp) | 相关 | [`comb/ntt`](../include/comb/ntt.hpp) |
| [`convolution_u64.hpp`](https://maspypy.github.io/library/poly/convolution_u64.hpp) | 相关 | [`comb/convolution`](../include/comb/convolution.hpp) |
| [`egf_convolution.hpp`](https://maspypy.github.io/library/poly/egf_convolution.hpp) | 相关 | [`comb/series`](../include/comb/series.hpp) |
| [`from_log_differentiation.hpp`](https://maspypy.github.io/library/poly/from_log_differentiation.hpp) | 相关 | [`comb/fps`](../include/comb/fps.hpp) |
| [`multipoint_evaluation_for_prefix_product.hpp`](https://maspypy.github.io/library/poly/multipoint_evaluation_for_prefix_product.hpp) | 相关 | [`comb/fps`](../include/comb/fps.hpp) · 前缀乘积的多点求值 |
| [`multivar_convolution_cyclic.hpp`](https://maspypy.github.io/library/poly/multivar_convolution_cyclic.hpp) | 相关 | [`comb/multivariate`](../include/comb/multivariate.hpp) · 多元循环卷积 |
| [`prefix_product_of_poly.hpp`](https://maspypy.github.io/library/poly/prefix_product_of_poly.hpp) | 相关 | [`comb/fps`](../include/comb/fps.hpp) |
| [`product_of_one_minus_xn.hpp`](https://maspypy.github.io/library/poly/product_of_one_minus_xn.hpp) | 相关 | [`comb/sequences`](../include/comb/sequences.hpp) |
| [`product_of_one_plus_xn.hpp`](https://maspypy.github.io/library/poly/product_of_one_plus_xn.hpp) | 相关 | [`comb/sequences`](../include/comb/sequences.hpp) |
| [`product_of_pow_of_linear.hpp`](https://maspypy.github.io/library/poly/product_of_pow_of_linear.hpp) | 相关 | [`comb/fps`](../include/comb/fps.hpp) |
| [`schroder.hpp`](https://maspypy.github.io/library/poly/schroder.hpp) | 相关 | [`comb/recurrence`](../include/comb/recurrence.hpp) |
| [`slice_rational_fps.hpp`](https://maspypy.github.io/library/poly/slice_rational_fps.hpp) | 相关 | [`comb/multivariate`](../include/comb/multivariate.hpp) |
| [`sparse_exp_of_div.hpp`](https://maspypy.github.io/library/poly/sparse_exp_of_div.hpp) | 相关 | [`comb/fps`](../include/comb/fps.hpp) |
| [`sum_of_C_negative.hpp`](https://maspypy.github.io/library/poly/sum_of_C_negative.hpp) | 相关 | [`comb/counting`](../include/comb/counting.hpp) |
| [`sum_of_exp_bx.hpp`](https://maspypy.github.io/library/poly/sum_of_exp_bx.hpp) | 相关 | [`comb/fps`](../include/comb/fps.hpp) |
| [`sum_of_power_of_roots.hpp`](https://maspypy.github.io/library/poly/sum_of_power_of_roots.hpp) | 相关 | [`comb/fps`](../include/comb/fps.hpp) |
| [`sum_of_rationals.hpp`](https://maspypy.github.io/library/poly/sum_of_rationals.hpp) | 相关 | [`comb/fps`](../include/comb/fps.hpp) |
| [`transposed_ntt.hpp`](https://maspypy.github.io/library/poly/transposed_ntt.hpp) | 相关 | [`comb/ntt`](../include/comb/ntt.hpp) |
| [`mod_2/convolution.hpp`](https://maspypy.github.io/library/poly/mod_2/convolution.hpp) | 相关 | [`comb/convolution`](../include/comb/convolution.hpp) |
| [`mod_2/fps_inv.hpp`](https://maspypy.github.io/library/poly/mod_2/fps_inv.hpp) | 相关 | [`comb/fps`](../include/comb/fps.hpp) |
| [`mod_2/power_projection.hpp`](https://maspypy.github.io/library/poly/mod_2/power_projection.hpp) | 相关 | [`comb/composition`](../include/comb/composition.hpp) |
| [`online/online_convolution_garner.hpp`](https://maspypy.github.io/library/poly/online/online_convolution_garner.hpp) | 相关 | [`comb/online`](../include/comb/online.hpp) |
| [`online/online_exp_garner.hpp`](https://maspypy.github.io/library/poly/online/online_exp_garner.hpp) | 相关 | [`comb/online`](../include/comb/online.hpp) · 已有在线卷积，缺逐项输入的 FPS 运算接口 |
| [`online/online_square.hpp`](https://maspypy.github.io/library/poly/online/online_square.hpp) | 相关 | 本轮新增 [在线形式幂级数运算](../include/comb/extra/online_fps.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/poly/online_fps) |
| [`2d/fps_inv_2d.hpp`](https://maspypy.github.io/library/poly/2d/fps_inv_2d.hpp) | 已有 | [`comb/multivariate`](../include/comb/multivariate.hpp) |
| [`coef_of_rational_fps.hpp`](https://maspypy.github.io/library/poly/coef_of_rational_fps.hpp) | 已有 | [`comb/recurrence`](../include/comb/recurrence.hpp) |
| [`coef_of_rational_fps_2d.hpp`](https://maspypy.github.io/library/poly/coef_of_rational_fps_2d.hpp) | 已有 | [`comb/multivariate`](../include/comb/multivariate.hpp) |
| [`composition.hpp`](https://maspypy.github.io/library/poly/composition.hpp) | 已有 | [`comb/composition`](../include/comb/composition.hpp) |
| [`compositional_inverse.hpp`](https://maspypy.github.io/library/poly/compositional_inverse.hpp) | 已有 | [`comb/composition`](../include/comb/composition.hpp) |
| [`compositional_inverse_old.hpp`](https://maspypy.github.io/library/poly/compositional_inverse_old.hpp) | 已有 | [`comb/composition`](../include/comb/composition.hpp) |
| [`convolution.hpp`](https://maspypy.github.io/library/poly/convolution.hpp) | 已有 | [`comb/ntt`](../include/comb/ntt.hpp) |
| [`convolution_all.hpp`](https://maspypy.github.io/library/poly/convolution_all.hpp) | 已有 | [`comb/fps`](../include/comb/fps.hpp) |
| [`convolution_fft.hpp`](https://maspypy.github.io/library/poly/convolution_fft.hpp) | 已有 | [`comb/fft`](../include/comb/fft.hpp) |
| [`differentiate.hpp`](https://maspypy.github.io/library/poly/differentiate.hpp) | 已有 | [`comb/fps`](../include/comb/fps.hpp) |
| [`fft.hpp`](https://maspypy.github.io/library/poly/fft.hpp) | 已有 | [`comb/fft`](../include/comb/fft.hpp) |
| [`fps_div.hpp`](https://maspypy.github.io/library/poly/fps_div.hpp) | 已有 | [`comb/fps`](../include/comb/fps.hpp) |
| [`fps_exp.hpp`](https://maspypy.github.io/library/poly/fps_exp.hpp) | 已有 | [`comb/fps`](../include/comb/fps.hpp) |
| [`fps_inv.hpp`](https://maspypy.github.io/library/poly/fps_inv.hpp) | 已有 | [`comb/fps`](../include/comb/fps.hpp) |
| [`fps_log.hpp`](https://maspypy.github.io/library/poly/fps_log.hpp) | 已有 | [`comb/fps`](../include/comb/fps.hpp) |
| [`fps_pow.hpp`](https://maspypy.github.io/library/poly/fps_pow.hpp) | 已有 | [`comb/fps`](../include/comb/fps.hpp) |
| [`fps_sqrt.hpp`](https://maspypy.github.io/library/poly/fps_sqrt.hpp) | 已有 | [`comb/fps`](../include/comb/fps.hpp) |
| [`integrate.hpp`](https://maspypy.github.io/library/poly/integrate.hpp) | 已有 | [`comb/fps`](../include/comb/fps.hpp) |
| [`lagrange_interpolate_iota.hpp`](https://maspypy.github.io/library/poly/lagrange_interpolate_iota.hpp) | 已有 | [`comb/interpolation`](../include/comb/interpolation.hpp) |
| [`middle_product.hpp`](https://maspypy.github.io/library/poly/middle_product.hpp) | 已有 | [`comb/ntt`](../include/comb/ntt.hpp) |
| [`multipoint.hpp`](https://maspypy.github.io/library/poly/multipoint.hpp) | 已有 | [`comb/fps`](../include/comb/fps.hpp) |
| [`multivar_convolution.hpp`](https://maspypy.github.io/library/poly/multivar_convolution.hpp) | 已有 | [`comb/multivariate`](../include/comb/multivariate.hpp) |
| [`ntt.hpp`](https://maspypy.github.io/library/poly/ntt.hpp) | 已有 | [`comb/ntt`](../include/comb/ntt.hpp) |
| [`ntt_doubling.hpp`](https://maspypy.github.io/library/poly/ntt_doubling.hpp) | 已有 | [`comb/ntt`](../include/comb/ntt.hpp) |
| [`poly_divmod.hpp`](https://maspypy.github.io/library/poly/poly_divmod.hpp) | 已有 | [`comb/fps`](../include/comb/fps.hpp) |
| [`poly_gcd.hpp`](https://maspypy.github.io/library/poly/poly_gcd.hpp) | 已有 | [`comb/fps`](../include/comb/fps.hpp) |
| [`poly_mod_pow.hpp`](https://maspypy.github.io/library/poly/poly_mod_pow.hpp) | 已有 | [`comb/fps`](../include/comb/fps.hpp) |
| [`poly_taylor_shift.hpp`](https://maspypy.github.io/library/poly/poly_taylor_shift.hpp) | 已有 | [`comb/fps`](../include/comb/fps.hpp) |
| [`power_projection.hpp`](https://maspypy.github.io/library/poly/power_projection.hpp) | 已有 | [`comb/composition`](../include/comb/composition.hpp) |
| [`prefix_sum_of_polynomial.hpp`](https://maspypy.github.io/library/poly/prefix_sum_of_polynomial.hpp) | 已有 | [`comb/counting`](../include/comb/counting.hpp) |
| [`online/online_convolution.hpp`](https://maspypy.github.io/library/poly/online/online_convolution.hpp) | 已有 | [`comb/online`](../include/comb/online.hpp) |
| [`count_terms.hpp`](https://maspypy.github.io/library/poly/count_terms.hpp) | 单列 | 通用工具或骨架 |
| [`typical_divide_conquer.hpp`](https://maspypy.github.io/library/poly/typical_divide_conquer.hpp) | 单列 | 通用工具或骨架 |

<a id="group-linalg"></a>
### 线性代数 · `linalg`

| 上游头文件 | 基线 | 本地入口或说明 |
|---|---|---|
| [`adjugate_matrix.hpp`](https://maspypy.github.io/library/linalg/adjugate_matrix.hpp) | 未定位 | 本轮新增 [伴随矩阵与低秩修改](../include/linear/matrix_update.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/linear/matrix_update) |
| [`ecottea_matrix_dp.hpp`](https://maspypy.github.io/library/linalg/ecottea_matrix_dp.hpp) | 未定位 | 本批新增或扩展 [从样本推断字符串矩阵 DP](../include/linear/infer_automaton.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/linear/infer_automaton) |
| [`frobenius.hpp`](https://maspypy.github.io/library/linalg/frobenius.hpp) | 未定位 | 本轮新增 [Frobenius 标准形与不变因子](../include/linear/frobenius.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/linear/frobenius) |
| [`matrix_lowrank_update.hpp`](https://maspypy.github.io/library/linalg/matrix_lowrank_update.hpp) | 未定位 | 本轮新增 [伴随矩阵与低秩修改](../include/linear/matrix_update.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/linear/matrix_update) |
| [`rank_for_all_column_subset.hpp`](https://maspypy.github.io/library/linalg/rank_for_all_column_subset.hpp) | 未定位 | 第四批 [所有列子集的秩](../include/linear/column_ranks.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/linear/column_ranks) |
| [`bitset/mat_inv.hpp`](https://maspypy.github.io/library/linalg/bitset/mat_inv.hpp) | 未定位 | 第四批 [二元域求逆、布尔乘法与位转置](../include/linear/binary_matrix.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/linear/binary_operations) |
| [`bitset/matrix_mul_and_or.hpp`](https://maspypy.github.io/library/linalg/bitset/matrix_mul_and_or.hpp) | 未定位 | 第四批 [二元域求逆、布尔乘法与位转置](../include/linear/binary_matrix.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/linear/binary_operations) |
| [`xor/transpose.hpp`](https://maspypy.github.io/library/linalg/xor/transpose.hpp) | 未定位 | 第四批 [二元域求逆、布尔乘法与位转置](../include/linear/binary_matrix.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/linear/binary_operations) |
| [`basis.hpp`](https://maspypy.github.io/library/linalg/basis.hpp) | 相关 | [`linear/matrix`](../include/linear/matrix.hpp) |
| [`diagonalize_triangular_matrix.hpp`](https://maspypy.github.io/library/linalg/diagonalize_triangular_matrix.hpp) | 相关 | [`linear/triangular`](../include/linear/triangular.hpp) |
| [`integer_programming.hpp`](https://maspypy.github.io/library/linalg/integer_programming.hpp) | 相关 | [`game/lp_simplex`](../include/game/lp_simplex.hpp) |
| [`maximum_weighted_basis.hpp`](https://maspypy.github.io/library/linalg/maximum_weighted_basis.hpp) | 相关 | [`greedy/matroid`](../include/greedy/matroid.hpp) |
| [`solve_linear_lower.hpp`](https://maspypy.github.io/library/linalg/solve_linear_lower.hpp) | 相关 | [`linear/hessenberg_system`](../include/linear/hessenberg_system.hpp) |
| [`blackbox/pascal.hpp`](https://maspypy.github.io/library/linalg/blackbox/pascal.hpp) | 相关 | [`comb/sequences`](../include/comb/sequences.hpp) · Pascal 矩阵和 Vandermonde 矩阵的快速乘法 |
| [`blackbox/vandermonde.hpp`](https://maspypy.github.io/library/linalg/blackbox/vandermonde.hpp) | 相关 | [`comb/evaluation`](../include/comb/evaluation.hpp) · Pascal 矩阵和 Vandermonde 矩阵的快速乘法 |
| [`xor/mat_inv.hpp`](https://maspypy.github.io/library/linalg/xor/mat_inv.hpp) | 相关 | [`ds/xor_basis`](../include/ds/xor_basis.hpp) |
| [`xor/maximum_weighted_basis.hpp`](https://maspypy.github.io/library/linalg/xor/maximum_weighted_basis.hpp) | 相关 | [`ds/xor_basis`](../include/ds/xor_basis.hpp) |
| [`characteristic_poly.hpp`](https://maspypy.github.io/library/linalg/characteristic_poly.hpp) | 已有 | [`linear/hessenberg`](../include/linear/hessenberg.hpp) |
| [`det.hpp`](https://maspypy.github.io/library/linalg/det.hpp) | 已有 | [`linear/matrix`](../include/linear/matrix.hpp) |
| [`det_A_plus_xB.hpp`](https://maspypy.github.io/library/linalg/det_A_plus_xB.hpp) | 已有 | [`linear/hessenberg`](../include/linear/hessenberg.hpp) |
| [`hafnian.hpp`](https://maspypy.github.io/library/linalg/hafnian.hpp) | 已有 | [`linear/hafnian`](../include/linear/hafnian.hpp) |
| [`matrix_inv.hpp`](https://maspypy.github.io/library/linalg/matrix_inv.hpp) | 已有 | [`linear/matrix`](../include/linear/matrix.hpp) |
| [`matrix_mul.hpp`](https://maspypy.github.io/library/linalg/matrix_mul.hpp) | 已有 | [`linear/matrix`](../include/linear/matrix.hpp) |
| [`matrix_pow.hpp`](https://maspypy.github.io/library/linalg/matrix_pow.hpp) | 已有 | [`linear/matrix`](../include/linear/matrix.hpp) |
| [`matrix_rank.hpp`](https://maspypy.github.io/library/linalg/matrix_rank.hpp) | 已有 | [`linear/matrix`](../include/linear/matrix.hpp) |
| [`rot90.hpp`](https://maspypy.github.io/library/linalg/rot90.hpp) | 已有 | [`misc/grid`](../include/misc/grid.hpp) |
| [`solve_linear.hpp`](https://maspypy.github.io/library/linalg/solve_linear.hpp) | 已有 | [`linear/matrix`](../include/linear/matrix.hpp) |
| [`solve_linear_real.hpp`](https://maspypy.github.io/library/linalg/solve_linear_real.hpp) | 已有 | [`linear/matrix`](../include/linear/matrix.hpp) |
| [`transpose.hpp`](https://maspypy.github.io/library/linalg/transpose.hpp) | 已有 | [`misc/grid`](../include/misc/grid.hpp) |
| [`bitset/det.hpp`](https://maspypy.github.io/library/linalg/bitset/det.hpp) | 已有 | [`linear/binary_matrix`](../include/linear/binary_matrix.hpp) |
| [`bitset/matrix_mul_mod_2.hpp`](https://maspypy.github.io/library/linalg/bitset/matrix_mul_mod_2.hpp) | 已有 | [`linear/binary_matrix`](../include/linear/binary_matrix.hpp) |
| [`bitset/matrix_pow.hpp`](https://maspypy.github.io/library/linalg/bitset/matrix_pow.hpp) | 已有 | [`linear/binary_matrix`](../include/linear/binary_matrix.hpp) |
| [`bitset/solve_linear.hpp`](https://maspypy.github.io/library/linalg/bitset/solve_linear.hpp) | 已有 | [`linear/binary_matrix`](../include/linear/binary_matrix.hpp) |
| [`blackbox/det.hpp`](https://maspypy.github.io/library/linalg/blackbox/det.hpp) | 已有 | [`linear/blackbox`](../include/linear/blackbox.hpp) |
| [`blackbox/min_poly.hpp`](https://maspypy.github.io/library/linalg/blackbox/min_poly.hpp) | 已有 | [`linear/blackbox`](../include/linear/blackbox.hpp) |
| [`blackbox/solve_linear.hpp`](https://maspypy.github.io/library/linalg/blackbox/solve_linear.hpp) | 已有 | [`linear/blackbox`](../include/linear/blackbox.hpp) |
| [`xor/basis.hpp`](https://maspypy.github.io/library/linalg/xor/basis.hpp) | 已有 | [`ds/xor_basis`](../include/ds/xor_basis.hpp) |
| [`xor/solve_linear.hpp`](https://maspypy.github.io/library/linalg/xor/solve_linear.hpp) | 已有 | [`linear/xor_system`](../include/linear/xor_system.hpp) |
| [`xor/vector_space.hpp`](https://maspypy.github.io/library/linalg/xor/vector_space.hpp) | 已有 | [`ds/xor_basis`](../include/ds/xor_basis.hpp) |

<a id="group-geo"></a>
### 平面几何 · `geo`

| 上游头文件 | 基线 | 本地入口或说明 |
|---|---|---|
| [`convex_polygon_edge_voronoi.hpp`](https://maspypy.github.io/library/geo/convex_polygon_edge_voronoi.hpp) | 未定位 | 本轮新增 [凸多边形边 Voronoi 图](../include/geometry/edge_voronoi.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/geometry/edge_voronoi) |
| [`count_points_in_triangles.hpp`](https://maspypy.github.io/library/geo/count_points_in_triangles.hpp) | 未定位 | 本轮新增 [三角形内点批量计数](../include/geometry/triangle_count.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/geometry/triangle_count) |
| [`min_slope_sum.hpp`](https://maspypy.github.io/library/geo/min_slope_sum.hpp) | 未定位 | 第五批 [整数斜率下凸包与点对和的最小斜率](../include/geometry/integer_support.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/geometry/integer_support) |
| [`minimum_three_distance_sum.hpp`](https://maspypy.github.io/library/geo/minimum_three_distance_sum.hpp) | 未定位 | 第四批 [三点距离和最小值](../include/geometry/fermat_distance.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/geometry/fermat_distance) |
| [`modint_real.hpp`](https://maspypy.github.io/library/geo/modint_real.hpp) | 未定位 | 本批新增或扩展 [浮点与模数并行的几何标量](../include/geometry/mod_real.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/geometry/mod_real) |
| [`range_closest_pair_query.hpp`](https://maspypy.github.io/library/geo/range_closest_pair_query.hpp) | 未定位 | 本轮新增 [区间最近点对](../include/geometry/range_closest.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/geometry/range_closest) |
| [`convex_polygon_dp_order.hpp`](https://maspypy.github.io/library/geo/convex_polygon_dp_order.hpp) | 相关 | [`geometry/inscribed_polygon`](../include/geometry/inscribed_polygon.hpp) |
| [`definite_integral.hpp`](https://maspypy.github.io/library/geo/definite_integral.hpp) | 相关 | [`misc/numerical`](../include/misc/numerical.hpp) |
| [`delaunay_triangulation_of_convex_polygon.hpp`](https://maspypy.github.io/library/geo/delaunay_triangulation_of_convex_polygon.hpp) | 相关 | [`geometry/delaunay`](../include/geometry/delaunay.hpp) · 已有一般 Delaunay，缺凸多边形专用实现 |
| [`lower_convex_hull_segtree.hpp`](https://maspypy.github.io/library/geo/lower_convex_hull_segtree.hpp) | 相关 | [`geometry/dynamic_hull`](../include/geometry/dynamic_hull.hpp) · 线段树维护下凸包 |
| [`max_norm_sum.hpp`](https://maspypy.github.io/library/geo/max_norm_sum.hpp) | 相关 | [`geometry/minkowski_sum`](../include/geometry/minkowski_sum.hpp) · 选取向量子集优化合向量长度 |
| [`angle_sort.hpp`](https://maspypy.github.io/library/geo/angle_sort.hpp) | 已有 | [`geometry/point2d`](../include/geometry/point2d.hpp) |
| [`apollonian_circle.hpp`](https://maspypy.github.io/library/geo/apollonian_circle.hpp) | 已有 | [`geometry/circle_geometry`](../include/geometry/circle_geometry.hpp) |
| [`base.hpp`](https://maspypy.github.io/library/geo/base.hpp) | 已有 | [`geometry/point2d`](../include/geometry/point2d.hpp) |
| [`closest_pair.hpp`](https://maspypy.github.io/library/geo/closest_pair.hpp) | 已有 | [`geometry/closest_pair`](../include/geometry/closest_pair.hpp) |
| [`convex_hull.hpp`](https://maspypy.github.io/library/geo/convex_hull.hpp) | 已有 | [`geometry/convex_hull`](../include/geometry/convex_hull.hpp) |
| [`convex_layers.hpp`](https://maspypy.github.io/library/geo/convex_layers.hpp) | 已有 | [`geometry/dynamic_hull`](../include/geometry/dynamic_hull.hpp) · 凸包分层在 dynamic_hull 中 |
| [`convex_polygon.hpp`](https://maspypy.github.io/library/geo/convex_polygon.hpp) | 已有 | [`geometry/convex_polygon`](../include/geometry/convex_polygon.hpp) |
| [`convex_polygon_maximum_incircle.hpp`](https://maspypy.github.io/library/geo/convex_polygon_maximum_incircle.hpp) | 已有 | [`geometry/halfplane`](../include/geometry/halfplane.hpp) · 已在半平面交中提供最大内切圆 |
| [`convex_polygon_union_area.hpp`](https://maspypy.github.io/library/geo/convex_polygon_union_area.hpp) | 已有 | [`geometry/polygon_union`](../include/geometry/polygon_union.hpp) |
| [`cross_point.hpp`](https://maspypy.github.io/library/geo/cross_point.hpp) | 已有 | [`geometry/line`](../include/geometry/line.hpp) |
| [`delaunay_triangulation.hpp`](https://maspypy.github.io/library/geo/delaunay_triangulation.hpp) | 已有 | [`geometry/delaunay`](../include/geometry/delaunay.hpp) |
| [`distance.hpp`](https://maspypy.github.io/library/geo/distance.hpp) | 已有 | [`geometry/line`](../include/geometry/line.hpp) |
| [`dynamic_upper_hull.hpp`](https://maspypy.github.io/library/geo/dynamic_upper_hull.hpp) | 已有 | [`geometry/dynamic_hull`](../include/geometry/dynamic_hull.hpp) |
| [`furthest_pair.hpp`](https://maspypy.github.io/library/geo/furthest_pair.hpp) | 已有 | [`geometry/calipers`](../include/geometry/calipers.hpp) |
| [`incircle.hpp`](https://maspypy.github.io/library/geo/incircle.hpp) | 已有 | [`geometry/triangle`](../include/geometry/triangle.hpp) |
| [`incremental_convex_hull.hpp`](https://maspypy.github.io/library/geo/incremental_convex_hull.hpp) | 已有 | [`geometry/dynamic_hull`](../include/geometry/dynamic_hull.hpp) |
| [`inside_polygon.hpp`](https://maspypy.github.io/library/geo/inside_polygon.hpp) | 已有 | [`geometry/polygon`](../include/geometry/polygon.hpp) |
| [`manhattan_mst.hpp`](https://maspypy.github.io/library/geo/manhattan_mst.hpp) | 已有 | [`geometry/manhattan`](../include/geometry/manhattan.hpp) |
| [`manhattan_nns.hpp`](https://maspypy.github.io/library/geo/manhattan_nns.hpp) | 已有 | [`geometry/manhattan`](../include/geometry/manhattan.hpp) |
| [`minimum_enclosing_circle.hpp`](https://maspypy.github.io/library/geo/minimum_enclosing_circle.hpp) | 已有 | [`geometry/minimum_enclosing_circle`](../include/geometry/minimum_enclosing_circle.hpp) |
| [`minkowski_sum.hpp`](https://maspypy.github.io/library/geo/minkowski_sum.hpp) | 已有 | [`geometry/minkowski_sum`](../include/geometry/minkowski_sum.hpp) |
| [`outcircle.hpp`](https://maspypy.github.io/library/geo/outcircle.hpp) | 已有 | [`geometry/triangle`](../include/geometry/triangle.hpp) |
| [`perpendicular_bisector.hpp`](https://maspypy.github.io/library/geo/perpendicular_bisector.hpp) | 已有 | [`geometry/linear`](../include/geometry/linear.hpp) |
| [`pick_formula.hpp`](https://maspypy.github.io/library/geo/pick_formula.hpp) | 已有 | [`geometry/simple_polygon`](../include/geometry/simple_polygon.hpp) |
| [`polygon.hpp`](https://maspypy.github.io/library/geo/polygon.hpp) | 已有 | [`geometry/polygon`](../include/geometry/polygon.hpp) |
| [`polygon_triangulation.hpp`](https://maspypy.github.io/library/geo/polygon_triangulation.hpp) | 已有 | [`geometry/simple_polygon`](../include/geometry/simple_polygon.hpp) |
| [`projection.hpp`](https://maspypy.github.io/library/geo/projection.hpp) | 已有 | [`geometry/line`](../include/geometry/line.hpp) |
| [`reflection.hpp`](https://maspypy.github.io/library/geo/reflection.hpp) | 已有 | [`geometry/line`](../include/geometry/line.hpp) |
| [`rotating_swaps.hpp`](https://maspypy.github.io/library/geo/rotating_swaps.hpp) | 已有 | [`geometry/sweep`](../include/geometry/sweep.hpp) |
| [`triangle_area.hpp`](https://maspypy.github.io/library/geo/triangle_area.hpp) | 已有 | [`geometry/point2d`](../include/geometry/point2d.hpp) |

<a id="group-geo3d"></a>
### 空间几何 · `geo3d`

| 上游头文件 | 基线 | 本地入口或说明 |
|---|---|---|
| [`base.hpp`](https://maspypy.github.io/library/geo3d/base.hpp) | 已有 | [`geometry/point3d`](../include/geometry/point3d.hpp) |
| [`cross_point.hpp`](https://maspypy.github.io/library/geo3d/cross_point.hpp) | 已有 | [`geometry/space`](../include/geometry/space.hpp) |

<a id="group-convex"></a>
### 凸优化与 Monge · `convex`

| 上游头文件 | 基线 | 本地入口或说明 |
|---|---|---|
| [`lower_integer_hull.hpp`](https://maspypy.github.io/library/convex/lower_integer_hull.hpp) | 未定位 | 第五批 [整数斜率下凸包与点对和的最小斜率](../include/geometry/integer_support.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/geometry/integer_support) |
| [`nth_element_from_sorted_lists.hpp`](https://maspypy.github.io/library/convex/nth_element_from_sorted_lists.hpp) | 未定位 | 第三批 [多路有序表与隐式矩阵第 k 小](../include/ds/extra/sorted_kth.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/sorted_kth) |
| [`nth_element_from_sorted_matrix.hpp`](https://maspypy.github.io/library/convex/nth_element_from_sorted_matrix.hpp) | 未定位 | 第三批 [多路有序表与隐式矩阵第 k 小](../include/ds/extra/sorted_kth.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/sorted_kth) |
| [`cht_monotone_F.hpp`](https://maspypy.github.io/library/convex/cht_monotone_F.hpp) | 相关 | [`ds/monotone_cht`](../include/ds/monotone_cht.hpp) |
| [`dynamic_lichao.hpp`](https://maspypy.github.io/library/convex/dynamic_lichao.hpp) | 相关 | [`ds/li_chao`](../include/ds/li_chao.hpp) · 当前 Li Chao 先登记查询坐标 |
| [`extended_lichao_1.hpp`](https://maspypy.github.io/library/convex/extended_lichao_1.hpp) | 相关 | [`ds/li_chao`](../include/ds/li_chao.hpp) · 扩展李超树，带区间累加或区间最值 |
| [`extended_lichao_2.hpp`](https://maspypy.github.io/library/convex/extended_lichao_2.hpp) | 相关 | [`ds/li_chao`](../include/ds/li_chao.hpp) · 扩展李超树，带区间累加或区间最值 |
| [`fenchel.hpp`](https://maspypy.github.io/library/convex/fenchel.hpp) | 相关 | [`ds/extra/dual_slope_trick`](../include/ds/extra/dual_slope_trick.hpp) |
| [`lattice_point_count.hpp`](https://maspypy.github.io/library/convex/lattice_point_count.hpp) | 相关 | [`geometry/simple_polygon`](../include/geometry/simple_polygon.hpp) · Pick 定理仅统计简单格多边形，缺半平面约束下的格点加权和 |
| [`lattice_point_sum_polynomial.hpp`](https://maspypy.github.io/library/convex/lattice_point_sum_polynomial.hpp) | 相关 | [`geometry/simple_polygon`](../include/geometry/simple_polygon.hpp) · Pick 定理仅统计简单格多边形，缺半平面约束下的格点加权和 |
| [`lattice_point_sum_polynomial_pq.hpp`](https://maspypy.github.io/library/convex/lattice_point_sum_polynomial_pq.hpp) | 相关 | [`geometry/simple_polygon`](../include/geometry/simple_polygon.hpp) · Pick 定理仅统计简单格多边形，缺半平面约束下的格点加权和 |
| [`line_min_function.hpp`](https://maspypy.github.io/library/convex/line_min_function.hpp) | 相关 | [`ds/line_container`](../include/ds/line_container.hpp) |
| [`minplus_convolution_of_triples.hpp`](https://maspypy.github.io/library/convex/minplus_convolution_of_triples.hpp) | 相关 | [`dp/minplus`](../include/dp/minplus.hpp) |
| [`static_segment_cht.hpp`](https://maspypy.github.io/library/convex/static_segment_cht.hpp) | 相关 | [`dp/offline_cht`](../include/dp/offline_cht.hpp) |
| [`monge/monge_dp_update.hpp`](https://maspypy.github.io/library/convex/monge/monge_dp_update.hpp) | 相关 | [`dp/online_monge`](../include/dp/online_monge.hpp) |
| [`monge/monge_matrix_product.hpp`](https://maspypy.github.io/library/convex/monge/monge_matrix_product.hpp) | 相关 | [`dp/minplus`](../include/dp/minplus.hpp) · Monge 矩阵乘法的专用加速 |
| [`slope_trick/slope_trick_1.hpp`](https://maspypy.github.io/library/convex/slope_trick/slope_trick_1.hpp) | 相关 | [`ds/slope_trick`](../include/ds/slope_trick.hpp) · 基础版和对偶版已在库，未核对所有扩展操作 |
| [`slope_trick/slope_trick_super.hpp`](https://maspypy.github.io/library/convex/slope_trick/slope_trick_super.hpp) | 相关 | [`ds/slope_trick`](../include/ds/slope_trick.hpp) · 基础版和对偶版已在库，未核对所有扩展操作 |
| [`alien_trick.hpp`](https://maspypy.github.io/library/convex/alien_trick.hpp) | 已有 | [`dp/aliens`](../include/dp/aliens.hpp) |
| [`cht.hpp`](https://maspypy.github.io/library/convex/cht.hpp) | 已有 | [`ds/line_container`](../include/ds/line_container.hpp) |
| [`cht_monotone.hpp`](https://maspypy.github.io/library/convex/cht_monotone.hpp) | 已有 | [`ds/monotone_cht`](../include/ds/monotone_cht.hpp) |
| [`larsch.hpp`](https://maspypy.github.io/library/convex/larsch.hpp) | 已有 | [`dp/larsch`](../include/dp/larsch.hpp) |
| [`lichao.hpp`](https://maspypy.github.io/library/convex/lichao.hpp) | 已有 | [`ds/li_chao`](../include/ds/li_chao.hpp) |
| [`maxplus_convolution.hpp`](https://maspypy.github.io/library/convex/maxplus_convolution.hpp) | 已有 | [`dp/minplus`](../include/dp/minplus.hpp) |
| [`minplus_convolution.hpp`](https://maspypy.github.io/library/convex/minplus_convolution.hpp) | 已有 | [`dp/minplus`](../include/dp/minplus.hpp) |
| [`monotone_minima.hpp`](https://maspypy.github.io/library/convex/monotone_minima.hpp) | 已有 | [`dp/monotone_minima`](../include/dp/monotone_minima.hpp) |
| [`smawk.hpp`](https://maspypy.github.io/library/convex/smawk.hpp) | 已有 | [`dp/smawk`](../include/dp/smawk.hpp) |
| [`monge/check_monge.hpp`](https://maspypy.github.io/library/convex/monge/check_monge.hpp) | 已有 | [`dp/monge_check`](../include/dp/monge_check.hpp) |
| [`monge/monge_shortest_path.hpp`](https://maspypy.github.io/library/convex/monge/monge_shortest_path.hpp) | 已有 | [`dp/online_monge`](../include/dp/online_monge.hpp) |
| [`monge/monge_shortest_path_d_edge.hpp`](https://maspypy.github.io/library/convex/monge/monge_shortest_path_d_edge.hpp) | 已有 | [`dp/monge_k_edges`](../include/dp/monge_k_edges.hpp) |
| [`slope_trick/slope_trick_0.hpp`](https://maspypy.github.io/library/convex/slope_trick/slope_trick_0.hpp) | 已有 | [`ds/slope_trick`](../include/ds/slope_trick.hpp) · 基础版和对偶版已在库，未核对所有扩展操作 |

<a id="group-seq"></a>
### 序列与组合 · `seq`

| 上游头文件 | 基线 | 本地入口或说明 |
|---|---|---|
| [`cycle_decomposition.hpp`](https://maspypy.github.io/library/seq/cycle_decomposition.hpp) | 未定位 | 本轮新增 [排列循环分解与 k 次根](../include/comb/permutation.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/comb/permutation_cycles) |
| [`domino_standard_tableaux.hpp`](https://maspypy.github.io/library/seq/domino_standard_tableaux.hpp) | 未定位 | 第五批 [标准多米诺杨表计数](../include/comb/young.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/comb/domino_tableaux) |
| [`kth_root_permutation.hpp`](https://maspypy.github.io/library/seq/kth_root_permutation.hpp) | 未定位 | 本轮新增 [排列循环分解与 k 次根](../include/comb/permutation.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/comb/permutation_cycles) |
| [`permutation_group_basis.hpp`](https://maspypy.github.io/library/seq/permutation_group_basis.hpp) | 未定位 | 本批新增或扩展 [置换群稳定子链与成员判断](../include/comb/permutation_group.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/comb/permutation_group) |
| [`reeds_sloane.hpp`](https://maspypy.github.io/library/seq/reeds_sloane.hpp) | 未定位 | 本批新增或扩展 [合数模下的最短线性递推](../include/comb/extra/composite_recurrence.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/poly/composite_recurrence) |
| [`rsk_correspondence.hpp`](https://maspypy.github.io/library/seq/rsk_correspondence.hpp) | 未定位 | 第三批 [RSK 插入表与逆向还原](../include/comb/young.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/comb/rsk_tables) |
| [`sidon_sequence.hpp`](https://maspypy.github.io/library/seq/sidon_sequence.hpp) | 未定位 | 第四批 [Sidon 序列构造](../include/misc/sidon.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/sidon) |
| [`famous/indecomposable_permutations.hpp`](https://maspypy.github.io/library/seq/famous/indecomposable_permutations.hpp) | 未定位 | 第四批 [不可分解排列与简单排列计数](../include/comb/permutation_series.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/comb/permutation_series) |
| [`famous/riemann_zeta_even.hpp`](https://maspypy.github.io/library/seq/famous/riemann_zeta_even.hpp) | 未定位 | 第四批 [偶数点 ζ 函数的有理系数](../include/comb/extra/zeta_even.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/comb/zeta_even) |
| [`famous/simple_permutations.hpp`](https://maspypy.github.io/library/seq/famous/simple_permutations.hpp) | 未定位 | 第四批 [不可分解排列与简单排列计数](../include/comb/permutation_series.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/comb/permutation_series) |
| [`count_grid_path.hpp`](https://maspypy.github.io/library/seq/count_grid_path.hpp) | 相关 | [`comb/extra/lattice`](../include/comb/extra/lattice.hpp) |
| [`factorial_digit_system.hpp`](https://maspypy.github.io/library/seq/factorial_digit_system.hpp) | 相关 | [`comb/order`](../include/comb/order.hpp) |
| [`geometric_sequence_sum.hpp`](https://maspypy.github.io/library/seq/geometric_sequence_sum.hpp) | 相关 | [`comb/extra/weighted_polynomial`](../include/comb/extra/weighted_polynomial.hpp) |
| [`geometric_sequence_sum_formula.hpp`](https://maspypy.github.io/library/seq/geometric_sequence_sum_formula.hpp) | 相关 | [`comb/extra/weighted_polynomial`](../include/comb/extra/weighted_polynomial.hpp) |
| [`interpolate_linear_rec.hpp`](https://maspypy.github.io/library/seq/interpolate_linear_rec.hpp) | 相关 | [`comb/recurrence`](../include/comb/recurrence.hpp) |
| [`interpolate_periodic_sequence.hpp`](https://maspypy.github.io/library/seq/interpolate_periodic_sequence.hpp) | 相关 | [`comb/extra/weighted_polynomial`](../include/comb/extra/weighted_polynomial.hpp) |
| [`interpolate_poly_exp.hpp`](https://maspypy.github.io/library/seq/interpolate_poly_exp.hpp) | 相关 | [`comb/extra/weighted_polynomial`](../include/comb/extra/weighted_polynomial.hpp) |
| [`interpolate_poly_exp_sum.hpp`](https://maspypy.github.io/library/seq/interpolate_poly_exp_sum.hpp) | 相关 | [`comb/extra/weighted_polynomial`](../include/comb/extra/weighted_polynomial.hpp) |
| [`kth_next_permutation.hpp`](https://maspypy.github.io/library/seq/kth_next_permutation.hpp) | 相关 | [`comb/permutation_rank`](../include/comb/permutation_rank.hpp) |
| [`sum_of_powers.hpp`](https://maspypy.github.io/library/seq/sum_of_powers.hpp) | 相关 | [`comb/interpolation`](../include/comb/interpolation.hpp) · 本库对连续整数求固定次幂和，上游对集合求多阶幂和 |
| [`famous/bell_number_large.hpp`](https://maspypy.github.io/library/seq/famous/bell_number_large.hpp) | 相关 | [`comb/sequences`](../include/comb/sequences.hpp) |
| [`famous/catalan_convolution.hpp`](https://maspypy.github.io/library/seq/famous/catalan_convolution.hpp) | 相关 | [`comb/counting`](../include/comb/counting.hpp) |
| [`famous/fibonacci.hpp`](https://maspypy.github.io/library/seq/famous/fibonacci.hpp) | 相关 | [`comb/recurrence`](../include/comb/recurrence.hpp) |
| [`famous/stirling_number_query.hpp`](https://maspypy.github.io/library/seq/famous/stirling_number_query.hpp) | 相关 | [`comb/sequences`](../include/comb/sequences.hpp) |
| [`cartesian_tree.hpp`](https://maspypy.github.io/library/seq/cartesian_tree.hpp) | 已有 | [`graph/tree/cartesian_tree`](../include/graph/tree/cartesian_tree.hpp) |
| [`common_interval_decomposition.hpp`](https://maspypy.github.io/library/seq/common_interval_decomposition.hpp) | 已有 | [`ds/extra/permutation_tree`](../include/ds/extra/permutation_tree.hpp) |
| [`find_linear_rec.hpp`](https://maspypy.github.io/library/seq/find_linear_rec.hpp) | 已有 | [`comb/recurrence`](../include/comb/recurrence.hpp) |
| [`hook_length_formula.hpp`](https://maspypy.github.io/library/seq/hook_length_formula.hpp) | 已有 | [`comb/young`](../include/comb/young.hpp) |
| [`inversion.hpp`](https://maspypy.github.io/library/seq/inversion.hpp) | 已有 | [`comb/dp`](../include/comb/dp.hpp) |
| [`limit_poly_exp_sum.hpp`](https://maspypy.github.io/library/seq/limit_poly_exp_sum.hpp) | 已有 | [`comb/extra/weighted_polynomial`](../include/comb/extra/weighted_polynomial.hpp) |
| [`longest_increasing_subsequence.hpp`](https://maspypy.github.io/library/seq/longest_increasing_subsequence.hpp) | 已有 | [`dp/lis`](../include/dp/lis.hpp) |
| [`p_recursive.hpp`](https://maspypy.github.io/library/seq/p_recursive.hpp) | 已有 | [`comb/holonomic`](../include/comb/holonomic.hpp) |
| [`famous/bell_number.hpp`](https://maspypy.github.io/library/seq/famous/bell_number.hpp) | 已有 | [`comb/sequences`](../include/comb/sequences.hpp) |
| [`famous/bernoulli.hpp`](https://maspypy.github.io/library/seq/famous/bernoulli.hpp) | 已有 | [`comb/series`](../include/comb/series.hpp) |
| [`famous/de_bruijn.hpp`](https://maspypy.github.io/library/seq/famous/de_bruijn.hpp) | 已有 | [`string/de_bruijn`](../include/string/de_bruijn.hpp) |
| [`famous/eulerian_number.hpp`](https://maspypy.github.io/library/seq/famous/eulerian_number.hpp) | 已有 | [`comb/classic`](../include/comb/classic.hpp) |
| [`famous/faulhaber.hpp`](https://maspypy.github.io/library/seq/famous/faulhaber.hpp) | 已有 | [`comb/interpolation`](../include/comb/interpolation.hpp) |
| [`famous/narayana.hpp`](https://maspypy.github.io/library/seq/famous/narayana.hpp) | 已有 | [`comb/counting`](../include/comb/counting.hpp) |
| [`famous/partition_number.hpp`](https://maspypy.github.io/library/seq/famous/partition_number.hpp) | 已有 | [`comb/sequences`](../include/comb/sequences.hpp) |
| [`famous/stirling_number_1.hpp`](https://maspypy.github.io/library/seq/famous/stirling_number_1.hpp) | 已有 | [`comb/sequences`](../include/comb/sequences.hpp) |
| [`famous/stirling_number_2.hpp`](https://maspypy.github.io/library/seq/famous/stirling_number_2.hpp) | 已有 | [`comb/sequences`](../include/comb/sequences.hpp) |
| [`famous/surjection.hpp`](https://maspypy.github.io/library/seq/famous/surjection.hpp) | 已有 | [`comb/counting`](../include/comb/counting.hpp) |
| [`famous/gray_code.hpp`](https://maspypy.github.io/library/seq/famous/gray_code.hpp) | 单列 | 通用工具或骨架 |
| [`famous/harmonic.hpp`](https://maspypy.github.io/library/seq/famous/harmonic.hpp) | 单列 | 通用工具或骨架 |

<a id="group-setfunc"></a>
### 集合幂级数与位运算 · `setfunc`

| 上游头文件 | 基线 | 本地入口或说明 |
|---|---|---|
| [`boolean_range_add_point_get.hpp`](https://maspypy.github.io/library/setfunc/boolean_range_add_point_get.hpp) | 未定位 | 第四批 [集合包含区间加与单点查询](../include/ds/extra/subset_interval.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/subset_interval) |
| [`sperner.hpp`](https://maspypy.github.io/library/setfunc/sperner.hpp) | 未定位 | 第四批 [布尔格的对称链分解](../include/comb/extra/sperner_chain.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/comb/sperner_chain) |
| [`xor_submask_lower_bound.hpp`](https://maspypy.github.io/library/setfunc/xor_submask_lower_bound.hpp) | 未定位 | 第四批 [异或子掩码的最小下界解](../include/ds/extra/xor_submask.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/xor_submask) |
| [`online/online_or_convolution.hpp`](https://maspypy.github.io/library/setfunc/online/online_or_convolution.hpp) | 未定位 | 本轮新增 [在线子集变换与 OR 卷积](../include/comb/sets.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/comb/online_subset) |
| [`online/online_subset_mobius.hpp`](https://maspypy.github.io/library/setfunc/online/online_subset_mobius.hpp) | 未定位 | 本轮新增 [在线子集变换与 OR 卷积](../include/comb/sets.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/comb/online_subset) |
| [`online/online_subset_zeta.hpp`](https://maspypy.github.io/library/setfunc/online/online_subset_zeta.hpp) | 未定位 | 本轮新增 [在线子集变换与 OR 卷积](../include/comb/sets.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/comb/online_subset) |
| [`all_k_subset.hpp`](https://maspypy.github.io/library/setfunc/all_k_subset.hpp) | 相关 | [`misc/iteration`](../include/misc/iteration.hpp) |
| [`division_free_xor_convolution.hpp`](https://maspypy.github.io/library/setfunc/division_free_xor_convolution.hpp) | 相关 | [`comb/sets`](../include/comb/sets.hpp) |
| [`maxmin_partition.hpp`](https://maspypy.github.io/library/setfunc/maxmin_partition.hpp) | 相关 | [`comb/sets`](../include/comb/sets.hpp) |
| [`and_convolution.hpp`](https://maspypy.github.io/library/setfunc/and_convolution.hpp) | 已有 | [`comb/sets`](../include/comb/sets.hpp) |
| [`bitwise_transform.hpp`](https://maspypy.github.io/library/setfunc/bitwise_transform.hpp) | 已有 | [`comb/sets`](../include/comb/sets.hpp) |
| [`count_surjection.hpp`](https://maspypy.github.io/library/setfunc/count_surjection.hpp) | 已有 | [`comb/counting`](../include/comb/counting.hpp) |
| [`hadamard.hpp`](https://maspypy.github.io/library/setfunc/hadamard.hpp) | 已有 | [`comb/sets`](../include/comb/sets.hpp) |
| [`or_convolution.hpp`](https://maspypy.github.io/library/setfunc/or_convolution.hpp) | 已有 | [`comb/sets`](../include/comb/sets.hpp) |
| [`power_projection_of_sps.hpp`](https://maspypy.github.io/library/setfunc/power_projection_of_sps.hpp) | 已有 | [`comb/sets`](../include/comb/sets.hpp) |
| [`ranked_zeta.hpp`](https://maspypy.github.io/library/setfunc/ranked_zeta.hpp) | 已有 | [`comb/sets`](../include/comb/sets.hpp) |
| [`sps_composition.hpp`](https://maspypy.github.io/library/setfunc/sps_composition.hpp) | 已有 | [`comb/sets`](../include/comb/sets.hpp) |
| [`sps_exp.hpp`](https://maspypy.github.io/library/setfunc/sps_exp.hpp) | 已有 | [`comb/sets`](../include/comb/sets.hpp) |
| [`sps_inv.hpp`](https://maspypy.github.io/library/setfunc/sps_inv.hpp) | 已有 | [`comb/sets`](../include/comb/sets.hpp) |
| [`sps_log.hpp`](https://maspypy.github.io/library/setfunc/sps_log.hpp) | 已有 | [`comb/sets`](../include/comb/sets.hpp) |
| [`subset_convolution.hpp`](https://maspypy.github.io/library/setfunc/subset_convolution.hpp) | 已有 | [`comb/sets`](../include/comb/sets.hpp) |
| [`xor_convolution.hpp`](https://maspypy.github.io/library/setfunc/xor_convolution.hpp) | 已有 | [`comb/sets`](../include/comb/sets.hpp) |
| [`zeta.hpp`](https://maspypy.github.io/library/setfunc/zeta.hpp) | 已有 | [`comb/sets`](../include/comb/sets.hpp) |

<a id="group-mod"></a>
### 模运算 · `mod`

| 上游头文件 | 基线 | 本地入口或说明 |
|---|---|---|
| [`barrett.hpp`](https://maspypy.github.io/library/mod/barrett.hpp) | 未定位 | 复用 [运行时模数与可逆性](../include/comb/runtime_mod.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/comb/runtime-mod) |
| [`first_mod_range_of_linear.hpp`](https://maspypy.github.io/library/mod/first_mod_range_of_linear.hpp) | 未定位 | 第四批 [线性模函数的最值与首次命中](../include/number/linear_residue.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/linear_residue) |
| [`floor_monoid_product.hpp`](https://maspypy.github.io/library/mod/floor_monoid_product.hpp) | 未定位 | 第五批 [取整路径的幺半群乘积](../include/number/floor_product.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/floor_product) |
| [`max_of_linear_segments.hpp`](https://maspypy.github.io/library/mod/max_of_linear_segments.hpp) | 未定位 | 第五批 [线性模函数的前缀最值分段](../include/number/linear_residue.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/residue_records) |
| [`min_of_linear.hpp`](https://maspypy.github.io/library/mod/min_of_linear.hpp) | 未定位 | 第四批 [线性模函数的最值与首次命中](../include/number/linear_residue.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/linear_residue) |
| [`min_of_linear_segments.hpp`](https://maspypy.github.io/library/mod/min_of_linear_segments.hpp) | 未定位 | 第五批 [线性模函数的前缀最值分段](../include/number/linear_residue.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/residue_records) |
| [`modular_subset_sum.hpp`](https://maspypy.github.io/library/mod/modular_subset_sum.hpp) | 未定位 | 第四批 [模意义子集和与方案还原](../include/number/modular_subset_sum.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/modular_subset_sum) |
| [`montgomery_modint.hpp`](https://maspypy.github.io/library/mod/montgomery_modint.hpp) | 未定位 | 复用 [模运算与逆元](../include/comb/modint.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/comb/modint) |
| [`multiplicative_convolution_mod_2n.hpp`](https://maspypy.github.io/library/mod/multiplicative_convolution_mod_2n.hpp) | 未定位 | 本批新增或扩展 [质数与 2 的幂下标乘法卷积](../include/comb/extra/index_product.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/poly/index_product) |
| [`multiplicative_convolution_mod_p.hpp`](https://maspypy.github.io/library/mod/multiplicative_convolution_mod_p.hpp) | 未定位 | 本批新增或扩展 [质数与 2 的幂下标乘法卷积](../include/comb/extra/index_product.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/poly/index_product) |
| [`tetration.hpp`](https://maspypy.github.io/library/mod/tetration.hpp) | 未定位 | 本批新增或扩展 [非互质模数下的幂塔](../include/number/tetration.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/tetration) |
| [`O1_inverse.hpp`](https://maspypy.github.io/library/mod/O1_inverse.hpp) | 相关 | [`comb/modint`](../include/comb/modint.hpp) |
| [`binomial_u64.hpp`](https://maspypy.github.io/library/mod/binomial_u64.hpp) | 相关 | [`comb/prime_power`](../include/comb/prime_power.hpp) |
| [`crt3.hpp`](https://maspypy.github.io/library/mod/crt3.hpp) | 相关 | [`comb/ntt`](../include/comb/ntt.hpp) |
| [`dynamic_modint_64.hpp`](https://maspypy.github.io/library/mod/dynamic_modint_64.hpp) | 相关 | [`comb/runtime_mod`](../include/comb/runtime_mod.hpp) |
| [`factorial107.hpp`](https://maspypy.github.io/library/mod/factorial107.hpp) | 相关 | [`comb/counting`](../include/comb/counting.hpp) |
| [`factorial998.hpp`](https://maspypy.github.io/library/mod/factorial998.hpp) | 相关 | [`comb/counting`](../include/comb/counting.hpp) |
| [`floor_sum_of_linear_polynomial.hpp`](https://maspypy.github.io/library/mod/floor_sum_of_linear_polynomial.hpp) | 相关 | [`number/floor_sum`](../include/number/floor_sum.hpp) |
| [`floor_sum_of_linear_polynomial_pq.hpp`](https://maspypy.github.io/library/mod/floor_sum_of_linear_polynomial_pq.hpp) | 相关 | [`number/floor_sum`](../include/number/floor_sum.hpp) |
| [`mod_inv_u64.hpp`](https://maspypy.github.io/library/mod/mod_inv_u64.hpp) | 相关 | [`number/congruence`](../include/number/congruence.hpp) |
| [`mod_pow_u64.hpp`](https://maspypy.github.io/library/mod/mod_pow_u64.hpp) | 相关 | [`number/modular`](../include/number/modular.hpp) |
| [`mod_sum_of_linear.hpp`](https://maspypy.github.io/library/mod/mod_sum_of_linear.hpp) | 相关 | [`number/floor_sum`](../include/number/floor_sum.hpp) |
| [`modint_64bit.hpp`](https://maspypy.github.io/library/mod/modint_64bit.hpp) | 相关 | [`number/mod61`](../include/number/mod61.hpp) |
| [`power_table.hpp`](https://maspypy.github.io/library/mod/power_table.hpp) | 相关 | [`comb/modint`](../include/comb/modint.hpp) |
| [`prefix_sum_of_binom.hpp`](https://maspypy.github.io/library/mod/prefix_sum_of_binom.hpp) | 相关 | [`comb/counting`](../include/comb/counting.hpp) |
| [`q_analogue.hpp`](https://maspypy.github.io/library/mod/q_analogue.hpp) | 相关 | [`comb/classic`](../include/comb/classic.hpp) |
| [`range_freq_mod.hpp`](https://maspypy.github.io/library/mod/range_freq_mod.hpp) | 相关 | [`number/floor_sum`](../include/number/floor_sum.hpp) |
| [`range_freq_of_linear.hpp`](https://maspypy.github.io/library/mod/range_freq_of_linear.hpp) | 相关 | [`number/floor_sum`](../include/number/floor_sum.hpp) |
| [`all_inverse.hpp`](https://maspypy.github.io/library/mod/all_inverse.hpp) | 已有 | [`comb/modint`](../include/comb/modint.hpp) |
| [`binomial.hpp`](https://maspypy.github.io/library/mod/binomial.hpp) | 已有 | [`comb/modint`](../include/comb/modint.hpp) |
| [`dynamic_modint.hpp`](https://maspypy.github.io/library/mod/dynamic_modint.hpp) | 已有 | [`comb/runtime_mod`](../include/comb/runtime_mod.hpp) |
| [`floor_sum_of_linear.hpp`](https://maspypy.github.io/library/mod/floor_sum_of_linear.hpp) | 已有 | [`number/floor_sum`](../include/number/floor_sum.hpp) |
| [`mod_inv.hpp`](https://maspypy.github.io/library/mod/mod_inv.hpp) | 已有 | [`number/congruence`](../include/number/congruence.hpp) |
| [`mod_pow.hpp`](https://maspypy.github.io/library/mod/mod_pow.hpp) | 已有 | [`number/modular`](../include/number/modular.hpp) |
| [`mod_sqrt.hpp`](https://maspypy.github.io/library/mod/mod_sqrt.hpp) | 已有 | [`comb/modint`](../include/comb/modint.hpp) |
| [`modint.hpp`](https://maspypy.github.io/library/mod/modint.hpp) | 已有 | [`comb/modint`](../include/comb/modint.hpp) |
| [`modint61.hpp`](https://maspypy.github.io/library/mod/modint61.hpp) | 已有 | [`number/mod61`](../include/number/mod61.hpp) |
| [`modint_common.hpp`](https://maspypy.github.io/library/mod/modint_common.hpp) | 已有 | [`comb/modint`](../include/comb/modint.hpp) |
| [`primitive_root.hpp`](https://maspypy.github.io/library/mod/primitive_root.hpp) | 已有 | [`linear/mod_matrix`](../include/linear/mod_matrix.hpp) |
| [`modfast.hpp`](https://maspypy.github.io/library/mod/modfast.hpp) | 单列 | 通用工具或骨架 |

<a id="group-nt"></a>
### 数论 · `nt`

| 上游头文件 | 基线 | 本地入口或说明 |
|---|---|---|
| [`EGZ.hpp`](https://maspypy.github.io/library/nt/EGZ.hpp) | 未定位 | 第五批 [EGZ 定理的整除子集构造](../include/number/egz.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/egz) |
| [`GF2.hpp`](https://maspypy.github.io/library/nt/GF2.hpp) | 未定位 | 本批新增或扩展 [二元扩域元素的四则运算](../include/number/binary_field.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/binary_field) |
| [`all_lcm.hpp`](https://maspypy.github.io/library/nt/all_lcm.hpp) | 未定位 | 第四批 [批量最小公倍数取模](../include/comb/sieve.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/comb/all_lcm) |
| [`find_coprime_pair.hpp`](https://maspypy.github.io/library/nt/find_coprime_pair.hpp) | 未定位 | 本批新增或扩展 [支持删除的互质邻居枚举](../include/number/coprime_set.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/coprime_set) |
| [`four_square.hpp`](https://maspypy.github.io/library/nt/four_square.hpp) | 未定位 | 本批新增或扩展 [三平方、四平方与三角数分解](../include/number/square_representations.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/square_representations) |
| [`hurwitz.hpp`](https://maspypy.github.io/library/nt/hurwitz.hpp) | 未定位 | 本批新增或扩展 [Hurwitz 四元数与带余除法](../include/number/hurwitz.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/hurwitz) |
| [`pythagorean_triple.hpp`](https://maspypy.github.io/library/nt/pythagorean_triple.hpp) | 未定位 | 第四批 [枚举勾股三元组](../include/number/pythagorean.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/pythagorean) |
| [`range_rational_count.hpp`](https://maspypy.github.io/library/nt/range_rational_count.hpp) | 未定位 | 第五批 [限分母既约分数排名与选择](../include/number/farey_index.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/farey_index) |
| [`three_square.hpp`](https://maspypy.github.io/library/nt/three_square.hpp) | 未定位 | 本批新增或扩展 [三平方、四平方与三角数分解](../include/number/square_representations.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/square_representations) |
| [`three_triangular.hpp`](https://maspypy.github.io/library/nt/three_triangular.hpp) | 未定位 | 本批新增或扩展 [三平方、四平方与三角数分解](../include/number/square_representations.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/square_representations) |
| [`array_on_divisors.hpp`](https://maspypy.github.io/library/nt/array_on_divisors.hpp) | 相关 | [`comb/arithmetic`](../include/comb/arithmetic.hpp) |
| [`array_on_floor.hpp`](https://maspypy.github.io/library/nt/array_on_floor.hpp) | 相关 | [`comb/min25`](../include/comb/min25.hpp) |
| [`convex_floor_sum.hpp`](https://maspypy.github.io/library/nt/convex_floor_sum.hpp) | 相关 | [`number/floor_sum`](../include/number/floor_sum.hpp) |
| [`digit_frequency.hpp`](https://maspypy.github.io/library/nt/digit_frequency.hpp) | 相关 | [`dp/digit_dp`](../include/dp/digit_dp.hpp) |
| [`digit_sum.hpp`](https://maspypy.github.io/library/nt/digit_sum.hpp) | 相关 | [`dp/digit_dp`](../include/dp/digit_dp.hpp) |
| [`dirichlet.hpp`](https://maspypy.github.io/library/nt/dirichlet.hpp) | 相关 | [`comb/arithmetic`](../include/comb/arithmetic.hpp) |
| [`divisors.hpp`](https://maspypy.github.io/library/nt/divisors.hpp) | 相关 | [`comb/sieve`](../include/comb/sieve.hpp) |
| [`is_prime.hpp`](https://maspypy.github.io/library/nt/is_prime.hpp) | 相关 | [`number/partitions`](../include/number/partitions.hpp) |
| [`mertens.hpp`](https://maspypy.github.io/library/nt/mertens.hpp) | 相关 | [`comb/mobius`](../include/comb/mobius.hpp) · 现有预筛前缀和，未核实大范围 Mertens 专用接口 |
| [`prime_sum_mod4.hpp`](https://maspypy.github.io/library/nt/prime_sum_mod4.hpp) | 相关 | [`comb/min25`](../include/comb/min25.hpp) |
| [`prime_sum_mod6.hpp`](https://maspypy.github.io/library/nt/prime_sum_mod6.hpp) | 相关 | [`comb/min25`](../include/comb/min25.hpp) |
| [`rational_binary_search.hpp`](https://maspypy.github.io/library/nt/rational_binary_search.hpp) | 相关 | [`number/stern_brocot`](../include/number/stern_brocot.hpp) |
| [`sigma_0_sum.hpp`](https://maspypy.github.io/library/nt/sigma_0_sum.hpp) | 相关 | [`number/integer_tools`](../include/number/integer_tools.hpp) |
| [`spf_table.hpp`](https://maspypy.github.io/library/nt/spf_table.hpp) | 相关 | [`comb/sieve`](../include/comb/sieve.hpp) · 线性筛内部维护最小素因子，未公开同名查询表 |
| [`two_square.hpp`](https://maspypy.github.io/library/nt/two_square.hpp) | 相关 | [`number/algebra`](../include/number/algebra.hpp) |
| [`zeta.hpp`](https://maspypy.github.io/library/nt/zeta.hpp) | 相关 | [`comb/arithmetic`](../include/comb/arithmetic.hpp) |
| [`nimber/solve_quadratic.hpp`](https://maspypy.github.io/library/nt/nimber/solve_quadratic.hpp) | 相关 | [`game/nimber`](../include/game/nimber.hpp) |
| [`crt.hpp`](https://maspypy.github.io/library/nt/crt.hpp) | 已有 | [`number/congruence`](../include/number/congruence.hpp) |
| [`euler_phi.hpp`](https://maspypy.github.io/library/nt/euler_phi.hpp) | 已有 | [`comb/sieve`](../include/comb/sieve.hpp) |
| [`ext_gcd.hpp`](https://maspypy.github.io/library/nt/ext_gcd.hpp) | 已有 | [`number/congruence`](../include/number/congruence.hpp) |
| [`gaussian_integers.hpp`](https://maspypy.github.io/library/nt/gaussian_integers.hpp) | 已有 | [`number/algebra`](../include/number/algebra.hpp) |
| [`gcd_convolution.hpp`](https://maspypy.github.io/library/nt/gcd_convolution.hpp) | 已有 | [`comb/arithmetic`](../include/comb/arithmetic.hpp) |
| [`integer_kth_root.hpp`](https://maspypy.github.io/library/nt/integer_kth_root.hpp) | 已有 | [`number/integer_tools`](../include/number/integer_tools.hpp) |
| [`lcm_convolution.hpp`](https://maspypy.github.io/library/nt/lcm_convolution.hpp) | 已有 | [`comb/arithmetic`](../include/comb/arithmetic.hpp) |
| [`mobius_table.hpp`](https://maspypy.github.io/library/nt/mobius_table.hpp) | 已有 | [`comb/sieve`](../include/comb/sieve.hpp) |
| [`multiplicative_sum.hpp`](https://maspypy.github.io/library/nt/multiplicative_sum.hpp) | 已有 | [`comb/min25`](../include/comb/min25.hpp) |
| [`pell_equation.hpp`](https://maspypy.github.io/library/nt/pell_equation.hpp) | 已有 | [`number/pell`](../include/number/pell.hpp) |
| [`prime_sum.hpp`](https://maspypy.github.io/library/nt/prime_sum.hpp) | 已有 | [`comb/min25`](../include/comb/min25.hpp) |
| [`prime_table.hpp`](https://maspypy.github.io/library/nt/prime_table.hpp) | 已有 | [`comb/sieve`](../include/comb/sieve.hpp) |
| [`rational.hpp`](https://maspypy.github.io/library/nt/rational.hpp) | 已有 | [`number/algebra`](../include/number/algebra.hpp) |
| [`stern_brocot_tree.hpp`](https://maspypy.github.io/library/nt/stern_brocot_tree.hpp) | 已有 | [`number/stern_brocot`](../include/number/stern_brocot.hpp) |
| [`nimber/base.hpp`](https://maspypy.github.io/library/nt/nimber/base.hpp) | 已有 | [`game/nimber`](../include/game/nimber.hpp) |
| [`nimber/nimber_impl.hpp`](https://maspypy.github.io/library/nt/nimber/nimber_impl.hpp) | 已有 | [`game/nimber`](../include/game/nimber.hpp) |

<a id="group-knapsack"></a>
### 背包 · `knapsack`

| 上游头文件 | 基线 | 本地入口或说明 |
|---|---|---|
| [`independent_set_knapsack.hpp`](https://maspypy.github.io/library/knapsack/independent_set_knapsack.hpp) | 相关 | [`graph/dynamic/dynamic_mwis`](../include/graph/dynamic/dynamic_mwis.hpp) |
| [`knapsack_branch_bound.hpp`](https://maspypy.github.io/library/knapsack/knapsack_branch_bound.hpp) | 相关 | [`dp/mitm_knapsack`](../include/dp/mitm_knapsack.hpp) · 分支限界与折半搜索的剪枝方式不同 |
| [`subset_sum.hpp`](https://maspypy.github.io/library/knapsack/subset_sum.hpp) | 相关 | [`dp/knapsack`](../include/dp/knapsack.hpp) |
| [`ancestor_closed_set_knapsack.hpp`](https://maspypy.github.io/library/knapsack/ancestor_closed_set_knapsack.hpp) | 已有 | [`dp/dependency_knapsack`](../include/dp/dependency_knapsack.hpp) |
| [`connected_set_knapsack.hpp`](https://maspypy.github.io/library/knapsack/connected_set_knapsack.hpp) | 已有 | [`graph/tree/connected_knapsack`](../include/graph/tree/connected_knapsack.hpp) |
| [`knapsack01.hpp`](https://maspypy.github.io/library/knapsack/knapsack01.hpp) | 已有 | [`dp/knapsack`](../include/dp/knapsack.hpp) |
| [`subset_sum_count.hpp`](https://maspypy.github.io/library/knapsack/subset_sum_count.hpp) | 已有 | [`comb/sequences`](../include/comb/sequences.hpp) |

<a id="group-matroid"></a>
### 拟阵 · `matroid`

| 上游头文件 | 基线 | 本地入口或说明 |
|---|---|---|
| [`K_forest.hpp`](https://maspypy.github.io/library/matroid/K_forest.hpp) | 已有 | [`greedy/extra/matroid_extensions`](../include/greedy/extra/matroid_extensions.hpp) |
| [`graphic_matroid.hpp`](https://maspypy.github.io/library/matroid/graphic_matroid.hpp) | 已有 | [`graph/optimization/matroid_intersection`](../include/graph/optimization/matroid_intersection.hpp) |
| [`matroid_intersection.hpp`](https://maspypy.github.io/library/matroid/matroid_intersection.hpp) | 已有 | [`graph/optimization/matroid_intersection`](../include/graph/optimization/matroid_intersection.hpp) |
| [`partition_matroid.hpp`](https://maspypy.github.io/library/matroid/partition_matroid.hpp) | 已有 | [`graph/optimization/matroid_intersection`](../include/graph/optimization/matroid_intersection.hpp) |

<a id="group-game"></a>
### 博弈 · `game`

| 上游头文件 | 基线 | 本地入口或说明 |
|---|---|---|
| [`graph_path_game.hpp`](https://maspypy.github.io/library/game/graph_path_game.hpp) | 未定位 | 复核已有 [GraphPathGame](../include/game/graph_path_game.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/game/bipartite-path) |
| [`dyadic_rational.hpp`](https://maspypy.github.io/library/game/dyadic_rational.hpp) | 已有 | [`game/dyadic_rational`](../include/game/dyadic_rational.hpp) |
| [`graph_game.hpp`](https://maspypy.github.io/library/game/graph_game.hpp) | 已有 | [`game/graph_game`](../include/game/graph_game.hpp) |
| [`number_and_star.hpp`](https://maspypy.github.io/library/game/number_and_star.hpp) | 已有 | [`game/partizan_solver`](../include/game/partizan_solver.hpp) |
| [`solve_partizan_game.hpp`](https://maspypy.github.io/library/game/solve_partizan_game.hpp) | 已有 | [`game/partizan_solver`](../include/game/partizan_solver.hpp) |

<a id="group-enumerate"></a>
### 枚举 · `enumerate`

| 上游头文件 | 基线 | 本地入口或说明 |
|---|---|---|
| [`asymmetric_unlabeled_tree.hpp`](https://maspypy.github.io/library/enumerate/asymmetric_unlabeled_tree.hpp) | 未定位 | 本批新增或扩展 [非对称无标号树枚举](../include/graph/asymmetric_trees.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/asymmetric_trees) |
| [`multiset.hpp`](https://maspypy.github.io/library/enumerate/multiset.hpp) | 未定位 | 第三批 [多重集与频数向量枚举](../include/misc/enumerate_multisets.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/enumerate_multisets) |
| [`bits.hpp`](https://maspypy.github.io/library/enumerate/bits.hpp) | 相关 | [`misc/iteration`](../include/misc/iteration.hpp) |
| [`ceil_range.hpp`](https://maspypy.github.io/library/enumerate/ceil_range.hpp) | 相关 | [`number/integer_tools`](../include/number/integer_tools.hpp) |
| [`labeled_tree.hpp`](https://maspypy.github.io/library/enumerate/labeled_tree.hpp) | 相关 | [`graph/tree/prufer`](../include/graph/tree/prufer.hpp) · Prüfer 编解码可用，未封装全枚举 |
| [`maximal_independent_set.hpp`](https://maspypy.github.io/library/enumerate/maximal_independent_set.hpp) | 相关 | [`graph/optimization/maximum_independent_set`](../include/graph/optimization/maximum_independent_set.hpp) |
| [`triangulation.hpp`](https://maspypy.github.io/library/enumerate/triangulation.hpp) | 相关 | [`geometry/simple_polygon`](../include/geometry/simple_polygon.hpp) · 已有单个三角剖分或树计数，缺全枚举 |
| [`unlabeled_tree.hpp`](https://maspypy.github.io/library/enumerate/unlabeled_tree.hpp) | 相关 | [`comb/structures`](../include/comb/structures.hpp) · 已有单个三角剖分或树计数，缺全枚举 |
| [`xor_range.hpp`](https://maspypy.github.io/library/enumerate/xor_range.hpp) | 相关 | [`number/integer_tools`](../include/number/integer_tools.hpp) |
| [`clique.hpp`](https://maspypy.github.io/library/enumerate/clique.hpp) | 已有 | [`graph/optimization/enumerate_cliques`](../include/graph/optimization/enumerate_cliques.hpp) |
| [`floor_range.hpp`](https://maspypy.github.io/library/enumerate/floor_range.hpp) | 已有 | [`number/integer_tools`](../include/number/integer_tools.hpp) |
| [`partition.hpp`](https://maspypy.github.io/library/enumerate/partition.hpp) | 已有 | [`number/partitions`](../include/number/partitions.hpp) |
| [`triangle.hpp`](https://maspypy.github.io/library/enumerate/triangle.hpp) | 已有 | [`graph/structure/triangles`](../include/graph/structure/triangles.hpp) |
| [`permutation.hpp`](https://maspypy.github.io/library/enumerate/permutation.hpp) | 单列 | 通用工具或骨架 |
| [`product.hpp`](https://maspypy.github.io/library/enumerate/product.hpp) | 单列 | 通用工具或骨架 |

<a id="group-bigint"></a>
### 大整数 · `bigint`

| 上游头文件 | 基线 | 本地入口或说明 |
|---|---|---|
| [`redundant_binary_number.hpp`](https://maspypy.github.io/library/bigint/redundant_binary_number.hpp) | 未定位 | 第五批 [稀疏带符号二进制与局部进位](../include/number/redundant_binary.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/redundant_binary) |
| [`binary.hpp`](https://maspypy.github.io/library/bigint/binary.hpp) | 相关 | [`number/big_integer`](../include/number/big_integer.hpp) |
| [`base.hpp`](https://maspypy.github.io/library/bigint/base.hpp) | 已有 | [`number/big_integer`](../include/number/big_integer.hpp) · 十进制大整数，未做超大规模性能对照 |

<a id="group-heuristic"></a>
### 启发式 · `heuristic`

| 上游头文件 | 基线 | 本地入口或说明 |
|---|---|---|
| [`beam_search.hpp`](https://maspypy.github.io/library/heuristic/beam_search.hpp) | 未定位 | 本轮新增 [束搜索](../include/misc/beam_search.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/beam_search) |

<a id="group-random"></a>
### 随机生成 · `random`

| 上游头文件 | 基线 | 本地入口或说明 |
|---|---|---|
| [`random_bracket.hpp`](https://maspypy.github.io/library/random/random_bracket.hpp) | 未定位 | 本轮新增 [随机图、矩阵、括号与简单多边形](../include/misc/random_cases.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/random_cases) |
| [`random_graph.hpp`](https://maspypy.github.io/library/random/random_graph.hpp) | 未定位 | 本轮新增 [随机图、矩阵、括号与简单多边形](../include/misc/random_cases.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/random_cases) |
| [`random_matrix.hpp`](https://maspypy.github.io/library/random/random_matrix.hpp) | 未定位 | 本轮新增 [随机图、矩阵、括号与简单多边形](../include/misc/random_cases.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/random_cases) |
| [`random_monge.hpp`](https://maspypy.github.io/library/random/random_monge.hpp) | 未定位 | 本轮新增 [随机图、矩阵、括号与简单多边形](../include/misc/random_cases.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/random_cases) |
| [`random_polygon.hpp`](https://maspypy.github.io/library/random/random_polygon.hpp) | 未定位 | 本轮新增 [随机图、矩阵、括号与简单多边形](../include/misc/random_cases.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/random_cases) |
| [`hash_pair.hpp`](https://maspypy.github.io/library/random/hash_pair.hpp) | 相关 | [`misc/contest_random`](../include/misc/contest_random.hpp) |
| [`hash_vector.hpp`](https://maspypy.github.io/library/random/hash_vector.hpp) | 相关 | [`misc/contest_random`](../include/misc/contest_random.hpp) |
| [`base.hpp`](https://maspypy.github.io/library/random/base.hpp) | 已有 | [`misc/contest_random`](../include/misc/contest_random.hpp) |
| [`random_real.hpp`](https://maspypy.github.io/library/random/random_real.hpp) | 已有 | [`misc/contest_random`](../include/misc/contest_random.hpp) |
| [`shuffle.hpp`](https://maspypy.github.io/library/random/shuffle.hpp) | 已有 | [`misc/contest_random`](../include/misc/contest_random.hpp) |

<a id="group-other"></a>
### 其他工具与算法 · `other`

| 上游头文件 | 基线 | 本地入口或说明 |
|---|---|---|
| [`count_seq_with_fixed_xor_value.hpp`](https://maspypy.github.io/library/other/count_seq_with_fixed_xor_value.hpp) | 未定位 | 第四批 [指定异或和的有界序列计数](../include/comb/extra/xor_sequence_count.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/comb/xor_sequence_count) |
| [`cuboid_union_volume.hpp`](https://maspypy.github.io/library/other/cuboid_union_volume.hpp) | 未定位 | 本轮新增 [轴对齐长方体并体积](../include/ds/extra/cuboid_union.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/cuboid_union) |
| [`equal_4square_sum_grid.hpp`](https://maspypy.github.io/library/other/equal_4square_sum_grid.hpp) | 未定位 | 本批新增或扩展 [相邻四格等和排列构造](../include/misc/equal_square_grid.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/equal_square_grid) |
| [`greedy_coin_counter_example.hpp`](https://maspypy.github.io/library/other/greedy_coin_counter_example.hpp) | 未定位 | 第三批 [贪心找零的最小反例](../include/misc/coin_counterexample.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/coin_counterexample) |
| [`knight_distance.hpp`](https://maspypy.github.io/library/other/knight_distance.hpp) | 未定位 | 第三批 [无限棋盘马步距离](../include/misc/knight_distance.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/knight_distance) |
| [`magic_square.hpp`](https://maspypy.github.io/library/other/magic_square.hpp) | 未定位 | 第三批 [任意阶幻方构造](../include/misc/magic_square.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/magic_square) |
| [`manhattan_path.hpp`](https://maspypy.github.io/library/other/manhattan_path.hpp) | 未定位 | 第三批 [指定步长的曼哈顿路径](../include/misc/manhattan_path.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/manhattan_path) |
| [`manhattan_walk.hpp`](https://maspypy.github.io/library/other/manhattan_walk.hpp) | 未定位 | 第三批 [指定步长的曼哈顿路径](../include/misc/manhattan_path.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/manhattan_path) |
| [`min_cost_cycle_interval_permutation.hpp`](https://maspypy.github.io/library/other/min_cost_cycle_interval_permutation.hpp) | 未定位 | 第五批 [有向区间的最小串接环费用](../include/graph/interval_cycle_cost.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/interval_cycle_cost) |
| [`optimize_1d_beam.hpp`](https://maspypy.github.io/library/other/optimize_1d_beam.hpp) | 未定位 | 第五批 [一维整数区间束搜索](../include/misc/beam_extremum.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/beam_extremum) |
| [`periodic_extremum_search.hpp`](https://maspypy.github.io/library/other/periodic_extremum_search.hpp) | 未定位 | 第四批 [周期序列局部极值](../include/misc/periodic_extremum.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/periodic_extremum) |
| [`poker.hpp`](https://maspypy.github.io/library/other/poker.hpp) | 未定位 | 第四批 [五张扑克牌型与大小比较](../include/misc/poker.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/poker) |
| [`sliding_puzzle_solver.hpp`](https://maspypy.github.io/library/other/sliding_puzzle_solver.hpp) | 未定位 | 第三批 [滑块拼图构造与空格路径](../include/misc/sliding_puzzle.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/sliding_puzzle) |
| [`solve_hukumenzan.hpp`](https://maspypy.github.io/library/other/solve_hukumenzan.hpp) | 未定位 | 第四批 [字母加法算式求解](../include/misc/alphametic.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/alphametic) |
| [`todd_coxeter.hpp`](https://maspypy.github.io/library/other/todd_coxeter.hpp) | 未定位 | 本批新增或扩展 [有限幺半群的生成元关系表](../include/misc/finite_monoid.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/finite_monoid) |
| [`DFA.hpp`](https://maspypy.github.io/library/other/DFA.hpp) | 相关 | [`string/kmp_dfa`](../include/string/kmp_dfa.hpp) |
| [`anulus_scheduling.hpp`](https://maspypy.github.io/library/other/anulus_scheduling.hpp) | 相关 | [`greedy/intervals`](../include/greedy/intervals.hpp) |
| [`connected_dp.hpp`](https://maspypy.github.io/library/other/connected_dp.hpp) | 相关 | [`dp/plug_cycle`](../include/dp/plug_cycle.hpp) |
| [`io_mmap.hpp`](https://maspypy.github.io/library/other/io_mmap.hpp) | 相关 | [`misc/contest_io`](../include/misc/contest_io.hpp) |
| [`optimize_2d.hpp`](https://maspypy.github.io/library/other/optimize_2d.hpp) | 相关 | [`misc/numerical`](../include/misc/numerical.hpp) |
| [`reduce_intervals.hpp`](https://maspypy.github.io/library/other/reduce_intervals.hpp) | 相关 | [`greedy/intervals`](../include/greedy/intervals.hpp) |
| [`dyadic_intervals.hpp`](https://maspypy.github.io/library/other/dyadic_intervals.hpp) | 已有 | [`misc/block_product`](../include/misc/block_product.hpp) |
| [`io.hpp`](https://maspypy.github.io/library/other/io.hpp) | 已有 | [`misc/contest_io`](../include/misc/contest_io.hpp) |
| [`io2.hpp`](https://maspypy.github.io/library/other/io2.hpp) | 已有 | [`misc/contest_io`](../include/misc/contest_io.hpp) |
| [`io_old.hpp`](https://maspypy.github.io/library/other/io_old.hpp) | 已有 | [`misc/contest_io`](../include/misc/contest_io.hpp) |
| [`timer.hpp`](https://maspypy.github.io/library/other/timer.hpp) | 已有 | [`misc/contest_io`](../include/misc/contest_io.hpp) |
| [`TLE.hpp`](https://maspypy.github.io/library/other/TLE.hpp) | 单列 | 通用工具或骨架 |
| [`all_but_one_products.hpp`](https://maspypy.github.io/library/other/all_but_one_products.hpp) | 单列 | 通用工具或骨架 |
| [`binary_search_real_abs_rel.hpp`](https://maspypy.github.io/library/other/binary_search_real_abs_rel.hpp) | 单列 | 通用工具或骨架 |
| [`dice.hpp`](https://maspypy.github.io/library/other/dice.hpp) | 单列 | 通用工具或骨架 |
| [`exp_search.hpp`](https://maspypy.github.io/library/other/exp_search.hpp) | 单列 | 通用工具或骨架 |
| [`fibonacci_search.hpp`](https://maspypy.github.io/library/other/fibonacci_search.hpp) | 单列 | 通用工具或骨架 |
| [`golden_search.hpp`](https://maspypy.github.io/library/other/golden_search.hpp) | 单列 | 通用工具或骨架 |
| [`merge_sort.hpp`](https://maspypy.github.io/library/other/merge_sort.hpp) | 单列 | 通用工具或骨架 |
| [`mex.hpp`](https://maspypy.github.io/library/other/mex.hpp) | 单列 | 通用工具或骨架 |

<a id="group-datetime"></a>
### 日期 · `datetime`

| 上游头文件 | 基线 | 本地入口或说明 |
|---|---|---|
| [`datetime.hpp`](https://maspypy.github.io/library/datetime/datetime.hpp) | 未定位 | 本轮新增 [公历日期与天数换算](../include/misc/date.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/date) |

<a id="group-template"></a>
### 模板骨架 · `template`

| 上游头文件 | 基线 | 本地入口或说明 |
|---|---|---|
| [`prefix_state_segtree.hpp`](https://maspypy.github.io/library/template/prefix_state_segtree.hpp) | 相关 | [`ds/segtree`](../include/ds/segtree.hpp) |
| [`rollback_dfs.hpp`](https://maspypy.github.io/library/template/rollback_dfs.hpp) | 相关 | [`ds/time_segment_tree`](../include/ds/time_segment_tree.hpp) |
| [`sqrt_decomposition.hpp`](https://maspypy.github.io/library/template/sqrt_decomposition.hpp) | 相关 | [`ds/blocks`](../include/ds/blocks.hpp) |
| [`actedmonoid.hpp`](https://maspypy.github.io/library/template/actedmonoid.hpp) | 已有 | [`ds/actions`](../include/ds/actions.hpp) |
| [`beats_template.hpp`](https://maspypy.github.io/library/template/beats_template.hpp) | 已有 | [`ds/beats`](../include/ds/beats.hpp) |
| [`grid.hpp`](https://maspypy.github.io/library/template/grid.hpp) | 已有 | [`misc/grid`](../include/misc/grid.hpp) |
| [`mo_main.hpp`](https://maspypy.github.io/library/template/mo_main.hpp) | 已有 | [`ds/mo`](../include/ds/mo.hpp) |
| [`mo_main_LR.hpp`](https://maspypy.github.io/library/template/mo_main_LR.hpp) | 已有 | [`ds/mo`](../include/ds/mo.hpp) |
| [`monoid.hpp`](https://maspypy.github.io/library/template/monoid.hpp) | 已有 | [`ds/monoid`](../include/ds/monoid.hpp) |
| [`rerooting_dp.hpp`](https://maspypy.github.io/library/template/rerooting_dp.hpp) | 已有 | [`graph/tree/reroot`](../include/graph/tree/reroot.hpp) |

<a id="group-my_template"></a>
### 起始模板 · `my_template`

| 上游头文件 | 基线 | 本地入口或说明 |
|---|---|---|
| [`my_template.hpp`](https://maspypy.github.io/library/my_template.hpp) | 单列 | 通用工具或骨架 |

<a id="group-new_poly"></a>
### 新多项式基础 · `new_poly`

| 上游头文件 | 基线 | 本地入口或说明 |
|---|---|---|
| [`base.hpp`](https://maspypy.github.io/library/new_poly/base.hpp) | 单列 | 通用工具或骨架 |
