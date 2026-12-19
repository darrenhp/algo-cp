#pragma once
#include "monoid.hpp"
#include "persistent_lazy_segtree.hpp"

namespace cp {
// 无区间标记的稀疏版本。空子树表示单位元，空标记不占独立存储。
template <class M> using PersistentDynamicSegTree = PersistentLazySegTree<detail::PlainAction<M>>;
} // namespace cp
