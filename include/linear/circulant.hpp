#pragma once
#include <cassert>
#include <vector>
#include <utility>

// 循环矩阵与向量乘法 · 默认乘法 O(n²)，可传快速卷积降至 O(n log n)
// 下标从 0 开始，A(i,j)=a[(i−j+n) mod n]，阶数为正。自定义卷积应返回长度 2n−1 的普通卷积。指数为 0 时返回单位矩阵。
namespace cp {
template <class T, auto Conv = nullptr> class Circulant {
    std::vector<T> a;

  public:
    explicit Circulant(std::vector<T> x) : a(std::move(x)) { assert(!a.empty()); }
    int size() const { return a.size(); }
    T operator()(int i, int j) const { return a[(i - j + size()) % size()]; }
    std::vector<T> operator*(const std::vector<T> &v) const {
        int n = size();
        assert(v.size() == a.size());
        if constexpr (requires { Conv(a, v); }) {
            auto z = Conv(a, v);
            for (int i = n; i < 2 * n - 1; ++i)
                z[i - n] += z[i];
            z.resize(n);
            return z;
        } else {
            std::vector<T> z(n);
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    z[(i + j) % n] += a[i] * v[j];
            return z;
        }
    }
    Circulant operator*(const Circulant &b) const { return Circulant((*this) * b.a); }
    Circulant operator+(const Circulant &b) const {
        assert(size() == b.size());
        auto c = *this;
        for (int i = 0; i < size(); ++i)
            c.a[i] += b.a[i];
        return c;
    }
    Circulant operator-(const Circulant &b) const {
        assert(size() == b.size());
        auto c = *this;
        for (int i = 0; i < size(); ++i)
            c.a[i] -= b.a[i];
        return c;
    }
    Circulant pow(unsigned long long k) const {
        auto p = *this;
        Circulant r{std::vector<T>(size())};
        r.a[0] = 1;
        while (k) {
            if (k & 1)
                r = r * p;
            k >>= 1;
            if (k)
                p = p * p;
        }
        return r;
    }
};
} // namespace cp
