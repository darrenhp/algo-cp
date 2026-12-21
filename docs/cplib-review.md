# cplib-cpp 功能对照

按 [cplib-cpp 公开目录](https://hitonanode.github.io/cplib-cpp/) 的 268 个头文件逐项列出本地入口。按上游文件计数，同一能力的不同实现会占多行。

| 状态 | 文件数 | 范围 |
|---|---:|---|
| 已覆盖 | 148 | 原有模板已提供核心功能 |
| 本轮接入 | 118 | 原先未找到的 57 项、部分覆盖的 48 项和工具 13 项 |
| 未评估 | 2 | 通用离散对数、整数分解，未新增实现或测试 |

本轮增加 58 个头文件和 64 篇讲解。可复用的能力直接链接到现有实现，例如区间并、隐式随机树、线性规划和极角排序。点击本地名称查看头文件，点击示例查看用法、依赖和边界约定。改写来源及许可见[第三方声明](../THIRD_PARTY_NOTICES.md)。

对照依据是竞赛中的核心用途。接口、复杂度及可选变体可能与上游不同，未逐一验证两库兼容性。例如黑盒矩阵算法使用随机投影，对称旅行商的局部搜索只提供可行解。具体条件以各模板说明为准。

[扩展测试](../scripts/test_extensions.cpp) 在小规模输入上用穷举或朴素实现验证部分算法，包括有上下界的费用流、矩形查询、线性空间求交与旅行商上下界。完整构建和测试命令见 [README](../README.md#构建与验证)。

## 逐项索引



### combinatorial_opt

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`basepolyhedron.hpp`](https://hitonanode.github.io/cplib-cpp/combinatorial_opt/basepolyhedron.hpp) | 本轮接入 | [基多面体上的线性优化](../include/greedy/extra/base_polyhedron.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/greedy/base_polyhedron) |
| [`convex_sum.hpp`](https://hitonanode.github.io/cplib-cpp/combinatorial_opt/convex_sum.hpp) | 本轮接入 | [带总量约束的离散凸函数和](../include/greedy/extra/convex_sum.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/greedy/convex_sum) |
| [`edge_disjoint_min_spanning_forests.hpp`](https://hitonanode.github.io/cplib-cpp/combinatorial_opt/edge_disjoint_min_spanning_forests.hpp) | 本轮接入 | [横截拟阵与带权拟阵交](../include/greedy/extra/matroid_extensions.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/greedy/matroid_extensions) |
| [`linear_matroid_parity.hpp`](https://hitonanode.github.io/cplib-cpp/combinatorial_opt/linear_matroid_parity.hpp) | 本轮接入 | [线性拟阵奇偶问题](../include/greedy/extra/linear_parity.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/greedy/linear_parity) |
| [`linear_sum_assignment.hpp`](https://hitonanode.github.io/cplib-cpp/combinatorial_opt/linear_sum_assignment.hpp) | 已覆盖 | [`linear_sum_assignment`](../include/graph/matching/linear_sum_assignment.hpp) |
| [`matroid_intersection.hpp`](https://hitonanode.github.io/cplib-cpp/combinatorial_opt/matroid_intersection.hpp) | 已覆盖 | [`matroid_intersection`](../include/graph/optimization/matroid_intersection.hpp) |
| [`matroid_intersection_dijkstra.hpp`](https://hitonanode.github.io/cplib-cpp/combinatorial_opt/matroid_intersection_dijkstra.hpp) | 本轮接入 | [横截拟阵与带权拟阵交](../include/greedy/extra/matroid_extensions.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/greedy/matroid_extensions) |
| [`matroid_union.hpp`](https://hitonanode.github.io/cplib-cpp/combinatorial_opt/matroid_union.hpp) | 已覆盖 | [`intersection`](../include/greedy/intersection.hpp) matroidUnion |
| [`simplex.hpp`](https://hitonanode.github.io/cplib-cpp/combinatorial_opt/simplex.hpp) | 本轮接入 | [两阶段单纯形法](../include/game/lp_simplex.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/greedy/simplex) |
| [`matroids/binary_matroid.hpp`](https://hitonanode.github.io/cplib-cpp/combinatorial_opt/matroids/binary_matroid.hpp) | 已覆盖 | [`matroid`](../include/greedy/matroid.hpp) BinaryMatroid |
| [`matroids/graphic_matroid.hpp`](https://hitonanode.github.io/cplib-cpp/combinatorial_opt/matroids/graphic_matroid.hpp) | 已覆盖 | [`matroid_intersection`](../include/graph/optimization/matroid_intersection.hpp) |
| [`matroids/matroid_example.hpp`](https://hitonanode.github.io/cplib-cpp/combinatorial_opt/matroids/matroid_example.hpp) | 本轮接入 | [横截拟阵与带权拟阵交](../include/greedy/extra/matroid_extensions.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/greedy/matroid_extensions) |
| [`matroids/partition_matroid.hpp`](https://hitonanode.github.io/cplib-cpp/combinatorial_opt/matroids/partition_matroid.hpp) | 已覆盖 | [`matroid_intersection`](../include/graph/optimization/matroid_intersection.hpp) |
| [`matroids/transversal_matroid.hpp`](https://hitonanode.github.io/cplib-cpp/combinatorial_opt/matroids/transversal_matroid.hpp) | 本轮接入 | [横截拟阵与带权拟阵交](../include/greedy/extra/matroid_extensions.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/greedy/matroid_extensions) |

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
| [`convolutive_translation_2d.hpp`](https://hitonanode.github.io/cplib-cpp/convolution/convolutive_translation_2d.hpp) | 本轮接入 | [二维卷积平移转移](../include/comb/extra/translation.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/poly/translation) |
| [`fft_arbitrary_mod.hpp`](https://hitonanode.github.io/cplib-cpp/convolution/fft_arbitrary_mod.hpp) | 已覆盖 | [`convolution`](../include/comb/convolution.hpp) any，使用三模重构 |
| [`fft_double.hpp`](https://hitonanode.github.io/cplib-cpp/convolution/fft_double.hpp) | 已覆盖 | [`fft`](../include/comb/fft.hpp) |
| [`hadamard.hpp`](https://hitonanode.github.io/cplib-cpp/convolution/hadamard.hpp) | 已覆盖 | [`sets`](../include/comb/sets.hpp) |
| [`multivar_ntt.hpp`](https://hitonanode.github.io/cplib-cpp/convolution/multivar_ntt.hpp) | 本轮接入 | [多元截断卷积与进位分层](../include/comb/multivariate.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/poly/multi_ntt) |
| [`ntt.hpp`](https://hitonanode.github.io/cplib-cpp/convolution/ntt.hpp) | 已覆盖 | [`ntt`](../include/comb/ntt.hpp) |
| [`relaxed_multiplication.hpp`](https://hitonanode.github.io/cplib-cpp/convolution/relaxed_multiplication.hpp) | 已覆盖 | [`online`](../include/comb/online.hpp) |
| [`semirelaxed_multiplication.hpp`](https://hitonanode.github.io/cplib-cpp/convolution/semirelaxed_multiplication.hpp) | 已覆盖 | [`online`](../include/comb/online.hpp) |

### data_structure

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`area_of_union_of_rectangles.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/area_of_union_of_rectangles.hpp) | 已覆盖 | [`rectangle_union`](../include/ds/rectangle_union.hpp)、[`rectangle_union`](../include/geometry/rectangle_union.hpp) |
| [`binary_trie.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/binary_trie.hpp) | 已覆盖 | [`binary_trie`](../include/ds/binary_trie.hpp) |
| [`dynamic_bitset.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/dynamic_bitset.hpp) | 已覆盖 | [`dynamic_bitset`](../include/ds/dynamic_bitset.hpp) |
| [`fast_hash_map.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/fast_hash_map.hpp) | 本轮接入 | [PBDS 顺序统计树与哈希表](../include/ds/extra/pbds.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/pbds) |
| [`fast_set.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/fast_set.hpp) | 已覆盖 | [`fast_set`](../include/ds/fast_set.hpp) |
| [`fibonacci_heap.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/fibonacci_heap.hpp) | 本轮接入 | [斐波那契堆与句柄减键](../include/ds/extra/fibonacci_heap.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/fibonacci_heap) |
| [`kd_tree_2d.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/kd_tree_2d.hpp) | 已覆盖 | [`kd_tree`](../include/ds/kd_tree.hpp)、[`kd_tree`](../include/geometry/kd_tree.hpp) |
| [`lazy_rbst.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/lazy_rbst.hpp) | 本轮接入 | [隐式随机树与区间作用](../include/ds/treap.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/lazy_sequence) |
| [`light_forward_list.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/light_forward_list.hpp) | 本轮接入 | [共享数组的单向链表](../include/ds/extra/light_forward_list.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/light_forward_list) |
| [`link_cut_tree.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/link_cut_tree.hpp) | 已覆盖 | [`link_cut`](../include/graph/dynamic/link_cut.hpp) |
| [`offline_dynamic_connectivity.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/offline_dynamic_connectivity.hpp) | 已覆盖 | [`offline_connectivity`](../include/graph/dynamic/offline_connectivity.hpp) |
| [`persistent_array.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/persistent_array.hpp) | 已覆盖 | [`persistent_array`](../include/ds/persistent_array.hpp) |
| [`persistent_queue.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/persistent_queue.hpp) | 已覆盖 | [`persistent_queue`](../include/ds/persistent_queue.hpp) |
| [`radix_heap.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/radix_heap.hpp) | 本轮接入 | [单调基数堆与按编号减键](../include/ds/extra/radix_heap.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/radix_heap) |
| [`radix_heap_array.hpp`](https://hitonanode.github.io/cplib-cpp/data_structure/radix_heap_array.hpp) | 本轮接入 | [单调基数堆与按编号减键](../include/ds/extra/radix_heap.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/radix_heap) |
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
| [`networksimplex.hpp`](https://hitonanode.github.io/cplib-cpp/flow/networksimplex.hpp) | 本轮接入 | [网络单纯形与有上下界的费用流](../include/graph/network_simplex.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/network_simplex) |
| [`submodular_optimization_via_graph_cut.hpp`](https://hitonanode.github.io/cplib-cpp/flow/submodular_optimization_via_graph_cut.hpp) | 已覆盖 | [`submodular_optimization_via_graph_cut`](../include/graph/flow/submodular_optimization_via_graph_cut.hpp) |

### formal_power_series

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`coeff_of_rational_function.hpp`](https://hitonanode.github.io/cplib-cpp/formal_power_series/coeff_of_rational_function.hpp) | 已覆盖 | [`recurrence`](../include/comb/recurrence.hpp) 有理函数系数提取 |
| [`factorial_power.hpp`](https://hitonanode.github.io/cplib-cpp/formal_power_series/factorial_power.hpp) | 本轮接入 | [下降阶乘幂基与采样点平移](../include/comb/extra/factorial_power.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/poly/factorial_power) |
| [`formal_power_series.hpp`](https://hitonanode.github.io/cplib-cpp/formal_power_series/formal_power_series.hpp) | 已覆盖 | [`fps`](../include/comb/fps.hpp) |
| [`lagrange_interpolation.hpp`](https://hitonanode.github.io/cplib-cpp/formal_power_series/lagrange_interpolation.hpp) | 已覆盖 | [`interpolation`](../include/comb/interpolation.hpp) 等距点用eval，一般点用[FPS::interpolate](../include/comb/fps.hpp) |
| [`linear_recurrence.hpp`](https://hitonanode.github.io/cplib-cpp/formal_power_series/linear_recurrence.hpp) | 已覆盖 | [`recurrence`](../include/comb/recurrence.hpp) |
| [`multipoint_evaluation.hpp`](https://hitonanode.github.io/cplib-cpp/formal_power_series/multipoint_evaluation.hpp) | 已覆盖 | [`evaluation`](../include/comb/evaluation.hpp) |
| [`polynomial_divmod.hpp`](https://hitonanode.github.io/cplib-cpp/formal_power_series/polynomial_divmod.hpp) | 已覆盖 | [`fps`](../include/comb/fps.hpp) |
| [`sparse_fps.hpp`](https://hitonanode.github.io/cplib-cpp/formal_power_series/sparse_fps.hpp) | 已覆盖 | [`fps`](../include/comb/fps.hpp) mul_sparse、div_sparse、sparse_series |
| [`sum_of_exponential_times_polynomial.hpp`](https://hitonanode.github.io/cplib-cpp/formal_power_series/sum_of_exponential_times_polynomial.hpp) | 本轮接入 | [指数乘多项式的有限和与形式极限](../include/comb/extra/weighted_polynomial.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/poly/weighted_polynomial) |
| [`sum_of_exponential_times_polynomial_limit.hpp`](https://hitonanode.github.io/cplib-cpp/formal_power_series/sum_of_exponential_times_polynomial_limit.hpp) | 本轮接入 | [指数乘多项式的有限和与形式极限](../include/comb/extra/weighted_polynomial.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/poly/weighted_polynomial) |

### modint.hpp

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`modint.hpp`](https://hitonanode.github.io/cplib-cpp/modint.hpp) | 已覆盖 | [`modint`](../include/comb/modint.hpp) |

### geometry

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`geometry.hpp`](https://hitonanode.github.io/cplib-cpp/geometry/geometry.hpp) | 已覆盖 | [`geometry`](../include/geometry/geometry.hpp) |
| [`point2d_w_error.hpp`](https://hitonanode.github.io/cplib-cpp/geometry/point2d_w_error.hpp) | 本轮接入 | [带误差界的平面点](../include/geometry/exact.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/geometry/measured_point) |
| [`point3d.hpp`](https://hitonanode.github.io/cplib-cpp/geometry/point3d.hpp) | 已覆盖 | [`point3d`](../include/geometry/point3d.hpp) |
| [`problem_of_apollonius.hpp`](https://hitonanode.github.io/cplib-cpp/geometry/problem_of_apollonius.hpp) | 已覆盖 | [`circle_geometry`](../include/geometry/circle_geometry.hpp) apollonius |
| [`sort_by_argument.hpp`](https://hitonanode.github.io/cplib-cpp/geometry/sort_by_argument.hpp) | 本轮接入 | [极角排序与同向点](../include/geometry/point2d.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/geometry/argument_order) |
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
| [`grid_graph_template.hpp`](https://hitonanode.github.io/cplib-cpp/graph/grid_graph_template.hpp) | 本轮接入 | [网格图与网格并查集](../include/graph/grid_graph.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/grid_graph) |
| [`incremental_bridge_connectivity.hpp`](https://hitonanode.github.io/cplib-cpp/graph/incremental_bridge_connectivity.hpp) | 已覆盖 | [`incremental_bridge_connectivity`](../include/graph/dynamic/incremental_bridge_connectivity.hpp) |
| [`incremental_scc.hpp`](https://hitonanode.github.io/cplib-cpp/graph/incremental_scc.hpp) | 已覆盖 | [`strongly_connected_components`](../include/graph/structure/strongly_connected_components.hpp) SCC::incremental |
| [`lowlink.hpp`](https://hitonanode.github.io/cplib-cpp/graph/lowlink.hpp) | 已覆盖 | [`lowlink`](../include/graph/structure/lowlink.hpp) |
| [`manhattan_mst.hpp`](https://hitonanode.github.io/cplib-cpp/graph/manhattan_mst.hpp) | 已覆盖 | [`manhattan_mst`](../include/graph/optimization/manhattan_mst.hpp) |
| [`max_weight_independent_set.hpp`](https://hitonanode.github.io/cplib-cpp/graph/max_weight_independent_set.hpp) | 本轮接入 | [一般图最大权独立集](../include/graph/weighted_independent_set.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/weighted_independent_set) |
| [`maximum_independent_set.hpp`](https://hitonanode.github.io/cplib-cpp/graph/maximum_independent_set.hpp) | 已覆盖 | [`maximum_independent_set`](../include/graph/optimization/maximum_independent_set.hpp) |
| [`minimum_steiner_tree.hpp`](https://hitonanode.github.io/cplib-cpp/graph/minimum_steiner_tree.hpp) | 已覆盖 | [`minimum_steiner_tree`](../include/graph/optimization/minimum_steiner_tree.hpp) |
| [`nonzero_path_of_group_labeled_graph.hpp`](https://hitonanode.github.io/cplib-cpp/graph/nonzero_path_of_group_labeled_graph.hpp) | 本轮接入 | [群标号图的非零最短路](../include/graph/nonzero_path.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/nonzero_path) |
| [`paths_of_length_two_decomposition.hpp`](https://hitonanode.github.io/cplib-cpp/graph/paths_of_length_two_decomposition.hpp) | 本轮接入 | [树的先序、欧拉游走与二边路径分解](../include/graph/tree_walk.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/tree_walk) |
| [`segment_edge_shortest_path.hpp`](https://hitonanode.github.io/cplib-cpp/graph/segment_edge_shortest_path.hpp) | 已覆盖 | [`segment_edge_shortest_path`](../include/graph/paths/segment_edge_shortest_path.hpp) |
| [`shortest_cycle.hpp`](https://hitonanode.github.io/cplib-cpp/graph/shortest_cycle.hpp) | 已覆盖 | [`shortest_cycle`](../include/graph/paths/shortest_cycle.hpp) |
| [`shortest_cycle01.hpp`](https://hitonanode.github.io/cplib-cpp/graph/shortest_cycle01.hpp) | 本轮接入 | [零一边权过指定点最短环](../include/graph/shortest_cycle_01.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/shortest_cycle_01) |
| [`shortest_path.hpp`](https://hitonanode.github.io/cplib-cpp/graph/shortest_path.hpp) | 已覆盖 | [`shortest_path`](../include/graph/paths/shortest_path.hpp) |
| [`strongly_connected_components.hpp`](https://hitonanode.github.io/cplib-cpp/graph/strongly_connected_components.hpp) | 已覆盖 | [`strongly_connected_components`](../include/graph/structure/strongly_connected_components.hpp) |
| [`strongly_connected_components_bitset.hpp`](https://hitonanode.github.io/cplib-cpp/graph/strongly_connected_components_bitset.hpp) | 本轮接入 | [位集加速的强连通分量](../include/graph/bitset_scc.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/bitset_scc) |

### heuristic

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`exponential_dist_sampler.hpp`](https://hitonanode.github.io/cplib-cpp/heuristic/exponential_dist_sampler.hpp) | 本轮接入 | [随机数、洗牌与多元正态采样](../include/misc/contest_random.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/contest_random) |
| [`multivariate_gaussian.hpp`](https://hitonanode.github.io/cplib-cpp/heuristic/multivariate_gaussian.hpp) | 本轮接入 | [随机数、洗牌与多元正态采样](../include/misc/contest_random.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/contest_random) |

### linear_algebra_matrix

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`blackbox_algorithm.hpp`](https://hitonanode.github.io/cplib-cpp/linear_algebra_matrix/blackbox_algorithm.hpp) | 本轮接入 | [黑盒矩阵、稀疏乘法与 Toeplitz](../include/linear/blackbox.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/linear/blackbox) |
| [`blackbox_matrices.hpp`](https://hitonanode.github.io/cplib-cpp/linear_algebra_matrix/blackbox_matrices.hpp) | 本轮接入 | [黑盒矩阵、稀疏乘法与 Toeplitz](../include/linear/blackbox.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/linear/blackbox) |
| [`characteristic_poly.hpp`](https://hitonanode.github.io/cplib-cpp/linear_algebra_matrix/characteristic_poly.hpp) | 本轮接入 | [Hessenberg 化与特征多项式](../include/linear/hessenberg.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/linear/hessenberg) |
| [`circular_binary_expansion.hpp`](https://hitonanode.github.io/cplib-cpp/linear_algebra_matrix/circular_binary_expansion.hpp) | 本轮接入 | [周期二值基展开](../include/linear/circular_basis.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/linear/circular_basis) |
| [`determinant_of_first_degree_poly_mat.hpp`](https://hitonanode.github.io/cplib-cpp/linear_algebra_matrix/determinant_of_first_degree_poly_mat.hpp) | 本轮接入 | [Hessenberg 化与特征多项式](../include/linear/hessenberg.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/linear/hessenberg) |
| [`f2_linear_space.hpp`](https://hitonanode.github.io/cplib-cpp/linear_algebra_matrix/f2_linear_space.hpp) | 本轮接入 | [位集矩阵与二元消元](../include/linear/binary_matrix.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/linear/binary_matrix) · [线性基求交](../include/ds/xor_basis.hpp) |
| [`hafnian.hpp`](https://hitonanode.github.io/cplib-cpp/linear_algebra_matrix/hafnian.hpp) | 本轮接入 | [Hafnian 与完美匹配计数](../include/linear/hafnian.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/linear/hafnian) |
| [`hessenberg_reduction.hpp`](https://hitonanode.github.io/cplib-cpp/linear_algebra_matrix/hessenberg_reduction.hpp) | 本轮接入 | [Hessenberg 化与特征多项式](../include/linear/hessenberg.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/linear/hessenberg) |
| [`hessenberg_system.hpp`](https://hitonanode.github.io/cplib-cpp/linear_algebra_matrix/hessenberg_system.hpp) | 本轮接入 | [Hessenberg 方程组](../include/linear/hessenberg_system.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/linear/hessenberg_system) |
| [`levinson.hpp`](https://hitonanode.github.io/cplib-cpp/linear_algebra_matrix/levinson.hpp) | 本轮接入 | [Levinson 递推](../include/linear/levinson.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/linear/levinson) |
| [`linalg_bitset.hpp`](https://hitonanode.github.io/cplib-cpp/linear_algebra_matrix/linalg_bitset.hpp) | 本轮接入 | [位集矩阵与二元消元](../include/linear/binary_matrix.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/linear/binary_matrix) |
| [`linalg_longlong.hpp`](https://hitonanode.github.io/cplib-cpp/linear_algebra_matrix/linalg_longlong.hpp) | 本轮接入 | [运行时模数矩阵消元](../include/linear/mod_matrix.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/linear/mod_matrix) |
| [`matrix.hpp`](https://hitonanode.github.io/cplib-cpp/linear_algebra_matrix/matrix.hpp) | 已覆盖 | [`matrix`](../include/linear/matrix.hpp) |
| [`pfaffian.hpp`](https://hitonanode.github.io/cplib-cpp/linear_algebra_matrix/pfaffian.hpp) | 本轮接入 | [Pfaffian 与带符号匹配](../include/linear/pfaffian.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/linear/pfaffian) |
| [`system_of_linear_equations.hpp`](https://hitonanode.github.io/cplib-cpp/linear_algebra_matrix/system_of_linear_equations.hpp) | 已覆盖 | [`matrix`](../include/linear/matrix.hpp) |
| [`upper_triangular_matrix.hpp`](https://hitonanode.github.io/cplib-cpp/linear_algebra_matrix/upper_triangular_matrix.hpp) | 本轮接入 | [定长上三角矩阵](../include/linear/triangular.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/linear/triangular) |

### multithread

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`parallel_runner.hpp`](https://hitonanode.github.io/cplib-cpp/multithread/parallel_runner.hpp) | 本轮接入 | [二分、分组、组合枚举与位集分派](../include/misc/iteration.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/iteration) |

### number

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`acl_modint.hpp`](https://hitonanode.github.io/cplib-cpp/number/acl_modint.hpp) | 已覆盖 | [`modint`](../include/comb/modint.hpp) |
| [`arithmetic_cumsum.hpp`](https://hitonanode.github.io/cplib-cpp/number/arithmetic_cumsum.hpp) | 已覆盖 | [`arithmetic`](../include/comb/arithmetic.hpp) |
| [`bare_mod_algebra.hpp`](https://hitonanode.github.io/cplib-cpp/number/bare_mod_algebra.hpp) | 本轮接入 | [运行时模数矩阵消元](../include/linear/mod_matrix.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/linear/mod_matrix) |
| [`big_combination_logarithm.hpp`](https://hitonanode.github.io/cplib-cpp/number/big_combination_logarithm.hpp) | 本轮接入 | [整数根、幂和与整除分块](../include/number/integer_tools.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/integer_tools) |
| [`binary_gcd.hpp`](https://hitonanode.github.io/cplib-cpp/number/binary_gcd.hpp) | 本轮接入 | [整数根、幂和与整除分块](../include/number/integer_tools.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/integer_tools) |
| [`bs_sieve.hpp`](https://hitonanode.github.io/cplib-cpp/number/bs_sieve.hpp) | 本轮接入 | [整数拆分枚举、位筛与分圆多项式](../include/number/partitions.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/partitions) |
| [`combination.hpp`](https://hitonanode.github.io/cplib-cpp/number/combination.hpp) | 已覆盖 | [`modint`](../include/comb/modint.hpp) |
| [`count_primes.hpp`](https://hitonanode.github.io/cplib-cpp/number/count_primes.hpp) | 已覆盖 | [`arithmetic`](../include/comb/arithmetic.hpp) prime_count |
| [`cyclotomic_polynomials.hpp`](https://hitonanode.github.io/cplib-cpp/number/cyclotomic_polynomials.hpp) | 本轮接入 | [整数拆分枚举、位筛与分圆多项式](../include/number/partitions.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/partitions) |
| [`discrete_logarithm.hpp`](https://hitonanode.github.io/cplib-cpp/number/discrete_logarithm.hpp) | 未评估 | 不在本次功能对照范围内 |
| [`dual_number.hpp`](https://hitonanode.github.io/cplib-cpp/number/dual_number.hpp) | 本轮接入 | [对偶数与自动求导](../include/number/dual_number.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/dual_number) |
| [`dyadic_rational.hpp`](https://hitonanode.github.io/cplib-cpp/number/dyadic_rational.hpp) | 已覆盖 | [`dyadic_rational`](../include/game/dyadic_rational.hpp) |
| [`enumerate_partitions.hpp`](https://hitonanode.github.io/cplib-cpp/number/enumerate_partitions.hpp) | 本轮接入 | [整数拆分枚举、位筛与分圆多项式](../include/number/partitions.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/partitions) |
| [`euler_totient_phi.hpp`](https://hitonanode.github.io/cplib-cpp/number/euler_totient_phi.hpp) | 已覆盖 | [`sieve`](../include/comb/sieve.hpp) |
| [`factorize.hpp`](https://hitonanode.github.io/cplib-cpp/number/factorize.hpp) | 未评估 | 不在本次功能对照范围内 |
| [`gaussian_integer.hpp`](https://hitonanode.github.io/cplib-cpp/number/gaussian_integer.hpp) | 本轮接入 | [有理数、高斯整数与路径半环](../include/number/algebra.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/algebra) |
| [`min_max_semiring.hpp`](https://hitonanode.github.io/cplib-cpp/number/min_max_semiring.hpp) | 本轮接入 | [有理数、高斯整数与路径半环](../include/number/algebra.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/algebra) |
| [`min_plus_semiring.hpp`](https://hitonanode.github.io/cplib-cpp/number/min_plus_semiring.hpp) | 本轮接入 | [有理数、高斯整数与路径半环](../include/number/algebra.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/algebra) |
| [`modint_mersenne61.hpp`](https://hitonanode.github.io/cplib-cpp/number/modint_mersenne61.hpp) | 本轮接入 | [梅森素数模整数](../include/number/mod61.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/mod61) |
| [`modint_runtime.hpp`](https://hitonanode.github.io/cplib-cpp/number/modint_runtime.hpp) | 已覆盖 | [`runtime_mod`](../include/comb/runtime_mod.hpp) |
| [`nimber.hpp`](https://hitonanode.github.io/cplib-cpp/number/nimber.hpp) | 已覆盖 | [`nimber`](../include/game/nimber.hpp) |
| [`pow_mod.hpp`](https://hitonanode.github.io/cplib-cpp/number/pow_mod.hpp) | 已覆盖 | [`modular`](../include/number/modular.hpp) |
| [`primitive_root.hpp`](https://hitonanode.github.io/cplib-cpp/number/primitive_root.hpp) | 本轮接入 | [运行时模数矩阵消元](../include/linear/mod_matrix.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/linear/mod_matrix) |
| [`rational_approximation.hpp`](https://hitonanode.github.io/cplib-cpp/number/rational_approximation.hpp) | 本轮接入 | [Stern–Brocot 树与有理逼近](../include/number/stern_brocot.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/stern_brocot) |
| [`sieve.hpp`](https://hitonanode.github.io/cplib-cpp/number/sieve.hpp) | 已覆盖 | [`sieve`](../include/comb/sieve.hpp) |
| [`sqrt_mod.hpp`](https://hitonanode.github.io/cplib-cpp/number/sqrt_mod.hpp) | 已覆盖 | [`modint`](../include/comb/modint.hpp) 素数模数下的sqrt() |
| [`square_sums.hpp`](https://hitonanode.github.io/cplib-cpp/number/square_sums.hpp) | 本轮接入 | [有理数、高斯整数与路径半环](../include/number/algebra.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/algebra) |
| [`stern_brocot_tree.hpp`](https://hitonanode.github.io/cplib-cpp/number/stern_brocot_tree.hpp) | 本轮接入 | [Stern–Brocot 树与有理逼近](../include/number/stern_brocot.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/stern_brocot) |
| [`zeta_moebius_transform.hpp`](https://hitonanode.github.io/cplib-cpp/number/zeta_moebius_transform.hpp) | 已覆盖 | [`arithmetic`](../include/comb/arithmetic.hpp) |

### other_algorithms

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`binary_lifting.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/binary_lifting.hpp) | 已覆盖 | [`binary_lifting`](../include/ds/binary_lifting.hpp) |
| [`bisect.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/bisect.hpp) | 本轮接入 | [二分、分组、组合枚举与位集分派](../include/misc/iteration.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/iteration) |
| [`bounded_knapsack.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/bounded_knapsack.hpp) | 已覆盖 | [`knapsack`](../include/dp/knapsack.hpp) |
| [`doubling.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/doubling.hpp) | 已覆盖 | [`binary_lifting`](../include/ds/binary_lifting.hpp) |
| [`dual_slope_trick.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/dual_slope_trick.hpp) | 本轮接入 | [对偶 Slope Trick](../include/ds/extra/dual_slope_trick.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/dual_slope_trick) |
| [`enumerate_triangles.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/enumerate_triangles.hpp) | 已覆盖 | [`triangles`](../include/graph/structure/triangles.hpp) |
| [`hilbert_order_mos.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/hilbert_order_mos.hpp) | 本轮接入 | [二维与三维 Hilbert 序莫队](../include/ds/extra/hilbert.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/hilbert) |
| [`hilbert_order_mos_3d.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/hilbert_order_mos_3d.hpp) | 本轮接入 | [二维与三维 Hilbert 序莫队](../include/ds/extra/hilbert.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/hilbert) |
| [`longest_increasing_subsequence.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/longest_increasing_subsequence.hpp) | 已覆盖 | [`lis`](../include/dp/lis.hpp) |
| [`monge_checker.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/monge_checker.hpp) | 已覆盖 | [`monge_check`](../include/dp/monge_check.hpp) |
| [`monge_d_edge_shortest_paths_enum.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/monge_d_edge_shortest_paths_enum.hpp) | 本轮接入 | [枚举 Monge 图各层最短路](../include/dp/extra/monge_layers.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/dp/monge_layers) |
| [`monge_shortest_path.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/monge_shortest_path.hpp) | 已覆盖 | [`online_monge`](../include/dp/online_monge.hpp) |
| [`monotone_minima.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/monotone_minima.hpp) | 已覆盖 | [`monotone_minima`](../include/dp/monotone_minima.hpp) |
| [`mos_algorithm.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/mos_algorithm.hpp) | 已覆盖 | [`mo`](../include/ds/mo.hpp) |
| [`north_east_lattice_paths.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/north_east_lattice_paths.hpp) | 本轮接入 | [单调格路径与边界卷积](../include/comb/extra/lattice.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/comb/lattice) |
| [`permutation_tree.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/permutation_tree.hpp) | 本轮接入 | [排列树与连续值域分解](../include/ds/extra/permutation_tree.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/permutation_tree) |
| [`slope_trick.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/slope_trick.hpp) | 已覆盖 | [`slope_trick`](../include/ds/slope_trick.hpp) |
| [`smawk.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/smawk.hpp) | 已覆盖 | [`smawk`](../include/dp/smawk.hpp) |
| [`tree_pop_order_optimization.hpp`](https://hitonanode.github.io/cplib-cpp/other_algorithms/tree_pop_order_optimization.hpp) | 本轮接入 | [树上拓扑序与逆序代价](../include/greedy/extra/tree_pop_order.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/greedy/tree_pop_order) |

### random

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`custom_hash.hpp`](https://hitonanode.github.io/cplib-cpp/random/custom_hash.hpp) | 本轮接入 | [随机数、洗牌与多元正态采样](../include/misc/contest_random.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/contest_random) |
| [`rand_nondeterministic.hpp`](https://hitonanode.github.io/cplib-cpp/random/rand_nondeterministic.hpp) | 本轮接入 | [随机数、洗牌与多元正态采样](../include/misc/contest_random.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/contest_random) |
| [`shuffle_container.hpp`](https://hitonanode.github.io/cplib-cpp/random/shuffle_container.hpp) | 本轮接入 | [随机数、洗牌与多元正态采样](../include/misc/contest_random.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/contest_random) |
| [`xorshift.hpp`](https://hitonanode.github.io/cplib-cpp/random/xorshift.hpp) | 本轮接入 | [随机数、洗牌与多元正态采样](../include/misc/contest_random.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/contest_random) |

### rational

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`rational_number.hpp`](https://hitonanode.github.io/cplib-cpp/rational/rational_number.hpp) | 本轮接入 | [有理数、高斯整数与路径半环](../include/number/algebra.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/algebra) |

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
| [`rangetree.hpp`](https://hitonanode.github.io/cplib-cpp/segmenttree/rangetree.hpp) | 本轮接入 | [二维范围树与交换幺半群](../include/ds/extra/range_tree_monoid.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/range_tree_monoid) |
| [`rangetree_bit.hpp`](https://hitonanode.github.io/cplib-cpp/segmenttree/rangetree_bit.hpp) | 已覆盖 | [`range_tree`](../include/ds/range_tree.hpp) |
| [`trees/acl_range-add-chmax-range-min.hpp`](https://hitonanode.github.io/cplib-cpp/segmenttree/trees/acl_range-add-chmax-range-min.hpp) | 已覆盖 | [`beats`](../include/ds/beats.hpp) |
| [`trees/acl_range-affine-range-sum.hpp`](https://hitonanode.github.io/cplib-cpp/segmenttree/trees/acl_range-affine-range-sum.hpp) | 已覆盖 | [`actions`](../include/ds/actions.hpp) |
| [`trees/acl_range-bitwiseandor-range-max.hpp`](https://hitonanode.github.io/cplib-cpp/segmenttree/trees/acl_range-bitwiseandor-range-max.hpp) | 已覆盖 | [`actions`](../include/ds/actions.hpp) |
| [`trees/acl_range-update-gcd-range-max-sum.hpp`](https://hitonanode.github.io/cplib-cpp/segmenttree/trees/acl_range-update-gcd-range-max-sum.hpp) | 本轮接入 | [区间赋值与 GCD 更新](../include/ds/extra/gcd_beats.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/gcd_beats) |
| [`trees/acl_range-update-range-sum-min.hpp`](https://hitonanode.github.io/cplib-cpp/segmenttree/trees/acl_range-update-range-sum-min.hpp) | 本轮接入 | [区间赋值与 GCD 更新](../include/ds/extra/gcd_beats.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/gcd_beats) |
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
| [`sparse_table_2d.hpp`](https://hitonanode.github.io/cplib-cpp/sparse_table/sparse_table_2d.hpp) | 本轮接入 | [二维 ST 表](../include/ds/extra/sparse_table_2d.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/sparse_table_2d) |

### string

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`aho_corasick.hpp`](https://hitonanode.github.io/cplib-cpp/string/aho_corasick.hpp) | 已覆盖 | [`aho_corasick`](../include/string/aho_corasick.hpp) |
| [`aho_corasick_online.hpp`](https://hitonanode.github.io/cplib-cpp/string/aho_corasick_online.hpp) | 已覆盖 | [`online_ac`](../include/string/online_ac.hpp) |
| [`incremental_matching.hpp`](https://hitonanode.github.io/cplib-cpp/string/incremental_matching.hpp) | 本轮接入 | [增量 AC 自动机](../include/string/extra/incremental_matching.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/string/incremental_matching) |
| [`longest_common_prefix.hpp`](https://hitonanode.github.io/cplib-cpp/string/longest_common_prefix.hpp) | 已覆盖 | [`suffix_array`](../include/string/suffix_array.hpp) |
| [`lyndon.hpp`](https://hitonanode.github.io/cplib-cpp/string/lyndon.hpp) | 已覆盖 | [`lyndon`](../include/string/lyndon.hpp) |
| [`manacher.hpp`](https://hitonanode.github.io/cplib-cpp/string/manacher.hpp) | 已覆盖 | [`manacher`](../include/string/manacher.hpp) |
| [`mp_algorithm.hpp`](https://hitonanode.github.io/cplib-cpp/string/mp_algorithm.hpp) | 已覆盖 | [`kmp`](../include/string/kmp.hpp) |
| [`palindromic_tree.hpp`](https://hitonanode.github.io/cplib-cpp/string/palindromic_tree.hpp) | 已覆盖 | [`eertree`](../include/string/eertree.hpp) |
| [`rolling_hash_1d.hpp`](https://hitonanode.github.io/cplib-cpp/string/rolling_hash_1d.hpp) | 本轮接入 | [可组合的多模滚动哈希](../include/string/extra/multi_hash.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/string/multi_hash) |
| [`rolling_hash_2d.hpp`](https://hitonanode.github.io/cplib-cpp/string/rolling_hash_2d.hpp) | 已覆盖 | [`rolling_hash_2d`](../include/string/rolling_hash_2d.hpp) |
| [`suffix_array.hpp`](https://hitonanode.github.io/cplib-cpp/string/suffix_array.hpp) | 已覆盖 | [`suffix_array`](../include/string/suffix_array.hpp) |
| [`suffix_array_doubling.hpp`](https://hitonanode.github.io/cplib-cpp/string/suffix_array_doubling.hpp) | 本轮接入 | [倍增构造后缀数组](../include/string/extra/doubling_sa.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/string/doubling_sa) |
| [`trie_light.hpp`](https://hitonanode.github.io/cplib-cpp/string/trie_light.hpp) | 已覆盖 | [`trie`](../include/string/trie.hpp) |
| [`z_algorithm.hpp`](https://hitonanode.github.io/cplib-cpp/string/z_algorithm.hpp) | 已覆盖 | [`z_function`](../include/string/z_function.hpp) |

### syntactic_analysis

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`ll1parser.hpp`](https://hitonanode.github.io/cplib-cpp/syntactic_analysis/ll1parser.hpp) | 本轮接入 | [LL(1) 表达式与语法树](../include/string/extra/expression.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/string/expression) |
| [`parsetree.hpp`](https://hitonanode.github.io/cplib-cpp/syntactic_analysis/parsetree.hpp) | 本轮接入 | [LL(1) 表达式与语法树](../include/string/extra/expression.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/string/expression) |

### tree

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`auxiliary_tree.hpp`](https://hitonanode.github.io/cplib-cpp/tree/auxiliary_tree.hpp) | 已覆盖 | [`auxiliary_tree`](../include/graph/tree/auxiliary_tree.hpp) |
| [`cartesian_tree.hpp`](https://hitonanode.github.io/cplib-cpp/tree/cartesian_tree.hpp) | 已覆盖 | [`cartesian_tree`](../include/graph/tree/cartesian_tree.hpp) |
| [`centroid_decomposition.hpp`](https://hitonanode.github.io/cplib-cpp/tree/centroid_decomposition.hpp) | 已覆盖 | [`centroid_decomposition`](../include/graph/tree/centroid_decomposition.hpp) |
| [`diameter.hpp`](https://hitonanode.github.io/cplib-cpp/tree/diameter.hpp) | 已覆盖 | [`tree_diameter`](../include/graph/tree/tree_diameter.hpp) |
| [`euler_tour.hpp`](https://hitonanode.github.io/cplib-cpp/tree/euler_tour.hpp) | 本轮接入 | [树的先序、欧拉游走与二边路径分解](../include/graph/tree_walk.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/tree_walk) |
| [`frequency_table_of_tree_distance.hpp`](https://hitonanode.github.io/cplib-cpp/tree/frequency_table_of_tree_distance.hpp) | 已覆盖 | [`distance_histogram`](../include/graph/tree/distance_histogram.hpp) |
| [`guni.hpp`](https://hitonanode.github.io/cplib-cpp/tree/guni.hpp) | 已覆盖 | [`dsu_on_tree`](../include/graph/tree/dsu_on_tree.hpp) |
| [`heavy_light_decomposition.hpp`](https://hitonanode.github.io/cplib-cpp/tree/heavy_light_decomposition.hpp) | 已覆盖 | [`heavy_light`](../include/graph/detail/heavy_light.hpp) |
| [`lca_rmq.hpp`](https://hitonanode.github.io/cplib-cpp/tree/lca_rmq.hpp) | 已覆盖 | [`lca_rmq`](../include/graph/tree/lca_rmq.hpp) |
| [`lowest_common_ancestor.hpp`](https://hitonanode.github.io/cplib-cpp/tree/lowest_common_ancestor.hpp) | 已覆盖 | [`heavy_light`](../include/graph/detail/heavy_light.hpp) |
| [`preorder_tree_dfs.hpp`](https://hitonanode.github.io/cplib-cpp/tree/preorder_tree_dfs.hpp) | 本轮接入 | [树的先序、欧拉游走与二边路径分解](../include/graph/tree_walk.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/tree_walk) |
| [`rerooting.hpp`](https://hitonanode.github.io/cplib-cpp/tree/rerooting.hpp) | 已覆盖 | [`reroot`](../include/graph/tree/reroot.hpp) |
| [`tree_isomorphism.hpp`](https://hitonanode.github.io/cplib-cpp/tree/tree_isomorphism.hpp) | 已覆盖 | [`tree_isomorphism`](../include/graph/tree/tree_isomorphism.hpp) |

### tsp

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`calc_lkh_alpha.hpp`](https://hitonanode.github.io/cplib-cpp/tsp/calc_lkh_alpha.hpp) | 本轮接入 | [旅行商距离矩阵与候选边](../include/misc/tsp_edges.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/tsp_edges) |
| [`csr_distance_matrix.hpp`](https://hitonanode.github.io/cplib-cpp/tsp/csr_distance_matrix.hpp) | 本轮接入 | [旅行商距离矩阵与候选边](../include/misc/tsp_edges.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/tsp_edges) |
| [`dense_distance_matrix.hpp`](https://hitonanode.github.io/cplib-cpp/tsp/dense_distance_matrix.hpp) | 本轮接入 | [旅行商距离矩阵与候选边](../include/misc/tsp_edges.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/tsp_edges) |
| [`held_karp.hpp`](https://hitonanode.github.io/cplib-cpp/tsp/held_karp.hpp) | 本轮接入 | [最小 1 树与 Held–Karp 下界](../include/misc/tsp_bound.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/tsp_bound) |
| [`minimum_one_tree.hpp`](https://hitonanode.github.io/cplib-cpp/tsp/minimum_one_tree.hpp) | 本轮接入 | [最小 1 树与 Held–Karp 下界](../include/misc/tsp_bound.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/tsp_bound) |
| [`mst_edges.hpp`](https://hitonanode.github.io/cplib-cpp/tsp/mst_edges.hpp) | 本轮接入 | [旅行商距离矩阵与候选边](../include/misc/tsp_edges.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/tsp_edges) |
| [`symmetric_tsp.hpp`](https://hitonanode.github.io/cplib-cpp/tsp/symmetric_tsp.hpp) | 本轮接入 | [对称旅行商局部搜索](../include/misc/symmetric_tsp.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/symmetric_tsp) |

### unionfind

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`fully_persistent_uf.hpp`](https://hitonanode.github.io/cplib-cpp/unionfind/fully_persistent_uf.hpp) | 已覆盖 | [`persistent_unionfind`](../include/ds/persistent_unionfind.hpp) |
| [`grid_unionfind.hpp`](https://hitonanode.github.io/cplib-cpp/unionfind/grid_unionfind.hpp) | 本轮接入 | [网格图与网格并查集](../include/graph/grid_graph.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/grid_graph) |
| [`partially_persistent_uf.hpp`](https://hitonanode.github.io/cplib-cpp/unionfind/partially_persistent_uf.hpp) | 已覆盖 | [`partial_unionfind`](../include/ds/partial_unionfind.hpp) |
| [`potentialized_unionfind.hpp`](https://hitonanode.github.io/cplib-cpp/unionfind/potentialized_unionfind.hpp) | 已覆盖 | [`weighted_dsu`](../include/ds/weighted_dsu.hpp) |
| [`undo_monoid_unionfind.hpp`](https://hitonanode.github.io/cplib-cpp/unionfind/undo_monoid_unionfind.hpp) | 本轮接入 | [可回滚并查集与连通块聚合](../include/ds/extra/undo_monoid_unionfind.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/undo_monoid_unionfind) |
| [`undo_unionfind.hpp`](https://hitonanode.github.io/cplib-cpp/unionfind/undo_unionfind.hpp) | 已覆盖 | [`undo_unionfind`](../include/ds/undo_unionfind.hpp) |
| [`unionfind.hpp`](https://hitonanode.github.io/cplib-cpp/unionfind/unionfind.hpp) | 已覆盖 | [`unionfind`](../include/ds/unionfind.hpp) |

### utilities

| 上游文件 | 判断 | 本地入口或说明 |
|---|---|---|
| [`floor_sum.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/floor_sum.hpp) | 已覆盖 | [`floor_sum`](../include/number/floor_sum.hpp) |
| [`gnu_pbds.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/gnu_pbds.hpp) | 本轮接入 | [PBDS 顺序统计树与哈希表](../include/ds/extra/pbds.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/pbds) |
| [`groupby.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/groupby.hpp) | 本轮接入 | [二分、分组、组合枚举与位集分派](../include/misc/iteration.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/iteration) |
| [`int128.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/int128.hpp) | 本轮接入 | [输入输出、128 位整数与计时](../include/misc/contest_io.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/contest_io) |
| [`int_kth_root.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/int_kth_root.hpp) | 本轮接入 | [整数根、幂和与整除分块](../include/number/integer_tools.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/integer_tools) |
| [`integer_segments.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/integer_segments.hpp) | 本轮接入 | [整数区间并与后继](../include/ds/interval_set.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/integer_segments) |
| [`kth_power_sum.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/kth_power_sum.hpp) | 已覆盖 | [`interpolation`](../include/comb/interpolation.hpp) power_sum |
| [`momentum_deque.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/momentum_deque.hpp) | 本轮接入 | [维护二阶矩的双端队列](../include/ds/extra/moment_deque.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/moment_deque) |
| [`multidim_index.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/multidim_index.hpp) | 本轮接入 | [多维下标与网格旋转](../include/misc/grid.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/grid) |
| [`multiprecision_int.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/multiprecision_int.hpp) | 本轮接入 | [有符号大整数与长除法](../include/number/big_integer.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/big_integer) |
| [`next_combination.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/next_combination.hpp) | 本轮接入 | [二分、分组、组合枚举与位集分派](../include/misc/iteration.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/iteration) |
| [`offline_sum_of_linear.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/offline_sum_of_linear.hpp) | 本轮接入 | [预计算块积、覆盖节点与等差更新](../include/misc/block_product.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/block_product) |
| [`pow.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/pow.hpp) | 本轮接入 | [整数根、幂和与整除分块](../include/number/integer_tools.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/integer_tools) |
| [`pow_op.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/pow_op.hpp) | 本轮接入 | [整数根、幂和与整除分块](../include/number/integer_tools.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/integer_tools) |
| [`pow_sum.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/pow_sum.hpp) | 本轮接入 | [整数根、幂和与整除分块](../include/number/integer_tools.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/integer_tools) |
| [`product_embedding.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/product_embedding.hpp) | 本轮接入 | [预计算块积、覆盖节点与等差更新](../include/misc/block_product.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/block_product) |
| [`quadratic_solver.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/quadratic_solver.hpp) | 本轮接入 | [整数根、幂和与整除分块](../include/number/integer_tools.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/integer_tools) |
| [`quotients.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/quotients.hpp) | 本轮接入 | [整数根、幂和与整除分块](../include/number/integer_tools.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/integer_tools) |
| [`reader.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/reader.hpp) | 本轮接入 | [输入输出、128 位整数与计时](../include/misc/contest_io.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/contest_io) |
| [`readline.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/readline.hpp) | 本轮接入 | [输入输出、128 位整数与计时](../include/misc/contest_io.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/contest_io) |
| [`rotate90.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/rotate90.hpp) | 本轮接入 | [多维下标与网格旋转](../include/misc/grid.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/grid) |
| [`run_length_encoding.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/run_length_encoding.hpp) | 已覆盖 | [`rle`](../include/string/rle.hpp) |
| [`segtree_range_covering_nodes.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/segtree_range_covering_nodes.hpp) | 本轮接入 | [预计算块积、覆盖节点与等差更新](../include/misc/block_product.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/block_product) |
| [`static_bitset_size_dispatch.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/static_bitset_size_dispatch.hpp) | 本轮接入 | [二分、分组、组合枚举与位集分派](../include/misc/iteration.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/iteration) |
| [`timer.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/timer.hpp) | 本轮接入 | [输入输出、128 位整数与计时](../include/misc/contest_io.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/contest_io) |
| [`transpose.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/transpose.hpp) | 本轮接入 | [多维下标与网格旋转](../include/misc/grid.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/grid) |
| [`writer.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/writer.hpp) | 本轮接入 | [输入输出、128 位整数与计时](../include/misc/contest_io.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/contest_io) |
| [`xor_of_interval.hpp`](https://hitonanode.github.io/cplib-cpp/utilities/xor_of_interval.hpp) | 本轮接入 | [整数根、幂和与整除分块](../include/number/integer_tools.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/integer_tools) |
