#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <utility>
#include <vector>

// CUT begin
namespace cp {
// 静态序列，任意幺半群。O(n log log n) 预处理，O(1) 查询。
// cp::SqrtTree<cp::SumMonoid<int>> t({2, 3, 4});
// assert(t.prod(0, 2) == 5);
template <class M> class SqrtTree {
    using S = typename M::S;
    struct Layer {
        int shift, width;
        std::vector<S> pre, suf, mid;
    };
    std::vector<S> a;
    std::vector<int> level;
    std::vector<Layer> layers;

  public:
    explicit SqrtTree(const std::vector<S> &v) : a(v) {
        int n = a.size();
        if (n <= 1) return;
        int h = std::bit_width(unsigned(n - 1));
        level.resize(h + 1);
        while (h > 1) {
            int shift = h / 2, b = 1 << shift, width = 1 << (h - shift), blocks = (n - 1) / b + 1;
            for (int k = shift + 1; k <= h; k++)
                level[k] = layers.size();
            Layer d{shift, width, a, a, std::vector<S>(std::size_t(blocks) * width, M::e())};
            for (int i = 0; i < blocks; i++) {
                int l = i * b, r = std::min(n, l + b);
                for (int j = l + 1; j < r; j++)
                    d.pre[j] = M::op(d.pre[j - 1], a[j]);
                for (int j = r - 2; j >= l; j--)
                    d.suf[j] = M::op(a[j], d.suf[j + 1]);
            }
            // 每行记录从块 i 到同一父块内的块 j 的积（两端都含）。
            for (int i = 0; i < blocks; i++) {
                S acc = M::e();
                for (int j = i; j < blocks && j / width == i / width; j++) {
                    acc = M::op(acc, d.suf[j * b]);
                    d.mid[std::size_t(i) * width + j % width] = acc;
                }
            }
            layers.push_back(std::move(d));
            h = shift;
        }
    }
    S prod(int l, int r) const {
        assert(0 <= l && l <= r && r <= int(a.size()));
        if (l == r) return M::e();
        --r;
        if (l == r) return a[l];
        if (l + 1 == r) return M::op(a[l], a[r]);
        const auto &d = layers[level[std::bit_width(unsigned(l ^ r))]];
        int x = l >> d.shift, y = r >> d.shift;
        S s = d.suf[l];
        if (x + 1 < y) s = M::op(s, d.mid[std::size_t(x + 1) * d.width + (y - 1) % d.width]);
        return M::op(s, d.pre[r]);
    }
};
} // namespace cp
