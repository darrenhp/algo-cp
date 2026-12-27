# suisen-cp / cp-library-cpp 功能对照

最新复用方案、补充接口和适用限制见[三库功能复核](cross-review.md)。下文保留此前的比较基线。

基线的 17 条未定位路径中，13 条新增或扩展，4 条复用。见[两库补齐与复用表](template-coverage.md)。以下保留原始统计。

[上游文档](https://suisen-cp.github.io/cp-library-cpp/)与[源码快照](https://github.com/suisen-cp/cp-library-cpp/tree/c49e847ae29ed11510ad9cd7713f5ec77ddf20b1/library)在解码路径后均为 365 个库头文件。以 [algo-cp 7a5c840](https://github.com/darrenhp/algo-cp/tree/7a5c840/include) 为基线，按上游路径统计，不含验证程序。**有对应 208，相关 111，未定位 17，单列 29。**

“有对应”表示核心用途可在本地找到。“相关”表示只覆盖部分场景、可用其他组件组合，或尚未确认性能与接口。“未定位”表示未找到直接入口。“单列”涵盖调试、工程工具和未评估的条目。依据目录、接口和重点源码进行静态筛查，未逐题运行上游测试。一份本地模板可以出现在多行。

## 容易混淆的入口

- [矩形面积并](https://darrenhp.github.io/algo-cp/#/ds/rectangle_union) 用 `cp::AreaOfUnionOfRectangles<T>`，按 `xl,xr,yl,yr` 传范围。[几何版](https://darrenhp.github.io/algo-cp/#/geometry/rectangle_union) 按两个角点传参，同时求周长和多重覆盖。
- [隐式 Treap](../include/ds/treap.hpp) 的 `PersistentSequence` 支持版本、翻转与区间操作。红黑树各变体标为相关，平衡方式和最坏时间保证不同。
- [矩形加矩形和](../include/ds/rectangle_add_sum.hpp) 适合所有查询看到全部修改。按时间交错的操作要另行处理。[树上距离区间](../include/graph/contour_tree.hpp) 支持点加和区间查询，反向更新与任意幺半群版本需要另外核对。
- [位集](../include/ds/dynamic_bitset.hpp) 可做批量位运算，库内没有直接等价的静态 rank/select 入口。静态区间异或 MEX 也不能直接用普通 MEX 替代。

## 分目录统计

| 目录 | 有对应 | 相关 | 未定位 | 单列 | 总计 |
|---|---:|---:|---:|---:|---:|
| [algebra](#algebra) | 2 | 1 | 0 | 0 | 3 |
| [algorithm](#algorithm) | 5 | 6 | 2 | 0 | 13 |
| [convolution](#convolution) | 14 | 7 | 2 | 0 | 23 |
| [datastructure](#datastructure) | 44 | 40 | 1 | 1 | 86 |
| [debug](#debug) | 0 | 0 | 0 | 3 | 3 |
| [dp](#dp) | 1 | 2 | 0 | 0 | 3 |
| [geom](#geom) | 4 | 1 | 0 | 0 | 5 |
| [graph](#graph) | 27 | 9 | 0 | 0 | 36 |
| [icpc](#icpc) | 0 | 1 | 0 | 0 | 1 |
| [integral_geom](#integral_geom) | 7 | 2 | 0 | 0 | 9 |
| [io](#io) | 2 | 0 | 0 | 0 | 2 |
| [linear_algebra](#linear_algebra) | 9 | 1 | 1 | 0 | 11 |
| [math](#math) | 3 | 9 | 1 | 1 | 14 |
| [number](#number) | 15 | 8 | 4 | 6 | 33 |
| [optimization](#optimization) | 1 | 2 | 0 | 0 | 3 |
| [polynomial](#polynomial) | 16 | 6 | 0 | 0 | 22 |
| [range_query](#range_query) | 5 | 1 | 0 | 0 | 6 |
| [sequence](#sequence) | 11 | 4 | 0 | 0 | 15 |
| [string](#string) | 11 | 3 | 0 | 0 | 14 |
| [template](#template) | 0 | 0 | 0 | 1 | 1 |
| [transform](#transform) | 6 | 0 | 2 | 0 | 8 |
| [tree](#tree) | 19 | 3 | 2 | 0 | 24 |
| [type_traits](#type_traits) | 0 | 0 | 0 | 2 | 2 |
| [util](#util) | 6 | 5 | 2 | 15 | 28 |

## 基线未定位的条目

- **algorithm**　[horn_sat](https://suisen-cp.github.io/cp-library-cpp/library/algorithm/horn_sat.hpp)、[maximum_square](https://suisen-cp.github.io/cp-library-cpp/library/algorithm/maximum_square.hpp)
- **convolution**　[convolution_2_64](https://suisen-cp.github.io/cp-library-cpp/library/convolution/convolution_2_64.hpp)、[multiplicative_convolution_mod_2^n](https://suisen-cp.github.io/cp-library-cpp/library/convolution/multiplicative_convolution_mod_2%5En.hpp)
- **datastructure**　[ZDD](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/ZDD.hpp)
- **linear_algebra**　[circulant_matrix](https://suisen-cp.github.io/cp-library-cpp/library/linear_algebra/circulant_matrix.hpp)
- **math**　[factorial_embeded](https://suisen-cp.github.io/cp-library-cpp/library/math/factorial_embeded.hpp)
- **number**　[barrett_reduction](https://suisen-cp.github.io/cp-library-cpp/library/number/barrett_reduction.hpp)、[factorized_form](https://suisen-cp.github.io/cp-library-cpp/library/number/factorized_form.hpp)、[montogomery](https://suisen-cp.github.io/cp-library-cpp/library/number/montogomery.hpp)、[tetration_mod](https://suisen-cp.github.io/cp-library-cpp/library/number/tetration_mod.hpp)
- **transform**　[kronecker](https://suisen-cp.github.io/cp-library-cpp/library/transform/kronecker.hpp)、[kronecker_power](https://suisen-cp.github.io/cp-library-cpp/library/transform/kronecker_power.hpp)
- **tree**　[point_get_range_contour_add_invertible](https://suisen-cp.github.io/cp-library-cpp/library/tree/point_get_range_contour_add_invertible.hpp)、[point_get_range_contour_operate](https://suisen-cp.github.io/cp-library-cpp/library/tree/point_get_range_contour_operate.hpp)
- **util**　[step_sum](https://suisen-cp.github.io/cp-library-cpp/library/util/step_sum.hpp)、[zobrist_hash](https://suisen-cp.github.io/cp-library-cpp/library/util/zobrist_hash.hpp)

### algebra

| 上游文件 | 判断 | 本地入口或相关组件 |
|---|---|---|
| [`field/nimber.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/algebra/field/nimber.hpp) | 有对应 | [`game/nimber`](../include/game/nimber.hpp) |
| [`monoid/affine.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/algebra/monoid/affine.hpp) | 有对应 | [`ds/monoid`](../include/ds/monoid.hpp) |
| [`monoid/affine_clamp.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/algebra/monoid/affine_clamp.hpp) | 相关 | [`ds/actions`](../include/ds/actions.hpp) |

### algorithm

| 上游文件 | 判断 | 本地入口或相关组件 |
|---|---|---|
| [`area_of_union_of_rectangles.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/algorithm/area_of_union_of_rectangles.hpp) | 有对应 | [`ds/rectangle_union`](../include/ds/rectangle_union.hpp) |
| [`dynamic_convex_hull_offline.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/algorithm/dynamic_convex_hull_offline.hpp) | 相关 | [`geometry/dynamic_hull`](../include/geometry/dynamic_hull.hpp) |
| [`horn_sat.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/algorithm/horn_sat.hpp) | 未定位 | 本批新增或扩展 [Horn 子句与最小真值赋值](../include/graph/horn_sat.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/horn_sat) |
| [`inversion_number.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/algorithm/inversion_number.hpp) | 相关 | [`ds/inversions`](../include/ds/inversions.hpp) |
| [`maximum_rectangle.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/algorithm/maximum_rectangle.hpp) | 相关 | [`misc/tricks`](../include/misc/tricks.hpp) |
| [`maximum_square.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/algorithm/maximum_square.hpp) | 未定位 | 本批新增或扩展 [最大全 1 正方形与边界](../include/misc/tricks.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/max_square) |
| [`mo.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/algorithm/mo.hpp) | 有对应 | [`ds/mo`](../include/ds/mo.hpp) |
| [`monotone_minima.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/algorithm/monotone_minima.hpp) | 有对应 | [`dp/monotone_minima`](../include/dp/monotone_minima.hpp) |
| [`offline_dynamic_connectivity.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/algorithm/offline_dynamic_connectivity.hpp) | 有对应 | [`graph/dynamic/offline_connectivity`](../include/graph/dynamic/offline_connectivity.hpp) |
| [`offline_dynamic_connectivity_component_sum.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/algorithm/offline_dynamic_connectivity_component_sum.hpp) | 相关 | [`graph/dynamic/offline_connectivity`](../include/graph/dynamic/offline_connectivity.hpp) |
| [`rmq_pm1.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/algorithm/rmq_pm1.hpp) | 相关 | [`graph/tree/lca_rmq`](../include/graph/tree/lca_rmq.hpp) |
| [`rmq_pm1_with_index.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/algorithm/rmq_pm1_with_index.hpp) | 相关 | [`graph/tree/lca_rmq`](../include/graph/tree/lca_rmq.hpp) |
| [`two_sat.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/algorithm/two_sat.hpp) | 有对应 | [`graph/structure/two_sat`](../include/graph/structure/two_sat.hpp) |

### convolution

| 上游文件 | 判断 | 本地入口或相关组件 |
|---|---|---|
| [`and_convolution.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/convolution/and_convolution.hpp) | 有对应 | [`comb/sets`](../include/comb/sets.hpp) |
| [`arbitrary_mod_convolution.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/convolution/arbitrary_mod_convolution.hpp) | 有对应 | [`comb/convolution`](../include/comb/convolution.hpp) |
| [`array_subset_convolution.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/convolution/array_subset_convolution.hpp) | 相关 | [`comb/sets`](../include/comb/sets.hpp) |
| [`convolution.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/convolution/convolution.hpp) | 有对应 | [`comb/ntt`](../include/comb/ntt.hpp) |
| [`convolution_2_64.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/convolution/convolution_2_64.hpp) | 未定位 | 复用 [模 2⁶⁴ 的自然溢出卷积](../include/comb/extra/karatsuba.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/poly/convolution_u64) |
| [`convolution_large.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/convolution/convolution_large.hpp) | 相关 | [`comb/ntt`](../include/comb/ntt.hpp) |
| [`convolution_naive.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/convolution/convolution_naive.hpp) | 相关 | [`comb/extra/karatsuba`](../include/comb/extra/karatsuba.hpp) |
| [`dirichlet_convolution.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/convolution/dirichlet_convolution.hpp) | 有对应 | [`comb/arithmetic`](../include/comb/arithmetic.hpp) |
| [`gcd_convolution.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/convolution/gcd_convolution.hpp) | 有对应 | [`comb/arithmetic`](../include/comb/arithmetic.hpp) |
| [`lcm_convolution.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/convolution/lcm_convolution.hpp) | 有对应 | [`comb/arithmetic`](../include/comb/arithmetic.hpp) |
| [`min_plus_convolution.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/convolution/min_plus_convolution.hpp) | 相关 | [`dp/convex_convolution`](../include/dp/convex_convolution.hpp) |
| [`multi_variate_convolution.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/convolution/multi_variate_convolution.hpp) | 有对应 | [`comb/multivariate`](../include/comb/multivariate.hpp) |
| [`multi_variate_convolution_circular.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/convolution/multi_variate_convolution_circular.hpp) | 相关 | [`comb/multivariate`](../include/comb/multivariate.hpp) |
| [`multiplicative_convolution_mod_2^n.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/convolution/multiplicative_convolution_mod_2%5En.hpp) | 未定位 | 本批新增或扩展 [质数与 2 的幂下标乘法卷积](../include/comb/extra/index_product.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/poly/index_product) |
| [`or_convolution.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/convolution/or_convolution.hpp) | 有对应 | [`comb/sets`](../include/comb/sets.hpp) |
| [`polynomial_eval.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/convolution/polynomial_eval.hpp) | 有对应 | [`comb/fps`](../include/comb/fps.hpp) |
| [`polynomial_eval_multipoint_eval.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/convolution/polynomial_eval_multipoint_eval.hpp) | 有对应 | [`comb/evaluation`](../include/comb/evaluation.hpp) |
| [`relaxed_convolution.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/convolution/relaxed_convolution.hpp) | 有对应 | [`comb/online`](../include/comb/online.hpp) |
| [`relaxed_convolution_ntt.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/convolution/relaxed_convolution_ntt.hpp) | 相关 | [`comb/online`](../include/comb/online.hpp) |
| [`semi_relaxed_convolution.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/convolution/semi_relaxed_convolution.hpp) | 有对应 | [`comb/online`](../include/comb/online.hpp) |
| [`semi_relaxed_convolution_ntt.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/convolution/semi_relaxed_convolution_ntt.hpp) | 相关 | [`comb/online`](../include/comb/online.hpp) |
| [`subset_convolution.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/convolution/subset_convolution.hpp) | 有对应 | [`comb/sets`](../include/comb/sets.hpp) |
| [`xor_convolution.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/convolution/xor_convolution.hpp) | 有对应 | [`comb/sets`](../include/comb/sets.hpp) |

### datastructure

| 上游文件 | 判断 | 本地入口或相关组件 |
|---|---|---|
| [`ZDD.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/ZDD.hpp) | 未定位 | 本批新增或扩展 [零压缩决策图与集合族运算](../include/ds/extra/zdd.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/zdd) |
| [`bbst/implicit_treap.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/bbst/implicit_treap.hpp) | 有对应 | [`ds/treap`](../include/ds/treap.hpp) |
| [`bbst/implicit_treap_base.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/bbst/implicit_treap_base.hpp) | 相关 | [`ds/treap`](../include/ds/treap.hpp) |
| [`bbst/implicit_treap_segtree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/bbst/implicit_treap_segtree.hpp) | 有对应 | [`ds/treap`](../include/ds/treap.hpp) |
| [`bbst/persistent_red_black_lazy_segment_tree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/bbst/persistent_red_black_lazy_segment_tree.hpp) | 相关 | [`ds/treap`](../include/ds/treap.hpp) |
| [`bbst/persistent_red_black_reversible_lazy_segment_tree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/bbst/persistent_red_black_reversible_lazy_segment_tree.hpp) | 相关 | [`ds/treap`](../include/ds/treap.hpp) |
| [`bbst/persistent_red_black_segment_tree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/bbst/persistent_red_black_segment_tree.hpp) | 相关 | [`ds/treap`](../include/ds/treap.hpp) |
| [`bbst/persistent_red_black_tree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/bbst/persistent_red_black_tree.hpp) | 相关 | [`ds/treap`](../include/ds/treap.hpp) |
| [`bbst/persistent_red_black_tree_base.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/bbst/persistent_red_black_tree_base.hpp) | 相关 | [`ds/treap`](../include/ds/treap.hpp) |
| [`bbst/red_black_lazy_segment_tree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/bbst/red_black_lazy_segment_tree.hpp) | 相关 | [`ds/treap`](../include/ds/treap.hpp) |
| [`bbst/red_black_reversible_lazy_segment_tree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/bbst/red_black_reversible_lazy_segment_tree.hpp) | 相关 | [`ds/treap`](../include/ds/treap.hpp) |
| [`bbst/red_black_segment_tree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/bbst/red_black_segment_tree.hpp) | 相关 | [`ds/treap`](../include/ds/treap.hpp) |
| [`bbst/red_black_tree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/bbst/red_black_tree.hpp) | 相关 | [`ds/treap`](../include/ds/treap.hpp) |
| [`bbst/red_black_tree_base.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/bbst/red_black_tree_base.hpp) | 相关 | [`ds/treap`](../include/ds/treap.hpp) |
| [`bbst/reversible_implicit_treap.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/bbst/reversible_implicit_treap.hpp) | 有对应 | [`ds/treap`](../include/ds/treap.hpp) |
| [`bbst/reversible_implicit_treap_base.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/bbst/reversible_implicit_treap_base.hpp) | 相关 | [`ds/lazy_treap`](../include/ds/lazy_treap.hpp) |
| [`bbst/reversible_implicit_treap_dual_segtree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/bbst/reversible_implicit_treap_dual_segtree.hpp) | 相关 | [`ds/lazy_treap`](../include/ds/lazy_treap.hpp) |
| [`bbst/reversible_implicit_treap_lazy_segtree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/bbst/reversible_implicit_treap_lazy_segtree.hpp) | 有对应 | [`ds/treap`](../include/ds/treap.hpp) |
| [`bbst/reversible_implicit_treap_segtree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/bbst/reversible_implicit_treap_segtree.hpp) | 有对应 | [`ds/treap`](../include/ds/treap.hpp) |
| [`binary_trie.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/binary_trie.hpp) | 有对应 | [`ds/binary_trie`](../include/ds/binary_trie.hpp) |
| [`binary_trie_patricia.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/binary_trie_patricia.hpp) | 有对应 | [`ds/extra/compressed_trie`](../include/ds/extra/compressed_trie.hpp) |
| [`bit_vector.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/bit_vector.hpp) | 相关 | [`ds/dynamic_bitset`](../include/ds/dynamic_bitset.hpp) |
| [`cartesian_tree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/cartesian_tree.hpp) | 有对应 | [`graph/tree/cartesian_tree`](../include/graph/tree/cartesian_tree.hpp) |
| [`compressed_wavelet_matrix.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/compressed_wavelet_matrix.hpp) | 有对应 | [`ds/wavelet_matrix`](../include/ds/wavelet_matrix.hpp) |
| [`convex_hull_trick.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/convex_hull_trick.hpp) | 有对应 | [`ds/line_container`](../include/ds/line_container.hpp) |
| [`deque_aggregation.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/deque_aggregation.hpp) | 相关 | [`ds/swag`](../include/ds/swag.hpp) |
| [`double_ended_priority_queue.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/double_ended_priority_queue.hpp) | 相关 | [`ds/meldable_heap`](../include/ds/meldable_heap.hpp) |
| [`dynamic_sequence.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/dynamic_sequence.hpp) | 有对应 | [`ds/treap`](../include/ds/treap.hpp) |
| [`fenwick_tree/compressed_fenwick_tree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/fenwick_tree/compressed_fenwick_tree.hpp) | 相关 | [`ds/fenwick`](../include/ds/fenwick.hpp) |
| [`fenwick_tree/compressed_fenwick_tree_prefix.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/fenwick_tree/compressed_fenwick_tree_prefix.hpp) | 相关 | [`ds/fenwick`](../include/ds/fenwick.hpp) |
| [`fenwick_tree/fenwick_tree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/fenwick_tree/fenwick_tree.hpp) | 有对应 | [`ds/fenwick`](../include/ds/fenwick.hpp) |
| [`fenwick_tree/fenwick_tree_2d.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/fenwick_tree/fenwick_tree_2d.hpp) | 有对应 | [`ds/bit2d`](../include/ds/bit2d.hpp) |
| [`fenwick_tree/fenwick_tree_2d_sparse.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/fenwick_tree/fenwick_tree_2d_sparse.hpp) | 相关 | [`ds/range_tree`](../include/ds/range_tree.hpp) |
| [`fenwick_tree/fenwick_tree_prefix.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/fenwick_tree/fenwick_tree_prefix.hpp) | 有对应 | [`ds/fenwick`](../include/ds/fenwick.hpp) |
| [`fenwick_tree/fenwick_tree_set.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/fenwick_tree/fenwick_tree_set.hpp) | 相关 | [`ds/fenwick`](../include/ds/fenwick.hpp) |
| [`fenwick_tree/offline_rectangle_add_point_get.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/fenwick_tree/offline_rectangle_add_point_get.hpp) | 相关 | [`ds/rectangle_add_sum`](../include/ds/rectangle_add_sum.hpp) |
| [`fenwick_tree/persistent_fenwick_tree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/fenwick_tree/persistent_fenwick_tree.hpp) | 相关 | [`ds/persistent_array`](../include/ds/persistent_array.hpp) |
| [`fenwick_tree/rectangle_add_rectangle_sum.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/fenwick_tree/rectangle_add_rectangle_sum.hpp) | 相关 | [`ds/bit2d`](../include/ds/bit2d.hpp) |
| [`fenwick_tree/static_rectangle_add_rectangle_sum.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/fenwick_tree/static_rectangle_add_rectangle_sum.hpp) | 有对应 | [`ds/rectangle_add_sum`](../include/ds/rectangle_add_sum.hpp) |
| [`heap/binary_heap.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/heap/binary_heap.hpp) | 相关 | [`ds/meldable_heap`](../include/ds/meldable_heap.hpp) |
| [`heap/heap_tag.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/heap/heap_tag.hpp) | 单列 | — |
| [`heap/interval_heap.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/heap/interval_heap.hpp) | 相关 | [`ds/meldable_heap`](../include/ds/meldable_heap.hpp) |
| [`lazy_eval_dynamic_sequence.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/lazy_eval_dynamic_sequence.hpp) | 有对应 | [`ds/treap`](../include/ds/treap.hpp) |
| [`lazy_eval_map.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/lazy_eval_map.hpp) | 相关 | [`ds/extra/splay`](../include/ds/extra/splay.hpp) |
| [`monotonic_convex_hull_trick.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/monotonic_convex_hull_trick.hpp) | 有对应 | [`ds/monotone_cht`](../include/ds/monotone_cht.hpp) |
| [`permutation_tree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/permutation_tree.hpp) | 有对应 | [`ds/extra/permutation_tree`](../include/ds/extra/permutation_tree.hpp) |
| [`persistent_array.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/persistent_array.hpp) | 有对应 | [`ds/persistent_array`](../include/ds/persistent_array.hpp) |
| [`priority_queue.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/priority_queue.hpp) | 相关 | [`ds/meldable_heap`](../include/ds/meldable_heap.hpp) |
| [`queue_aggregation.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/queue_aggregation.hpp) | 有对应 | [`ds/swag`](../include/ds/swag.hpp) |
| [`range_foldable_dynamic_sequence.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/range_foldable_dynamic_sequence.hpp) | 有对应 | [`ds/treap`](../include/ds/treap.hpp) |
| [`range_foldable_map.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/range_foldable_map.hpp) | 相关 | [`ds/extra/splay`](../include/ds/extra/splay.hpp) |
| [`segment_tree/commutative_dual_segment_tree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/segment_tree/commutative_dual_segment_tree.hpp) | 有对应 | [`ds/dual_segtree`](../include/ds/dual_segtree.hpp) |
| [`segment_tree/compressed_segment_tree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/segment_tree/compressed_segment_tree.hpp) | 相关 | [`ds/segtree`](../include/ds/segtree.hpp) |
| [`segment_tree/dual_segment_tree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/segment_tree/dual_segment_tree.hpp) | 有对应 | [`ds/dual_segtree`](../include/ds/dual_segtree.hpp) |
| [`segment_tree/lazy_segment_tree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/segment_tree/lazy_segment_tree.hpp) | 有对应 | [`ds/lazy_segtree`](../include/ds/lazy_segtree.hpp) |
| [`segment_tree/li_chao_segment_tree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/segment_tree/li_chao_segment_tree.hpp) | 有对应 | [`ds/li_chao`](../include/ds/li_chao.hpp) |
| [`segment_tree/persistent_commutative_dual_segment_tree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/segment_tree/persistent_commutative_dual_segment_tree.hpp) | 相关 | [`ds/persistent_lazy_segtree`](../include/ds/persistent_lazy_segtree.hpp) |
| [`segment_tree/persistent_dual_segment_tree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/segment_tree/persistent_dual_segment_tree.hpp) | 相关 | [`ds/persistent_lazy_segtree`](../include/ds/persistent_lazy_segtree.hpp) |
| [`segment_tree/persistent_lazy_segment_tree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/segment_tree/persistent_lazy_segment_tree.hpp) | 有对应 | [`ds/persistent_lazy_segtree`](../include/ds/persistent_lazy_segtree.hpp) |
| [`segment_tree/persistent_segment_tree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/segment_tree/persistent_segment_tree.hpp) | 有对应 | [`ds/persistent_segtree`](../include/ds/persistent_segtree.hpp) |
| [`segment_tree/segment_tree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/segment_tree/segment_tree.hpp) | 有对应 | [`ds/segtree`](../include/ds/segtree.hpp) |
| [`segment_tree/segment_tree_2d.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/segment_tree/segment_tree_2d.hpp) | 相关 | [`ds/dynamic_segtree_2d`](../include/ds/dynamic_segtree_2d.hpp) |
| [`segment_tree/segment_tree_2d_sparse.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/segment_tree/segment_tree_2d_sparse.hpp) | 有对应 | [`ds/extra/range_tree_monoid`](../include/ds/extra/range_tree_monoid.hpp) |
| [`segment_tree/segment_tree_beats.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/segment_tree/segment_tree_beats.hpp) | 有对应 | [`ds/beats`](../include/ds/beats.hpp) |
| [`segment_tree/sortable_segment_tree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/segment_tree/sortable_segment_tree.hpp) | 有对应 | [`ds/sortable_segtree`](../include/ds/sortable_segtree.hpp) |
| [`segment_tree/sparse_lazy_segment_tree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/segment_tree/sparse_lazy_segment_tree.hpp) | 有对应 | [`ds/dynamic_lazy_segtree`](../include/ds/dynamic_lazy_segtree.hpp) |
| [`segment_tree/sparse_segment_tree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/segment_tree/sparse_segment_tree.hpp) | 有对应 | [`ds/dynamic_segtree`](../include/ds/dynamic_segtree.hpp) |
| [`sliding_window_minimum.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/sliding_window_minimum.hpp) | 有对应 | [`ds/monotone_queue`](../include/ds/monotone_queue.hpp) |
| [`slope_trick.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/slope_trick.hpp) | 有对应 | [`ds/slope_trick`](../include/ds/slope_trick.hpp) |
| [`sparse_table.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/sparse_table.hpp) | 有对应 | [`ds/sparse_table`](../include/ds/sparse_table.hpp) |
| [`splay_tree_map.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/splay_tree_map.hpp) | 相关 | [`ds/ordered_treap`](../include/ds/ordered_treap.hpp) |
| [`splay_tree_set.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/splay_tree_set.hpp) | 相关 | [`ds/ordered_treap`](../include/ds/ordered_treap.hpp) |
| [`union_find/linked_union_find.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/union_find/linked_union_find.hpp) | 相关 | [`ds/unionfind`](../include/ds/unionfind.hpp) |
| [`union_find/merge_history_forest.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/union_find/merge_history_forest.hpp) | 相关 | [`graph/optimization/kruskal_tree`](../include/graph/optimization/kruskal_tree.hpp) |
| [`union_find/persistent_union_find.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/union_find/persistent_union_find.hpp) | 有对应 | [`ds/persistent_unionfind`](../include/ds/persistent_unionfind.hpp) |
| [`union_find/undo_union_find.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/union_find/undo_union_find.hpp) | 有对应 | [`ds/undo_unionfind`](../include/ds/undo_unionfind.hpp) |
| [`union_find/undo_union_find_component_sum.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/union_find/undo_union_find_component_sum.hpp) | 有对应 | [`ds/undo_unionfind`](../include/ds/undo_unionfind.hpp) |
| [`union_find/union_find.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/union_find/union_find.hpp) | 有对应 | [`ds/unionfind`](../include/ds/unionfind.hpp) |
| [`union_find/union_find_component_sum.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/union_find/union_find_component_sum.hpp) | 相关 | [`ds/undo_unionfind`](../include/ds/undo_unionfind.hpp) |
| [`union_find/union_find_lazy.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/union_find/union_find_lazy.hpp) | 相关 | [`ds/extra/dual_unionfind`](../include/ds/extra/dual_unionfind.hpp) |
| [`union_find/weighted_union_find.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/union_find/weighted_union_find.hpp) | 有对应 | [`ds/weighted_dsu`](../include/ds/weighted_dsu.hpp) |
| [`util/dynamic_bitset.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/util/dynamic_bitset.hpp) | 有对应 | [`ds/dynamic_bitset`](../include/ds/dynamic_bitset.hpp) |
| [`util/priority_sum.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/util/priority_sum.hpp) | 相关 | [`ds/top_k`](../include/ds/top_k.hpp) |
| [`util/range_set.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/util/range_set.hpp) | 有对应 | [`ds/odt`](../include/ds/odt.hpp) |
| [`util/static_bitset.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/util/static_bitset.hpp) | 相关 | [`ds/dynamic_bitset`](../include/ds/dynamic_bitset.hpp) |
| [`wavelet_matrix.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/datastructure/wavelet_matrix.hpp) | 有对应 | [`ds/wavelet_matrix`](../include/ds/wavelet_matrix.hpp) |

### debug

| 上游文件 | 判断 | 本地入口或相关组件 |
|---|---|---|
| [`suffix_automaton.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/debug/suffix_automaton.hpp) | 单列 | — |
| [`tree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/debug/tree.hpp) | 单列 | — |
| [`warning.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/debug/warning.hpp) | 单列 | — |

### dp

| 上游文件 | 判断 | 本地入口或相关组件 |
|---|---|---|
| [`grid_connectivity.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/dp/grid_connectivity.hpp) | 相关 | [`dp/plug_cycle`](../include/dp/plug_cycle.hpp) |
| [`longest_increasing_subsequence.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/dp/longest_increasing_subsequence.hpp) | 有对应 | [`dp/lis`](../include/dp/lis.hpp) |
| [`number_of_subsequences.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/dp/number_of_subsequences.hpp) | 相关 | [`string/counting_dp`](../include/string/counting_dp.hpp) |

### geom

| 上游文件 | 判断 | 本地入口或相关组件 |
|---|---|---|
| [`closest_pair.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/geom/closest_pair.hpp) | 有对应 | [`geometry/closest_pair`](../include/geometry/closest_pair.hpp) |
| [`convex_hull.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/geom/convex_hull.hpp) | 有对应 | [`geometry/convex_hull`](../include/geometry/convex_hull.hpp) |
| [`geometry.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/geom/geometry.hpp) | 有对应 | [`geometry/geometry`](../include/geometry/geometry.hpp) |
| [`geometry3d.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/geom/geometry3d.hpp) | 有对应 | [`geometry/space`](../include/geometry/space.hpp) |
| [`segment_intersections.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/geom/segment_intersections.hpp) | 相关 | [`geometry/sweep`](../include/geometry/sweep.hpp) |

### graph

| 上游文件 | 判断 | 本地入口或相关组件 |
|---|---|---|
| [`assignment_problem.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/assignment_problem.hpp) | 有对应 | [`graph/matching/linear_sum_assignment`](../include/graph/matching/linear_sum_assignment.hpp) |
| [`bfs.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/bfs.hpp) | 有对应 | [`graph/core/graph`](../include/graph/core/graph.hpp) |
| [`bfs01.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/bfs01.hpp) | 有对应 | [`graph/core/graph`](../include/graph/core/graph.hpp) |
| [`bfs_complement.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/bfs_complement.hpp) | 有对应 | [`graph/paths/complement_path`](../include/graph/paths/complement_path.hpp) |
| [`biconnected_components.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/biconnected_components.hpp) | 有对应 | [`graph/structure/lowlink`](../include/graph/structure/lowlink.hpp) |
| [`bipartite_graph_recognition.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/bipartite_graph_recognition.hpp) | 相关 | [`ds/rollback_parity`](../include/ds/rollback_parity.hpp) |
| [`bipartite_matching.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/bipartite_matching.hpp) | 有对应 | [`graph/matching/bipartite_matching`](../include/graph/matching/bipartite_matching.hpp) |
| [`block_cut_forest.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/block_cut_forest.hpp) | 有对应 | [`graph/structure/extended_block_cut_trees`](../include/graph/structure/extended_block_cut_trees.hpp) |
| [`chromatic_number.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/chromatic_number.hpp) | 有对应 | [`graph/optimization/chromatic_number`](../include/graph/optimization/chromatic_number.hpp) |
| [`csr_graph.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/csr_graph.hpp) | 相关 | [`graph/core/graph`](../include/graph/core/graph.hpp) |
| [`cycle_detection.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/cycle_detection.hpp) | 相关 | [`graph/structure/strongly_connected_components`](../include/graph/structure/strongly_connected_components.hpp) |
| [`dijkstra.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/dijkstra.hpp) | 有对应 | [`graph/paths/shortest_path`](../include/graph/paths/shortest_path.hpp) |
| [`directed_eulerian_graph.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/directed_eulerian_graph.hpp) | 有对应 | [`graph/structure/eulerian_trail`](../include/graph/structure/eulerian_trail.hpp) |
| [`dulmage_mendelsohn_decomposition.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/dulmage_mendelsohn_decomposition.hpp) | 有对应 | [`graph/matching/dulmage_mendelsohn_decomposition`](../include/graph/matching/dulmage_mendelsohn_decomposition.hpp) |
| [`edge_coloring_of_bipartite_graph.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/edge_coloring_of_bipartite_graph.hpp) | 有对应 | [`graph/matching/edge_coloring`](../include/graph/matching/edge_coloring.hpp) |
| [`enumerate_cliques.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/enumerate_cliques.hpp) | 有对应 | [`graph/optimization/enumerate_cliques`](../include/graph/optimization/enumerate_cliques.hpp) |
| [`enumerate_triangles.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/enumerate_triangles.hpp) | 有对应 | [`graph/structure/triangles`](../include/graph/structure/triangles.hpp) |
| [`functional_graph.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/functional_graph.hpp) | 有对应 | [`graph/structure/functional_graph`](../include/graph/structure/functional_graph.hpp) |
| [`kruscal.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/kruscal.hpp) | 相关 | [`graph/detail/kruskal`](../include/graph/detail/kruskal.hpp) |
| [`low_link.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/low_link.hpp) | 有对应 | [`graph/structure/lowlink`](../include/graph/structure/lowlink.hpp) |
| [`manhattan_minimum_distances.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/manhattan_minimum_distances.hpp) | 相关 | [`geometry/manhattan`](../include/geometry/manhattan.hpp) |
| [`manhattan_mst.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/manhattan_mst.hpp) | 有对应 | [`graph/optimization/manhattan_mst`](../include/graph/optimization/manhattan_mst.hpp) |
| [`maximum_clique.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/maximum_clique.hpp) | 相关 | [`graph/optimization/maximum_independent_set`](../include/graph/optimization/maximum_independent_set.hpp) |
| [`maximum_independent_set.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/maximum_independent_set.hpp) | 有对应 | [`graph/optimization/maximum_independent_set`](../include/graph/optimization/maximum_independent_set.hpp) |
| [`min_cost_flow.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/min_cost_flow.hpp) | 有对应 | [`graph/flow/mincostflow_nonegativeloop`](../include/graph/flow/mincostflow_nonegativeloop.hpp) |
| [`minimum_vertex_cover.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/minimum_vertex_cover.hpp) | 有对应 | [`graph/matching/bipartite_cover`](../include/graph/matching/bipartite_cover.hpp) |
| [`minmax_floyd_warshall.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/minmax_floyd_warshall.hpp) | 相关 | [`graph/paths/shortest_path`](../include/graph/paths/shortest_path.hpp) |
| [`remove_multiedges.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/remove_multiedges.hpp) | 相关 | [`graph/core/graph`](../include/graph/core/graph.hpp) |
| [`scc_tournament.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/scc_tournament.hpp) | 有对应 | [`graph/tournament`](../include/graph/tournament.hpp) |
| [`segment_tree_graph.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/segment_tree_graph.hpp) | 有对应 | [`graph/paths/segment_edge_shortest_path`](../include/graph/paths/segment_edge_shortest_path.hpp) |
| [`single_source_shortest_path_dag.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/single_source_shortest_path_dag.hpp) | 有对应 | [`graph/paths/shortest_path`](../include/graph/paths/shortest_path.hpp) |
| [`topological_sort.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/topological_sort.hpp) | 有对应 | [`graph/core/graph`](../include/graph/core/graph.hpp) |
| [`tree_decomposition_tw2.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/tree_decomposition_tw2.hpp) | 有对应 | [`graph/structure/treewidth_two`](../include/graph/structure/treewidth_two.hpp) |
| [`tree_decomposition_tw2_dp.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/tree_decomposition_tw2_dp.hpp) | 相关 | [`graph/structure/treewidth_two`](../include/graph/structure/treewidth_two.hpp) |
| [`two_edge_connected_components.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/two_edge_connected_components.hpp) | 有对应 | [`graph/structure/lowlink`](../include/graph/structure/lowlink.hpp) |
| [`undirected_eulerian_graph.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/graph/undirected_eulerian_graph.hpp) | 有对应 | [`graph/structure/eulerian_trail`](../include/graph/structure/eulerian_trail.hpp) |

### icpc

| 上游文件 | 判断 | 本地入口或相关组件 |
|---|---|---|
| [`parsing.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/icpc/parsing.hpp) | 相关 | [`string/extra/expression`](../include/string/extra/expression.hpp) |

### integral_geom

| 上游文件 | 判断 | 本地入口或相关组件 |
|---|---|---|
| [`closest_pair.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/integral_geom/closest_pair.hpp) | 有对应 | [`geometry/closest_pair`](../include/geometry/closest_pair.hpp) |
| [`convex_hull.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/integral_geom/convex_hull.hpp) | 有对应 | [`geometry/convex_hull`](../include/geometry/convex_hull.hpp) |
| [`convex_hull_inclusion.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/integral_geom/convex_hull_inclusion.hpp) | 有对应 | [`geometry/convex_polygon`](../include/geometry/convex_polygon.hpp) |
| [`count_lattice_point.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/integral_geom/count_lattice_point.hpp) | 相关 | [`geometry/polygon`](../include/geometry/polygon.hpp) |
| [`farthest_pair.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/integral_geom/farthest_pair.hpp) | 有对应 | [`geometry/calipers`](../include/geometry/calipers.hpp) |
| [`geometry.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/integral_geom/geometry.hpp) | 有对应 | [`geometry/point2d`](../include/geometry/point2d.hpp) |
| [`inclusion.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/integral_geom/inclusion.hpp) | 有对应 | [`geometry/polygon`](../include/geometry/polygon.hpp) |
| [`point.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/integral_geom/point.hpp) | 有对应 | [`geometry/point2d`](../include/geometry/point2d.hpp) |
| [`sort_points_by_argument.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/integral_geom/sort_points_by_argument.hpp) | 相关 | [`geometry/point2d`](../include/geometry/point2d.hpp) |

### io

| 上游文件 | 判断 | 本地入口或相关组件 |
|---|---|---|
| [`input_stream.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/io/input_stream.hpp) | 有对应 | [`misc/contest_io`](../include/misc/contest_io.hpp) |
| [`output_stream.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/io/output_stream.hpp) | 有对应 | [`misc/contest_io`](../include/misc/contest_io.hpp) |

### linear_algebra

| 上游文件 | 判断 | 本地入口或相关组件 |
|---|---|---|
| [`array_matrix.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/linear_algebra/array_matrix.hpp) | 相关 | [`linear/matrix`](../include/linear/matrix.hpp) |
| [`characteristic_polynomial.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/linear_algebra/characteristic_polynomial.hpp) | 有对应 | [`linear/hessenberg`](../include/linear/hessenberg.hpp) |
| [`circulant_matrix.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/linear_algebra/circulant_matrix.hpp) | 未定位 | 本批新增或扩展 [循环矩阵与向量乘法](../include/linear/circulant.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/linear/circulant) |
| [`count_spanning_trees.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/linear_algebra/count_spanning_trees.hpp) | 有对应 | [`graph/optimization/matrix_tree`](../include/graph/optimization/matrix_tree.hpp) |
| [`gaussian_elimination.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/linear_algebra/gaussian_elimination.hpp) | 有对应 | [`linear/matrix`](../include/linear/matrix.hpp) |
| [`gaussian_elimination_f2.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/linear_algebra/gaussian_elimination_f2.hpp) | 有对应 | [`linear/binary_matrix`](../include/linear/binary_matrix.hpp) |
| [`hafnian.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/linear_algebra/hafnian.hpp) | 有对应 | [`linear/hafnian`](../include/linear/hafnian.hpp) |
| [`hessenberg_reduction.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/linear_algebra/hessenberg_reduction.hpp) | 有对应 | [`linear/hessenberg`](../include/linear/hessenberg.hpp) |
| [`matrix.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/linear_algebra/matrix.hpp) | 有对应 | [`linear/matrix`](../include/linear/matrix.hpp) |
| [`matrix_f2.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/linear_algebra/matrix_f2.hpp) | 有对应 | [`linear/binary_matrix`](../include/linear/binary_matrix.hpp) |
| [`xor_base.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/linear_algebra/xor_base.hpp) | 有对应 | [`ds/xor_basis`](../include/ds/xor_basis.hpp) |

### math

| 上游文件 | 判断 | 本地入口或相关组件 |
|---|---|---|
| [`array_set_power_series.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/math/array_set_power_series.hpp) | 相关 | [`comb/sets`](../include/comb/sets.hpp) |
| [`bigint.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/math/bigint.hpp) | 有对应 | [`number/big_integer`](../include/number/big_integer.hpp) |
| [`binomial_coefficient_sum.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/math/binomial_coefficient_sum.hpp) | 相关 | [`comb/modint`](../include/comb/modint.hpp) |
| [`factorial.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/math/factorial.hpp) | 有对应 | [`comb/modint`](../include/comb/modint.hpp) |
| [`factorial_embeded.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/math/factorial_embeded.hpp) | 未定位 | 复用 [大下标阶乘与分块递推](../include/comb/holonomic.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/comb/factorial_queries) |
| [`factorial_large.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/math/factorial_large.hpp) | 相关 | [`comb/modint`](../include/comb/modint.hpp) |
| [`inv_mods.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/math/inv_mods.hpp) | 相关 | [`comb/modint`](../include/comb/modint.hpp) |
| [`modint_extension.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/math/modint_extension.hpp) | 相关 | [`comb/modint`](../include/comb/modint.hpp) |
| [`pow_mods.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/math/pow_mods.hpp) | 相关 | [`number/integer_tools`](../include/number/integer_tools.hpp) |
| [`product_of_differences.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/math/product_of_differences.hpp) | 相关 | [`comb/evaluation`](../include/comb/evaluation.hpp) |
| [`set_power_series.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/math/set_power_series.hpp) | 有对应 | [`comb/sets`](../include/comb/sets.hpp) |
| [`sum_i^d_r^i.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/math/sum_i%5Ed_r%5Ei.hpp) | 相关 | [`comb/extra/weighted_polynomial`](../include/comb/extra/weighted_polynomial.hpp) |
| [`unsigned_bigint.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/math/unsigned_bigint.hpp) | 相关 | [`number/big_integer`](../include/number/big_integer.hpp) |
| [`util.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/math/util.hpp) | 单列 | — |

### number

| 上游文件 | 判断 | 本地入口或相关组件 |
|---|---|---|
| [`barrett_reduction.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/number/barrett_reduction.hpp) | 未定位 | 复用 [运行时模数与可逆性](../include/comb/runtime_mod.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/comb/runtime-mod) |
| [`bezout_equation.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/number/bezout_equation.hpp) | 有对应 | [`number/congruence`](../include/number/congruence.hpp) |
| [`count_square_free.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/number/count_square_free.hpp) | 相关 | [`comb/sieve`](../include/comb/sieve.hpp) |
| [`deterministic_miller_rabin.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/number/deterministic_miller_rabin.hpp) | 单列 | — |
| [`deterministic_miller_rabin_simd.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/number/deterministic_miller_rabin_simd.hpp) | 单列 | — |
| [`discrete_logarithm.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/number/discrete_logarithm.hpp) | 单列 | — |
| [`enumerate_quotient.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/number/enumerate_quotient.hpp) | 有对应 | [`number/integer_tools`](../include/number/integer_tools.hpp) |
| [`ext_gcd.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/number/ext_gcd.hpp) | 有对应 | [`number/congruence`](../include/number/congruence.hpp) |
| [`factorial_number.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/number/factorial_number.hpp) | 相关 | [`comb/order`](../include/comb/order.hpp) |
| [`factorized_form.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/number/factorized_form.hpp) | 未定位 | 本批新增或扩展 [筛表内的质因数与指数对](../include/comb/sieve.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/comb/factor_powers) |
| [`fast_discrete_logarithm.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/number/fast_discrete_logarithm.hpp) | 单列 | — |
| [`fast_factorize.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/number/fast_factorize.hpp) | 单列 | — |
| [`find_denominators.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/number/find_denominators.hpp) | 相关 | [`number/stern_brocot`](../include/number/stern_brocot.hpp) |
| [`garner.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/number/garner.hpp) | 相关 | [`number/congruence`](../include/number/congruence.hpp) |
| [`internal_eratosthenes.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/number/internal_eratosthenes.hpp) | 有对应 | [`number/partitions`](../include/number/partitions.hpp) |
| [`kth_root_round.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/number/kth_root_round.hpp) | 有对应 | [`number/integer_tools`](../include/number/integer_tools.hpp) |
| [`linear_sieve.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/number/linear_sieve.hpp) | 有对应 | [`comb/sieve`](../include/comb/sieve.hpp) |
| [`min_of_mod_of_linear.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/number/min_of_mod_of_linear.hpp) | 有对应 | [`number/linear_residue`](../include/number/linear_residue.hpp) |
| [`mobius_function.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/number/mobius_function.hpp) | 有对应 | [`comb/sieve`](../include/comb/sieve.hpp) |
| [`mod_sqrt.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/number/mod_sqrt.hpp) | 相关 | [`comb/modint`](../include/comb/modint.hpp) |
| [`modint.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/number/modint.hpp) | 有对应 | [`comb/modint`](../include/comb/modint.hpp) |
| [`modint_2^61m1.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/number/modint_2%5E61m1.hpp) | 有对应 | [`number/mod61`](../include/number/mod61.hpp) |
| [`montogomery.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/number/montogomery.hpp) | 未定位 | 复用 [模运算与逆元](../include/comb/modint.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/comb/modint) |
| [`order_Z_mZ.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/number/order_Z_mZ.hpp) | 相关 | [`comb/modint`](../include/comb/modint.hpp) |
| [`primitive_root.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/number/primitive_root.hpp) | 有对应 | [`comb/modint`](../include/comb/modint.hpp) |
| [`rational.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/number/rational.hpp) | 有对应 | [`number/algebra`](../include/number/algebra.hpp) |
| [`sieve_of_eratosthenes.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/number/sieve_of_eratosthenes.hpp) | 有对应 | [`number/partitions`](../include/number/partitions.hpp) |
| [`sieve_of_eratosthenes_constexpr.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/number/sieve_of_eratosthenes_constexpr.hpp) | 相关 | [`number/partitions`](../include/number/partitions.hpp) |
| [`stern_brocot_tree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/number/stern_brocot_tree.hpp) | 有对应 | [`number/stern_brocot`](../include/number/stern_brocot.hpp) |
| [`sum_of_mobius_function.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/number/sum_of_mobius_function.hpp) | 相关 | [`comb/sieve`](../include/comb/sieve.hpp) |
| [`sum_of_totient_function.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/number/sum_of_totient_function.hpp) | 有对应 | [`comb/arithmetic`](../include/comb/arithmetic.hpp) |
| [`tetration_mod.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/number/tetration_mod.hpp) | 未定位 | 本批新增或扩展 [非互质模数下的幂塔](../include/number/tetration.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/number/tetration) |
| [`util.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/number/util.hpp) | 单列 | — |

### optimization

| 上游文件 | 判断 | 本地入口或相关组件 |
|---|---|---|
| [`alien_dp.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/optimization/alien_dp.hpp) | 有对应 | [`dp/aliens`](../include/dp/aliens.hpp) |
| [`k_project_selection_problem.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/optimization/k_project_selection_problem.hpp) | 相关 | [`graph/flow/submodular_optimization_via_graph_cut`](../include/graph/flow/submodular_optimization_via_graph_cut.hpp) |
| [`project_selection_problem.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/optimization/project_selection_problem.hpp) | 相关 | [`graph/flow/submodular_optimization_via_graph_cut`](../include/graph/flow/submodular_optimization_via_graph_cut.hpp) |

### polynomial

| 上游文件 | 判断 | 本地入口或相关组件 |
|---|---|---|
| [`array_fps_naive.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/polynomial/array_fps_naive.hpp) | 相关 | [`comb/fps`](../include/comb/fps.hpp) |
| [`berlekamp_massey.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/polynomial/berlekamp_massey.hpp) | 有对应 | [`comb/recurrence`](../include/comb/recurrence.hpp) |
| [`bostan_mori.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/polynomial/bostan_mori.hpp) | 有对应 | [`comb/recurrence`](../include/comb/recurrence.hpp) |
| [`compose.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/polynomial/compose.hpp) | 有对应 | [`comb/composition`](../include/comb/composition.hpp) |
| [`compose_exp.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/polynomial/compose_exp.hpp) | 相关 | [`comb/composition`](../include/comb/composition.hpp) |
| [`compose_inv.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/polynomial/compose_inv.hpp) | 有对应 | [`comb/composition`](../include/comb/composition.hpp) |
| [`convert_to_newton_basis.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/polynomial/convert_to_newton_basis.hpp) | 相关 | [`comb/extra/factorial_power`](../include/comb/extra/factorial_power.hpp) |
| [`formal_power_series.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/polynomial/formal_power_series.hpp) | 有对应 | [`comb/fps`](../include/comb/fps.hpp) |
| [`formal_power_series_relaxed.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/polynomial/formal_power_series_relaxed.hpp) | 有对应 | [`comb/extra/online_fps`](../include/comb/extra/online_fps.hpp) |
| [`fps.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/polynomial/fps.hpp) | 有对应 | [`comb/fps`](../include/comb/fps.hpp) |
| [`fps_naive.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/polynomial/fps_naive.hpp) | 相关 | [`comb/fps`](../include/comb/fps.hpp) |
| [`lagrange_interpolation.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/polynomial/lagrange_interpolation.hpp) | 有对应 | [`comb/interpolation`](../include/comb/interpolation.hpp) |
| [`multi_point_eval.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/polynomial/multi_point_eval.hpp) | 有对应 | [`comb/evaluation`](../include/comb/evaluation.hpp) |
| [`polynomial_gcd.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/polynomial/polynomial_gcd.hpp) | 有对应 | [`comb/fps`](../include/comb/fps.hpp) |
| [`polynomial_interpolation.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/polynomial/polynomial_interpolation.hpp) | 有对应 | [`comb/evaluation`](../include/comb/evaluation.hpp) |
| [`polynomial_taylor_shift.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/polynomial/polynomial_taylor_shift.hpp) | 有对应 | [`comb/fps`](../include/comb/fps.hpp) |
| [`prod_f(r^k_x).hpp`](https://suisen-cp.github.io/cp-library-cpp/library/polynomial/prod_f(r%5Ek_x).hpp) | 有对应 | [`comb/extra/series_products`](../include/comb/extra/series_products.hpp) |
| [`rational_fps.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/polynomial/rational_fps.hpp) | 相关 | [`comb/recurrence`](../include/comb/recurrence.hpp) |
| [`rook_polynomial.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/polynomial/rook_polynomial.hpp) | 有对应 | [`comb/rook`](../include/comb/rook.hpp) |
| [`shift_of_sampling_points.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/polynomial/shift_of_sampling_points.hpp) | 有对应 | [`comb/extra/factorial_power`](../include/comb/extra/factorial_power.hpp) |
| [`subset_sum.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/polynomial/subset_sum.hpp) | 有对应 | [`comb/sequences`](../include/comb/sequences.hpp) |
| [`vec_sparse_fps.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/polynomial/vec_sparse_fps.hpp) | 相关 | [`comb/fps`](../include/comb/fps.hpp) |

### range_query

| 上游文件 | 判断 | 本地入口或相关组件 |
|---|---|---|
| [`range_chmin_chmax_add_range_sum.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/range_query/range_chmin_chmax_add_range_sum.hpp) | 有对应 | [`ds/beats`](../include/ds/beats.hpp) |
| [`range_set_range_composite.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/range_query/range_set_range_composite.hpp) | 有对应 | [`ds/range_assign_prod`](../include/ds/range_assign_prod.hpp) |
| [`static range_count_distinct.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/range_query/static%20range_count_distinct.hpp) | 有对应 | [`ds/range_distinct`](../include/ds/range_distinct.hpp) |
| [`static_range_inversion_number_query.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/range_query/static_range_inversion_number_query.hpp) | 有对应 | [`ds/inversions`](../include/ds/inversions.hpp) |
| [`static_range_mode_query.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/range_query/static_range_mode_query.hpp) | 有对应 | [`ds/range_mode`](../include/ds/range_mode.hpp) |
| [`static_range_xored_mex_query.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/range_query/static_range_xored_mex_query.hpp) | 相关 | [`ds/persistent_trie`](../include/ds/persistent_trie.hpp) |

### sequence

| 上游文件 | 判断 | 本地入口或相关组件 |
|---|---|---|
| [`bell_number.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/sequence/bell_number.hpp) | 有对应 | [`comb/sequences`](../include/comb/sequences.hpp) |
| [`bernoulli_number.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/sequence/bernoulli_number.hpp) | 有对应 | [`comb/series`](../include/comb/series.hpp) |
| [`binomial_coefficient.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/sequence/binomial_coefficient.hpp) | 有对应 | [`comb/modint`](../include/comb/modint.hpp) |
| [`binomial_coefficient_small_prime_mod.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/sequence/binomial_coefficient_small_prime_mod.hpp) | 有对应 | [`comb/modint`](../include/comb/modint.hpp) |
| [`binomial_coefficient_small_r_offline.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/sequence/binomial_coefficient_small_r_offline.hpp) | 相关 | [`comb/modint`](../include/comb/modint.hpp) |
| [`binomial_coefficitnt_enumeration.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/sequence/binomial_coefficitnt_enumeration.hpp) | 有对应 | [`comb/modint`](../include/comb/modint.hpp) |
| [`eulerian_number.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/sequence/eulerian_number.hpp) | 有对应 | [`comb/classic`](../include/comb/classic.hpp) |
| [`montmort_number.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/sequence/montmort_number.hpp) | 有对应 | [`comb/counting`](../include/comb/counting.hpp) |
| [`partition_number.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/sequence/partition_number.hpp) | 有对应 | [`comb/sequences`](../include/comb/sequences.hpp) |
| [`powers.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/sequence/powers.hpp) | 相关 | [`number/integer_tools`](../include/number/integer_tools.hpp) |
| [`stirling_number1.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/sequence/stirling_number1.hpp) | 有对应 | [`comb/sequences`](../include/comb/sequences.hpp) |
| [`stirling_number1_small_prime_mod.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/sequence/stirling_number1_small_prime_mod.hpp) | 相关 | [`comb/sequences`](../include/comb/sequences.hpp) |
| [`stirling_number2.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/sequence/stirling_number2.hpp) | 有对应 | [`comb/sequences`](../include/comb/sequences.hpp) |
| [`stirling_number2_small_prime_mod.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/sequence/stirling_number2_small_prime_mod.hpp) | 相关 | [`comb/sequences`](../include/comb/sequences.hpp) |
| [`sum_of_powers.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/sequence/sum_of_powers.hpp) | 有对应 | [`comb/interpolation`](../include/comb/interpolation.hpp) |

### string

| 上游文件 | 判断 | 本地入口或相关组件 |
|---|---|---|
| [`aho_corasick.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/string/aho_corasick.hpp) | 有对应 | [`string/aho_corasick`](../include/string/aho_corasick.hpp) |
| [`aho_corasick_array.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/string/aho_corasick_array.hpp) | 有对应 | [`string/aho_corasick`](../include/string/aho_corasick.hpp) |
| [`compare_substring.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/string/compare_substring.hpp) | 有对应 | [`string/suffix_array`](../include/string/suffix_array.hpp) |
| [`dynamic_rolling_hash.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/string/dynamic_rolling_hash.hpp) | 有对应 | [`string/dynamic_hash`](../include/string/dynamic_hash.hpp) |
| [`manacher.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/string/manacher.hpp) | 有对应 | [`string/manacher`](../include/string/manacher.hpp) |
| [`morris_pratt.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/string/morris_pratt.hpp) | 有对应 | [`string/kmp`](../include/string/kmp.hpp) |
| [`palindromic_tree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/string/palindromic_tree.hpp) | 有对应 | [`string/eertree`](../include/string/eertree.hpp) |
| [`rolling_hash.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/string/rolling_hash.hpp) | 有对应 | [`string/rolling_hash`](../include/string/rolling_hash.hpp) |
| [`rolling_hash_field.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/string/rolling_hash_field.hpp) | 相关 | [`string/rolling_hash`](../include/string/rolling_hash.hpp) |
| [`run_enumerate.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/string/run_enumerate.hpp) | 有对应 | [`string/runs`](../include/string/runs.hpp) |
| [`substring_set.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/string/substring_set.hpp) | 相关 | [`string/substring_index`](../include/string/substring_index.hpp) |
| [`suffix_automaton.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/string/suffix_automaton.hpp) | 有对应 | [`string/sam`](../include/string/sam.hpp) |
| [`trie_array.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/string/trie_array.hpp) | 有对应 | [`string/trie`](../include/string/trie.hpp) |
| [`trie_map.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/string/trie_map.hpp) | 相关 | [`string/trie`](../include/string/trie.hpp) |

### template

| 上游文件 | 判断 | 本地入口或相关组件 |
|---|---|---|
| [`template.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/template.hpp) | 单列 | — |

### transform

| 上游文件 | 判断 | 本地入口或相关组件 |
|---|---|---|
| [`chirp_z_transform.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/transform/chirp_z_transform.hpp) | 有对应 | [`comb/evaluation`](../include/comb/evaluation.hpp) |
| [`divisor.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/transform/divisor.hpp) | 有对应 | [`comb/arithmetic`](../include/comb/arithmetic.hpp) |
| [`kronecker.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/transform/kronecker.hpp) | 未定位 | 本批新增或扩展 [Kronecker 积作用与多维变换](../include/linear/kronecker.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/linear/kronecker) |
| [`kronecker_power.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/transform/kronecker_power.hpp) | 未定位 | 本批新增或扩展 [Kronecker 积作用与多维变换](../include/linear/kronecker.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/linear/kronecker) |
| [`multiple.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/transform/multiple.hpp) | 有对应 | [`comb/arithmetic`](../include/comb/arithmetic.hpp) |
| [`subset.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/transform/subset.hpp) | 有对应 | [`comb/sets`](../include/comb/sets.hpp) |
| [`supset.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/transform/supset.hpp) | 有对应 | [`comb/sets`](../include/comb/sets.hpp) |
| [`walsh_hadamard.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/transform/walsh_hadamard.hpp) | 有对应 | [`comb/sets`](../include/comb/sets.hpp) |

### tree

| 上游文件 | 判断 | 本地入口或相关组件 |
|---|---|---|
| [`auxiliary_tree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/tree/auxiliary_tree.hpp) | 有对应 | [`graph/tree/auxiliary_tree`](../include/graph/tree/auxiliary_tree.hpp) |
| [`centroid_decomposition.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/tree/centroid_decomposition.hpp) | 有对应 | [`graph/tree/centroid_decomposition`](../include/graph/tree/centroid_decomposition.hpp) |
| [`contour_sum.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/tree/contour_sum.hpp) | 有对应 | [`graph/contour_tree`](../include/graph/contour_tree.hpp) |
| [`euler_tour.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/tree/euler_tour.hpp) | 有对应 | [`graph/tree_walk`](../include/graph/tree_walk.hpp) |
| [`find_centroid.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/tree/find_centroid.hpp) | 有对应 | [`graph/tree/centroid_decomposition`](../include/graph/tree/centroid_decomposition.hpp) |
| [`frequency_table_of_tree_distance.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/tree/frequency_table_of_tree_distance.hpp) | 有对应 | [`graph/tree/distance_histogram`](../include/graph/tree/distance_histogram.hpp) |
| [`get_path.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/tree/get_path.hpp) | 有对应 | [`graph/tree/hld`](../include/graph/tree/hld.hpp) |
| [`heavy_light_decomposition.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/tree/heavy_light_decomposition.hpp) | 有对应 | [`graph/tree/hld`](../include/graph/tree/hld.hpp) |
| [`level_ancestor.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/tree/level_ancestor.hpp) | 有对应 | [`graph/tree/hld`](../include/graph/tree/hld.hpp) |
| [`link_cut_tree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/tree/link_cut_tree.hpp) | 有对应 | [`graph/dynamic/link_cut`](../include/graph/dynamic/link_cut.hpp) |
| [`link_cut_tree_base.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/tree/link_cut_tree_base.hpp) | 相关 | [`graph/dynamic/link_cut`](../include/graph/dynamic/link_cut.hpp) |
| [`link_cut_tree_path_foldable.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/tree/link_cut_tree_path_foldable.hpp) | 有对应 | [`graph/dynamic/link_cut`](../include/graph/dynamic/link_cut.hpp) |
| [`link_cut_tree_path_foldable_lazy.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/tree/link_cut_tree_path_foldable_lazy.hpp) | 有对应 | [`graph/dynamic/link_cut`](../include/graph/dynamic/link_cut.hpp) |
| [`lowest_common_ancestor.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/tree/lowest_common_ancestor.hpp) | 有对应 | [`graph/tree/hld`](../include/graph/tree/hld.hpp) |
| [`point_add_range_contour_sum.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/tree/point_add_range_contour_sum.hpp) | 有对应 | [`graph/contour_tree`](../include/graph/contour_tree.hpp) |
| [`point_add_range_contour_sum_invertible.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/tree/point_add_range_contour_sum_invertible.hpp) | 有对应 | [`graph/contour_tree`](../include/graph/contour_tree.hpp) |
| [`point_get_range_contour_add_invertible.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/tree/point_get_range_contour_add_invertible.hpp) | 未定位 | 本批新增或扩展 [树上距离区间作用与单点查询](../include/graph/contour_updates.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/contour_updates) |
| [`point_get_range_contour_operate.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/tree/point_get_range_contour_operate.hpp) | 未定位 | 本批新增或扩展 [树上距离区间作用与单点查询](../include/graph/contour_updates.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/graph/contour_updates) |
| [`point_set_range_contour_sum.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/tree/point_set_range_contour_sum.hpp) | 相关 | [`graph/contour_tree`](../include/graph/contour_tree.hpp) |
| [`range_contour_sum_invertible.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/tree/range_contour_sum_invertible.hpp) | 有对应 | [`graph/contour_tree`](../include/graph/contour_tree.hpp) |
| [`rerooting.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/tree/rerooting.hpp) | 有对应 | [`graph/tree/reroot`](../include/graph/tree/reroot.hpp) |
| [`rerooting_invertible.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/tree/rerooting_invertible.hpp) | 相关 | [`graph/tree/reroot`](../include/graph/tree/reroot.hpp) |
| [`static_top_tree.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/tree/static_top_tree.hpp) | 有对应 | [`graph/tree/static_top_tree`](../include/graph/tree/static_top_tree.hpp) |
| [`tree_isomorphism_classification.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/tree/tree_isomorphism_classification.hpp) | 有对应 | [`graph/tree/tree_isomorphism`](../include/graph/tree/tree_isomorphism.hpp) |

### type_traits

| 上游文件 | 判断 | 本地入口或相关组件 |
|---|---|---|
| [`operator.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/type_traits/operator.hpp) | 单列 | — |
| [`type_traits.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/type_traits/type_traits.hpp) | 单列 | — |

### util

| 上游文件 | 判断 | 本地入口或相关组件 |
|---|---|---|
| [`bit_utils.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/util/bit_utils.hpp) | 单列 | — |
| [`container_utils.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/util/container_utils.hpp) | 单列 | — |
| [`coordinate_compressor.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/util/coordinate_compressor.hpp) | 有对应 | [`ds/compress`](../include/ds/compress.hpp) |
| [`cumulative_sum.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/util/cumulative_sum.hpp) | 相关 | [`ds/range_fenwick`](../include/ds/range_fenwick.hpp) |
| [`cumulative_sum_2d.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/util/cumulative_sum_2d.hpp) | 相关 | [`ds/bit2d`](../include/ds/bit2d.hpp) |
| [`default_operator.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/util/default_operator.hpp) | 单列 | — |
| [`default_vector.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/util/default_vector.hpp) | 单列 | — |
| [`grid_utils.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/util/grid_utils.hpp) | 有对应 | [`graph/grid_graph`](../include/graph/grid_graph.hpp) |
| [`hashes.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/util/hashes.hpp) | 单列 | — |
| [`iter_util.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/util/iter_util.hpp) | 单列 | — |
| [`object_pool.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/util/object_pool.hpp) | 单列 | — |
| [`pair_ops.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/util/pair_ops.hpp) | 单列 | — |
| [`permutation.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/util/permutation.hpp) | 有对应 | [`comb/permutation`](../include/comb/permutation.hpp) |
| [`pointer_32bit.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/util/pointer_32bit.hpp) | 单列 | — |
| [`rot90.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/util/rot90.hpp) | 相关 | [`misc/grid`](../include/misc/grid.hpp) |
| [`run_length_encoder.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/util/run_length_encoder.hpp) | 有对应 | [`string/rle`](../include/string/rle.hpp) |
| [`search.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/util/search.hpp) | 有对应 | [`misc/search`](../include/misc/search.hpp) |
| [`step_sum.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/util/step_sum.hpp) | 未定位 | 本批新增或扩展 [等步长子序列区间和](../include/ds/extra/step_sum.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/ds/step_sum) |
| [`step_view.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/util/step_view.hpp) | 单列 | — |
| [`subset_iterator.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/util/subset_iterator.hpp) | 有对应 | [`misc/iteration`](../include/misc/iteration.hpp) |
| [`sum_count.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/util/sum_count.hpp) | 相关 | [`ds/fenwick`](../include/ds/fenwick.hpp) |
| [`timer.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/util/timer.hpp) | 单列 | — |
| [`transpose.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/util/transpose.hpp) | 相关 | [`linear/binary_matrix`](../include/linear/binary_matrix.hpp) |
| [`tuple_ops.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/util/tuple_ops.hpp) | 单列 | — |
| [`update_proxy_object.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/util/update_proxy_object.hpp) | 单列 | — |
| [`variant_utils.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/util/variant_utils.hpp) | 单列 | — |
| [`vector_ops.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/util/vector_ops.hpp) | 单列 | — |
| [`zobrist_hash.hpp`](https://suisen-cp.github.io/cp-library-cpp/library/util/zobrist_hash.hpp) | 未定位 | 本批新增或扩展 [Zobrist 集合指纹](../include/misc/zobrist.hpp) · [示例](https://darrenhp.github.io/algo-cp/#/misc/zobrist) |
