# 竞赛模板接口审查

类型采用 PascalCase，保留 HLD、SCC 等惯用缩写。操作采用小写加下划线。同一种结构的不同聚合规则优先用类型别名，例如 `MinSparseTable<int>`、`MaxSparseTable<int>`、`GcdSparseTable<int>`。

## 下标与方向

- 默认从 0 编号，`[l,r)` 和 `[begin,end)` 左闭右开，空区间允许时返回单位元。闭区间写作 `[from,to]`。数学上的开区间写作 `(l,r)`，不含两端。
- 图的内部顶点从 0 开始。读入函数若默认 `base=1`，表示读入时将编号减一。顶点路径包含两端。HLD 的 `path` 按行走顺序给出半开区间和方向，非交换运算要处理上行段。
- 排名以具体接口注释为准。线性基和小波矩阵的 k 从 0 开始。线性基按不同的值计数，小波矩阵保留重复元素。字符串中的长度、出现次数和子串排名不能直接按数组下标处理。

| 异或线性基 | 空集 | 值 0 |
|---|---|---|
| `kth(k)` | 允许 | 首项总是 0 |
| `kth_nonempty(k)` | 排除 | 存在线性相关时保留，包括插入过零向量 |
| `kth_positive(k)` | 排除 | 一律跳过 |

例如插入 3 和 5 后，非空结果依次为 3、5、6。再插入 6，三者异或为 0，非空结果变成 0、3、5、6。

## 懒线段树

| 需要的操作 | 用数组 a 建树 | 查询 |
|---|---|---|
| [加、乘、赋值与和、最值](../include/ds/range_segtree.hpp) | `cp::RangeSegTree t(a)` | `sum(l,r)`、`min(l,r)`、`max(l,r)`，或 `auto [s,mn,mx] = t.prod(l,r)` |
| 同一份文件，取模求和 | `cp::RangeSegTree<long long, 998244353> t(a)` 或 `cp::RangeSegTree<mint> t(a)` | `sum(l,r)`，取模后不维护最值 |
| [默认模 998244353 的简写](../include/ds/affine_sum.hpp) | `cp::AffineSum<> t(a)` | `sum(l,r)`，可用 `apply(l,r,k,b)` 做仿射变换 |
| [自定义规则、二分与等值分段](../include/ds/lazy_segtree.hpp) | `cp::LazySegTree<A> t(a)` | `get(i)`、`prod(l,r)` 返回完整节点。含 sum 字段时可用 `sum(l,r)` |

下标从 0 开始，题面从 1 开始的闭区间 `[L,R]` 传 `L-1,R`。数值版用 `add(l,r,x)`、`mul(l,r,x)`、`assign(l,r,x)`，也可以用 `affine(l,r,k,b)` 一次完成乘 k 再加 b。单点用 `get(i)`、`set(i,x)`、`add(i,x)`。默认类型为 long long，确保区间和、标记和中间乘积可表示。

通用版用 `apply(l,r,f)`。规则提供 `add`、`multiply`、`assign` 时可以直接调用树的 `add`、`mul`、`assign`。`t(n)` 优先调用 `A::initial(i,i+1)`，没有该函数时填 `A::e()`。`t(n,x)` 和 `set(i,x)` 都可传原值或节点。例如 `A = cp::AffineSumAction<>` 时，`t(n)` 建 n 个零，整段加 3 后和为 3n。`t(n,A::e())` 则建 n 个空节点，整段长度为零。

## 固定一端做二分和等值分段

[稀疏表](../include/ds/sparse_table.hpp)、[线段树](../include/ds/segtree.hpp)和[懒线段树](../include/ds/lazy_segtree.hpp)共用下面的接口。查询区间始终是从 0 开始的 `[l,r)`。右端点可以取到 n。

| 需求 | 固定 l，向右扩展 | 固定 r，向左扩展 |
|---|---|---|
| 找到最后一个满足条件的端点 | `max_right(l, f)` 返回最大 r | `min_left(r, f)` 返回最小 l |
| 枚举非空区间的等值段 | `right_runs(l)` 从 l+1 到 n | `left_runs(r)` 从 r−1 到 0 |
| 只枚举指定的端点 | `right_runs(l, from, to)` 从 from 到 to | `left_runs(r, from, to)` 从 to 到 from |

二分的第三个参数 `init` 默认为单位元。向右时判定 `f(op(init, prod(l,r)))`，向左时判定 `f(op(prod(l,r), init))`。要求 `f(init)` 为真，扩展时只能由真变假。若第一个元素就不满足条件，返回固定端点。也可以把函数指针作为模板参数，例如 `max_right<check>(l)`。

