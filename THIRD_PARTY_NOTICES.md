# 第三方代码与致谢

本文件说明所列第三方代码的来源和许可。作品版权归相应作者所有。分发包含下列 MIT 代码的副本或实质性部分时，请一并保留对应的版权声明及许可原文。

## Ryotaro Sato（hitonanode）

感谢 [cplib-cpp](https://github.com/hitonanode/cplib-cpp) 的作者。数据结构参考版本为 [d6b5225](https://github.com/hitonanode/cplib-cpp/tree/d6b5225cd27427b4c99ac6d3579df42f0d4dd9f6)，图论参考版本为 [30eca5d](https://github.com/hitonanode/cplib-cpp/tree/30eca5de7eb8e520cd13d5d7fd23d9edaeebe60e)。对应文件如下，模板包内路径省略开头的 `include/`。

- `include/ds/beats.hpp`
- `include/ds/binary_trie.hpp`
- `include/ds/disjoint_sparse_table.hpp`
- `include/ds/fast_set.hpp`
- `include/ds/inversions.hpp`
- `include/ds/kd_tree.hpp`
- `include/ds/lazy_segtree.hpp`
- `include/ds/li_chao.hpp`
- `include/ds/merge_sort_tree.hpp`
- `include/ds/mo.hpp`
- `include/ds/parallel_bs.hpp`
- `include/ds/persistent_queue.hpp`
- `include/ds/persistent_segtree.hpp`
- `include/ds/range_tree.hpp`
- `include/ds/rectangle_union.hpp`
- `include/ds/segtree.hpp`
- `include/ds/slope_trick.hpp`
- `include/ds/sparse_table.hpp`
- `include/ds/swag.hpp`
- `include/ds/undo_unionfind.hpp`
- `include/ds/unionfind.hpp`
- `include/ds/wavelet_matrix.hpp`
- `include/graph/core/potentialized_unionfind.hpp`
- `include/graph/detail/scc_index.hpp`
- `include/graph/detail/scc_solver.hpp`
- `include/graph/dynamic/incremental_bridge_connectivity.hpp`
- `include/graph/dynamic/incremental_scc.hpp`
- `include/graph/flow/b-flow.hpp`
- `include/graph/flow/gomory_hu.hpp`
- `include/graph/flow/max_closure.hpp`
- `include/graph/flow/maxflow.hpp`
- `include/graph/flow/maxflow_lowerbound.hpp`
- `include/graph/flow/maxflow_pushrelabel.hpp`
- `include/graph/flow/mincostflow_nonegativeloop.hpp`
- `include/graph/flow/submodular_optimization_via_graph_cut.hpp`
- `include/graph/matching/bipartite_matching.hpp`
- `include/graph/matching/dulmage_mendelsohn_decomposition.hpp`
- `include/graph/matching/linear_sum_assignment.hpp`
- `include/graph/optimization/directed_mst.hpp`
- `include/graph/optimization/enumerate_cliques.hpp`
- `include/graph/optimization/manhattan_mst.hpp`
- `include/graph/optimization/matroid_intersection.hpp`
- `include/graph/optimization/maximum_independent_set.hpp`
- `include/graph/optimization/minimum_steiner_tree.hpp`
- `include/graph/paths/shortest_cycle.hpp`
- `include/graph/paths/shortest_path.hpp`
- `include/graph/structure/eulerian_trail.hpp`
- `include/graph/structure/extended_block_cut_trees.hpp`
- `include/graph/structure/lowlink.hpp`
- `include/graph/structure/two_sat.hpp`
- `include/graph/tree/auxiliary_tree.hpp`
- `include/graph/tree/cartesian_tree.hpp`
- `include/graph/tree/centroid_decomposition.hpp`
- `include/graph/paths/segment_edge_shortest_path.hpp`

```text
MIT License

Copyright (c) 2019 Ryotaro Sato

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

## 其他参考

- [ei1333/library](https://github.com/ei1333/library/tree/5b877b0) 的图论实现采用 [Unlicense](https://github.com/ei1333/library/blob/5b877b0/LICENSE)，相关文件标注上游路径。
- [tko919/library](https://github.com/tko919/library/tree/718014e) 的一般图带权匹配采用 CC0 1.0。
- 感谢 [AtCoder Library](https://github.com/atcoder/ac-library) 提供的接口设计参考，感谢 [maspypy](https://github.com/maspypy/library) 提供的博弈题型参考。
- 网站依赖的第三方前端库沿用各自随附的许可。

## 许可待核实的历史实现

`include/game/nimber_log.hpp` 沿用原项目实现（最初提交 `6093d0d`），原文件注明改编自 [maspypy/library](https://github.com/maspypy/library) 的 `nt/nimber/nimber_log.hpp`，风格参考 ACL 和 hitonanode。未核实该上游文件的再分发许可。前述 MIT 许可不涵盖此文件，致谢不代表已取得授权。
