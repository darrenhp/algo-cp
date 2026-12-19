#pragma once
#include "persistent_lazy_segtree.hpp"

namespace cp {
// 无区间标记的稀疏版本。空子树表示单位元，空标记不占独立存储。
namespace detail {
template <class M> struct PlainAction {
    using S = typename M::S;
    struct F {
        bool operator==(const F &) const = default;
    };
    static S e() { return M::e(); }
    static S op(S a, S b) { return M::op(a, b); }
    static S initial(long long, long long) { return M::e(); }
    static F id() { return {}; }
    static F composition(F, F) { return {}; }
    static S mapping(F, S x) { return x; }
};
} // namespace detail

template <class M> using PersistentDynamicSegTree = PersistentLazySegTree<detail::PlainAction<M>>;
} // namespace cp
