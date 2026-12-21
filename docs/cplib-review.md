# cplib-cpp 功能对照

按 [cplib-cpp 公开目录](https://hitonanode.github.io/cplib-cpp/) 的 268 个头文件逐项对照本仓库的 `include/`。按上游文件计数，同一套算法的不同实现可能占多行。已覆盖指核心用途有对应入口，部分表示仅有相关能力或变体仍需核对。未找到表示本次静态检查没有定位到专用实现。未逐项运行两库的兼容性测试。

未找到 57 · 部分 48 · 已覆盖 148 · 工具 13 · 未评估 2

## 建议顺序

1. 先补二维 ST 表、排列树、可回滚并查集的连通块聚合。二维 ST 表按矩形半开区间查询，预先说明空间成本。排列树单独成篇，配连续值域区间分解示例。
2. 把二维和三维 Hilbert 序加到现有莫队作为可选排序策略。给普通莫队和带修莫队各做一组移动次数对比，保留原排序。
3. 线性代数值得扩成独立二级分类，优先特征多项式、Hessenberg 化、Pfaffian 与 Hafnian。图论可补一般图最大权独立集、长为二的路径分解和网络单纯形。
4. 高级拟阵、旅行商启发式和语法分析按需求分批做。随机数、读写和容器包装优先复用现有环境。

## 哪些值得单独开专题

| 方向 | 建议归属 | 主要缺口 |
|---|---|---|
| 结构化矩阵与多项式 | 线性代数下新增二级分类 | 特征多项式、Hessenberg、黑盒矩阵、Levinson、Pfaffian、Hafnian |
| 组合优化 | 先串联贪心的拟阵和图论的匹配、网络流 | 横截拟阵、线性拟阵奇偶、边不交生成森林、网络单纯形 |
| 区间与离线查询 | 复用现有数据结构、其他专题 | 二维 ST 表、排列树、Hilbert 排序、带聚合的可回滚并查集 |
| 字符串与表达式 | 语法分析放在字符串下 | LL(1)、语法树。双向哈希和二维哈希已经接入 |
| 启发式与旅行商 | 其他下的二级分类 | 对称 TSP、最小 1 树、候选边、专用距离矩阵 |

## 容易重复引入的能力

- `SCC::incremental` 复用强连通分量入口。费用缩放在 `b-flow.hpp` 中。
- `MonotoneCHT` 同时支持二分和单调查询。区间逆序对见 `StaticRangeInversion`。
- `FPS` 同时提供稠密与稀疏运算。等距插值用 `Interpolation::eval`，一般点集用 `FPS::interpolate`。
- `RollingHash` 和 `RollingHash2D` 共用横向底数。区间双向哈希、树上路径哈希复用 `StringHashMonoid`。

## 逐项索引


### combinatorial_opt

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`basepolyhedron.hpp`](https://hitonanode.github.io/cplib-cpp/combinatorial_opt/basepolyhedron.hpp) | 未找到 | 未定位到专用实现 |
| [`convex_sum.hpp`](https://hitonanode.github.io/cplib-cpp/combinatorial_opt/convex_sum.hpp) | 部分 | [`threshold_allocation`](../include/dp/threshold_allocation.hpp) 仅相关资源分配模型 |
| [`edge_disjoint_min_spanning_forests.hpp`](https://hitonanode.github.io/cplib-cpp/combinatorial_opt/edge_disjoint_min_spanning_forests.hpp) | 未找到 | 未定位到专用实现 |
| [`linear_matroid_parity.hpp`](https://hitonanode.github.io/cplib-cpp/combinatorial_opt/linear_matroid_parity.hpp) | 未找到 | 未定位到专用实现 |
| [`linear_sum_assignment.hpp`](https://hitonanode.github.io/cplib-cpp/combinatorial_opt/linear_sum_assignment.hpp) | 已覆盖 | [`linear_sum_assignment`](../include/graph/matching/linear_sum_assignment.hpp) |
| [`matroid_intersection.hpp`](https://hitonanode.github.io/cplib-cpp/combinatorial_opt/matroid_intersection.hpp) | 已覆盖 | [`matroid_intersection`](../include/graph/optimization/matroid_intersection.hpp) |
| [`matroid_intersection_dijkstra.hpp`](https://hitonanode.github.io/cplib-cpp/combinatorial_opt/matroid_intersection_dijkstra.hpp) | 部分 | [`matroid_intersection`](../include/graph/optimization/matroid_intersection.hpp) 已有带权交，未找到独立的势能加速版 |
| [`matroid_union.hpp`](https://hitonanode.github.io/cplib-cpp/combinatorial_opt/matroid_union.hpp) | 已覆盖 | [`intersection`](../include/greedy/intersection.hpp) matroidUnion |
| [`simplex.hpp`](https://hitonanode.github.io/cplib-cpp/combinatorial_opt/simplex.hpp) | 部分 | [`lp_simplex`](../include/game/lp_simplex.hpp) 核对变量约束与返回状态 |
| [`matroids/binary_matroid.hpp`](https://hitonanode.github.io/cplib-cpp/combinatorial_opt/matroids/binary_matroid.hpp) | 已覆盖 | [`matroid`](../include/greedy/matroid.hpp) BinaryMatroid |
| [`matroids/graphic_matroid.hpp`](https://hitonanode.github.io/cplib-cpp/combinatorial_opt/matroids/graphic_matroid.hpp) | 已覆盖 | [`matroid_intersection`](../include/graph/optimization/matroid_intersection.hpp) |
| [`matroids/matroid_example.hpp`](https://hitonanode.github.io/cplib-cpp/combinatorial_opt/matroids/matroid_example.hpp) | 部分 | [`matroid`](../include/greedy/matroid.hpp) 示例分散在贪心与图论 |
| [`matroids/partition_matroid.hpp`](https://hitonanode.github.io/cplib-cpp/combinatorial_opt/matroids/partition_matroid.hpp) | 已覆盖 | [`matroid_intersection`](../include/graph/optimization/matroid_intersection.hpp) |
| [`matroids/transversal_matroid.hpp`](https://hitonanode.github.io/cplib-cpp/combinatorial_opt/matroids/transversal_matroid.hpp) | 未找到 | 未定位到专用实现 |

### combinatorics

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`hook_length_formula.hpp`](https://hitonanode.github.io/cplib-cpp/combinatorics/hook_length_formula.hpp) | 已覆盖 | [`young`](../include/comb/young.hpp) tableaux |

### convex_hull_trick

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`add-get-monotone_cht.hpp`](https://hitonanode.github.io/cplib-cpp/convex_hull_trick/add-get-monotone_cht.hpp) | 已覆盖 | [`monotone_cht`](../include/ds/monotone_cht.hpp) pop_min、get |
| [`add-monotone_cht.hpp`](https://hitonanode.github.io/cplib-cpp/convex_hull_trick/add-monotone_cht.hpp) | 已覆盖 | [`monotone_cht`](../include/ds/monotone_cht.hpp) pop_min、get |
| [`convex_hull_trick.hpp`](https://hitonanode.github.io/cplib-cpp/convex_hull_trick/convex_hull_trick.hpp) | 已覆盖 | [`line_container`](../include/ds/line_container.hpp) |
| [`li_chao_tree.hpp`](https://hitonanode.github.io/cplib-cpp/convex_hull_trick/li_chao_tree.hpp) | 已覆盖 | [`li_chao`](../include/ds/li_chao.hpp) |

### convolution

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`convolution_on_tree.hpp`](https://hitonanode.github.io/cplib-cpp/convolution/convolution_on_tree.hpp) | 已覆盖 | [`tree_convolution`](../include/graph/tree/tree_convolution.hpp) |
| [`convolutive_translation_2d.hpp`](https://hitonanode.github.io/cplib-cpp/convolution/convolutive_translation_2d.hpp) | 部分 | [`convolution`](../include/comb/convolution.hpp) bivariate，未核对平移约定 |
| [`fft_arbitrary_mod.hpp`](https://hitonanode.github.io/cplib-cpp/convolution/fft_arbitrary_mod.hpp) | 已覆盖 | [`convolution`](../include/comb/convolution.hpp) any，使用三模重构 |
| [`fft_double.hpp`](https://hitonanode.github.io/cplib-cpp/convolution/fft_double.hpp) | 已覆盖 | [`fft`](../include/comb/fft.hpp) |
| [`hadamard.hpp`](https://hitonanode.github.io/cplib-cpp/convolution/hadamard.hpp) | 已覆盖 | [`sets`](../include/comb/sets.hpp) |
| [`multivar_ntt.hpp`](https://hitonanode.github.io/cplib-cpp/convolution/multivar_ntt.hpp) | 部分 | [`multivariate`](../include/comb/multivariate.hpp) 多元乘法 |
| [`ntt.hpp`](https://hitonanode.github.io/cplib-cpp/convolution/ntt.hpp) | 已覆盖 | [`ntt`](../include/comb/ntt.hpp) |
| [`relaxed_multiplication.hpp`](https://hitonanode.github.io/cplib-cpp/convolution/relaxed_multiplication.hpp) | 已覆盖 | [`online`](../include/comb/online.hpp) |
| [`semirelaxed_multiplication.hpp`](https://hitonanode.github.io/cplib-cpp/convolution/semirelaxed_multiplication.hpp) | 已覆盖 | [`online`](../include/comb/online.hpp) |

### data_structure

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`area_of_union_of_rectangles.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/area_of_union_of_rectangles.hpp) | 已覆盖 | [`rectangle_union`](../include/ds/rectangle_union.hpp)、[`rectangle_union`](../include/geometry/rectangle_union.hpp) |
| [`binary_trie.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/binary_trie.hpp) | 已覆盖 | [`binary_trie`](../include/ds/binary_trie.hpp) |
| [`dynamic_bitset.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/dynamic_bitset.hpp) | 已覆盖 | [`dynamic_bitset`](../include/ds/dynamic_bitset.hpp) |
| [`fast_hash_map.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/fast_hash_map.hpp) | 未找到 | 未定位到专用实现 |
| [`fast_set.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/fast_set.hpp) | 已覆盖 | [`fast_set`](../include/ds/fast_set.hpp) |
| [`fibonacci_heap.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/fibonacci_heap.hpp) | 部分 | [`meldable_heap`](../include/ds/meldable_heap.hpp) 其他可并堆 |
| [`kd_tree_2d.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/kd_tree_2d.hpp) | 已覆盖 | [`kd_tree`](../include/ds/kd_tree.hpp)、[`kd_tree`](../include/geometry/kd_tree.hpp) |
| [`lazy_rbst.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/lazy_rbst.hpp) | 部分 | [`treap`](../include/ds/treap.hpp) 隐式序列，平衡策略不同 |
| [`light_forward_list.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/light_forward_list.hpp) | 未找到 | 未定位到专用实现 |
| [`link_cut_tree.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/link_cut_tree.hpp) | 已覆盖 | [`link_cut`](../include/graph/dynamic/link_cut.hpp) |
| [`offline_dynamic_connectivity.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/offline_dynamic_connectivity.hpp) | 已覆盖 | [`offline_connectivity`](../include/graph/dynamic/offline_connectivity.hpp) |
| [`persistent_array.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/persistent_array.hpp) | 已覆盖 | [`persistent_array`](../include/ds/persistent_array.hpp) |
| [`persistent_queue.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/persistent_queue.hpp) | 已覆盖 | [`persistent_queue`](../include/ds/persistent_queue.hpp) |
| [`radix_heap.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/radix_heap.hpp) | 未找到 | 未定位到专用实现 |
| [`radix_heap_array.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/radix_heap_array.hpp) | 未找到 | 未定位到专用实现 |
| [`range_kth_smallest_offline.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/range_kth_smallest_offline.hpp) | 已覆盖 | [`parallel_bs`](../include/ds/parallel_bs.hpp) |
| [`rectangle_add_rectangle_sum.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/rectangle_add_rectangle_sum.hpp) | 已覆盖 | [`rectangle_add_sum`](../include/ds/rectangle_add_sum.hpp) |
| [`rectangle_sum.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/rectangle_sum.hpp) | 已覆盖 | [`range_tree`](../include/ds/range_tree.hpp) |
| [`sliding_window_aggregation.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/sliding_window_aggregation.hpp) | 已覆盖 | [`swag`](../include/ds/swag.hpp) |
| [`static_range_inversion.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/static_range_inversion.hpp) | 已覆盖 | [`inversions`](../include/ds/inversions.hpp) |
| [`static_toptree.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/static_toptree.hpp) | 已覆盖 | [`static_top_tree`](../include/graph/tree/static_top_tree.hpp) |
| [`wavelet_matrix.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/wavelet_matrix.hpp) | 已覆盖 | [`wavelet_matrix`](../include/ds/wavelet_matrix.hpp)、[`wavelet_matrix`](../include/string/wavelet_matrix.hpp) |

### flow

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`b-flow.hpp`](https://hitonanode.github.io/cplib-cpp/flow/b-flow.hpp) | 已覆盖 | [`b-flow`](../include/graph/flow/b-flow.hpp) 内含费用缩放 |
| [`maxflow.hpp`](https://hitonanode.github.io/cplib-cpp/flow/maxflow.hpp) | 已覆盖 | [`maxflow`](../include/graph/flow/maxflow.hpp) |
| [`maxflow_lowerbound.hpp`](https://hitonanode.github.io/cplib-cpp/flow/maxflow_lowerbound.hpp) | 已覆盖 | [`maxflow_lowerbound`](../include/graph/flow/maxflow_lowerbound.hpp) |
| [`maxflow_pushrelabel.hpp`](https://hitonanode.github.io/cplib-cpp/flow/maxflow_pushrelabel.hpp) | 已覆盖 | [`maxflow_pushrelabel`](../include/graph/flow/maxflow_pushrelabel.hpp) |
| [`mcf_costscaling.hpp`](https://hitonanode.github.io/cplib-cpp/flow/mcf_costscaling.hpp) | 已覆盖 | [`b-flow`](../include/graph/flow/b-flow.hpp) 内含费用缩放 |
| [`mincostflow.hpp`](https://hitonanode.github.io/cplib-cpp/flow/mincostflow.hpp) | 已覆盖 | [`mincostflow_nonegativeloop`](../include/graph/flow/mincostflow_nonegativeloop.hpp) 留意负环前提 |
| [`mincostflow_nonegativeloop.hpp`](https://hitonanode.github.io/cplib-cpp/flow/mincostflow_nonegativeloop.hpp) | 已覆盖 | [`mincostflow_nonegativeloop`](../include/graph/flow/mincostflow_nonegativeloop.hpp) 留意负环前提 |
| [`networksimplex.hpp`](https://hitonanode.github.io/cplib-cpp/flow/networksimplex.hpp) | 未找到 | 未定位到专用实现 |
| [`submodular_optimization_via_graph_cut.hpp`](https://hitonanode.github.io/cplib-cpp/flow/submodular_optimization_via_graph_cut.hpp) | 已覆盖 | [`submodular_optimization_via_graph_cut`](../include/graph/flow/submodular_optimization_via_graph_cut.hpp) |

### formal_power_series

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`coeff_of_rational_function.hpp`](https://hitonanode.github.io/cplib-cpp/formal_power_series/coeff_of_rational_function.hpp) | 已覆盖 | [`recurrence`](../include/comb/recurrence.hpp) 有理函数系数提取 |
| [`factorial_power.hpp`](https://hitonanode.github.io/cplib-cpp/formal_power_series/factorial_power.hpp) | 部分 | [`sequences`](../include/comb/sequences.hpp) 相关数列，未核对阶乘幂基变换 |
| [`formal_power_series.hpp`](https://hitonanode.github.io/cplib-cpp/formal_power_series/formal_power_series.hpp) | 已覆盖 | [`fps`](../include/comb/fps.hpp) |
| [`lagrange_interpolation.hpp`](https://hitonanode.github.io/cplib-cpp/formal_power_series/lagrange_interpolation.hpp) | 已覆盖 | [`interpolation`](../include/comb/interpolation.hpp) 等距点用eval，一般点用[FPS::interpolate](../include/comb/fps.hpp) |
| [`linear_recurrence.hpp`](https://hitonanode.github.io/cplib-cpp/formal_power_series/linear_recurrence.hpp) | 已覆盖 | [`recurrence`](../include/comb/recurrence.hpp) |
| [`multipoint_evaluation.hpp`](https://hitonanode.github.io/cplib-cpp/formal_power_series/multipoint_evaluation.hpp) | 已覆盖 | [`evaluation`](../include/comb/evaluation.hpp) |
| [`polynomial_divmod.hpp`](https://hitonanode.github.io/cplib-cpp/formal_power_series/polynomial_divmod.hpp) | 已覆盖 | [`fps`](../include/comb/fps.hpp) |
| [`sparse_fps.hpp`](https://hitonanode.github.io/cplib-cpp/formal_power_series/sparse_fps.hpp) | 已覆盖 | [`fps`](../include/comb/fps.hpp) mul_sparse、div_sparse、sparse_series |
| [`sum_of_exponential_times_polynomial.hpp`](https://hitonanode.github.io/cplib-cpp/formal_power_series/sum_of_exponential_times_polynomial.hpp) | 未找到 | 未定位到专用实现 |
| [`sum_of_exponential_times_polynomial_limit.hpp`](https://hitonanode.github.io/cplib-cpp/formal_power_series/sum_of_exponential_times_polynomial_limit.hpp) | 未找到 | 未定位到专用实现 |

### modint.hpp

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`modint.hpp`](https://hitonanode.github.io/cplib-cpp/modint.hpp) | 已覆盖 | [`modint`](../include/comb/modint.hpp) |

### geometry

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`geometry.hpp`](https://hitonanode.github.io/cplib-cpp/geometry/geometry.hpp) | 已覆盖 | [`geometry`](../include/geometry/geometry.hpp) |
| [`point2d_w_error.hpp`](https://hitonanode.github.io/cplib-cpp/geometry/point2d_w_error.hpp) | 部分 | [`exact`](../include/geometry/exact.hpp) 误差判定 |
| [`point3d.hpp`](https://hitonanode.github.io/cplib-cpp/geometry/point3d.hpp) | 已覆盖 | [`point3d`](../include/geometry/point3d.hpp) |
| [`problem_of_apollonius.hpp`](https://hitonanode.github.io/cplib-cpp/geometry/problem_of_apollonius.hpp) | 已覆盖 | [`circle_geometry`](../include/geometry/circle_geometry.hpp) apollonius |
| [`sort_by_argument.hpp`](https://hitonanode.github.io/cplib-cpp/geometry/sort_by_argument.hpp) | 部分 | [`point2d`](../include/geometry/point2d.hpp) 极角排序需核对同方向点规则 |
| [`triangle.hpp`](https://hitonanode.github.io/cplib-cpp/geometry/triangle.hpp) | 已覆盖 | [`triangle`](../include/geometry/triangle.hpp) |

### graph

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`bipartite_matching.hpp`](https://hitonanode.github.io/cplib-cpp/graph/bipartite_matching.hpp) | 已覆盖 | [`bipartite_matching`](../include/graph/matching/bipartite_matching.hpp) |
| [`chromatic_number.hpp`](https://hitonanode.github.io/cplib-cpp/graph/chromatic_number.hpp) | 已覆盖 | [`chromatic_number`](../include/graph/optimization/chromatic_number.hpp) |
| [`directed_mst.hpp`](https://hitonanode.github.io/cplib-cpp/graph/directed_mst.hpp) | 已覆盖 | [`directed_mst`](../include/graph/optimization/directed_mst.hpp) |
| [`dulmage_mendelsohn_decomposition.hpp`](https://hitonanode.github.io/cplib-cpp/graph/dulmage_mendelsohn_decomposition.hpp) | 已覆盖 | [`dulmage_mendelsohn_decomposition`](../include/graph/matching/dulmage_mendelsohn_decomposition.hpp) |
| [`enumerate_cliques.hpp`](https://hitonanode.github.io/cplib-cpp/graph/enumerate_cliques.hpp) | 已覆盖 | [`enumerate_cliques`](../include/graph/optimization/enumerate_cliques.hpp) |
| [`eulerian_trail.hpp`](https://hitonanode.github.io/cplib-cpp/graph/eulerian_trail.hpp) | 已覆盖 | [`eulerian_trail`](../include/graph/structure/eulerian_trail.hpp) |
| [`extended_block_cut_trees.hpp`](https://hitonanode.github.io/cplib-cpp/graph/extended_block_cut_trees.hpp) | 已覆盖 | [`extended_block_cut_trees`](../include/graph/structure/extended_block_cut_trees.hpp) |
| [`general_matching.hpp`](https://hitonanode.github.io/cplib-cpp/graph/general_matching.hpp) | 已覆盖 | [`blossom`](../include/graph/matching/blossom.hpp) |
| [`grid_graph_template.hpp`](https://hitonanode.github.io/cplib-cpp/graph/grid_graph_template.hpp) | 部分 | [`implicit_graph`](../include/graph/paths/implicit_graph.hpp) 可自行生成网格邻居 |
| [`incremental_bridge_connectivity.hpp`](https://hitonanode.github.io/cplib-cpp/graph/incremental_bridge_connectivity.hpp) | 已覆盖 | [`incremental_bridge_connectivity`](../include/graph/dynamic/incremental_bridge_connectivity.hpp) |
| [`incremental_scc.hpp`](https://hitonanode.github.io/cplib-cpp/graph/incremental_scc.hpp) | 已覆盖 | [`strongly_connected_components`](../include/graph/structure/strongly_connected_components.hpp) SCC::incremental |
| [`lowlink.hpp`](https://hitonanode.github.io/cplib-cpp/graph/lowlink.hpp) | 已覆盖 | [`lowlink`](../include/graph/structure/lowlink.hpp) |
| [`manhattan_mst.hpp`](https://hitonanode.github.io/cplib-cpp/graph/manhattan_mst.hpp) | 已覆盖 | [`manhattan_mst`](../include/graph/optimization/manhattan_mst.hpp) |
| [`max_weight_independent_set.hpp`](https://hitonanode.github.io/cplib-cpp/graph/max_weight_independent_set.hpp) | 部分 | [`maximum_independent_set`](../include/graph/optimization/maximum_independent_set.hpp) 一般图无权版，树上带权另有动态模板 |
| [`maximum_independent_set.hpp`](https://hitonanode.github.io/cplib-cpp/graph/maximum_independent_set.hpp) | 已覆盖 | [`maximum_independent_set`](../include/graph/optimization/maximum_independent_set.hpp) |
| [`minimum_steiner_tree.hpp`](https://hitonanode.github.io/cplib-cpp/graph/minimum_steiner_tree.hpp) | 已覆盖 | [`minimum_steiner_tree`](../include/graph/optimization/minimum_steiner_tree.hpp) |
| [`nonzero_path_of_group_labeled_graph.hpp`](https://hitonanode.github.io/cplib-cpp/graph/nonzero_path_of_group_labeled_graph.hpp) | 未找到 | 未定位到专用实现 |
| [`paths_of_length_two_decomposition.hpp`](https://hitonanode.github.io/cplib-cpp/graph/paths_of_length_two_decomposition.hpp) | 未找到 | 未定位到专用实现 |
| [`segment_edge_shortest_path.hpp`](https://hitonanode.github.io/cplib-cpp/graph/segment_edge_shortest_path.hpp) | 已覆盖 | [`segment_edge_shortest_path`](../include/graph/paths/segment_edge_shortest_path.hpp) |
| [`shortest_cycle.hpp`](https://hitonanode.github.io/cplib-cpp/graph/shortest_cycle.hpp) | 已覆盖 | [`shortest_cycle`](../include/graph/paths/shortest_cycle.hpp) |
| [`shortest_cycle01.hpp`](https://hitonanode.github.io/cplib-cpp/graph/shortest_cycle01.hpp) | 部分 | [`shortest_cycle`](../include/graph/paths/shortest_cycle.hpp) 未见专用的零一权版本 |
| [`shortest_path.hpp`](https://hitonanode.github.io/cplib-cpp/graph/shortest_path.hpp) | 已覆盖 | [`shortest_path`](../include/graph/paths/shortest_path.hpp) |
| [`strongly_connected_components.hpp`](https://hitonanode.github.io/cplib-cpp/graph/strongly_connected_components.hpp) | 已覆盖 | [`strongly_connected_components`](../include/graph/structure/strongly_connected_components.hpp) |
| [`strongly_connected_components_bitset.hpp`](https://hitonanode.github.io/cplib-cpp/graph/strongly_connected_components_bitset.hpp) | 部分 | [`strongly_connected_components`](../include/graph/structure/strongly_connected_components.hpp) 未见位集加速版 |

### heuristic

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`exponential_dist_sampler.hpp`](https://hitonanode.github.io/cplib-cpp/heuristic/exponential_dist_sampler.hpp) | 未找到 | 未定位到专用实现 |
| [`multivariate_gaussian.hpp`](https://hitonanode.github.io/cplib-cpp/heuristic/multivariate_gaussian.hpp) | 未找到 | 未定位到专用实现 |

### linear_algebra_matrix

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`blackbox_algorithm.hpp`](https://hitonanode.github.io/cplib-cpp/linear_algebra_matrix/blackbox_algorithm.hpp) | 未找到 | 未定位到专用实现 |
| [`blackbox_matrices.hpp`](https://hitonanode.github.io/cplib-cpp/linear_algebra_matrix/blackbox_matrices.hpp) | 未找到 | 未定位到专用实现 |
| [`characteristic_poly.hpp`](https://hitonanode.github.io/cplib-cpp/linear_algebra_matrix/characteristic_poly.hpp) | 未找到 | 未定位到专用实现 |
| [`circular_binary_expansion.hpp`](https://hitonanode.github.io/cplib-cpp/linear_algebra_matrix/circular_binary_expansion.hpp) | 未找到 | 未定位到专用实现 |
| [`determinant_of_first_degree_poly_mat.hpp`](https://hitonanode.github.io/cplib-cpp/linear_algebra_matrix/determinant_of_first_degree_poly_mat.hpp) | 未找到 | 未定位到专用实现 |
| [`f2_linear_space.hpp`](https://hitonanode.github.io/cplib-cpp/linear_algebra_matrix/f2_linear_space.hpp) | 部分 | [`xor_basis`](../include/ds/xor_basis.hpp) 异或线性基 |
| [`hafnian.hpp`](https://hitonanode.github.io/cplib-cpp/linear_algebra_matrix/hafnian.hpp) | 未找到 | 未定位到专用实现 |
| [`hessenberg_reduction.hpp`](https://hitonanode.github.io/cplib-cpp/linear_algebra_matrix/hessenberg_reduction.hpp) | 未找到 | 未定位到专用实现 |
| [`hessenberg_system.hpp`](https://hitonanode.github.io/cplib-cpp/linear_algebra_matrix/hessenberg_system.hpp) | 未找到 | 未定位到专用实现 |
| [`levinson.hpp`](https://hitonanode.github.io/cplib-cpp/linear_algebra_matrix/levinson.hpp) | 未找到 | 未定位到专用实现 |
| [`linalg_bitset.hpp`](https://hitonanode.github.io/cplib-cpp/linear_algebra_matrix/linalg_bitset.hpp) | 部分 | [`xor_system`](../include/linear/xor_system.hpp) 二元方程组，矩阵接口不同 |
| [`linalg_longlong.hpp`](https://hitonanode.github.io/cplib-cpp/linear_algebra_matrix/linalg_longlong.hpp) | 部分 | [`xor_system`](../include/linear/xor_system.hpp) 二元方程组，矩阵接口不同 |
| [`matrix.hpp`](https://hitonanode.github.io/cplib-cpp/linear_algebra_matrix/matrix.hpp) | 已覆盖 | [`matrix`](../include/linear/matrix.hpp) |
| [`pfaffian.hpp`](https://hitonanode.github.io/cplib-cpp/linear_algebra_matrix/pfaffian.hpp) | 未找到 | 未定位到专用实现 |
| [`system_of_linear_equations.hpp`](https://hitonanode.github.io/cplib-cpp/linear_algebra_matrix/system_of_linear_equations.hpp) | 已覆盖 | [`matrix`](../include/linear/matrix.hpp) |
| [`upper_triangular_matrix.hpp`](https://hitonanode.github.io/cplib-cpp/linear_algebra_matrix/upper_triangular_matrix.hpp) | 未找到 | 未定位到专用实现 |

### multithread

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`parallel_runner.hpp`](https://hitonanode.github.io/cplib-cpp/multithread/parallel_runner.hpp) | 工具 | 可按需使用标准库、第三方库或个人起始模板 |

### number

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`acl_modint.hpp`](https://hitonanode.github.io/cplib-cpp/number/acl_modint.hpp) | 已覆盖 | [`modint`](../include/comb/modint.hpp) |
| [`arithmetic_cumsum.hpp`](https://hitonanode.github.io/cplib-cpp/number/arithmetic_cumsum.hpp) | 已覆盖 | [`arithmetic`](../include/comb/arithmetic.hpp) |
| [`bare_mod_algebra.hpp`](https://hitonanode.github.io/cplib-cpp/number/bare_mod_algebra.hpp) | 部分 | [`modular`](../include/number/modular.hpp) |
| [`big_combination_logarithm.hpp`](https://hitonanode.github.io/cplib-cpp/number/big_combination_logarithm.hpp) | 未找到 | 未定位到专用实现 |
| [`binary_gcd.hpp`](https://hitonanode.github.io/cplib-cpp/number/binary_gcd.hpp) | 工具 | 可按需使用标准库、第三方库或个人起始模板 |
| [`bs_sieve.hpp`](https://hitonanode.github.io/cplib-cpp/number/bs_sieve.hpp) | 部分 | [`segmented_sieve`](../include/number/segmented_sieve.hpp) 未核对位压缩 |
| [`combination.hpp`](https://hitonanode.github.io/cplib-cpp/number/combination.hpp) | 已覆盖 | [`modint`](../include/comb/modint.hpp) |
| [`count_primes.hpp`](https://hitonanode.github.io/cplib-cpp/number/count_primes.hpp) | 已覆盖 | [`arithmetic`](../include/comb/arithmetic.hpp) prime_count |
| [`cyclotomic_polynomials.hpp`](https://hitonanode.github.io/cplib-cpp/number/cyclotomic_polynomials.hpp) | 未找到 | 未定位到专用实现 |
| [`discrete_logarithm.hpp`](https://hitonanode.github.io/cplib-cpp/number/discrete_logarithm.hpp) | 未评估 | 不在本次功能对照范围内 |
| [`dual_number.hpp`](https://hitonanode.github.io/cplib-cpp/number/dual_number.hpp) | 未找到 | 未定位到专用实现 |
| [`dyadic_rational.hpp`](https://hitonanode.github.io/cplib-cpp/number/dyadic_rational.hpp) | 已覆盖 | [`dyadic_rational`](../include/game/dyadic_rational.hpp) |
| [`enumerate_partitions.hpp`](https://hitonanode.github.io/cplib-cpp/number/enumerate_partitions.hpp) | 部分 | [`counting`](../include/comb/counting.hpp) 计数与枚举需区分 |
| [`euler_totient_phi.hpp`](https://hitonanode.github.io/cplib-cpp/number/euler_totient_phi.hpp) | 已覆盖 | [`sieve`](../include/comb/sieve.hpp) |
| [`factorize.hpp`](https://hitonanode.github.io/cplib-cpp/number/factorize.hpp) | 未评估 | 不在本次功能对照范围内 |
| [`gaussian_integer.hpp`](https://hitonanode.github.io/cplib-cpp/number/gaussian_integer.hpp) | 未找到 | 未定位到专用实现 |
| [`min_max_semiring.hpp`](https://hitonanode.github.io/cplib-cpp/number/min_max_semiring.hpp) | 未找到 | 未定位到专用实现 |
| [`min_plus_semiring.hpp`](https://hitonanode.github.io/cplib-cpp/number/min_plus_semiring.hpp) | 部分 | [`minplus`](../include/dp/minplus.hpp) |
| [`modint_mersenne61.hpp`](https://hitonanode.github.io/cplib-cpp/number/modint_mersenne61.hpp) | 部分 | [`string_hash_monoid`](../include/ds/string_hash_monoid.hpp) 只封装指纹所需运算 |
| [`modint_runtime.hpp`](https://hitonanode.github.io/cplib-cpp/number/modint_runtime.hpp) | 已覆盖 | [`runtime_mod`](../include/comb/runtime_mod.hpp) |
| [`nimber.hpp`](https://hitonanode.github.io/cplib-cpp/number/nimber.hpp) | 已覆盖 | [`nimber`](../include/game/nimber.hpp) |
| [`pow_mod.hpp`](https://hitonanode.github.io/cplib-cpp/number/pow_mod.hpp) | 已覆盖 | [`modular`](../include/number/modular.hpp) |
| [`primitive_root.hpp`](https://hitonanode.github.io/cplib-cpp/number/primitive_root.hpp) | 部分 | [`modint`](../include/comb/modint.hpp) 模板模数的原根 |
| [`rational_approximation.hpp`](https://hitonanode.github.io/cplib-cpp/number/rational_approximation.hpp) | 部分 | [`fractions`](../include/number/fractions.hpp) 连分数和法里序列 |
| [`sieve.hpp`](https://hitonanode.github.io/cplib-cpp/number/sieve.hpp) | 已覆盖 | [`sieve`](../include/comb/sieve.hpp) |
| [`sqrt_mod.hpp`](https://hitonanode.github.io/cplib-cpp/number/sqrt_mod.hpp) | 已覆盖 | [`modint`](../include/comb/modint.hpp) 素数模数下的sqrt() |
| [`square_sums.hpp`](https://hitonanode.github.io/cplib-cpp/number/square_sums.hpp) | 未找到 | 未定位到专用实现 |
| [`stern_brocot_tree.hpp`](https://hitonanode.github.io/cplib-cpp/number/stern_brocot_tree.hpp) | 部分 | [`fractions`](../include/number/fractions.hpp) 连分数和法里序列 |
| [`zeta_moebius_transform.hpp`](https://hitonanode.github.io/cplib-cpp/number/zeta_moebius_transform.hpp) | 已覆盖 | [`arithmetic`](../include/comb/arithmetic.hpp) |

### other_algorithms

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`binary_lifting.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/binary_lifting.hpp) | 已覆盖 | [`binary_lifting`](../include/ds/binary_lifting.hpp) |
| [`bisect.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/bisect.hpp) | 工具 | 可按需使用标准库、第三方库或个人起始模板 |
| [`bounded_knapsack.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/bounded_knapsack.hpp) | 已覆盖 | [`knapsack`](../include/dp/knapsack.hpp) |
| [`doubling.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/doubling.hpp) | 已覆盖 | [`binary_lifting`](../include/ds/binary_lifting.hpp) |
| [`dual_slope_trick.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/dual_slope_trick.hpp) | 未找到 | 未定位到专用实现 |
| [`enumerate_triangles.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/enumerate_triangles.hpp) | 已覆盖 | [`triangles`](../include/graph/structure/triangles.hpp) |
| [`hilbert_order_mos.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/hilbert_order_mos.hpp) | 部分 | [`mo`](../include/ds/mo.hpp) 普通排序 |
| [`hilbert_order_mos_3d.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/hilbert_order_mos_3d.hpp) | 部分 | [`mo_updates`](../include/ds/mo_updates.hpp) 带修莫队已有，缺三维排序策略 |
| [`longest_increasing_subsequence.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/longest_increasing_subsequence.hpp) | 已覆盖 | [`lis`](../include/dp/lis.hpp) |
| [`monge_checker.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/monge_checker.hpp) | 已覆盖 | [`monge_check`](../include/dp/monge_check.hpp) |
| [`monge_d_edge_shortest_paths_enum.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/monge_d_edge_shortest_paths_enum.hpp) | 部分 | [`monge_k_edges`](../include/dp/monge_k_edges.hpp) 固定边数 |
| [`monge_shortest_path.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/monge_shortest_path.hpp) | 已覆盖 | [`online_monge`](../include/dp/online_monge.hpp) |
| [`monotone_minima.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/monotone_minima.hpp) | 已覆盖 | [`monotone_minima`](../include/dp/monotone_minima.hpp) |
| [`mos_algorithm.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/mos_algorithm.hpp) | 已覆盖 | [`mo`](../include/ds/mo.hpp) |
| [`north_east_lattice_paths.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/north_east_lattice_paths.hpp) | 部分 | [`paths`](../include/comb/paths.hpp) 带障碍的格路径 |
| [`permutation_tree.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/permutation_tree.hpp) | 未找到 | 未定位到专用实现 |
| [`slope_trick.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/slope_trick.hpp) | 已覆盖 | [`slope_trick`](../include/ds/slope_trick.hpp) |
| [`smawk.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/smawk.hpp) | 已覆盖 | [`smawk`](../include/dp/smawk.hpp) |
| [`tree_pop_order_optimization.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/tree_pop_order_optimization.hpp) | 未找到 | 未定位到专用实现 |

### random

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`custom_hash.hpp`](https://hitonanode.github.io/cplib-cpp/random/custom_hash.hpp) | 未找到 | 未定位到专用实现 |
| [`rand_nondeterministic.hpp`](https://hitonanode.github.io/cplib-cpp/random/rand_nondeterministic.hpp) | 工具 | 可按需使用标准库、第三方库或个人起始模板 |
| [`shuffle_container.hpp`](https://hitonanode.github.io/cplib-cpp/random/shuffle_container.hpp) | 工具 | 可按需使用标准库、第三方库或个人起始模板 |
| [`xorshift.hpp`](https://hitonanode.github.io/cplib-cpp/random/xorshift.hpp) | 未找到 | 未定位到专用实现 |

### rational

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`rational_number.hpp`](https://hitonanode.github.io/cplib-cpp/rational/rational_number.hpp) | 部分 | [`exact`](../include/geometry/exact.hpp) 几何用有理数 |

### segmenttree

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`acl_beats.hpp`](https://hitonanode.github.io/cplib-cpp/segmenttree/acl_beats.hpp) | 已覆盖 | [`beats`](../include/ds/beats.hpp) |
| [`acl_lazysegtree.hpp`](https://hitonanode.github.io/cplib-cpp/segmenttree/acl_lazysegtree.hpp) | 已覆盖 | [`lazy_segtree`](../include/ds/lazy_segtree.hpp) |
| [`acl_segtree.hpp`](https://hitonanode.github.io/cplib-cpp/segmenttree/acl_segtree.hpp) | 已覆盖 | [`segtree`](../include/ds/segtree.hpp) |
| [`binary_indexed_tree.hpp`](https://hitonanode.github.io/cplib-cpp/segmenttree/binary_indexed_tree.hpp) | 已覆盖 | [`fenwick`](../include/ds/fenwick.hpp) |
| [`binary_indexed_tree_2d.hpp`](https://hitonanode.github.io/cplib-cpp/segmenttree/binary_indexed_tree_2d.hpp) | 已覆盖 | [`bit2d`](../include/ds/bit2d.hpp) |
| [`merge_sort_tree.hpp`](https://hitonanode.github.io/cplib-cpp/segmenttree/merge_sort_tree.hpp) | 已覆盖 | [`merge_sort_tree`](../include/ds/merge_sort_tree.hpp) |
| [`persistent_segtree.hpp`](https://hitonanode.github.io/cplib-cpp/segmenttree/persistent_segtree.hpp) | 已覆盖 | [`persistent_segtree`](../include/ds/persistent_segtree.hpp) |
| [`point-update-range-get_nonrecursive.hpp`](https://hitonanode.github.io/cplib-cpp/segmenttree/point-update-range-get_nonrecursive.hpp) | 已覆盖 | [`segtree`](../include/ds/segtree.hpp) |
| [`range-add-range-min.hpp`](https://hitonanode.github.io/cplib-cpp/segmenttree/range-add-range-min.hpp) | 已覆盖 | [`actions`](../include/ds/actions.hpp) |
| [`range_minimum_query.hpp`](https://hitonanode.github.io/cplib-cpp/segmenttree/range_minimum_query.hpp) | 已覆盖 | [`sparse_table`](../include/ds/sparse_table.hpp) |
| [`rangetree.hpp`](https://hitonanode.github.io/cplib-cpp/segmenttree/rangetree.hpp) | 部分 | [`range_tree`](../include/ds/range_tree.hpp) 需核对幺半群要求 |
| [`rangetree_bit.hpp`](https://hitonanode.github.io/cplib-cpp/segmenttree/rangetree_bit.hpp) | 已覆盖 | [`range_tree`](../include/ds/range_tree.hpp) |
| [`trees/acl_range-add-chmax-range-min.hpp`](https://hitonanode.github.io/cplib-cpp/segmenttree/trees/acl_range-add-chmax-range-min.hpp) | 已覆盖 | [`beats`](../include/ds/beats.hpp) |
| [`trees/acl_range-affine-range-sum.hpp`](https://hitonanode.github.io/cplib-cpp/segmenttree/trees/acl_range-affine-range-sum.hpp) | 已覆盖 | [`actions`](../include/ds/actions.hpp) |
| [`trees/acl_range-bitwiseandor-range-max.hpp`](https://hitonanode.github.io/cplib-cpp/segmenttree/trees/acl_range-bitwiseandor-range-max.hpp) | 已覆盖 | [`actions`](../include/ds/actions.hpp) |
| [`trees/acl_range-update-gcd-range-max-sum.hpp`](https://hitonanode.github.io/cplib-cpp/segmenttree/trees/acl_range-update-gcd-range-max-sum.hpp) | 部分 | [`range_add_gcd`](../include/ds/range_add_gcd.hpp) 仅区间加与查询最大公约数，缺对区间取最大公约数的更新 |
| [`trees/acl_range-update-range-sum-min.hpp`](https://hitonanode.github.io/cplib-cpp/segmenttree/trees/acl_range-update-range-sum-min.hpp) | 部分 | [`actions`](../include/ds/actions.hpp) 可用赋值作用组合自定义摘要 |
| [`trees/range-chmax-add-range-sum.hpp`](https://hitonanode.github.io/cplib-cpp/segmenttree/trees/range-chmax-add-range-sum.hpp) | 已覆盖 | [`beats`](../include/ds/beats.hpp) |
| [`trees/range-chmax-range-sum.hpp`](https://hitonanode.github.io/cplib-cpp/segmenttree/trees/range-chmax-range-sum.hpp) | 已覆盖 | [`beats`](../include/ds/beats.hpp) |
| [`trees/range-chmin-chmax-add-range-sum.hpp`](https://hitonanode.github.io/cplib-cpp/segmenttree/trees/range-chmin-chmax-add-range-sum.hpp) | 已覆盖 | [`beats`](../include/ds/beats.hpp) |

### set_power_series

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`subset_convolution.hpp`](https://hitonanode.github.io/cplib-cpp/set_power_series/subset_convolution.hpp) | 已覆盖 | [`sets`](../include/comb/sets.hpp) |

### sparse_table

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`disjoint_sparse_table.hpp`](https://hitonanode.github.io/cplib-cpp/sparse_table/disjoint_sparse_table.hpp) | 已覆盖 | [`disjoint_sparse_table`](../include/ds/disjoint_sparse_table.hpp) |
| [`rmq_sparse_table.hpp`](https://hitonanode.github.io/cplib-cpp/sparse_table/rmq_sparse_table.hpp) | 已覆盖 | [`sparse_table`](../include/ds/sparse_table.hpp) |
| [`sparse_table.hpp`](https://hitonanode.github.io/cplib-cpp/sparse_table/sparse_table.hpp) | 已覆盖 | [`sparse_table`](../include/ds/sparse_table.hpp) |
| [`sparse_table_2d.hpp`](https://hitonanode.github.io/cplib-cpp/sparse_table/sparse_table_2d.hpp) | 未找到 | 未定位到专用实现 |

### string

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`aho_corasick.hpp`](https://hitonanode.github.io/cplib-cpp/string/aho_corasick.hpp) | 已覆盖 | [`aho_corasick`](../include/string/aho_corasick.hpp) |
| [`aho_corasick_online.hpp`](https://hitonanode.github.io/cplib-cpp/string/aho_corasick_online.hpp) | 已覆盖 | [`online_ac`](../include/string/online_ac.hpp) |
| [`incremental_matching.hpp`](https://hitonanode.github.io/cplib-cpp/string/incremental_matching.hpp) | 部分 | [`kmp`](../include/string/kmp.hpp) 可逐字符匹配，未核对增量接口 |
| [`longest_common_prefix.hpp`](https://hitonanode.github.io/cplib-cpp/string/longest_common_prefix.hpp) | 已覆盖 | [`suffix_array`](../include/string/suffix_array.hpp) |
| [`lyndon.hpp`](https://hitonanode.github.io/cplib-cpp/string/lyndon.hpp) | 已覆盖 | [`lyndon`](../include/string/lyndon.hpp) |
| [`manacher.hpp`](https://hitonanode.github.io/cplib-cpp/string/manacher.hpp) | 已覆盖 | [`manacher`](../include/string/manacher.hpp) |
| [`mp_algorithm.hpp`](https://hitonanode.github.io/cplib-cpp/string/mp_algorithm.hpp) | 已覆盖 | [`kmp`](../include/string/kmp.hpp) |
| [`palindromic_tree.hpp`](https://hitonanode.github.io/cplib-cpp/string/palindromic_tree.hpp) | 已覆盖 | [`eertree`](../include/string/eertree.hpp) |
| [`rolling_hash_1d.hpp`](https://hitonanode.github.io/cplib-cpp/string/rolling_hash_1d.hpp) | 部分 | [`rolling_hash`](../include/string/rolling_hash.hpp) 字符串与整数序列，未提供任意多模组合 |
| [`rolling_hash_2d.hpp`](https://hitonanode.github.io/cplib-cpp/string/rolling_hash_2d.hpp) | 已覆盖 | [`rolling_hash_2d`](../include/string/rolling_hash_2d.hpp) |
| [`suffix_array.hpp`](https://hitonanode.github.io/cplib-cpp/string/suffix_array.hpp) | 已覆盖 | [`suffix_array`](../include/string/suffix_array.hpp) |
| [`suffix_array_doubling.hpp`](https://hitonanode.github.io/cplib-cpp/string/suffix_array_doubling.hpp) | 部分 | [`suffix_array`](../include/string/suffix_array.hpp) 已有后缀数组，未要求相同构造方式 |
| [`trie_light.hpp`](https://hitonanode.github.io/cplib-cpp/string/trie_light.hpp) | 已覆盖 | [`trie`](../include/string/trie.hpp) |
| [`z_algorithm.hpp`](https://hitonanode.github.io/cplib-cpp/string/z_algorithm.hpp) | 已覆盖 | [`z_function`](../include/string/z_function.hpp) |

### syntactic_analysis

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`ll1parser.hpp`](https://hitonanode.github.io/cplib-cpp/syntactic_analysis/ll1parser.hpp) | 未找到 | 未定位到专用实现 |
| [`parsetree.hpp`](https://hitonanode.github.io/cplib-cpp/syntactic_analysis/parsetree.hpp) | 未找到 | 未定位到专用实现 |

### tree

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`auxiliary_tree.hpp`](https://hitonanode.github.io/cplib-cpp/tree/auxiliary_tree.hpp) | 已覆盖 | [`auxiliary_tree`](../include/graph/tree/auxiliary_tree.hpp) |
| [`cartesian_tree.hpp`](https://hitonanode.github.io/cplib-cpp/tree/cartesian_tree.hpp) | 已覆盖 | [`cartesian_tree`](../include/graph/tree/cartesian_tree.hpp) |
| [`centroid_decomposition.hpp`](https://hitonanode.github.io/cplib-cpp/tree/centroid_decomposition.hpp) | 已覆盖 | [`centroid_decomposition`](../include/graph/tree/centroid_decomposition.hpp) |
| [`diameter.hpp`](https://hitonanode.github.io/cplib-cpp/tree/diameter.hpp) | 已覆盖 | [`tree_diameter`](../include/graph/tree/tree_diameter.hpp) |
| [`euler_tour.hpp`](https://hitonanode.github.io/cplib-cpp/tree/euler_tour.hpp) | 部分 | [`heavy_light`](../include/graph/detail/heavy_light.hpp) 可用链剖分编号，非独立遍历工具 |
| [`frequency_table_of_tree_distance.hpp`](https://hitonanode.github.io/cplib-cpp/tree/frequency_table_of_tree_distance.hpp) | 已覆盖 | [`distance_histogram`](../include/graph/tree/distance_histogram.hpp) |
| [`guni.hpp`](https://hitonanode.github.io/cplib-cpp/tree/guni.hpp) | 已覆盖 | [`dsu_on_tree`](../include/graph/tree/dsu_on_tree.hpp) |
| [`heavy_light_decomposition.hpp`](https://hitonanode.github.io/cplib-cpp/tree/heavy_light_decomposition.hpp) | 已覆盖 | [`heavy_light`](../include/graph/detail/heavy_light.hpp) |
| [`lca_rmq.hpp`](https://hitonanode.github.io/cplib-cpp/tree/lca_rmq.hpp) | 已覆盖 | [`lca_rmq`](../include/graph/tree/lca_rmq.hpp) |
| [`lowest_common_ancestor.hpp`](https://hitonanode.github.io/cplib-cpp/tree/lowest_common_ancestor.hpp) | 已覆盖 | [`heavy_light`](../include/graph/detail/heavy_light.hpp) |
| [`preorder_tree_dfs.hpp`](https://hitonanode.github.io/cplib-cpp/tree/preorder_tree_dfs.hpp) | 部分 | [`heavy_light`](../include/graph/detail/heavy_light.hpp) 可用链剖分编号，非独立遍历工具 |
| [`rerooting.hpp`](https://hitonanode.github.io/cplib-cpp/tree/rerooting.hpp) | 已覆盖 | [`reroot`](../include/graph/tree/reroot.hpp) |
| [`tree_isomorphism.hpp`](https://hitonanode.github.io/cplib-cpp/tree/tree_isomorphism.hpp) | 已覆盖 | [`tree_isomorphism`](../include/graph/tree/tree_isomorphism.hpp) |

### tsp

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`calc_lkh_alpha.hpp`](https://hitonanode.github.io/cplib-cpp/tsp/calc_lkh_alpha.hpp) | 未找到 | 未定位到专用实现 |
| [`csr_distance_matrix.hpp`](https://hitonanode.github.io/cplib-cpp/tsp/csr_distance_matrix.hpp) | 未找到 | 未定位到专用实现 |
| [`dense_distance_matrix.hpp`](https://hitonanode.github.io/cplib-cpp/tsp/dense_distance_matrix.hpp) | 未找到 | 未定位到专用实现 |
| [`held_karp.hpp`](https://hitonanode.github.io/cplib-cpp/tsp/held_karp.hpp) | 部分 | [`hamilton`](../include/graph/optimization/hamilton.hpp) 核对具体目标，未见完整旅行商工具链 |
| [`minimum_one_tree.hpp`](https://hitonanode.github.io/cplib-cpp/tsp/minimum_one_tree.hpp) | 未找到 | 未定位到专用实现 |
| [`mst_edges.hpp`](https://hitonanode.github.io/cplib-cpp/tsp/mst_edges.hpp) | 部分 | [`kruskal`](../include/graph/detail/kruskal.hpp) 一般图最小生成树 |
| [`symmetric_tsp.hpp`](https://hitonanode.github.io/cplib-cpp/tsp/symmetric_tsp.hpp) | 未找到 | 未定位到专用实现 |

### unionfind

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`fully_persistent_uf.hpp`](https://hitonanode.github.io/cplib-cpp/unionfind/fully_persistent_uf.hpp) | 已覆盖 | [`persistent_unionfind`](../include/ds/persistent_unionfind.hpp) |
| [`grid_unionfind.hpp`](https://hitonanode.github.io/cplib-cpp/unionfind/grid_unionfind.hpp) | 部分 | [`unionfind`](../include/ds/unionfind.hpp) 缺网格坐标封装 |
| [`partially_persistent_uf.hpp`](https://hitonanode.github.io/cplib-cpp/unionfind/partially_persistent_uf.hpp) | 已覆盖 | [`partial_unionfind`](../include/ds/partial_unionfind.hpp) |
| [`potentialized_unionfind.hpp`](https://hitonanode.github.io/cplib-cpp/unionfind/potentialized_unionfind.hpp) | 已覆盖 | [`weighted_dsu`](../include/ds/weighted_dsu.hpp) |
| [`undo_monoid_unionfind.hpp`](https://hitonanode.github.io/cplib-cpp/unionfind/undo_monoid_unionfind.hpp) | 部分 | [`undo_unionfind`](../include/ds/undo_unionfind.hpp) 缺通用连通块聚合 |
| [`undo_unionfind.hpp`](https://hitonanode.github.io/cplib-cpp/unionfind/undo_unionfind.hpp) | 已覆盖 | [`undo_unionfind`](../include/ds/undo_unionfind.hpp) |
| [`unionfind.hpp`](https://hitonanode.github.io/cplib-cpp/unionfind/unionfind.hpp) | 已覆盖 | [`unionfind`](../include/ds/unionfind.hpp) |

### utilities

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`floor_sum.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/floor_sum.hpp) | 已覆盖 | [`floor_sum`](../include/number/floor_sum.hpp) |
| [`gnu_pbds.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/gnu_pbds.hpp) | 未找到 | 未定位到专用实现 |
| [`groupby.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/groupby.hpp) | 工具 | 可按需使用标准库、第三方库或个人起始模板 |
| [`int128.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/int128.hpp) | 部分 | [`exact`](../include/geometry/exact.hpp) 只在具体模板内使用宽整数 |
| [`int_kth_root.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/int_kth_root.hpp) | 未找到 | 未定位到专用实现 |
| [`integer_segments.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/integer_segments.hpp) | 未找到 | 未定位到专用实现 |
| [`kth_power_sum.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/kth_power_sum.hpp) | 已覆盖 | [`interpolation`](../include/comb/interpolation.hpp) power_sum |
| [`momentum_deque.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/momentum_deque.hpp) | 未找到 | 未定位到专用实现 |
| [`multidim_index.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/multidim_index.hpp) | 未找到 | 未定位到专用实现 |
| [`multiprecision_int.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/multiprecision_int.hpp) | 工具 | 可按需使用标准库、第三方库或个人起始模板 |
| [`next_combination.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/next_combination.hpp) | 部分 | [`gosper`](../include/comb/gosper.hpp) 定长位集枚举 |
| [`offline_sum_of_linear.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/offline_sum_of_linear.hpp) | 未找到 | 未定位到专用实现 |
| [`pow.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/pow.hpp) | 部分 | [`modular`](../include/number/modular.hpp) 模幂 |
| [`pow_op.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/pow_op.hpp) | 未找到 | 未定位到专用实现 |
| [`pow_sum.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/pow_sum.hpp) | 未找到 | 未定位到专用实现 |
| [`product_embedding.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/product_embedding.hpp) | 未找到 | 未定位到专用实现 |
| [`quadratic_solver.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/quadratic_solver.hpp) | 未找到 | 未定位到专用实现 |
| [`quotients.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/quotients.hpp) | 部分 | [`sieve`](../include/comb/sieve.hpp) 整除分块 |
| [`reader.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/reader.hpp) | 工具 | 可按需使用标准库、第三方库或个人起始模板 |
| [`readline.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/readline.hpp) | 工具 | 可按需使用标准库、第三方库或个人起始模板 |
| [`rotate90.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/rotate90.hpp) | 工具 | 可按需使用标准库、第三方库或个人起始模板 |
| [`run_length_encoding.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/run_length_encoding.hpp) | 已覆盖 | [`rle`](../include/string/rle.hpp) |
| [`segtree_range_covering_nodes.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/segtree_range_covering_nodes.hpp) | 部分 | [`segment_edge_shortest_path`](../include/graph/paths/segment_edge_shortest_path.hpp) 内部区间建图 |
| [`static_bitset_size_dispatch.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/static_bitset_size_dispatch.hpp) | 未找到 | 未定位到专用实现 |
| [`timer.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/timer.hpp) | 工具 | 可按需使用标准库、第三方库或个人起始模板 |
| [`transpose.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/transpose.hpp) | 工具 | 可按需使用标准库、第三方库或个人起始模板 |
| [`writer.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/writer.hpp) | 工具 | 可按需使用标准库、第三方库或个人起始模板 |
| [`xor_of_interval.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/xor_of_interval.hpp) | 未找到 | 未定位到专用实现 |