分段接口按扩展顺序返回 `vector<ProdRun<T>>`，每个 `{value, from, to}` 里的 **[from,to] 含两端**，代表 `to - from + 1` 个查询。指定 `from > to`、调用 `right_runs(n)` 或 `left_runs(0)` 都得到空列表。显式写 `right_runs(l,l,n)` 或 `left_runs(r,0,r)` 才计入空区间。

例如 `B.right_runs(i)` 输出 `{6,2,3}` 表示 `B.prod(i,2)` 和 `B.prod(i,3)` 都等于 6。若需要输出这些查询包含的最后一个元素的下标，则对应 `[1,2]`。若在数组开头补了一项，原数据下标为 1 到 n，最后一项对应的右端点是 n+1。

```cpp
std::vector<int> a{12, 18, 6, 9, 3};
cp::GcdSparseTable<int> B(a);
int i = 0, j = 2, n = B.size();
int x = B.prod(i, j);
int k = B.max_right(j, [x](int g) { return g == x; }, x);
assert(k == 3);  // 只求第一段的末端
auto D = B.right_runs(i, j, n);  // {6,2,3}, {3,4,5}
auto L = B.left_runs(4, 1, 3);   // {9,3,3}, {3,1,2}
long long total = 0;
for (auto [g, from, to] : D) total += 1LL * g * (to - from + 1);
assert(total == 18);

cp::SegTree<cp::GcdMonoid<int>> t(a);
t.set(1, 12);
auto runs = t.right_runs(0);    // {12,1,2}, {6,3,3}, {3,4,5}
```

若节点含多个字段，最后一个参数可以传成员指针或函数。例如 `t.right_runs(l, &S::min)` 只比较最小值，忽略出现次数。也可写 `t.left_runs(r, from, to, &S::min)`。投影值须支持相等比较，沿扩展方向一旦改变就不能变回。最值、非负整数的 GCD、按位与和按位或满足这个条件。异或、含负数的区间和往往会回到旧值。

每段先查询当前区间，再在指定的端点范围内二分新增部分能延伸多远。只要求该范围内的投影值不回返。例如数组为 `[4,0,7,-7]` 时，区间和的 `right_runs(0,1,3)` 得到 `{4,1,2}`、`{11,3,3}`。端点 4 处的和回到 4，因此这个例子不能把枚举范围扩大到 4。

一次二分 O(log n)，输出 k 段共 O(k log n) 时间、O(k) 结果空间。严格递增数组的前缀最大值可以产生 n 段。

## 无解、越界和可选值

对照修改前的 62 个含 `optional<` 的头文件，目前 47 个仍有该类型。这个数量包括内部缓存、回调和懒标记。接口约定按可用值域选择。

| 返回形式 | 使用场景 |
|---|---|
| `-1` | `mod_inverse`、小波矩阵的前驱后继压缩下标。合法值非负，模 1 下的 0 也有效 |
| `{-1,-1}` | Pell 方程无可返回的解、Monge 检查未发现违例、扫描线没有相交线段对 |
| `pair<bool,T>` | 异或线性基排名、倍增首次命中、两类小波矩阵排名、静态小波矩阵前驱后继、带权并查集差值和可回滚李超树查询 |
| `pair<bool,T>` | 两种费用流的指定流量、保序匹配、数值积分。合法结果可以为负或为零，先检查状态位 |

```cpp
auto [ok, value] = basis.kth_nonempty(k);
if (ok) cout << value << '\n';
```

### 保留 optional 的理由

下表文件名相对于 `include/`，省略扩展名。单个文件可能兼有内部和公开用途。

| 文件 | 语义 |
|---|---|
| geometry 下的 circle、circle_geometry | 无穷多解和有限空集需要区分 |
| geometry 下的 exact、line、space、triangle、triangle_centers、convex_polygon、polygon、closest_pair、halfplane、inscribed_polygon、optimization、minimum_enclosing_circle、polyhedron | 点、圆、见证或精确判定可能不存在，原点与零值都合法 |
| ds 下的 ordered_treap、persistent_treap、top_k，以及 misc/tricks | 泛型元素未必能默认构造，也没有通用哨兵 |
| comb 下的 modint、runtime_mod、fps、gosper，linear 下的 matrix、xor_system | 逆元、根、组合后继或线性方程解可能不存在 |
| dp 下的 dag_fold、set_cover、threshold_allocation，string/paired_palindrome，game/cp_omnibus_algebra_search | 区分不可达、无解和合法的空方案 |
| graph 下的 flow/vertex_cut、matching/kuhn_munkres、matching/quota_matching、matching/weighted_bipartite_matching、optimization/second_mst、optimization/mst_sensitivity、paths/shortest_cycle、structure/euler_path、structure/planar_dual | 方案、路径或某个候选可能缺失 |
| graph/matching 下的 linear_sum_assignment、k_best_assignment | 回调需要表达禁用边，避免把大代价误当不可达 |
| ds/actions、graph/dynamic/link_cut、graph/tree/lazy_hld | 区分无懒标记和赋值为零 |
| string/modules/sam_index、dp/monotone_minima、game/cp_ultimate_ext | 缓存或算法内部临时状态 |

