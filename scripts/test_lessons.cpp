{
    vector<int> a{5, 2, 9, 1};
    cp::SegTree<cp::SumMonoid<int>> sum(a);
    assert(sum.prod(1, 3) == 11);
    auto tree = cp::make_segtree<cp::MinMaxMonoid<int>>(a);
    auto [mn, mx] = tree.prod(1, 3);
    assert(mn == 2 && mx == 9);
    auto squares = cp::make_segtree<cp::SumMonoid<long long>>(a, [](int x) { return 1LL*x*x; });
    assert(squares.prod(1, 3) == 85);
}
// 同时验证模整数与浮点数的方差计算。
assert(cp::Probability<>::variance({cp::mint(1)/2,0,cp::mint(1)/2}) == 1);
for (int n = 0; n <= 9; ++n) {
    for (int k = 0; k <= n; ++k) {
        cp::CombinationOrder subsets(n, k);
        for (auto r = 0ULL; r < subsets.size(); ++r)
            assert(subsets.rank(subsets.unrank(r)) == r);
    }
    vector<int> a(n);
    iota(a.begin(), a.end(), 0);
    int rank = 0;
    do {
        assert(cp::Order::unrank(n, rank) == a && cp::Order::rank(a) == rank);
        ++rank;
    } while (next_permutation(a.begin(), a.end()));
}
for (int n = 0; n < 30; ++n)
    for (int m = 1; m < 18; ++m)
        for (int a = -10; a <= 10; ++a)
            for (int b = -10; b <= 10; ++b) {
                int s = 0;
                for (int i = 0; i < n; ++i) s += int(floor(double(a*i+b)/m));
                assert(s == cp::floor_sum(n,m,a,b));
            }
for (int l = 0; l < 500; ++l) {
    auto flags = cp::segmented_sieve(l,l+99);
    for (int i = 0; i < 100; ++i) {
        bool prime = l+i >= 2;
        for (int j = 2; j*j <= l+i; ++j) if ((l+i)%j == 0) prime = false;
        assert(flags[i] == prime);
    }
}
mt19937 rng(2026);
for (int trial = 0; trial < 4000; ++trial) {
    cp::Congruence c;
    int a = int(rng()%31)-15, b = int(rng()%31)-15, m = rng()%20+1;
    int r = rng()%20, t = rng()%20+1;
    assert(c.merge(r,t));
    bool ok = c.add(a,b,m), found = false;
    for (int x = 0; x < 2*m*t; ++x) {
        bool valid = (x-r)%t == 0 && (a*x-b)%m == 0;
        assert(valid == (ok && x%c.period == c.residue));
        found |= valid;
    }
    assert(found == ok);
    if (!ok) assert(c.residue == r%t && c.period == t);
}
using A = cp::AffineMomentsAction<>;
vector<long long> a(20);
cp::LazySegTree<A> tree(vector<A::S>(20,A::leaf(0)));
for (int i = 0; i < 5000; ++i) {
    int l = rng()%21, r = rng()%21;
    if (l > r) swap(l,r);
    A::F f{int(rng()%3)-1,int(rng()%7)-3};
    tree.apply(l,r,f);
    for (int j = l; j < r; ++j) a[j] = f.a*a[j]+f.b;
    auto s = tree.prod(0,20);
    long long p = 0, q = 0, z = 0;
    for (auto x : a) { p += x; q += x*x; z += x*x*x; }
    assert(s.sum == p && s.square == q && s.cube == z);
}
using B = cp::BracketMonoid;
cp::SegTree<B> brackets(vector<B::S>{B::leaf('('),B::leaf(')')});
assert(brackets.prod(0,2).balanced());
