// 二维容器支持推导、复制、移动和跨类型构造，保留行列表和指定维度的写法。
{
    std::vector<std::vector<int>> v{{-1, 2, 3}, {4, 5, 6}};
    cp::Matrix a(v);
    static_assert(std::same_as<decltype(a), cp::Matrix<int>>);
    a[0][0] = 0;
    assert(v[0][0] == -1 && a.n == 2 && a.m == 3);
    cp::Matrix<cp::mint> b(v);
    assert(b[0][0].val() == 998244352 && b[1][2] == 6);
    auto data = v.data();
    cp::Matrix c(std::move(v));
    assert(c.a.data() == data && c[0][0] == -1);
    cp::Matrix empty(std::vector<std::vector<int>>{});
    cp::Matrix<int> cols(std::vector<std::vector<int>>(2));
    assert(empty.n == 0 && empty.m == 0 && cols.n == 2 && cols.m == 0);
    cp::Matrix<int> d{{1, 2}, {3, 4}};
    assert(d[1][0] == 3 && cp::Matrix<int>(0, 3).m == 3);
}
// 运行时模数和静态素数幂组合应给出相同结果，包含零建表和越界查询。
{
    cp::BinomialMod full(72), mixed(72, 8), direct(72, 0), other(7);
    cp::ExLucas<cp::PrimePower<2, 8>, cp::PrimePower<3, 9>> fixed;
    std::vector<int> row{1};
    for (int n = 0; n <= 60; ++n) {
        for (int k = -1; k <= n + 1; ++k) {
            int expected = k < 0 || k > n ? 0 : row[k];
            assert(full.C(n,k) == expected && mixed.C(n,k) == expected);
            assert(direct.C(n,k) == expected && fixed.C(n,k) == expected);
        }
        row.push_back(0);
        for (int i = n + 1; i > 0; --i) row[i] = (row[i] + row[i-1]) % 72;
    }
    assert(other.C(10,4) == 0 && full.C(10,4) == 66);
}
// 两个模数分别验证别名、成员方法和 dbg 使用的非限定调用。
{
    using Mint = cp::ModInt<1'000'000'007>;
    static_assert(cp::mint::mod() == 998244353);
    assert(to_string(cp::mint(-1)) == "998244352");
    assert(Mint(-1).to_string() == "1000000006");
    assert(to_string(Mint(1'000'000'008)) == "1");
    assert(cp::to_string(Mint(0)) == "0");
}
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
        assert(cp::PermutationRank::unrank(n, rank) == a && cp::PermutationRank::rank(a) == rank);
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

{
    cp::PartialUnionFind uf(3);
    assert(uf.unite(0,1) && !uf.unite(1,0) && uf.time()==2);
    assert(!uf.same(0,0,1) && uf.count(2,0)==2);
    uf.reset(3);
    assert(uf.time()==0 && uf.first_same(0,1)==-1);
    cp::WeightedDSU<int> d(3);
    assert(d.merge(0,1,-1));
    auto [ok, delta]=d.diff(0,1);
    assert(ok && delta==-1 && !d.diff(0,2).first);
    cp::XorBasis<> b;
    b.insert(3);
    assert(b.kth(0).second==0 && b.kth_nonempty(0).second==3);
    b.insert(3);
    assert(b.kth_nonempty(0).second==0 && b.kth_positive(0).second==3);
    auto when=cp::SCC::incremental({{0,1},{1,0},{1,2},{2,2}});
    assert(when==std::vector<int>({1,1,4,4}));
    cp::HLD h(3);
    h.add(0,1);
    h.add(0,2);
    h.work();
    assert(h.lca(1,2)==0 && h.jump(1,2,1)==0);
}
{
    using H = cp::StringHashMonoid;
    mt19937 rng(42);
    for (int n = 0; n <= 30; ++n) {
        string s(n, 0);
        vector<H::S> a;
        for (auto &c : s) {
            c = char(rng() % 4 * 85);
            a.push_back(H::leaf(c));
        }
        cp::ImplicitTreap<H> t(a);
        cp::DynamicHash d(s);
        for (int k = 0; k < 50; ++k) {
            int l = rng() % (n+1), r = rng() % (n+1);
            if (l > r) swap(l,r);
            t.reverse(l,r);
            reverse(s.begin()+l,s.begin()+r);
            for (int i=l; i<r; ++i) d.set(i,s[i]);
            cp::RollingHash f(s), b(string(s.rbegin(),s.rend()));
            auto x = d.get(l,r);
            assert(x == t.prod(l,r) && H::reverse(x) == t.prod_reverse(l,r));
            assert(x.forward == f.get(l,r) && x.backward == b.get(n-r,n-l));
            assert(x.is_pal() == equal(s.begin()+l,s.begin()+r,s.rbegin()+n-r));
            assert(d.get(0,n).forward == f.get(0,n));
        }
    }
    vector<vector<int>> a{{-5,300,0},{7,1,-1},{0,0,7}};
    cp::RollingHash2D h(a);
    for (int i=0;i<=3;++i) for (int j=i;j<=3;++j)
        for (int l=0;l<=3;++l) for (int r=l;r<=3;++r) {
            vector<vector<int>> b;
            for (int k=i;k<j;++k) b.emplace_back(a[k].begin()+l,a[k].begin()+r);
            assert(h.get(i,j,l,r)==cp::RollingHash2D(b).get(0,j-i,0,i==j?0:r-l));
            if (j==i+1) assert(h.get(i,j,l,r)==cp::RollingHash(a[i]).get(l,r));
        }
}