## 字符串哈希组合

静态子串查询使用 `RollingHash`，矩形用 `RollingHash2D`。动态单点更新可用 `DynamicHash`，或直接写 `auto t = cp::make_segtree<cp::StringHashMonoid>(s);`。聚合结果的 `forward` 和 `backward` 对应两个方向。`reverse(x)` 交换摘要方向。需要改变区间内的字符顺序时使用隐式 Treap 的 `reverse(l,r)`。

各结构在同一次运行中共用横向底数。比较前检查长度或矩形形状，指纹相等有碰撞概率。整数按模数编码，差为模数倍数的值会映射到相同编码。需要精确答案时应再核实原序列。

## 模板组合与示例依赖

网页的源码面板列出模板本身引用的头文件。调用示例额外使用的类型在示例上方单独列出，点击文件名即可查看源码。手工组合时先准备依赖，再插入主模板和调用代码。示例中的断言由竞赛起始模板提供。

例如 `StringHashMonoid` 可以单独做字符串拼接。要运行[树上路径哈希示例](https://darrenhp.github.io/algo-cp/#/string/path_hash)，还要准备 `graph/tree/hld.hpp` 和 `ds/segtree.hpp`。在补充讲解的 JSON 中使用 `"example_deps": ["graph/hld", "ds/segtree"]`，构建时按同一份模板清单解析路径。CI 从生成的网页数据读取示例和文件名，逐个编译，再运行组合测试。

## 近期接口调整

| 模板 | 调用与边界 |
|---|---|
| [区间取最值与加法](../include/ds/beats.hpp) | 单个值用 `B::leaf(x)`，连续相同值用 `B::repeat(x,count)`，更新用 `chmin`、`chmax`、`add`，区间为从 0 开始的 [l,r) |
| [排列树](../include/ds/extra/permutation_tree.hpp) | 输入为 0 到 n−1 的非空排列。节点位置 [l,r)，值域 [from,to]，长度用 `size()` |
| [斜率技巧](../include/ds/slope_trick.hpp) | `get_min()` 的最优区间 [lo,hi] 包含两端。`f.merge_destructive(g)` 将两函数相加并清空 g，要求 f 和 g 为不同对象 |
| [位集 SCC](../include/graph/bitset_scc.hpp) | `BitsetSCC<N> s(g)` 自动构造转置图，已有转置图则用 `s(g,rev)`。点和分量从 0 编号，跨分量边指向更大编号 |
| [图割](../include/graph/flow/submodular_optimization_via_graph_cut.hpp) | `make_int_var(vars,inf)` 用 k 个变量表示 [0,k] 内的整数，`impose` 指定代价，`work()` 返回结果，先判断 `solved` |
| [增量 AC](../include/string/extra/incremental_matching.hpp) | `cp::IncrementalMatching ac;` 按字节精确匹配，非空模式从 0 编号。重复插入分别编号，重叠出现分别计数，无需显式构建 |

## 共用存储的接口

| 需求 | 选用的类型 | 共用的部分 |
|---|---|---|
| 分段赋值、遍历各段 | `IntervalMap<T>(n, value)` | 用有序映射存值变化的位置，赋值后合并相邻同值段 |
| 区间并、覆盖长度、动态 MEX | `IntervalSet` 即 `IntervalMap<bool>` | 复用分裂和合并，仅布尔版本维护覆盖长度 |
| 可回滚并查集 | `UndoUnionFind`、`UndoMonoidUnionFind<M>` | 共用按大小合并与撤销记录，普通版省去聚合值数组 |
| 前缀版本异或查询 | `XorTrie` 即 `PersistentTrie<32>` | 共用节点池、版本差分与异或统计，其他位宽直接指定模板参数 |
| DAG 可达性、传递约简、最大权反链 | `DAGClosure`、`weighted_antichain` | 共用逆拓扑序计算的可达位集 |

`IntervalSet` 默认从空集开始，允许负坐标。区间为左闭右开，`next_missing()` 从 0 开始。若原题维护可重复出现的值，需另存频数，只在频数跨过 0 时更新集合。

```cpp
cp::IntervalSet s;
s.insert(-2, 3);
s.insert(3, 6);
assert(s.next_missing() == 6);
s.erase(1, 2);
assert(s.next_missing() == 1);
```

压缩 Trie 只保留分叉节点，持久化 Trie 需要保留历史路径。两者的节点布局和更新语义不同，分别提供。共享数组单链表仅适合大量短链头插、统一释放的情况，保留在 `include/ds/detail/light_forward_list.hpp`，不单列课程。
