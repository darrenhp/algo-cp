# CP DS · 数据结构算法库

[在线网站](https://darrenhp.github.io/algo-cp/ds/) · [训练题单](https://darrenhp.github.io/algo-cp/ds/#road) · [专题工具](https://darrenhp.github.io/algo-cp/#/extra/ds) · [91 个 C++23 头文件](../../include/ds/) · [下载模板包](https://darrenhp.github.io/algo-cp/ds/cp-ds-snippets.zip) · [分段路线](ROADMAP.md) · [随机对拍](tests/random.cpp)

在根目录运行 `python3 scripts/build.py` 构建站点。收藏、主题、已掌握模板与练习进度保存在当前浏览器。

[模板库](https://darrenhp.github.io/algo-cp/ds/#templates) 支持按文件名和题号搜索，在搜索框按上下键切换源码。勾选多份文件后可预览和下载合并头文件，公共依赖只展开一次。跨分类筛选和刷新会保留已选文件。宽屏算法库右侧可直接预览用法，训练页按分段显示双列题单。

模板库可按 76 个主模板、11 个组合用法和 4 个配套规则筛选。组合用法保留了题目相关的转换与边界处理，例如用差分维护区间加与 GCD。搜索时自动查找所有类型。

### 合并后的头文件

| 原头文件 | 现在包含 | 调用方式 |
| --- | --- | --- |
| `window_min.hpp` | [monotone_queue.hpp](../../include/ds/monotone_queue.hpp) | 改用 `cp::MonotoneQueue<T>`。依次调用 `push(i, a[i])`、`expire_before(i-k+1)`，窗口形成后取 `best().index`。 |
| `doubling.hpp` | `binary_lifting.hpp` | `cp::BinaryLifting<M> t(to, w)` 或 `cp::make_binary_lifting(to, w, op, unit)` |
| `fenwick_monoid.hpp` | `fenwick.hpp` | 保留 `FenwickMonoid` 和 `MonoidBIT` |
| `persistent_sequence.hpp` | `treap.hpp` | 保留 `PersistentSequence<A>` |
| `persistent_dynamic_segtree.hpp` | `persistent_lazy_segtree.hpp` | 保留 `PersistentDynamicSegTree<M>` |

整体二分已统一使用 `Fenwick<T>`，移除了未使用的辅助实现 `KthOfflineBIT`。树状数组的更新位置从 0 开始。前缀参数是长度，`sum(0)` 为空前缀，`sum(1)` 查询首项。

## 从 2100 到 3000

首页的「从题面选结构」按操作类型比较候选算法。点击线段树的叶子可以沿路径核对祖先区间和。训练题单按六档组织，收录 109 道去重后的相关练习与拓展题。CF 标签为建议学习难度，题目可能还需要额外建模。

| 阶段 | 练习 | 复盘问题 |
| --- | --- | --- |
| 1800–2199 | 树状数组二分、区间仿射、最大子段和、主席树 | 负频数会破坏哪一步？覆盖和加法应按什么顺序复合？ |
| 2200–2499 | 小波矩阵、整体二分、回滚莫队、CDQ、隐式 Treap | 同一个第 k 小问题，哪些解法能在线查询？哪些操作会改变元素的下标？ |
| 2500–2799 | Beats、树套树、Slope Trick | 更新何时能停在当前节点？预先知道哪些坐标可以节约内存？ |
| 2800+ | 历史最大值、分层位图、动态锦标赛树 | 是否丢失了中间状态？时间倒退时哪些证明会失效？ |

可从 `#chairman` 开始，拖动两个端点和排名，观察每层左右子树的计数差。再用 `#wavelet_matrix` 与 `#parallel_bs` 解决同一题。加入单点修改后，切换到 `#dynamic_kth`，检查整体二分如何保留修改与询问的先后次序。树剖、LCT、动态连通性等专题见 [CP Graph](https://darrenhp.github.io/algo-cp/graph/)。

## 区间第 k 小怎么选

| 限制 | 参考模板或题解 | 取舍 |
| --- | --- | --- |
| 数组不变，在线回答 | [静态小波矩阵](https://darrenhp.github.io/algo-cp/ds/#wavelet_matrix) | 按层稳定分组，使用压缩值域 |
| 固定位置修改，能提前读入询问 | [P2617 离线整体二分](examples/dynamic_kth_p2617.cpp) | 事件须按原顺序划分，只保留一个位置树状数组 |
| 修改后立即查询，或插入、删除导致位置变化 | [P2617 在线小波矩阵](examples/dynamic_wavelet_matrix_p2617.cpp) | 每一位都要维护动态位序列，支持未知的新值 |

打开[动态小波矩阵实验](https://darrenhp.github.io/algo-cp/ds/#dynamic_wavelet_matrix)，拖动插入位置和值，观察描边元素每一层的去向。实验用三位非负数展示稳定分组。C++ 模板处理完整整数位宽，有符号整数先翻转符号位。P2617 的排名从 1 开始，传给库时减 1。

```cpp
#include "ds/dynamic_wavelet_matrix.hpp"

int main() {
    cp::DynamicWaveletMatrix<int> w({3, -1, 3});
    w.insert(1, 7);
    w.erase(0);
    assert(w.kth_smallest(0, 3, 1).second == 3);
    assert(w.range_freq(0, 3, -1, 4) == 2);
}
```

## 区间加、乘、赋值与求和、最值

在 Compro 搜索 [RangeSegTree](https://darrenhp.github.io/algo-cp/#/ds/range_segtree)，只用 [range_segtree.hpp](../../include/ds/range_segtree.hpp)。直接传原数组，或用 `t(n)` 建 n 个零、`t(n, x)` 建 n 个 x。题面从 1 开始的闭区间 `[L,R]` 对应从 0 开始的 `[L-1,R)`，见[完整读入与查询示例](examples/range_segtree.cpp)。

```cpp
#include "ds/range_segtree.hpp"

int main() {
    std::vector<int> a{1, 2, 3, 4};
    cp::RangeSegTree t(a);  // 默认用 long long
    t.add(1, 4, 2);     // [1, 4, 5, 6]
    t.assign(0, 2, 3);  // [3, 3, 5, 6]
    t.mul(2, 4, -1);    // [3, 3, -5, -6]
    auto [s, mn, mx] = t.prod(0, 4);
    assert(s == -5 && mn == -6 && mx == 3);
    t.set(2, 0);
    assert(t.get(2) == 0 && t.sum(0, 4) == 0);
}
```

仅查一项时直接用 `t.sum(l,r)`、`t.min(l,r)` 或 `t.max(l,r)`。取模求和用同一份头文件的 `cp::RangeSegTree<long long, 998244353>`，已有模整数类型时也可以写 `cp::RangeSegTree<mint>`。取模版只维护和。

## 用视图建树

`make_segtree` 和 `make_lazy_segtree` 接受输入范围，包括数组、过滤视图和只能读取一次的输入流。每个元素按顺序转换一次，建树完成后可以释放输入。筛选后的下标按保留元素重新编号。

```cpp
#include "ds/lazy_segtree.hpp"
#include "ds/actions.hpp"

int main() {
    using A = cp::AffineSumAction<>;
    auto odd = std::views::iota(1, 8) | std::views::filter([](int x) { return x % 2 == 1; });
    auto t = cp::make_lazy_segtree<A>(odd); // 1, 3, 5, 7
    t.add(1, 3, 2);
    assert(t.all_prod().sum == 20);
}
```

## 用一份合并规则切换容器

把按下标依次执行的函数存进 [AffineMonoid](https://darrenhp.github.io/algo-cp/ds/#monoid)。例如先执行 2x+1，再执行 3x+4，输入 5 得到 37。把合并顺序写反会得到 39。

```cpp
#include "ds/monoid.hpp"
#include "ds/segtree.hpp"

int main() {
    using M = cp::AffineMonoid<>;
    cp::SegTree<M> t({{2, 1}, {3, 4}});
    assert(t.prod(0, 2)(5) == 37);
}
```

| 操作 | 写法 | 需要注意 |
| --- | --- | --- |
| [静态最值、GCD、按位与或](https://darrenhp.github.io/algo-cp/#/ds/sparse_table) | `cp::SparseTable<M>` | 合并需结合且幂等，O(1) 查询，O(log n) 二分 |
| [单点修改、区间二分](https://darrenhp.github.io/algo-cp/#/ds/segtree) | `cp::SegTree<M>` | `M::op(left,right)` 从左到右 |
| [猫树（不交稀疏表，DST）](https://darrenhp.github.io/algo-cp/#/ds/disjoint_sparse_table) | `cp::DisjointSparseTable<M>` | O(n log n) 预处理，O(1) 查询 |
| 静态区间聚合，含空段 | `cp::SqrtTree<M>` | O(n log log n) 预处理，O(1) 查询，注意常数开销 |
| 历史序列切分与拼接 | `cp::WeightBalancedTree<M>` | 根编号 0 表示空树，历史节点不回收 |
| 矩形点权在线更新 | `cp::DynamicSegTree2D<M>` | 无需预登记修改坐标，M 必须可交换 |
| 固定顺序滑动窗口 | `cp::Swag<M>` | 均摊 O(1) 入队出队 |
| 整段改为相同函数 | `cp::RangeAssignProd<M>` | 段首总数按操作数摊还，单次覆盖可能删除许多段 |
| [单点加、单点赋值、区间和](https://darrenhp.github.io/algo-cp/#/ds/fenwick) | `cp::Fenwick<T>` | `kth(k)` 的频数须非负，排名从 0 开始，越界返回 n |
| 可交换前缀聚合 | `cp::MonoidBIT<M>` | `apply` 合并贡献，维护前缀最大值时只允许把单点改大 |
| [单点任意赋值、区间最值](https://darrenhp.github.io/algo-cp/#/ds/fenwick_extrema) | `cp::FenwickMin<T>`、`cp::FenwickMax<T>`、`cp::FenwickMinMax<T>` | `query(from,to)` 含两端，`prod(l,r)` 查 [l,r)，两者都从 0 开始 |
| [区间加、区间和](https://darrenhp.github.io/algo-cp/#/ds/range_fenwick) | `cp::RangeFenwick<T>` | `add(l,r,x)` 修改 [l,r)，也支持单点 `set` 和非负频数的 `kth` |
| [区间加、乘、赋值](https://darrenhp.github.io/algo-cp/#/ds/range_segtree) | `cp::RangeSegTree` | 和、最小值、最大值一次查询。取模时只维护和 |
| [自定义区间作用与区间二分](https://darrenhp.github.io/algo-cp/#/ds/lazy_segtree) | `cp::LazySegTree<A>` | `A::composition(f,g)` 先执行 g |
| 区间作用与撤销 | `cp::RollbackLazySegTree<A>` | 查询不写历史，支持 `snapshot()` 与 `rollback(s)` |

稀疏表、`SegTree` 和 `LazySegTree` 都支持 `max_right`、`min_left`。若固定一端后查询值一旦变化就不会变回，可用 `right_runs(l)` 或 `left_runs(r)` 枚举等值段。查询区间是 `[l,r)`，每段的移动端点范围是 `[from,to]`。参见[二分和等值分段示例](../../docs/api-review.md#固定一端做二分和等值分段)。

规则 M 提供 `S / op / e`。可用 `ReverseMonoid<M>` 翻转顺序，或用 `ProductMonoid<L,R>` 同时保存两套信息。作用规则 A 还提供 `F / mapping / composition / id`。使用[加乘覆盖与翻转逆序对](https://darrenhp.github.io/algo-cp/#/ds/actions)时，`cp::LazySegTree<A> t(a)` 自动把数组转为叶子，`t(n)` 建 n 个零。需要暂时排除全部位置时用 `t(n, A::e())`。

对照 [单点修改](examples/point_set_range_composite.cpp) 和 [区间覆盖](examples/range_set_range_composite.cpp)，两份程序的查询完全相同。再看 [成段连边](examples/range_parallel_unionfind.cpp)，每次通过保留根与被并根的回调更新外部贡献。

使用 `MaxSubarrayMonoid<T>` 时单点用 `leaf(x)`，全负区间的答案仍须选择一个元素。`GcdMonoid<T>` 要求非负整数。`AddMinCountAction<T>` 在覆盖次数始终非负时，可用最小值和出现次数求未覆盖长度。`IndexedAffineAction<T>` 的 `progression(l,first,step)` 从位置 l 开始加等差数列，T 须能容纳下标和及中间乘积。

## 位置变化与历史分支

| 需要的操作 | 模板 | 代价与条件 |
| --- | --- | --- |
| 不改数组，在线查询出现次数最多的值 | [RangeMode](examples/range_mode.cpp) | O(n√n) 预处理，O(n) 空间，O(√n) 查询 |
| 成组交换相邻的等长片段 | [XorSegTree](examples/xor_segtree.cpp) | 长度是二次幂。每次翻转一个下标位，用掩码累计 |
| 修改、翻转、剪切和移动 | [ImplicitTreap](../../include/ds/treap.hpp) 或 [LazyTreap](examples/lazy_treap.cpp) | 前者接收幺半群或逐元素作用，后者直接处理模意义下的仿射与求和 |
| 只在历史版本上入队、出队和按下标读取 | [persistent_queue](examples/persistent_queue.cpp) | 记录队尾和长度。倍增最高位 D 按最大队长选择，分叉 O(1)，入队和出队 O(D+1) |
| 跨版本切分和拼接 | [WeightBalancedTree](../../include/ds/weight_balanced_tree.hpp) | 保留根编号，允许跨版本共享子树 |
| 保留旧版并独立反转、更新一段 | [PersistentSequence](examples/persistent_sequence.cpp) | 复制对象共享根，编辑时只复制共享路径，期望 O(log n) |

```cpp
#include "ds/actions.hpp"
#include "ds/treap.hpp"

int main() {
    using A = cp::FlipInversions;
    cp::PersistentSequence<A> a({A::leaf(1), A::leaf(1), A::leaf(0)});
    auto b = a;
    b.reverse(0, 3);
    auto c = b;
    c.apply(0, 3, true);
    assert(a.all_prod().inv == 2);
    assert(b.all_prod().inv == 0);
    assert(c.all_prod().inv == 2);
}
```

持久化序列的作用必须能逐元素施加，并与反转相容。绑定绝对下标的 `IndexedAffineAction` 不适合直接用于会改变位置的序列。

在 [CF 1716E 实验](https://darrenhp.github.io/algo-cp/ds/#xor_segtree) 中切换下标位，观察最优子段如何变化。该题只查全段，取块长 B=n 可以 O(1) 回答，每层占 n 个聚合值。若还要修改单点，默认 B 接近 √n。这里异或的是下标，`XorMonoid` 计算的则是元素值的异或和。

## 直线何时生效

1. [整线插入与查询](examples/line_container.cpp) 只需按顺序加线、查询，无需提前登记横坐标。
2. [有限横坐标区间](examples/rollback_li_chao.cpp) 使用 `add_segment(l,r,a,b)`。先登记所有可能查询的横坐标，查询返回 {是否有直线覆盖, 最优值}。
3. [CF 678F](examples/rollback_li_chao_cf678f.cpp) 将每条直线的有效时间交给 `TimeSegmentTree`。回滚李超树的 `snapshot()` 和 `rollback(s)` 让退出子树时可以撤销该段新增的直线。

## 进阶组合练习

| 题面 | 示例程序 | 容易出错的地方 |
| --- | --- | --- |
| 大坐标区间仿射 | [动态开点懒线段树](examples/dynamic_lazy_segtree.cpp) | 全零区间仍有长度。查询携带标记，不分配新节点 |
| 按键排序后复合函数 | [区间排序线段树](examples/sortable_segtree.cpp) | 每段同时维护正向和反向积。相同键按元素初始编号比较，降序也反转编号 |
| 带权约束可以撤销 | [可回滚带权并查集](examples/rollback_weighted_dsu.cpp) | `merge(x,y,w)` 表示 y 的势能减 x 的势能等于 w。拒绝冲突需主动回退 |
| 先加矩形，再问矩形和 | [二维差分与扫描线](examples/rectangle_add_sum.cpp) | 所有查询看到全部更新。坐标相乘要留足位宽 |
| 求最少删除次数 | [CF 750E](examples/tropical_matrix.cpp) | 已经得到 2017 后还要防止形成 2016 |

在 [CF 750E 交互实验](https://darrenhp.github.io/algo-cp/ds/#tropical_matrix) 里，先尝试把 `201676` 从 `201` 后面切开，再把分割点移到末尾。两个 6 都必须删除。用 `20162017` 试试，删除前面的某个匹配字符也能让第一个 6 失去作用。

```cpp
#include "ds/actions.hpp"
#include "ds/dynamic_lazy_segtree.hpp"

int main() {
    using A = cp::AffineSumAction<>;
    cp::DynamicLazySegTree<A> t(0, 1000000000000LL);
    t.apply(1, 4, A::add(7));
    assert(t.prod(0, 3).sum == 14);
}
```

`AffineMinMaxAction<MinMaxMonoid<T>>` 同时维护区间最小值和最大值，乘以负数时交换两端。`AssignAction<M>` 可把幺半群包装成覆盖规则，赋值用二进制幂计算重复合并的结果，在普通懒线段树上操作上界为 O(log² n)。

普通懒线段树、可回滚懒线段树和动态开点懒线段树共用作用规则。动态开点额外需要 `A::initial(l,r)` 给出未修改区间的信息，也可通过第二个模板参数传入初始化函数。整数规则的长度和中间结果须可表示。

## 倍增与区间修改

| 题面 | 模板 | 关键约定 |
| --- | --- | --- |
| 从状态 v 出发，求第 k 步落点 | [BinaryLifting](../../include/ds/binary_lifting.hpp) | 终止状态为 -1，支持 64 位无符号步数 |
| 同时累加权值或按先后顺序复合 | [带权倍增](examples/binary_lifting_cf702e.cpp) | 离开状态时计权，终止后不再累计。`BinaryLifting<M> t(to, weight)` 复用线段树的幺半群 |
| 判断环内点、查入环点和环长 | [后继倍增](../../include/ds/binary_lifting.hpp) | 首次环查询 O(n)，之后 O(1)，可处理终止链 |
| 枚举所有环或计算有向距离 | [CP Graph 的 FunctionalGraph](https://darrenhp.github.io/algo-cp/graph/#functional_graph) | 每个点恰有一个后继 |
| 区间变换与区间聚合 | [通用懒线段树](../../include/ds/lazy_segtree.hpp) | composition(f,g) 先执行 g 再执行 f |
| 区间变换与单点查询 | [对偶线段树](../../include/ds/dual_segtree.hpp) | 按时间复合标记，无需区间合并 |
| 从任意历史版本区间加 | [可持久化懒线段树](../../include/ds/persistent_lazy_segtree.hpp) | 初始数组全零，查询不分配新节点 |

在网站搜索 `lazy_segtree` 后可交换覆盖、加法和乘法的顺序，核对区间和与复合标记。打开[倍增实验](https://darrenhp.github.io/algo-cp/ds/#binary_lifting) 可观察转移块、路径权值与入环位置。

```cpp
#include "ds/binary_lifting.hpp"
#include "ds/monoid.hpp"

int main() {
    cp::BinaryLifting t({1, 2, 1, -1});
    assert(!t.in_cycle(0) && t.in_cycle(1));
    assert(t.cycle_entry(0) == 1 && t.distance_to_cycle(0) == 1);
    assert(t.cycle_length(0) == 2 && t.cycle_entry(3) == -1);

    cp::BinaryLifting<cp::SumMonoid<long long>> w({1, 2, -1}, {3, 2, 4});
    assert(w.pow_next(0, 1) == 2 && w.pow_prod(0, 1) == 5);
    assert(w.prod(0, 100) == 9);
}
```

环上的点以自己为入环点，到环距离为 0。终止链的入环点和到环距离均为 −1，环长为 0。查询环信息无需建立倍增表。带权时 `first_true` 检查前缀聚合，`first_vertex` 检查沿途节点。

## 从单点修改到跨版本复制

1. 在 [CSES 1737](https://darrenhp.github.io/algo-cp/ds/#solution/persistent_segtree) 里，复制整个数组只要保留另一个根编号。修改指定数组时，只更新这个编号。
2. 在 [区间复制实验](https://darrenhp.github.io/algo-cp/ds/#persistent_affine) 里，先从同一数组派生加法和乘法两个版本。拖动左右端点，观察新数组如何从两棵树中选择整段。
3. 用 [Library Checker 的持久化仿射题](https://darrenhp.github.io/algo-cp/ds/#solution/persistent_affine) 检验标记复合和版本编号。部分复制时，目标与来源都可能有未下传的祖先标记。

[通用可持久化懒线段树](../../include/ds/persistent_lazy_segtree.hpp) 与 `LazySegTree<A>` 共用作用规则。传入叶子数组时无需 `initial`。若要在大坐标域上按需开点，则由 `A::initial(l,r)` 给出未写入区间的值。旧的 `PersistentLazySegTree<>` 仍可直接区间加与求和。

```cpp
#include "ds/persistent_lazy_segtree.hpp"
#include "ds/actions.hpp"

int main() {
    using A = cp::ModAffineSumAction<>;
    cp::PersistentLazySegTree<A> t(0, 1000000000000LL);
    int a = t.apply(0, 2, 6, A::assign(3));
    int b = t.apply(a, 3, 5, A::multiply(4));
    int c = t.copy_range(a, b, 4, 6);
    assert(t.prod(c, 2, 6).sum == 21);
}
```

[可持久化数组](../../include/ds/persistent_array.hpp) 用 `set_pair` 一次写两项，共享路径只复制一次。[可持久化并查集](../../include/ds/persistent_unionfind.hpp) 用它同步写父节点和分量大小，重复合并仅派生版本。[专项测试](tests/persistent_composition.cpp) 检查节点数、旧版本、负坐标、标记顺序与非交换聚合。

## 从离线删除到动态约束

[时间线段树](../../include/ds/time_segment_tree.hpp) 负责事件的生存期，[可撤销奇偶并查集](../../include/ds/rollback_parity.hpp) 负责检查冲突。先在[交互实验](https://darrenhp.github.io/algo-cp/ds/#time_segment_tree)中观察时刻 2、3 和 6 的区别，再对照两种输入方式。

- 洛谷 P5787 直接给出每条边的有效区间。
- CF 813F 每次切换边的状态，需要自行配对插入和删除，最后补全仍然有效的边。

## 历史连通性怎么选

| 需求 | 参考实现 | 代价 |
| --- | --- | --- |
| 只在末尾加边，回看任意时刻 | [部分可持久化并查集](examples/partial_unionfind.cpp) | 分量大小与首次连通时刻均为 O(log n)，总空间 O(n) |
| 从任意旧图继续加边 | [全可持久化并查集](examples/persistent_unionfind.cpp) | 合并与查询 O(log² n)，每次成功合并新增 O(log n) 节点 |
| 批量求最早达标的前缀 | [并行二分](examples/parallel_first_true.cpp) | O(log(m+2)) 轮，每轮顺序重放事件 |

对照 [Stamp Rally](https://atcoder.jp/contests/agc002/tasks/agc002_d) 的两种解法。先只看前 t 条边，两个起点的分量大小之和在它们连通后会重复计数。改为求并集大小后，判定才准确。若询问必须随到随答，可在历史版本上二分。若能收集全部询问，可重放加边过程并共用一次扫描。

## 实战题解

在[数据结构](https://darrenhp.github.io/algo-cp/#/ds)里搜题号或模板名，例如 `cses/1735`、`RangeSegTree`、`LazySegTree`。讲解页的「例题与延伸阅读」可以展开完整程序和自测输入输出。

| 原题 | 建模与实现 |
| --- | --- |
| [CF 438D](https://codeforces.com/problemset/problem/438/D) | [区间取模与势能分析](examples/range_mod.cpp) |
| [ABC322 F](https://atcoder.jp/contests/abc322/tasks/abc322_f) | [二进制翻转与最长连续段](examples/binary_runs.cpp) |
| [洛谷 P10463](https://www.luogu.com.cn/problem/P10463) | [差分与区间 GCD](examples/range_add_gcd.cpp) |
| [CSES 1735](https://cses.fi/problemset/task/1735/) | [区间加、赋值与求和](examples/range_segtree.cpp) |
| [CSES 1737](https://cses.fi/problemset/task/1737/) | [数组复制与路径复制](examples/persistent_segtree.cpp) |
| [Library Checker](https://judge.yosupo.jp/problem/persistent_range_affine_range_sum) | [可持久化仿射与区间复制](examples/persistent_affine.cpp) |
| [洛谷 P5787](https://www.luogu.com.cn/problem/P5787) | [按时间分治与回滚](examples/time_segment_tree.cpp) |
| [CF 813F](https://codeforces.com/problemset/problem/813/F) | [从边的开关记录恢复生存期](examples/rollback_parity.cpp) |
| [CF 702E](https://codeforces.com/problemset/problem/702/E) | [倍增同时累计和与最小值](examples/binary_lifting_cf702e.cpp) |
| [CF 1100F](https://codeforces.com/problemset/problem/1100/F) | [带位置线性基限制区间](examples/range_xor_basis.cpp) |
| [AtCoder practice2 L](https://atcoder.jp/contests/practice2/tasks/practice2_l) | [懒标记翻转与逆序对](examples/lazy_segtree.cpp) |
| [ABC241 E](https://atcoder.jp/contests/abc241/tasks/abc241_e) | [余数状态与非取模累计值](examples/binary_lifting_abc241e.cpp) |
| [ABC281 E](https://atcoder.jp/contests/abc281/tasks/abc281_e) | [滑窗前 k 小之和](examples/top_k.cpp) |
| [AtCoder DP Q](https://atcoder.jp/contests/dp/tasks/dp_q) | [前缀最大值优化 DP](examples/fenwick_monoid.cpp) |
| [CSES 1750](https://cses.fi/problemset/task/1750/) | [跳转与编号转换](examples/binary_lifting.cpp) |
| [CSES 1734](https://cses.fi/problemset/task/1734/) | [离线统计不同值](examples/range_distinct.cpp) |

仓库里的 [examples/](examples/) 使用本地头文件。可在根目录运行 `clang++ -std=c++23 -I. examples/lazy_segtree.cpp -o /tmp/cp-ds-lazy` 编译程序。

## 比赛使用

所有模板统一使用 `namespace cp`。旧代码迁移时，为原来的全局接口添加 `cp::` 前缀，将 `atcoder::segtree` 和 `atcoder::lazy_segtree` 分别换成 `cp::SegTreeBase` 和 `cp::LazySegTreeBase`。

所有头文件平铺在 [snippets/](../../include/ds/)，专题模板可引用同目录的通用容器与规则。网站源码页默认展示本文件，点击「展开依赖」可查看完整代码。网页复制、单独下载以及 ZIP 中的每个头文件均自动展开依赖。下载的头文件保留 `#pragma once`，网站复制的版本去掉这一行，便于直接贴到 main 前。点击「复制可运行示例」可以一起复制带断言的 main。

```cpp
#include "ds/chairman.hpp"

int main() {
    cp::Chairman<int> t({4, 1, 4, 2});
    assert(t.kth(1, 4, 1) == 2);
    assert(t.count_less(0, 4, 4) == 2);
}
```

下标和排名从 0 开始，序列使用左闭右开区间。KD 树按闭矩形报告点。各文件开头注明参数、边界和示例。KTT、凸包和李超树示例使用 GCC 与 Clang 的 `__int128`。

在网站收藏模板后，进入[我的收藏](https://darrenhp.github.io/algo-cp/ds/#saved) 即可合并当前筛选结果。复制适合粘贴到 main 前，下载会额外加上 `#pragma once`。本地可用同一套去重逻辑生成单文件。

```sh
python3 tools/build.py --bundle monoid segtree swag > combined.hpp
python3 tools/build.py --bundle actions time_segment_tree rollback_lazy_segtree > offline.hpp
```

VS Code 的 Compro Snippet from File 可直接指向模板包解压后的目录。

```json
{
  "compro-snippet-from-file.snippetDirectory": "/path/to/cp_ds/snippets",
  "compro-snippet-from-file.snippetExtensions": ["hpp"]
}
```

## 复用线段树

[区间加与 GCD](../../include/ds/range_add_gcd.hpp) 把差分映射成一对值，交给 `SegTree<ProductMonoid<SumMonoid<long long>, GcdMonoid<long long>>>`。前缀和还原首项，后续差分的 GCD 与首项再取一次 GCD。区间加只需改两个边界。使用 `get(i)` 可直接还原单点。

[区间取模](../../include/ds/range_mod.hpp) 和 [静态 MEX](../../include/ds/range_mex.hpp) 都用 `max_right`。前者找首个需要取模的数，后者在值域上找首个最近出现位置早于左端点的数。

[历史最大值与截断](../../include/ds/history_beats.hpp) 通过 `Beats<HistoryBeatsAction>` 共用懒线段树。上界等于严格次大值时必须下探，避免两组合并后沿用旧标记。[专项对拍](tests/beats_versions.cpp) 同时覆盖按位与或、分数级联和稀疏坐标上的跨版本复制。

## 树状数组与矩形查询

`Fenwick<T>` 复用 `FenwickMonoid` 的建树、前缀聚合与二分。两者都可从数组线性建树，`reset()` 恢复单位元。[静态第 k 小](examples/parallel_bs.cpp) 把按值激活下标的顺序交给 `parallel_first_true`。带修改时需要额外保持事件时间顺序，见 [DynamicKth](../../include/ds/dynamic_kth.hpp)。

| 题面条件 | 推荐组合 |
| --- | --- |
| 稠密初始矩阵，矩形加与矩形和 | [Fenwick2DRangeSum](../../include/ds/bit2d.hpp)，线性建树 |
| 已知修改坐标，点加与矩形和 | [RangeTree](examples/range_tree.cpp)，重复建树清空权值 |
| 点坐标在线给出 | [DynamicSegTree2D](examples/dynamic_segtree_2d.cpp) |
| 矩形修改与查询交错，已知修改角点 | [RangeTree 与 RectangleMoment](https://darrenhp.github.io/algo-cp/ds/#rectangle_moment)，只登记修改角点 |
| 所有查询都看见全部修改 | [RectangleAddSum](../../include/ds/rectangle_add_sum.hpp)，扫描线加一维树状数组 |

[组合对拍](tests/fenwick_composition.cpp) 检查负坐标、重复登记、空矩形、重复建树与三种矩形求和方法的一致性。

## 构建与校验

Python 3.9+，构建无需安装前端依赖。新增模板时在 `include/ds/` 放置头文件，依赖请在文件顶部使用同目录的 `#include "segtree.hpp"` 写法，在 `web/catalog.json` 登记同名 id、讲解、题号和调用示例。同步更新头文件中的用法注释。构建时检查目录与清单一一对应。

```sh
python3 tools/build.py
CXX=clang++ python3 tools/build.py --test
CXX=g++ python3 tools/build.py --test
```

[格式化工具](tools/format_cpp.py) 同时处理头文件、题解、测试和网页里的 C++ 示例。循环体另起一行，多步修改按执行顺序分行。保留简短的边界判断与单行返回。第一条命令去掉 `--check` 后会写入文件。第二条检查嵌套控制流的花括号和独立的逗号表达式，保留 for 循环更新部分的多变量递增。

```sh
uv run --with clang-format==23.1.8 python tools/format_cpp.py --check
uv run --with tree-sitter==0.27.0 --with tree-sitter-cpp==0.23.4 python tools/check_control_flow.py
```

[多轮对拍](tools/stress.py) 只编译一次选定的测试，再按种子区间运行。省略测试名会运行全部套件。失败时用输出的种子重放同一组测试输入。未显式传入种子的随机容器仍可能生成不同的内部树形。

```sh
CXX=clang++ python3 tools/stress.py --sanitize --seed 1000 --rounds 20 treap_composition branches
```

测试会逐份编译运行网页示例，再将所有头文件放进同一翻译单元执行随机对拍。[扩展测试](tests/extensions.cpp) 还会单独检查终止状态、非交换聚合、双向二分、历史分支和重复元素。[实战题解的自测数据](examples/cases.json) 包含每份程序的输入与预期输出。题解未提交在线评测。

[进阶测试](tests/advanced.cpp) 用朴素数组检查版本隔离和区间变换，通过穷举染色检查时间分治的叶子状态。新增组合题解时，在文件开头连续包含所需的 snippets 头文件，第一份决定题解所在文章。构建时会按顺序展开所有头文件，测试与网页复制共用相同的程序内容。

[组合测试](tests/composition.cpp) 比较同一规则下不同容器的结果，并检查历史回滚及区间合并的回调。[补充对拍](tests/coverage.cpp) 覆盖带修莫队、李超树、矩形查询和历史版本等。每次构建测试还会运行 [32 个网页组合示例](web/recipes.json)，并编译全量合并结果。发布前 CI 在 GCC 和 Clang 下运行测试，核对 ZIP 内容和 HTML，并在 Chromium 中检查网页行为。

[进阶组合对拍](tests/advanced_composition.cpp) 覆盖重复键的区间排序、超大值域的只读查询、矩形权值叠加、带权约束回退和动态最大独立集。[CF 750E 校验](tests/cf750e.py) 用枚举保留子序列的方法检查 3,130 个小字符串。

[序列与空间查询对拍](tests/sequence.cpp) 用朴素数组核对动态插入、删除、改值与排名，用历史数组核对拼接后的函数顺序，并用点集直接扫描核对在线矩形最大值。Library Checker 的 range_kth_smallest 仅测试小波矩阵的静态查询。

[01 字典树对拍](tests/trie.cpp) 比较可增删的 [BinaryTrie](examples/binary_trie.cpp) 和前缀版本 [PersistentTrie](../../include/ds/persistent_trie.hpp)。两者均可按异或结果取最值、选第 k 小和统计严格小于阈值的个数。k 从 0 开始，重复值分别占位。无符号键可使用完整 64 位。

[Treap 对拍](tests/treap_composition.cpp) 用有序数组检查重复值、反序比较器与历史排名，用二进制数组检查区间移动、取反和正反向逆序对。普通序列和可持久化序列共用 [ImplicitTreap](../../include/ds/treap.hpp)，前者复制 O(n)，后者复制 O(1)。`move_range(l,r,k)` 的 k 按剪下后的序列计算。例如从 1234 剪下 [1,3)，剩下 14，插到 k=2 后得到 1423。

[分支与回滚对拍](tests/branches.cpp) 核对历史版本隔离、翻转与标记复合、所有合法块长的异或置换、区间众数和直线回滚。实战程序还通过 [CF 1716E 的直接交换校验](tests/cf1716e.py) 与 [CF 678F 的有效直线扫描](tests/cf678f.py)。动态序列的官方题只操作一个版本，历史分支由本库测试覆盖。

### 复测 Library Checker 数据

22 道题的 26 份程序已在本地通过 439 组去重后的 [Library Checker 官方数据](https://github.com/yosupo06/library-checker-problems/tree/3fa0e478c1440b8cf2c0c119a49c3bca70b1cfb8/data_structure)。同题的所有程序都会执行，合计 528 次比对。校验脚本从 [题解清单](examples/cases.json) 读取题名和组数，先核对输入与参考输出的哈希，再比对程序输出。区间众数允许并列，校验时检查最优频数及返回值在区间内的实际频数。可在仓库根目录用 Python、uv 和 C++ 编译器复测。

```sh
checker=$(mktemp -d)
git clone --filter=blob:none --sparse https://github.com/yosupo06/library-checker-problems.git "$checker"
git -C "$checker" checkout 3fa0e478c1440b8cf2c0c119a49c3bca70b1cfb8
python3 tools/verify_library_checker.py --list > "$checker/problems.txt"
{ echo common; sed 's|^|data_structure/|' "$checker/problems.txt"; } | git -C "$checker" sparse-checkout set --stdin
while read -r name; do
    problem="$checker/data_structure/$name"
    (cd "$checker" && uv run --with colorlog python generate.py "$problem/info.toml") || break
    python3 tools/verify_library_checker.py "$problem" || break
done < "$checker/problems.txt"
```

### 浏览器验证

在仓库根目录构建并启动统一网站后，可用 Chrome 和 playwright-core 运行 `node scripts/test_site.cjs`。

## 来源

- 页面与离线构建方式改编自 [darrenhp/cp_graph](https://github.com/darrenhp/algo-cp/tree/9024ff78d339cac41d58acf0baa33e72885e81ea)。
- 部分实现改编自 [hitonanode/cplib-cpp](https://github.com/hitonanode/cplib-cpp/tree/d6b5225cd27427b4c99ac6d3579df42f0d4dd9f6)，头文件注明上游路径并保留 [MIT 许可](../../THIRD_PARTY_NOTICES.md)。其中 ACL 系列源自 [AtCoder Library](https://github.com/atcoder/ac-library)。
- 普通可并堆与 [maspypy 的左偏堆](https://github.com/maspypy/library/blob/c9340f6b9056442217d0e6234f438db230bbd332/ds/meldable_heap.hpp) 的合并流程相近，本库使用节点下标和自定义比较器。动态锦标赛树参考 [CF 82094](https://codeforces.com/blog/entry/82094)。主席树、线段树合并、分块和隐式 Treap 等结合个人笔记重新实现。
- 分组统计参考 Slide_Split_Sum。区间覆盖、可回滚懒线段树及区间并行并查集参考 [maspypy/library 的专题和接口](https://github.com/maspypy/library/tree/e8c67dbbd25a7391d253e332b8c3c5da06b08431/ds)，在本库独立实现。
