#pragma once
#include <cmath>
#include <functional>
#include <queue>
#include "../../misc/contest_random.hpp"

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#include <ext/pb_ds/priority_queue.hpp>
// PBDS 顺序统计树与哈希表 · 树 O(log n)，散列表期望 O(1)
// 用树的子树大小统计严格小于键的元素个数，用探测式散列表保存整数映射。
// 仅适用于 GNU PBDS。排名从 0 开始，重复值用二元组区分。
namespace cp {
// 顺序统计树只保留互异键。可用 (键,编号) 表示重复值。排名从 0 开始。
template <class T, class Less = std::less<T>>
using OrderedSet = __gnu_pbds::tree<T, __gnu_pbds::null_type, Less, __gnu_pbds::rb_tree_tag,
                                    __gnu_pbds::tree_order_statistics_node_update>;
template <class K, class V, class Hash = CustomHash>
using FastHashMap = __gnu_pbds::gp_hash_table<K, V, Hash>;
// 默认小根堆，push 返回句柄，modify 按句柄修改，join 合并后清空来源堆。
template <class T, class Compare = std::greater<T>>
using ThinHeap = __gnu_pbds::priority_queue<T, Compare, __gnu_pbds::thin_heap_tag>;
} // namespace cp
