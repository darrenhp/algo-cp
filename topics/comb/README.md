# CP Comb · 组合数学算法库

[算法库](https://darrenhp.github.io/algo-cp/comb/) · [建模与转换](https://darrenhp.github.io/algo-cp/comb/#model) · [组合数变形](https://darrenhp.github.io/algo-cp/comb/#transforms) · [专题题单](https://darrenhp.github.io/algo-cp/comb/#practice) · [学习路线](https://darrenhp.github.io/algo-cp/comb/#roadmap) · [使用指南](https://darrenhp.github.io/algo-cp/comb/#guide) · [独立模板](../../include/comb/)

中文竞赛组合数学讲解与 C++23 模板。CF 分段是学习顺序的粗略建议。模板按常用操作组织，同一类的多篇讲解共用一份实现。

## 从题面开始

- [决策索引](https://darrenhp.github.io/algo-cp/comb/#decide) 有 47 个题面分支。先问条件能否独立选择、对象能否交换、合并状态是否丢信息，再查看朴素做法、提速依据和反例。
- [建模与转换](https://darrenhp.github.io/algo-cp/comb/#model) 从对象是否有标号、首个违规点、带权选择、等价关系和递推结构等题面特征切入，逐步建立模型，包含 47 个案例。每篇附变式、解答、样例和可复制下载的完整 C++23 程序。
- [十二重计数实验](https://darrenhp.github.io/algo-cp/comb/#twelve) 同时比较四种标号方式、三种容量条件，点击单元格查看推导。
- [按规模估算](https://darrenhp.github.io/algo-cp/comb/#select) 比较单次组合数、多项式乘法和不交子集卷积的时间、内存与模数条件。估算仅作初筛。
- [易错点与反例](https://darrenhp.github.io/algo-cp/comb/#pitfalls) 按条件、题面和算法检索。
- [分配实验](https://darrenhp.github.io/algo-cp/comb/#experiment) 可调整物品数、盒子数和上限，对照枚举、容斥与生成函数。
- [反演实验](https://darrenhp.github.io/algo-cp/comb/#fixed-lab) 按排列长度和目标不动点数对比恰好数、至少数、钦定数。
- [集合反演实验](https://darrenhp.github.io/algo-cp/comb/#set-lab) 改变成员、目标和并交规则，对照逐位变换与暴力枚举。
- [组合数变形](https://darrenhp.github.io/algo-cp/comb/#transforms) 按求和式特征查询 34 条公式，包含广义二项式、上下标变换、差分、反演、单位根筛与模数条件。
- [题单](https://darrenhp.github.io/algo-cp/comb/#practice) 提供 71 道题，支持按平台和专题筛选。28 道题共 641 组已用 [Library Checker 官方数据本地验证](verify/)。
- 算法库有 11 个专题、217 篇讲解和 39 个可独立使用的 C++23 头文件。

## 使用模板

[多模板合并](https://darrenhp.github.io/algo-cp/comb/#bundle) 支持跨搜索结果勾选模块，自动按依赖顺序合并，公共模块和标准库头只输出一次。可复制代码，也可下载 cp_comb.hpp。选项保留到刷新页面。只需单个模板时仍可直接使用 snippets 文件夹。

三个同题多解案例可直接运行，每个程序按相同顺序输出三种解法的答案。

- [有界分配](https://darrenhp.github.io/algo-cp/comb/#model-44) 对照滑窗 DP、容斥、多项式幂。
- [带斜步的格路径](https://darrenhp.github.io/algo-cp/comb/#model-45) 对照滚动 DP、按斜步数分类、二元有理式取系数。
- [单人与配对](https://darrenhp.github.io/algo-cp/comb/#model-46) 对照逐项递推、按配对数量求和、整式递推分块。

默认编译选项为 `-std=c++23`。标准库需支持 `std::views::zip`（`__cpp_lib_ranges_zip >= 202110L`）。配对遍历用 `views::zip`，倒序读取用 `views::reverse`，原地 DP 保留显式的更新方向。仅支持 C++17 的评测环境可使用[迁移前的独立片段](https://github.com/darrenhp/algo-cp/tree/80b6a73/snippets)。

所有 C++23 模板统一使用命名空间 `cp`。可以直接写 `cp::mint`、`cp::Poly`，或在自己的代码中写 `using namespace cp;`。更新本地片段时请整目录替换，旧版的命名空间前缀也要同步更新。

### Compro Snippet from File

[下载独立模板 ZIP](https://darrenhp.github.io/algo-cp/comb/cp-comb-snippets.zip) 并解压，将 [snippets](../../include/comb/) 整个目录复制到现有片段库，或在 VS Code 的 settings.json 中合并以下设置，把路径换成实际绝对路径。

```json
{
  "compro-snippet-from-file.snippetDirectory": "/path/to/cp_comb/snippets",
  "compro-snippet-from-file.snippetExtensions": ["hpp"]
}
```

重新打开 VS Code，执行 `compro-snippet-from-file: Insert snippet`，选择文件并插入到全局作用域。每个文件包含标准头和已展开的本地依赖，有宏保护，允许多个片段共用同一个 ModInt。网站的复制按钮使用相同内容。

### 直接包含

用 GCC 或 Clang 加 `-std=c++23 -Iinclude`，仅包含需要的模块。一个翻译单元内选择 include 或 snippets 其中一套。

```cpp
#include "counting.hpp"
#include "sequences.hpp"

int main() {
    using namespace cp;
    mint::reserve(200000);
    std::cout << mint::C(10, 3) << '\n';              // 120
    std::cout << Counting<>::bounded(5, 3, 2) << '\n'; // 3
    std::cout << Sequences<>::bell(5)[5] << '\n';      // 52
}
```

| 头文件 | 入口与用途 |
| --- | --- |
| [multivariate](../../include/comb/multivariate.hpp) | MultiFPS，多维截断乘法、求逆与除法。MultiBostan，稀疏多元有理式取系数 |
| [holonomic](../../include/comb/holonomic.hpp) | Holonomic，连续多项式矩阵积、低阶整式递推分块远项 |
| [twelvefold](../../include/comb/twelvefold.hpp) | Twelvefold，返回物品与盒子分配的十二种计数 |
| [subgraphs](../../include/comb/subgraphs.hpp) | Subgraphs，独立集、匹配、染色多项式、连通生成子图与分量分布 |
| [automaton](../../include/comb/automaton.hpp) | AvoidWords，禁串自动机、前缀计数与线性递推 |
| [gosper](../../include/comb/gosper.hpp) | Gosper，在指定次数和平移范围搜索超几何求和证书，搜索失败不能证明无解 |
| [sieve](../../include/comb/sieve.hpp) | Sieve，线性筛、积性函数表和整除分块 |
| [modint](../../include/comb/modint.hpp) | ModInt&lt;P&gt;、mint，四则运算、超长十进制读入、负指数、try_inv、模平方根、原根、阶乘缓存、排列组合、自动选法、多项式系数 Lucas、批量求逆和连续组合数 |
| [runtime_mod](../../include/comb/runtime_mod.hpp) | RuntimeMod，按 Id 隔离的运行时模数、批量求逆，换模前清空旧值 |
| [rook](../../include/comb/rook.hpp) | RookBoard，禁格车多项式和命中数分布，支持合数模 |
| [structures](../../include/comb/structures.hpp) | Structures，车多项式、记录值、相邻捆绑、禁串簇、无标号树、括号与树的双射 |
| [coefficients](../../include/comb/coefficients.hpp) | Coefficients，SEQ、SET、CYC、上升段、Riordan 阵、对角线、MacMahon、交叉依赖的二元反演与多维有界分配 |
| [counting](../../include/comb/counting.hpp) | Counting，反射法、Narayana、错排、不动点、有界分配自动选法、二项式反演、Raney 数 |
| [paths](../../include/comb/paths.hpp) | Paths，障碍格路径、边界走廊与 LGV |
| [sequences](../../include/comb/sequences.hpp) | Sequences，两类斯特林数、Bell 数、整数拆分、上下三角二项式变换 |
| [sets](../../include/comb/sets.hpp) | Sets、SetFPS，子集与超集反演、位运算卷积、不交子集卷积、集合幂级数求逆、指数、对数、复合与幂投影 |
| [ntt](../../include/comb/ntt.hpp) | NTT，原地变换、频谱倍增、固定核复用、卷积、中间积与三模重构 |
| [fps](../../include/comb/fps.hpp) | FPS、Poly、ProductTree，原地运算、稀疏乘除、连乘、模多项式幂、单点与多点求值、固定点集插值、微积分、逆、对数、指数、幂、开方、除法、Half-GCD、扩展欧几里得、Padé 逼近、模逆和平移 |
| [lagrange](../../include/comb/lagrange.hpp) | Lagrange，隐式树方程系数提取 |
| [recurrence](../../include/comb/recurrence.hpp) | Recurrence、LinearRecurrence，BM 推断、Kitamasa、Bostan–Mori 多次查询、区间和与等距采样 |
| [interpolation](../../include/comb/interpolation.hpp) | Interpolation，连续整数点插值和幂和 |
| [trees](../../include/comb/trees.hpp) | Trees、RootedForests，指定边、一般子式、指定根集与有根森林分布、Prüfer、Cayley、有向与无向加权矩阵树、LGV 用行列式、一次矩阵行列式与度数分布 |
| [burnside](../../include/comb/burnside.hpp) | Burnside，项链、手链与多色库存 |
| [prime_power](../../include/comb/prime_power.hpp) | PrimePower&lt;P,Q&gt;，模小素数幂 Q 的组合数，BinomialMod 支持运行时合数模、素数幂表与短乘积混用 |
| [mobius](../../include/comb/mobius.hpp) | Mobius，线性筛、矩形 gcd 计数 |
| [arithmetic](../../include/comb/arithmetic.hpp) | Arithmetic，Dirichlet 卷积、杜教筛、素数计数。DivisorTransform，约数和倍数反演、GCD 与 LCM 卷积、子集 GCD 分布 |
| [min25](../../include/comb/min25.hpp) | Min25，完全积性权值的素数前缀表、通用积性函数前缀和、欧拉函数与约数计数 |
| [young](../../include/comb/young.hpp) | YoungDiagram，RSK 形状、转置、单格钩长、标准杨表与 Schur 特化 |
| [classic](../../include/comb/classic.hpp) | Classic，经典数列、q-二项式、杨表和 RSK 形状 |
| [composition](../../include/comb/composition.hpp) | Composition，幂投影、快速复合与复合逆 |
| [convolution](../../include/comb/convolution.hpp) | Convolution，三模 NTT 重构和二元卷积 |
| [dp](../../include/comb/dp.hpp) | DP，背包、区间滑窗、逆序、升降排列、数位、矩阵、树上连通集合 |
| [evaluation](../../include/comb/evaluation.hpp) | Evaluation，多点求值、插值、几何点列与下降幂转换 |
| [fft](../../include/comb/fft.hpp) | FFT，实系数卷积 |
| [graph_count](../../include/comb/graph_count.hpp) | GraphCount，有向矩阵树、BEST、指定起终点的欧拉路径、Tutte、偶度子图 |
| [online](../../include/comb/online.hpp) | Online，在线卷积、固定核半在线卷积、CDQ |
| [order](../../include/comb/order.hpp) | Order，匹配、偏序、康托展开 |
| [probability](../../include/comb/probability.hpp) | Probability，概率分布、收集期望、随机游走、方差与吸收时间高阶矩 |
| [series](../../include/comb/series.hpp) | Series，隐函数、微分方程、伯努利数、图类 EGF、点双连通图 |

默认 mint 为 ModInt&lt;998244353&gt;。阶乘表要求下标小于素数模数，Lucas 适合小素数，超大 n 和小 k 用 C_large。多项式按升幂存储，精度 n 截断到 xⁿ 之前。

- 同一行只取一段时用 [binomial_range](https://darrenhp.github.io/algo-cp/comb/#binomial-range)。下标为闭区间，要求 0≤l≤r＜p。它和 C_large 都会复用已有阶乘表，均不会触发扩容。
- [FPS 的移位](https://darrenhp.github.io/algo-cp/comb/#fps-order)支持乘 x 的幂和丢弃低次项。shift(c) 计算 f(x+c)。
- 同一递推求多个远项时可用 [LinearRecurrence](https://darrenhp.github.io/algo-cp/comb/#rec-many)。只查一次时 Recurrence::nth 更省空间。

直接调用 NTT::transform 要求素数模数，长度是整除 P−1 的二次幂，默认模数支持到 2²³。NTT::multiply 和 FPS 乘法在原模数不支持对应长度时会自动使用三模重构（补零长度至多 2²⁴）。FPS 中间乘积也要核对长度，除法仍要求分母可逆。

同一个模数的多次询问可复用 BinomialMod。默认构造按每个素数幂 q 建表，先估算约 8∑q 字节。若较小下标很小，用 [BinomialMod(m,0)](https://darrenhp.github.io/algo-cp/comb/#small-side) 禁用表，也可把第二参数设为允许建表的单个素数幂上限。

### 如何组合模板

- [多变量生成函数](https://darrenhp.github.io/algo-cp/comb/#box-product) 的 shape 传每维项数。例如 MultiFPS<> box({4,3}) 保留 x 的 0 到 3 次，y 的 0 到 2 次。用 box.index({i,j}) 访问扁平 Poly。单点查询也可用 [MultiBostan](https://darrenhp.github.io/algo-cp/comb/#multi-bostan)，注意消元时稀疏项数没有固定上界。
- [整式递推](https://darrenhp.github.io/algo-cp/comb/#holonomic-fast) 使用和 Recurrence::polynomial 相同的初值与系数顺序。批量求前缀选逐项递推，单个远项用 Holonomic<>::nth。要求递推区间内首项系数可逆，块的多项式次数低于素数模数。

- [ModInt](https://darrenhp.github.io/algo-cp/comb/#api-modint) 的 choose(n,k,limit) 按 Lucas 数位选择查表或短乘积。limit 只限制新表的触发条件，扩容可能翻倍。cached_through() 查看范围，clear_cache() 释放缓存。
- [禁串计数](https://darrenhp.github.io/algo-cp/comb/#automaton) 中 AvoidWords 的 recurrence() 返回 LinearRecurrence，可直接查 nth(n)、prefix(end)、sum(l,r) 或 stride(start,step,count)。两个求和接口均不含右端点。
- [集合卷积](https://darrenhp.github.io/algo-cp/comb/#set-work) 可把同一个 SetFPS<>::Workspace 传给 a.multiply(b,work)。Subgraphs 将连通生成子图装进 SetFPS 后调用 partitions() 得到按分量数的分布。
- [半在线卷积](https://darrenhp.github.io/algo-cp/comb/#semi-online) 用 Online<>::Fixed 保存固定序列。逐项 push，reset() 清除输入与输出，保留固定核的频点。

### 接口选择与兼容性

[模板目录](https://darrenhp.github.io/algo-cp/comb/#guide) 可按接口名、文件名、中文专题搜索。展开条目可检查本地依赖和生成片段的行数。源码在 include，独立片段在 snippets。

| 操作 | 单次调用 | 多次查询 |
| --- | --- | --- |
| 单点与多点求值 | f.eval(x)、f.eval(xs) | ProductTree 复用相同横坐标的乘积树 |
| 插值 | Poly::interpolate(xs,ys) | tree.interpolate(ys)，点必须互异 |
| 集合乘法 | Sets::subset(a,b) | SetFPS 通过乘号表示不交并 |
| 统计禁位命中 | Structures::hits(board,k) | RookBoard 一次生成所有命中数，之后按 k 常数查询 |
| 杨表与钩长 | Classic::tableaux(shape) | YoungDiagram 复用列高与钩长乘积的逆 |

~~~cpp
#include "fps.hpp"
#include "sets.hpp"
#include "rook.hpp"
#include "young.hpp"
using namespace cp;

int main() {
    Poly f{1,2,3}, xs{0,1,2};
    ProductTree<> tree(xs);
    assert(f.eval(2) == 17 && tree.interpolate(f.eval(xs)) == f);

    SetFPS<> a(2); a[1] = 2; a[2] = 3; a[3] = 5;
    assert((a*a)[3] == 12 && a.exp()[3] == 11);
    assert(a.partitions()[2] == 6);
    RookBoard<> board({3,2,4});
    assert(board.hits() == 1 && board.hits(1) == 3);
    YoungDiagram<> shape({3,2});
    assert(shape.hook(0,0) == 4 && shape.tableaux() == 5);
}
~~~

- FPS 用普通次数索引，构造 SetFPS 时传入集合大小 k，元素个数为 2ᵏ。已有系数向量用 from_coeffs，取出系数用 coeffs。SetFPS 的乘号采用紧凑子集卷积，允许重叠时显式选 Sets 的 OR 卷积。
- a.compose(f) 表示把集合级数 a 代入普通多项式 f。a.partitions() 统计全集按非空无序块数的划分权重，要求 a[0]=0，无需阶乘逆元。inv 要求空集项可逆，exp 与 log 分别要求空集项为 0 和 1。
- Evaluation 仍支持复用点集、等比点列和基底转换，旧 basis 调用保留。新代码可以用 to_falling 和 to_ordinary 表达方向。直接包含 classic.hpp 或 structures.hpp 也保留原来的杨表与车多项式接口。

### 选用模板

- 钦定计数还原恰好数用 Sequences 的 upper_inverse，反方向用 upper_transform。下三角变换用 binomial_transform 和 binomial_inverse。原 binomial 接口保留。
- NTT 的单位根缓存按线程和模数保留，长度 L 的根表约占 4L 字节。FPS 的 mul_pre(b,n) 只保留乘积前 n 项。Sets 的 subset 默认使用紧凑表，subset_compact 保留为兼容入口。
- Counting 的 ranges_auto 在素数模下按容量与目标估计代价。若两个维度都很大，先估算内存。合数模且缺口小时可以直接用 DP 的 ranges。
- Coefficients 的 diagonal 逐格提取有理函数的有限对角线，good 处理 U=xφ(V)、V=yψ(U) 这一类二元系统。Structures 的 cluster 处理单个非空模式。

### 集合反演如何选方向

先把目标 S 固定，写出放松后哪些精确状态 T 会被计入。下表的函数均原地修改数组。

| 放松后的条件 | 汇总精确计数 | 还原精确计数 |
| --- | --- | --- |
| 团队技能并集 T ⊆ S | subset_zeta | subset_mobius |
| 团队技能交集 T ⊇ S | superset_zeta | superset_mobius |

[并集案例](https://darrenhp.github.io/algo-cp/comb/#model-20) 中，先对个人技能频次做子集和，得到候选人数 c。将每项替换为 2ᶜ−1 后才是非空团队的累计数，再做子集反演。换成恰好选两人时，只需把中间一步换成 C(c,2)。

### 组合数的两种约定

普通组合数在非法状态返回零，例如 mint::C(-3,4) 为 0。广义组合数 mint::generalized(-3,4) 为 15。若要求 (1+x) 的任意域元素次幂的前 n 项，使用 mint::binomial_series(alpha,n)，要求 n 不大于素数模数。上界很大时优先考虑 C_large 和 Counting<>::ranges_large，后者的输入是扣除下界后的总量与各盒子容量。

### 大范围积性计数

Min25 的构造参数是上界 N。若素数权值 f(p)=a+bp，使用 sum(a,b,回调)，回调按 p、e、q=pᵉ 三个参数返回 f(q)。例如统计满足 ab≤N 且 gcd(a,b)=1 的正整数有序对，每个质因子的全部幂次必须交给同一侧，故每个素数幂都贡献两种选择。

~~~cpp
#include "min25.hpp"
int main() {
    cp::Min25<> s(10);
    auto coprime = s.sum(2,0,[](long long,int,long long){ return 2; });
    assert(coprime == 23);
    assert(s.divisors() == 27);
}
~~~

更一般的 f(p) 需要先得到所有整除商处的素数权值前缀和，再传给 extend。可对前缀和容易计算的完全积性函数分别调用 sieve 后线性组合。时间与内存受 N 的大小和权值计算成本限制。

## 维护与发布

需要 Node.js 24、npm、Python 3 和 GCC 或 Clang。

```sh
npm ci
npm run build
npm test
python3 -m http.server 8000 --directory dist
```

- C++ 模板和案例使用紧凑写法，单个短判断、单层短循环可写在一行。嵌套循环每层独占一行，互斥分支分行写，涉及多步状态更新时展开循环体。vector、map 等容器的声明和简短初始化也放在同一行。循环开头只做筛选时可写成 `for (...) if(条件) { ... }`。若跳过前还有状态更新，保留原有执行顺序。
- 修改 [include](../../include/comb/) 和 [基础文章](web/topics.txt)、[扩展文章](web/extended.txt)，运行构建同步 snippets、tests/examples.cpp 和 dist。提交前检查生成文件。
- 建模案例、组合数变形和题单分别维护在 web/models.txt、web/identities.txt、web/problems.txt，关联算法时使用文章锚点。变式见 web/thinking.txt，程序与输入输出见 examples/cases.json 和对应 .cpp，使用从零开始的案例编号。构建会校验引用与案例完整性。
- web/api.txt 记录各模块的核心参数与返回值。web/paths.txt 每行按建议学习顺序列出文章锚点。构建时将正文和源码拆到 dist/modules，需通过 HTTP 预览。
- web/decisions.txt 每行依次为题面类别、识别信号、朴素方案、选型理由、反例、相关锚点和案例编号。构建检查每篇教程均有可达分支。
- 每篇讲解一行，以竖线分隔，字段依次为锚点、模块、标题、参考分、复杂度、问题、思路、公式、推导、限制、断言表达式、样例解释、搜索关键词。以 # 开头的行划分主题。
- 测试包括各头文件独立编译、讲解示例运行、随机对拍和恒等式检查。tests/cases.py 会编译站点实际提供下载的程序并核对样例。所有文章的示例还会分别仅含对应独立头文件进行编译运行。官方测试数据的运行方式见 [verify](verify/)。
- 在本地运行 `bash scripts/publish.sh` 会重新构建、测试并将静态产物推送到 origin 的 gh-pages 分支。GitHub Pages 的发布源为该分支根目录。脚本使用当前工作区内容，不修改 main 分支。

接口组织参考 [hitonanode/cplib-cpp](https://hitonanode.github.io/cplib-cpp/)，专题参考 [maspypy/library](https://maspypy.github.io/library/)。页面使用 KaTeX、highlight.js 与 Lucide。

## 浏览器回归

已安装 Playwright 及 Chromium 的环境中，启动上述本地服务后执行 `node tests/website.cjs`。如果 Playwright 是全局安装的，可用 `NODE_PATH=$(npm root -g) node tests/website.cjs`。也可以追加待测站点 URL。检查包含手机布局、题单筛选、公式检索、模板剪贴板、分配实验和反演实验的全部参数组合。

## 复测幂级数与集合卷积

用同一个 benchmarks/series.cpp 对不同版本的 include 目录编译。第一个参数 k 指定 2ᵏ 项，建议从 17 开始。每个操作在独立进程中先预热一次，输出随后五次计时的中位数和结果校验值。校验值用于快速发现差异，正确性另由 tests/series_paths.cpp 的逐项对拍检查。

    c++ -O2 -DNDEBUG -std=c++23 -Iinclude benchmarks/series.cpp -o /tmp/comb-series
    for op in mul exp sqrt sparse-exp sparse-sqrt subset set-exp set-log; do
        /tmp/comb-series 17 "$op"
    done

## 复测多项式辗转相除

使用相邻的 Fibonacci 多项式，除法每轮恰好降一次。程序校验首一 GCD 及 Bézout 等式，预热后对三次运行取中位数。传入参数为较大多项式的次数。

    c++ -O2 -DNDEBUG -std=c++23 -Iinclude benchmarks/euclid.cpp -o /tmp/cp-euclid
    /tmp/cp-euclid 16384

## 复测在线卷积、复合与幂投影

使用同一随机种子，预热后取三次计时的中位数。各操作在独立进程中执行，可用系统计时工具额外记录峰值内存。

    c++ -O2 -DNDEBUG -std=c++23 -Iinclude benchmarks/streams.cpp -o /tmp/cp-streams
    for op in online compose project; do
        /tmp/cp-streams 15 "$op"
    done

## 复测有理式取系数与 Newton 求逆

固定 4096 阶分母，查询约第 10¹² 项。求逆取 131072 项。每组预热一次，输出随后五次的中位耗时与校验值。

    c++ -O2 -DNDEBUG -std=c++23 -Iinclude benchmarks/rational.cpp -o /tmp/cp-rational
    /tmp/cp-rational
