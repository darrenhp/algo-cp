import { renderCodeBlock } from "./utils.js";
import { DIAGRAMS } from "./diagrams.js";

export const ICG_CHAPTERS = [
  {
    id: "overview",
    num: "00",
    title: "博弈论谱系与进阶路线",
    badge: "导论 · 全景地图",
    summary: "从经典 ICG 到 Nimber 域、超现实数、二分图最大流与有环图逆推（猫鼠追逐）的中高阶算法竞赛博弈体系。",
    keywords: ["OI Wiki", "hitonanode", "maspypy", "Ferguson", "Conway", "杜瑜皓", "谱系"],
    html: () => `
      <div class="chapter-meta">
        <span class="badge level-adv">中高阶路线</span>
        <span class="badge">OI Wiki · Codeforces · maspypy · hitonanode</span>
      </div>
      <h1 id="main-heading" tabindex="-1">算法竞赛中的博弈论：中高阶全景图谱</h1>
      <p>
        在信息学竞赛（OI / ICPC / AtCoder / Codeforces）中，博弈论问题远不止“背结论的 Bash / Nim”。真正决定高分段区分度的，是对<strong>代数结构</strong>（如 $\\mathbb{F}_{2^{64}}$ Nim 积域、二进有理数与超现实数）、<strong>图论对偶</strong>（二分图匹配必经点、最大流残余网络、有向图逆推与平局环收敛）以及<strong>组合构造</strong>（Colon / Fusion 缩环原则、Strategy Stealing）的深刻把握。
      </p>

      <div class="callout theorem">
        <div class="callout-title">体系参考来源与文献谱系</div>
        <ul>
          <li><strong>OI Wiki &amp; 洛谷高阶专栏</strong>：公平组合游戏、SG 函数、阶梯 Nim、Anti-Nim (SJ 定理)、树上删边博弈。</li>
          <li><strong>maspypy/library</strong>：<code>game/graph_game.hpp</code>（一般有向图逆推与最优步数）、<code>game/graph_path_game.hpp</code>（多重访问二分图路径博弈）、<code>game/solve_partizan_game.hpp</code>（$a + *b$ 不平等博弈求解器）、<code>nt/nimber/</code>（$64$-bit Nimber 域、离散对数、二次方程）。</li>
          <li><strong>hitonanode/cplib-cpp</strong>：<code>number/nimber.hpp</code>（$8$-bit 拆分 $O(1)$ Nim 积）、<code>number/dyadic_rational.hpp</code>（二进有理数与最简超现实数 $\\{l \\mid r\\}$）。</li>
          <li><strong>经典教材与集训队论文</strong>：Conway《On Numbers and Games》、Berlekamp-Conway-Guy《Winning Ways》、Thomas S. Ferguson《Game Theory》（Part I–IV）、杜瑜皓《OI 中的超现实数和不平等博弈问题》。</li>
        </ul>
      </div>

      <h2>核心专题速览</h2>
      ${DIAGRAMS.overviewTaxonomy()}
      <div class="topic-grid">
        <article class="topic-card">
          <h3>1. SG 代数与进阶 ICG</h3>
          <p>阶梯 Nim 及其树上推广、Anti-Nim (SJ 定理)、Take-and-Break 分裂模型（HNOI2007）、策略窃取与偏序集 Chomp!。</p>
          <a class="card-action" href="#sg-algebra">进入专题 →</a>
        </article>
        <article class="topic-card">
          <h3>2. Wythoff / Beatty / Fibonacci</h3>
          <p>Zeckendorf 唯一分解与 Fibonacci Nim、Rayleigh 定理与 Beatty 互补划分、$k$-Wythoff 推广与构造。</p>
          <a class="card-action" href="#classic-models">进入专题 →</a>
        </article>
        <article class="topic-card">
          <h3>3. 二分图与多重路径博弈</h3>
          <p>经典二分图博弈充要条件（最大匹配必经点）与 <code>maspypy::graph_path_game</code> 多重容量最大流残余网络模型。</p>
          <a class="card-action" href="#bipartite-path">进入专题 →</a>
        </article>
        <article class="topic-card">
          <h3>4. 翻硬币与 Nimber 域 $\\mathbb{F}_{2^{64}}$</h3>
          <p>Tartan 定理与 Turning Corners、费马 $2$-幂 $F_n = 2^{2^n}$ 性质、$O(1)$ Nim 积、Nimber 离散对数与 $x^2+x=a$。</p>
          <a class="card-action" href="#nimber-field">进入专题 →</a>
        </article>
        <article class="topic-card">
          <h3>5. Green Hackenbush 缩环</h3>
          <p>Colon 原则（树上删边）与 <strong>Fusion 原则</strong>（一般有向/无向含环图用 Tarjan 边双缩点化简）。</p>
          <a class="card-action" href="#green-hackenbush">进入专题 →</a>
        </article>
        <article class="topic-card">
          <h3>6. 超现实数与不平等博弈</h3>
          <p>Conway $\\{G^L \\mid G^R\\}$、Simplicity Rule、<code>DyadicRational</code>、<code>NumberAndStar</code>、Switches 温度与 $\\omega$ 序数。</p>
          <a class="card-action" href="#surreal-partizan">进入专题 →</a>
        </article>
        <article class="topic-card">
          <h3>7. 专题：猫鼠追逐与有环图</h3>
          <p>状态乘积图 $(m,c,t)$、三色逆推与平局环收敛、胜者最短/败者最长步数、带权 Min-Max Dijkstra 与 Cops &amp; Robbers。</p>
          <a class="card-action" href="#cat-and-mouse">进入专题 →</a>
        </article>
        <article class="topic-card">
          <h3>8. 零和矩阵与非零和博弈</h3>
          <p>Von Neumann Minimax 与对偶单纯形法、有环随机期望消元、Kuhn 树非零和及去博弈化构造。</p>
          <a class="card-action" href="#zero-sum-lp">进入专题 →</a>
        </article>
        <article class="topic-card">
          <h3>9. Moore Nimₖ、Welter 与点格棋</h3>
          <p>一次动 k 堆的 (k+1) 进制平衡、跳子配对定理、Double-Cross 控制权与一般 Misère。</p>
          <a class="card-action" href="#moore-welter-misere">进入专题 →</a>
        </article>
        <article class="topic-card">
          <h3>10. Nimber 对数、FWT 计数与构造</h3>
          <p>Pohlig–Hellman 离散对数、SG 周期探测、FWT 方案计数，以及对称模仿/自适应交互对抗。</p>
          <a class="card-action" href="#algebraic-counting">进入专题 →</a>
        </article>
        <article class="topic-card">
          <h3>21. 交互式博弈实验室 (Lab 1–6)</h3>
          <p>猫鼠逆推、Nimber F₂₆₄、Hackenbush 交互树、Moore Nimₖ、Nash/Core 计算器与人机最优 AI 对弈。</p>
          <a class="card-action" href="#interactive-lab">打开实验室 →</a>
        </article>
        <article class="topic-card">
          <h3>13–14. 热图冷却 · 原子权 · Smith 有环与商结构</h3>
          <p>Partizan 正则化简、Thermostrat、Heating/Cooling、All-Small 原子权；Octal 算术周期、Smith $\\infty(S)$ 与 Nimstring。</p>
          <a class="card-action" href="#thermography-canonical">进入完全体 CGT →</a>
        </article>
        <article class="topic-card">
          <h3>15–16. Ferguson 完全体与 <em>Winning Ways</em> 谜题</h3>
          <p>原对偶策略 $(p^*,q^*)$、Kuhn 行为策略、Shapley 随机收缩；Nash 支持集枚举、Core / Shapley / Nucleolus、Shannon 双树与 Pagoda。</p>
          <a class="card-action" href="#ferguson-zero-sum-complete">进入完全体矩阵/联盟 →</a>
        </article>
        <article class="topic-card">
          <h3>17. CF / AtCoder / 洛谷实战大满贯</h3>
          <p>Every-SG、CF455B、01-Trie 全局异或 MEX、AGC048D、P3210 消峰、P4363 轮廓线、Mousetrap 堵边与 P2490 数位 DP。</p>
          <a class="card-action" href="#cp-contest-advanced">进入竞赛专题 →</a>
        </article>
        <article class="topic-card">
          <h3>18–19. 序列 LP · Lemke–Howson · 混合博弈全书</h3>
          <p>Sequence Form 序列型 LP、Everett 无贴现递归、连续扑克、BRG Hackenbush、过热算子、Col/Snort、Tartan 翻币与 Sidling。</p>
          <a class="card-action" href="#sequence-lemke-everett">进入终极 DLC →</a>
        </article>
        <article class="topic-card">
          <h3>20 · 21. DP 套博弈 · 万级树 Hackenbush · 超限括号串</h3>
          <p>博弈状态自动机、Maker–Breaker 势能、<code>DyadicSparseVal</code> 万级蓝红树归并、<code>u(v)w</code> 三阶超限值、Cutcake 与纸带双格 Col。</p>
          <a class="card-action" href="#du-surreal-trees-cutcake">进入 21 章扩展 →</a>
        </article>
        <article class="topic-card">
          <h3>22–23. 决斗 / 相关均衡 / 谎言 / 多警察追逃收官</h3>
          <p>Ferguson 有声静默决斗、Blotto、CE 相关均衡、议价与 Penney 领数；补图 DAG 线性 SG、CF1149E、GDOI2022、Spencer 谎言二分与 k-Cops。</p>
          <a class="card-action" href="#cp-omnibus-complement-ulam">进入 Omnibus 终章 →</a>
        </article>
        <article class="topic-card">
          <h3>24. ONAG 复合微小数 · WW3 · Ferguson 终局</h3>
          <p>Steinhaus Remoteness / Suspense、Tiny +_x 非阿基米德序；Mock Turtles、Acrostic Twins、Fox &amp; Geese、Magic 15、Lewthwaite、TU/NTU λ-Transfer 与 All-In 扑克终局。</p>
          <a class="card-action" href="#onag-ww-ferguson-epilogue">阅读补遗终章 →</a>
        </article>
        <article class="topic-card">
          <h3>25 · 26 · 27. 7 大交互沙盒 · 79 题全代码 · 28 头文件</h3>
          <p>七个浏览器实时交互实验室（含 Penney / Ulam / k-Cops）、79/79 全覆盖源码弹窗真题矩阵，以及全部 28 个 C++20 模板文件与 zip 下载。</p>
          <a class="card-action" href="#problem-index">浏览真题与模板 →</a>
        </article>
      </div>

      <h2>博弈问题分类决策树（完全体全景速查）</h2>
      <table>
        <caption>表 0.1：按游戏规则特征快速定位算法模型与模板头文件</caption>
        <thead>
          <tr>
            <th scope="col">游戏特征</th>
            <th scope="col">关键不变量 / 工具</th>
            <th scope="col">典型代表 / 模板</th>
          </tr>
        </thead>
        <tbody>
          <tr>
            <td>双人规则对称 + 无环 (DAG) + 正常规则</td>
            <td>Sprague–Grundy 定理：$g(G_1+G_2) = g(G_1) \\oplus g(G_2)$；分裂走 Octal 算术周期</td>
            <td>Nim, HNOI2007, Kayles <code>0.77</code></td>
          </tr>
          <tr>
            <td>双人规则对称 + 反常规则 (Misère)</td>
            <td>独立单堆用 SJ 定理；允许分裂用 Plambeck–Siegel Misère Quotient 商幺半群</td>
            <td>Anti-Nim, <code>misere_loopy_octal.hpp</code></td>
          </tr>
          <tr>
            <td>双人规则对称 + 含环平局多分量求和</td>
            <td>C.A.B. Smith 广义 SG $\\infty(S)$ + 分层核不动点</td>
            <td><code>SmithLoopySG</code></td>
          </tr>
          <tr>
            <td>硬币翻转 / 多维直积（二维矩形翻）</td>
            <td>Tartan 定理 + Nimber 域 $(\\mathbb{F}_{2^{2^n}}, \\oplus, \\otimes)$ + 离散对数</td>
            <td>Turning Corners, HDU 6173, <code>nimber.hpp</code></td>
          </tr>
          <tr>
            <td>无向含环图删边（不与地连通即消失）</td>
            <td>Colon Principle + Fusion Principle (Tarjan BCC 缩奇偶环)</td>
            <td>AGC017 D, <code>green_hackenbush.hpp</code></td>
          </tr>
          <tr>
            <td>棋盘/图上行走不重复（含多重容量）</td>
            <td>二分图最大匹配必经点 / Dinic 残余网络可达性 / Shannon 双生成树</td>
            <td>CCPC 长春 H, <code>graph_path_game.hpp</code>, <code>ShannonSwitchingGame</code></td>
          </tr>
          <tr>
            <td>双人合法操作集不对称（Partizan 热/全小）</td>
            <td>Conway $\\{L \\mid R\\}$ 正则化简、Thermography / Cooling / Heating、All-Small 原子权</td>
            <td>ABC229 H, Domineering, <code>partizan_thermograph.hpp</code></td>
          </tr>
          <tr>
            <td>状态图含环 / 追逐逃逸（存在平局）</td>
            <td>乘积图三色逆推（Retrograde BFS）/ 带权 Min-Max Dijkstra / 树上堵边二分</td>
            <td>LeetCode 913, ABC261 Ex, CEOI2017 Mousetrap</td>
          </tr>
          <tr>
            <td>零和同时矩阵 / 不完全信息扩展树 / 随机转移</td>
            <td>原对偶 Simplex、$2\\times n$ 包络、Kuhn 行为策略、Shapley Bellman 压缩迭代</td>
            <td><code>zero_sum_complete.hpp</code></td>
          </tr>
          <tr>
            <td>一般和 Nash 均衡 / 寡头 / 多人联盟合作</td>
            <td>IESDS、支持集枚举 Nash、Cournot/Stackelberg、Core 核心、Shapley Value、Nucleolus</td>
            <td><code>general_sum_coalitional.hpp</code></td>
          </tr>
          <tr>
            <td>CF / AtCoder / 省选树与区间结构博弈</td>
            <td>Every-SG、<code>01-Trie</code> MEX、P3210 山峰消去、P4363 轮廓线、AGC045A 线性基</td>
            <td><code>cp_advanced_games.hpp</code></td>
          </tr>
          <tr>
            <td>完美回忆扩展树 / 非对称双矩阵 / Everett 递归 / 连续扑克</td>
            <td>Sequence Form LP、Lemke–Howson、对角/三角/群对称特解、$(w,u)$ 正负不动点</td>
            <td><code>sequence_lemke_recursive.hpp</code></td>
          </tr>
          <tr>
            <td>BRG 混合树、过热、Col/Snort、Tartan、有环 Sidling 与军棋追逃</td>
            <td>Berlekamp 串法则、$d$ 维 Nim 积、On/Off Sidling、Sylver、Misère Abacus Welter</td>
            <td><code>loopy_partizan_tartan_hackenbush.hpp</code></td>
          </tr>
          <tr>
            <td>DP 套博弈计数、Maker–Breaker 势能、动态区间 Nim 与深度搜索</td>
            <td>博弈 DFA + 矩阵快速幂、Erdős–Selfridge 势能、<code>SegTreeNim</code>、Pass Nim、Alpha–Beta</td>
            <td><code>cp_ultimate_ext.hpp</code></td>
          </tr>
          <tr>
            <td>$10^5$ 树上红蓝 Hackenbush、$u(v)w$ 超限括号串、Cutcake 与纸带 Col</td>
            <td><code>DyadicSparseVal</code> 惰性平移、三阶 $(\\omega,c,1/\\omega)$ 精算、<code>O(1)</code> Cutcake、周期降阶</td>
            <td><code>surreal_tree_duels_bargaining.hpp</code></td>
          </tr>
          <tr>
            <td>Timing 决斗、Blotto、相关均衡、议价、ESS、投票 DP、Richman 与 Penney</td>
            <td>有声/静默阈值、两阶段 Simplex CE、Nash/Rubinstein、Cholesky ESS、Conway 领数</td>
            <td><code>surreal_tree_duels_bargaining.hpp</code></td>
          </tr>
          <tr>
            <td>补图 DAG、层级 XOR、$\\mathbb{F}_{2^{64}}$ 行列式、Spencer 谎言二分与多警察追逃</td>
            <td><code>ComplementDAGSG</code> $O(N+M)$、<code>CF1149E</code>、<code>GDOI2022</code>、<code>UlamLiarSearcher</code>、<code>k-Cops</code></td>
            <td><code>cp_omnibus_algebra_search.hpp</code></td>
          </tr>
          <tr>
            <td>ONAG 复合和与微小数、WW 卷三硬币棋盘与 Ferguson TU/NTU 终局</td>
            <td><code>Remoteness / Suspense</code>、$+_x$、Mock Turtles、Fox &amp; Geese、Latin 方、$\\lambda$-Transfer</td>
            <td><code>onag_ww_ferguson_epilogue.hpp</code></td>
          </tr>
        </tbody>
      </table>
    `
  },

  {
    id: "sg-algebra",
    num: "01",
    title: "公平组合游戏与 SG 代数进阶",
    badge: "ICG 核心 · SG 定理",
    summary: "超越基础 Nim：阶梯 Nim 的奇偶同构、Anti-Nim SJ 定理严格证明、Take-and-Break 分裂与 Strategy Stealing。",
    keywords: ["SG定理", "mex", "阶梯Nim", "Anti-Nim", "SJ定理", "Take-and-Break", "Lasker", "HNOI2007", "Strategy Stealing", "Chomp"],
    html: () => `
      <div class="chapter-meta">
        <span class="badge level-adv">中高阶 · 必备底座</span>
        <span class="badge">参考：OI Wiki · gameTheory1 · Ferguson Ch.1–4</span>
      </div>
      <h1 id="main-heading" tabindex="-1">公平组合游戏（ICG）与 SG 代数进阶</h1>
      <p>
        对于任意有限有向无环图（DAG）上的公平组合游戏，定义状态 $x$ 的 Sprague–Grundy 值为
        $$g(x) = \\operatorname{mex}\\{g(y) \\mid y \\in F(x)\\}$$
        其中 $F(x)$ 为 $x$ 的一步后继状态集合。正常规则（Normal Play，无路可走者负）下，$x$ 为 $\\mathscr{P}$ 态当且仅当 $g(x)=0$。
      </p>

      <h2>1.1 Sprague–Grundy 定理的代数视角</h2>
      <p>
        把每个单游戏等价成一颗石子数为 $g(x)$ 的 Nim 堆后，游戏的<strong>析取和（Disjunctive Sum）</strong> $G = G_1 + G_2 + \\dots + G_n$ 满足
        $$g(x_1,\\dots,x_n) = \\bigoplus_{i=1}^n g_i(x_i)$$
        在集合运算层面，这本质上等价于：所有终局 $\\mathscr{P}$ 态构成集合上关于 $\\oplus$ 的<strong>核（Kernel）</strong>——任何 $g(x) > 0$ 的状态取最高二进制位 $k$ 对应的堆 $x_i$，必存在后继 $x_i' \\in F(x_i)$ 使得 $g_i(x_i') = g_i(x_i) \\oplus g(x) &lt; g_i(x_i)$；而任意移动都会改变某一个分量的 $g_i$，从而破坏 $\\bigoplus g_i = 0$。
      </p>

      <h2>1.2 阶梯 Nim 及其树/DAG 推广（Staircase Nim）</h2>
      <div class="callout theorem">
        <div class="callout-title">定理（Staircase Nim 与树上阶梯博弈）</div>
        <p>
          设有一棵以 $0$ 为根的有根树（链即为经典阶梯），节点 $u$ 上有 $a_u$ 颗石子。每次玩家可以选择一个非根节点 $u$ 并将 $k \\ge 1$ 颗石子移动到其父节点 $fa(u)$。
          记 $d(u)$ 为 $u$ 到根的距离（深度）。则该游戏<strong>等价于仅取所有奇数深度节点上的石子做 Nim</strong>：
          $$\\mathscr{P}\\text{-state} \\iff \\bigoplus_{d(u) \\equiv 1 \\pmod 2} a_u = 0$$
        </p>
      </div>
      <p>
        <strong>核心直觉（配对模仿策略）</strong>：若对手移动偶数层石子到奇数层，则胜者立刻把同一批石子再向下移动一层到偶数层（因为总能移向根方向，直到入根 $0$），使所有奇数层石子分布保持完全不变。因此偶数层成为“透明缓冲区”。
      </p>
      ${DIAGRAMS.staircaseAndChomp()}
      <p>
        <strong>高阶变体（倍增跳跃 / 取 $k$ 个单位）</strong>：若从 $i$ 移动到 $i-1$ 时每次最多移动 $c$ 个，只需将每堆奇数层石子对 $(c+1)$ 取模即可；若可以在 DAG 上移向任意后继，需用拓扑序先做基础 SG，再看是否构成“石子数量不减反降的配对”。典型例题：<strong>[HNOI2007] 分裂游戏</strong>、<strong>POJ 1704 Georgia and Bob</strong>（差分构造阶梯）、<strong>CF1458C / 树上移石子</strong>。
      </p>

      <h2>1.3 Take-and-Break 与分裂游戏</h2>
      <p>
        当一步操作允许“把一个状态分裂为多个独立子游戏之和”（如 Lasker's Nim 允许将堆 $n$ 拆成 $(a, b)$，且 $a+b=n, a,b \\ge 1$），后继状态不再是单一节点而是子游戏的和，因此转移公式变为：
        $$g(n) = \\operatorname{mex}\\Big( \\{g(n') \\mid n' \\in \\text{take}(n)\\} \\cup \\{g(a) \\oplus g(b) \\mid (a,b) \\in \\text{split}(n)\\} \\Big)$$
      </p>
      <ul>
        <li><strong>Lasker's Nim</strong>：可取走任意个，或分裂为两非空堆。打表可得周期为 $4$ 的规律：$g(4k+1)=4k+1,\\ g(4k+2)=4k+2,\\ g(4k+3)=4k+4,\\ g(4k+4)=4k+3$（仅对 $k \\ge 0$ 错位）。</li>
        <li><strong>[HNOI2007] 分裂游戏</strong>：瓶子 $i$ 中取 $1$ 粒并在 $j,k\\ (i &lt; j \\le k)$ 各放 $1$ 粒。因为每个豆子彼此独立，把第 $i$ 个瓶子中的一颗豆子视为独立子游戏 $G_i$，操作等价于 $G_i \\to G_j + G_k$，故 $sg(i) = \\operatorname{mex}_{i &lt; j \\le k}\\{sg(j) \\oplus sg(k)\\}$。</li>
      </ul>

      <h2>1.4 反常博弈（Misère Play）与 SJ 定理</h2>
      <p>
        在 Misère 规则下，<strong>最后无法操作者胜</strong>。由于 $\\mathscr{P}/\\mathscr{N}$ 终态反转，SG 定理一般不再直接成立（例如单堆 $1$ 在正常和反常下均为某种单值，但多个游戏组合时不能直接异或）。然而对于“每个后继状态全在单堆内部”的普通组合游戏，<strong>SJ 定理（Sha / Jia, 2007 论文总结）</strong>给出了完整的充要条件：
      </p>
      <div class="callout insight">
        <div class="callout-title">SJ 定理（Anti-SG 必胜充要条件）</div>
        <p>
          对于任意反常组合游戏（各个独立子游戏 $G_i$ 的 SG 值为 $g_i$，且任意单步仅作用于某个 $G_i$）：先手必胜当且仅当满足以下两条之一：
        </p>
        <ol>
          <li>所有子游戏的 $g_i \\le 1$，且 $g_i = 1$ 的子游戏个数为<strong>偶数</strong>（即 $\\bigoplus g_i = 0$ 且全 $\\le 1$）；</li>
          <li>至少存在一个子游戏满足 $g_i &gt; 1$，且总异或和 $\\bigoplus_{i=1}^n g_i \\neq 0$。</li>
        </ol>
      </div>
      <p>
        <strong>注意陷阱</strong>：一旦某个子游戏允许<strong>分裂</strong>（如 Multi-SG，一步产生两个子游戏），SJ 定理的“孤立性”假设可能被打破，通常需要专门处理边界（如 HDU 2509 苹果段需区分是否允许拆成全 $1$，或计算 Ferguson 的 Misère Quotient）。
      </p>

      <h2>1.5 Strategy Stealing（策略窃取）与偏序集 Chomp!</h2>
      <p>
        在 $n \\times m$ 矩形饼干游戏 <strong>Chomp!</strong> 中，$(1,1)$ 有毒，吃掉 $(x,y)$ 会连带吃掉所有 $i \\ge x, j \\ge y$。当 $(n,m) \\neq (1,1)$ 时<strong>先手必胜</strong>，其存在性证明极其优雅（非构造性）：
      </p>
      <p>
        假设先手必败，那么考虑先手第一步吃掉最右下角 $(n,m)$ 仅一步，后手必有必胜回应 $(x_0, y_0)$。但吃掉 $(x_0, y_0)$ 后留下的盘面，与先手直接开局吃掉 $(x_0, y_0)$ 留下的盘面<strong>完全相同</strong>！于是先手可以直接“窃取”这个 $(x_0, y_0)$ 作为第一步，矛盾！该论证可推广到任意含唯一最大元且存在最小元的有限偏序集 $(S, \\le)$。
      </p>

      ${renderCodeBlock("cpp/take_break_sg.hpp (ACL / hitonanode style)", `
#pragma once
#include <algorithm>
#include <vector>

namespace cpgame {

// Compute SG values for general 1-pile Take-and-Break games (e.g. Lasker's Nim / Grundy's Game)
// split_rule(n) returns pairs (a, b) reachable in one split; take_rule(n) returns single heaps.
template <class TakeRule, class SplitRule>
std::vector<int> compute_take_break_sg(int max_n, TakeRule take_rule, SplitRule split_rule) {
    std::vector<int> sg(max_n + 1, 0);
    std::vector<int> seen(max_n * 2 + 16, -1);
    for (int n = 1; n <= max_n; ++n) {
        for (int nxt : take_rule(n)) {
            if (sg[nxt] < static_cast<int>(seen.size())) seen[sg[nxt]] = n;
        }
        for (auto [a, b] : split_rule(n)) {
            int x = sg[a] ^ sg[b];
            if (x < static_cast<int>(seen.size())) seen[x] = n;
        }
        int mex = 0;
        while (mex < static_cast<int>(seen.size()) && seen[mex] == n) ++mex;
        sg[n] = mex;
    }
    return sg;
}

// SJ Theorem for Anti-ICG (Misere Play on independent subgames with SG values g)
inline bool anti_icg_first_wins(const std::vector<int> &g) {
    int xor_sum = 0;
    bool has_gt1 = false;
    for (int v : g) {
        xor_sum ^= v;
        if (v > 1) has_gt1 = true;
    }
    return has_gt1 ? (xor_sum != 0) : (xor_sum == 0);
}

} // namespace cpgame
      `)}
    `
  },

  {
    id: "classic-models",
    num: "02",
    title: "Wythoff、Beatty 序列与 Fibonacci Nim",
    badge: "数论博弈 · 黄金分割",
    summary: "Zeckendorf 唯一表示下的动态限制博弈、Rayleigh 定理与 Beatty 互补序列对 Wythoff P-态的刻画，以及 k-Wythoff 推广。",
    keywords: ["Wythoff", "Beatty", "Rayleigh", "Fibonacci Nim", "Zeckendorf", "k-Wythoff", "黄金分割"],
    html: () => `
      <div class="chapter-meta">
        <span class="badge level-adv">数论与构造博弈</span>
        <span class="badge">参考：gameTheory2 · Ferguson Ch.2</span>
      </div>
      <h1 id="main-heading" tabindex="-1">Wythoff、Beatty 序列与 Fibonacci Nim</h1>

      <h2>2.1 Fibonacci Nim 与 Zeckendorf 定理</h2>
      <p>
        初始有 $n$ 颗石子，先手第一次可取 $1 \\dots n-1$ 颗，之后每次可取 $1 \\dots 2 \\cdot \\text{last}$ 颗，无法取者负。
      </p>
      <div class="callout theorem">
        <div class="callout-title">Zeckendorf 定理与 Fibonacci Nim 结论</div>
        <p>
          任一正整数 $n$ 可唯一表示为若干<strong>不相邻</strong>的 Fibonacci 数之和（$F_1=1, F_2=2, F_k = F_{k-1}+F_{k-2}$）：
          $$n = F_{i_1} + F_{i_2} + \\dots + F_{i_k} \\quad (i_1 &gt; i_2 + 1 &gt; \\dots)$$
          <strong>定理（Whinihan, 1963）</strong>：先手必败当且仅当 $n$ 本身是 Fibonacci 数；若 $n$ 非 Fibonacci 数，先手第一步取最小项 $F_{i_k}$ 即可必胜。
        </p>
      </div>
      <p>
        <strong>证明关键</strong>：若取走 $F_{i_k}$，下一次对手最多取 $2 F_{i_k}$。由于不相邻性，$i_{k-1} \\ge i_k + 2$，而 $F_{i_k+2} = F_{i_k+1} + F_{i_k} &gt; 2 F_{i_k}$。所以对手无法一次拿光下一项 $F_{i_{k-1}}$！而且不论对手从 $F_{i_{k-1}}$ 中取多少（记为 $y$），剩余部分 $F_{i_{k-1}} - y$ 仍能被先手在相同规则下继续消耗直至率先清空该段，从而把整个博弈按“最小 Fibonacci 块”逐段收割。
      </p>

      <h2>2.2 Wythoff 博弈与 Beatty 互补划分</h2>
      <p>
        两堆石子 $(a, b)$，每次可从一堆取任意正整数颗，或从两堆同时取<strong>相同</strong>正整数颗。设对称化的 $\\mathscr{P}$ 态按 $a_k \\le b_k$ 排序为 $(a_0,b_0)=(0,0),(1,2),(3,5),(4,7),(6,10),\\dots$：
        $$a_k = \\operatorname{mex}\\{a_i, b_i \\mid i &lt; k\\}, \\qquad b_k = a_k + k$$
      </p>
      <div class="callout theorem">
        <div class="callout-title">Rayleigh 定理（Beatty 序列互补定理）</div>
        <p>
          设正无理数 $\\alpha, \\beta &gt; 1$ 满足 $\\frac{1}{\\alpha} + \\frac{1}{\\beta} = 1$，定义 Beatty 序列 $B_\\alpha = \\{\\lfloor k\\alpha \\rfloor \\mid k \\ge 1\\}$ 与 $B_\\beta = \\{\\lfloor k\\beta \\rfloor \\mid k \\ge 1\\}$。则 $B_\\alpha$ 与 $B_\\beta$ 构成正整数集 $\\mathbb{Z}^+$ 的一个<strong>不重不漏划分</strong>。
        </p>
      </div>
      <p>
        取 $\\alpha = \\phi = \\frac{1+\\sqrt{5}}{2}$ 与 $\\beta = \\phi^2 = \\phi + 1$，因 $\\frac{1}{\\phi} + \\frac{1}{\\phi^2} = 1$ 且 $\\lfloor k\\phi^2 \\rfloor - \\lfloor k\\phi \\rfloor = k$，由数学归纳法即证 $(a_k, b_k) = (\\lfloor k\\phi \\rfloor, \\lfloor k\\phi^2 \\rfloor)$！
      </p>
      ${DIAGRAMS.wythoffAndFib()}
      <p>
        <strong>精度提醒（竞赛防坑）</strong>：当 $n \\le 10^{18}$ 时，<code>double</code>（53 bit 尾数）求 $\\lfloor k\\phi \\rfloor$ 会出现浮点精度误差！工程上应使用 <code>long double</code>（或 <code>__int128</code> 配合精确有理逼近 / <code>sqrtl</code> 并检查相邻 $k\\pm 1$）。
      </p>

      <h2>2.3 进阶推广：$k$-Wythoff 博弈</h2>
      <p>
        若允许从两堆分别取 $x, y$ 个且满足 $|x - y| &lt; k$（即允许两堆取石子数之差不超过 $k-1$；原版 Wythoff 为 $k=1$），此时 $\\mathscr{P}$ 态满足 $b_m = a_m + k \\cdot m$，依然对应一对满足 $\\frac{1}{\\alpha} + \\frac{1}{\\beta} = 1$ 且 $\\beta - \\alpha = k$ 的无理数 Beatty 序列：
        $$\\alpha = \\frac{2 - k + \\sqrt{k^2 + 4}}{2}, \\qquad \\beta = \\alpha + k$$
        特别注意：$k \\ge 2$ 时需要解 $\\frac{1}{\\alpha} + \\frac{1}{\\alpha+k} = 1 \\implies \\alpha^2 + (k-2)\\alpha - k = 0$。
      </p>

      ${renderCodeBlock("cpp/wythoff_fibonacci.hpp (ACL / hitonanode style)", `
#pragma once
#include <cmath>
#include <cstdint>
#include <utility>

namespace cpgame {

// Precision-safe Wythoff P-state check for 64-bit integers.
// Checks (min(a,b), max(a,b)) == (floor(k * phi), floor(k * phi^2)) where k = |a - b|.
inline bool is_wythoff_losing(long long a, long long b) {
    if (a > b) std::swap(a, b);
    long long k = b - a;
    // Exact check using continued fraction / high-precision long double + local neighborhood
    static const long double PHI = (1.0L + std::sqrt(5.0L)) / 2.0L;
    long long expected_a = static_cast<long long>(PHI * static_cast<long double>(k));
    // Guard against 1-ULP rounding near boundaries for 10^18 inputs
    for (long long dk = -1; dk <= 1; ++dk) {
        if (expected_a + dk == a) {
            // Verify: a < k * phi < a + 1  <=>  (2a - k)^2 < 5 k^2 < (2a + 2 - k)^2
            __int128 lhs = static_cast<__int128>(2) * a - k;
            __int128 rhs = static_cast<__int128>(2) * a + 2 - k;
            __int128 five_k2 = static_cast<__int128>(5) * k * k;
            if ((lhs < 0 || lhs * lhs < five_k2) && rhs > 0 && five_k2 < rhs * rhs) {
                return true;
            }
        }
    }
    return false;
}

// k-Wythoff: simultaneous removal allowed when |dx - dy| < K
inline bool is_k_wythoff_losing(long long a, long long b, long long K) {
    if (a > b) std::swap(a, b);
    if ((b - a) % K != 0) return false;
    long long m = (b - a) / K;
    long double alpha = (2.0L - K + std::sqrt(static_cast<long double>(K) * K + 4.0L)) * 0.5L;
    long long expected_a = static_cast<long long>(alpha * static_cast<long double>(m));
    return expected_a == a;
}

// Fibonacci Nim: returns smallest winning first move, or 0 if losing (n is Fibonacci)
inline long long fibonacci_nim_winning_move(long long n) {
    long long f1 = 1, f2 = 2;
    while (f2 <= n) {
        long long nxt = f1 + f2;
        f1 = f2;
        f2 = nxt;
    }
    long long last_taken = 0;
    long long orig = n;
    while (n > 0) {
        if (f1 <= n) {
            n -= f1;
            last_taken = f1;
        }
        long long prev = f2 - f1;
        f2 = f1;
        f1 = prev;
    }
    return (last_taken == orig) ? 0 : last_taken;
}

} // namespace cpgame
      `)}
    `
  },

  {
    id: "bipartite-path",
    num: "03",
    title: "二分图博弈与多重路径博弈",
    badge: "图匹配 · 最大流残余网络",
    summary: "经典二分图不能重走博弈的最大匹配必经点定理，以及 maspypy 的多重访问容量（Graph Path Game）最大流建模。",
    keywords: ["二分图博弈", "最大匹配", "König", "残余网络", "maspypy", "graph_path_game", "CCPC长春"],
    html: () => `
      <div class="chapter-meta">
        <span class="badge level-adv">图论 × 博弈论核心交汇</span>
        <span class="badge">参考：maspypy::graph_path_game · gameTheory2</span>
      </div>
      <h1 id="main-heading" tabindex="-1">二分图博弈与多重路径博弈（Graph Path Game）</h1>

      <h2>3.1 经典二分图博弈（每点限访问一次）</h2>
      <p>
        给定二分图 $G=(V,E)$ 与起始点 $s$。Alice 与 Bob 轮流把棋子沿着边移动到<strong>尚未访问过</strong>的相邻节点，无法移动者负。
      </p>
      <div class="callout theorem">
        <div class="callout-title">定理（二分图最大匹配必经点准则）</div>
        <p>
          先手必胜 $\\iff$ <strong>起点 $s$ 包含在 $G$ 的每一个最大匹配中</strong>（即删去 $s$ 后，最大匹配数严格减 $1$：$\\nu(G \\setminus \\{s\\}) = \\nu(G) - 1$）。
        </p>
      </div>
      <p>
        <strong>构造性证明（交错路陷阱）</strong>：
      </p>
      <ul>
        <li>若 $s$ 在所有最大匹配中：任取一个最大匹配 $M$，$s$ 必被匹配。先手第一步沿匹配边走到 $t = M(s)$。此后每次后手只能走非匹配边到达某个点 $u$；由于 $M$ 是最大匹配，且已走路径恰是一条 $M$-交错路，不可能出现从起点出发的未匹配增广路，故 $u$ 必定仍有匹配边供先手继续沿 $M$ 走下去，最终先手必胜！</li>
        <li>若存在不含 $s$ 的最大匹配 $M$：先手第一步若能走，必走到某个已在 $M$ 中的点 $v$（否则 $(s,v)$ 可扩充 $M$），之后后手只需始终沿 $M$ 走匹配边，角色互换后后手必胜。</li>
      </ul>

      <h2>3.2 进阶推广：<code>maspypy::graph_path_game</code>（多重顶点容量）</h2>
      <p>
        如果每个顶点 $v$ 最多允许被访问 $A_v \\ge 1$ 次（在二分图上从任意起点出发交替行走，每次消耗目标点 $1$ 次访问额度），怎样一次性求出<strong>所有</strong>先手必胜的起点 $s$？
      </p>
      <p>
        在 <code>maspypy/library/game/graph_path_game.hpp</code> 中，这一问题被优雅地归约为<strong>最大流（b-匹配）+ 残余网络可达性</strong>：
      </p>
      <ol>
        <li>将二分图二染色为左右部 $L, R$，建立源点 $S$、汇点 $T$：连边 $S \\xrightarrow{A_u} u\\ (u\\in L)$、$v \\xrightarrow{A_v} T\\ (v\\in R)$，以及原图边 $u \\xrightarrow{\\infty} v$。</li>
        <li>跑一遍 Dinic 最大流。记最终流网络对应的残余网络为 $H$。</li>
        <li>结论：左侧点 $u \\in L$ 存在某个最大流方案<strong>未满流</strong>（即可被绕过）$\\iff$ 在残余网络 $H$ 中 $u$ 可以从源点 $S$ 到达！同理，右侧点 $v \\in R$ 可被绕过 $\\iff$ 在 $H$ 中 $v$ 可以到达汇点 $T$。</li>
        <li>凡是<strong>无法绕过</strong>的点（$u \\notin \\text{Reach}_H(S)$ 或 $v \\notin \\text{Reach}_{H^{\\text{rev}}}(T)$），正是先手必胜的起点集合！</li>
      </ol>

      <div class="callout insight">
        <div class="callout-title">复杂度与实战意义</div>
        <p>
          相比对每个起点 $s$ 暴力删点重跑匹配（$O(N \\cdot M\\sqrt{N})$），一次 Dinic 加上两次 BFS 遍历残余网络即可在 $O(M\\sqrt{N})$ 内判定全部 $N$ 个点是否为必胜起点。常见应用场景：网格黑白染色棋盘（如马走日、多米诺移动）、密码锁状态翻转（<strong>2020 CCPC 长春 H</strong>）。
        </p>
      </div>
      ${DIAGRAMS.bipartiteMaxFlow()}

      ${renderCodeBlock("cpp/graph_path_game.hpp (ACL / hitonanode style)", `
#pragma once
#include <algorithm>
#include <cassert>
#include <limits>
#include <queue>
#include <vector>

namespace cpgame {

// Multi-visit Bipartite Graph Path Game (maspypy/library game/graph_path_game.hpp in ACL style).
// Vertex v can be visited at most cap[v] times (for classic bipartite game, cap[v] = 1).
// Returns all winning starting vertices (vertices saturated in EVERY maximum flow).
struct GraphPathGame {
    int n;
    std::vector<std::vector<int>> adj;

    explicit GraphPathGame(int n_ = 0) : n(n_), adj(n_) {}

    void add_edge(int u, int v) {
        assert(0 <= u && u < n && 0 <= v && v < n);
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    std::vector<int> winning_starts(const std::vector<int> &cap) const {
        std::vector<int> color(n, -1);
        for (int s = 0; s < n; ++s) {
            if (color[s] != -1) continue;
            std::queue<int> q;
            color[s] = 0;
            q.push(s);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                for (int v : adj[u]) {
                    if (color[v] == -1) {
                        color[v] = color[u] ^ 1;
                        q.push(v);
                    } else {
                        assert(color[v] != color[u]);
                    }
                }
            }
        }

        struct Edge { int to, rev, cap; };
        const int src = n, snk = n + 1;
        std::vector<std::vector<Edge>> flow_g(n + 2);
        auto add_flow_edge = [&](int u, int v, int c) {
            flow_g[u].push_back({v, static_cast<int>(flow_g[v].size()), c});
            flow_g[v].push_back({u, static_cast<int>(flow_g[u].size()) - 1, 0});
        };

        constexpr int INF = std::numeric_limits<int>::max() / 4;
        for (int v = 0; v < n; ++v) {
            if (color[v] == 0) add_flow_edge(src, v, cap[v]);
            else add_flow_edge(v, snk, cap[v]);
            if (color[v] == 0) {
                for (int to : adj[v]) add_flow_edge(v, to, INF);
            }
        }

        std::vector<int> level(n + 2), ptr(n + 2);
        auto dinic_bfs = [&]() {
            std::fill(level.begin(), level.end(), -1);
            std::queue<int> q;
            level[src] = 0;
            q.push(src);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                for (const auto &e : flow_g[u]) {
                    if (e.cap > 0 && level[e.to] == -1) {
                        level[e.to] = level[u] + 1;
                        q.push(e.to);
                    }
                }
            }
            return level[snk] != -1;
        };
        auto dinic_dfs = [&](auto &self, int u, int pushed) -> int {
            if (pushed == 0 || u == snk) return pushed;
            for (int &cid = ptr[u]; cid < static_cast<int>(flow_g[u].size()); ++cid) {
                auto &e = flow_g[u][cid];
                if (level[e.to] != level[u] + 1 || e.cap == 0) continue;
                int tr = self(self, e.to, std::min(pushed, e.cap));
                if (tr == 0) continue;
                e.cap -= tr;
                flow_g[e.to][e.rev].cap += tr;
                return tr;
            }
            return 0;
        };
        while (dinic_bfs()) {
            std::fill(ptr.begin(), ptr.end(), 0);
            while (dinic_dfs(dinic_dfs, src, INF) > 0) {}
        }

        std::vector<bool> vis_l(n + 2, false), vis_r(n + 2, false);
        auto mark_reach = [&](int start, bool forward, std::vector<bool> &vis) {
            std::queue<int> q;
            vis[start] = true;
            q.push(start);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                for (const auto &e : flow_g[u]) {
                    int rem = forward ? e.cap : flow_g[e.to][e.rev].cap;
                    if (rem > 0 && !vis[e.to]) {
                        vis[e.to] = true;
                        q.push(e.to);
                    }
                }
            }
        };
        mark_reach(src, true, vis_l);
        mark_reach(snk, false, vis_r);

        std::vector<int> ans;
        for (int v = 0; v < n; ++v) {
            if (cap[v] == 0) continue;
            bool avoidable = (color[v] == 0 ? vis_l[v] : vis_r[v]);
            if (!avoidable) ans.push_back(v);
        }
        return ans;
    }
};

} // namespace cpgame
      `)}
    `
  },

  {
    id: "nimber-field",
    num: "04",
    title: "翻硬币游戏与 Nimber 域 𝔽₂₆₄",
    badge: "高阶代数 · 有限域",
    summary: "从一维翻硬币的线性独立性到二维 Turning Corners 的 Tartan 定理，构建 64-bit Nimber 域乘法、逆元、离散对数与二次方程求根。",
    keywords: ["Nim积", "Nimber", "Tartan", "Turning Corners", "Fermat 2-power", "hitonanode", "maspypy", "HDU 6173"],
    html: () => `
      <div class="chapter-meta">
        <span class="badge level-adv">高阶代数 · 竞赛必会大招</span>
        <span class="badge">参考：hitonanode/nimber · maspypy/nt/nimber · gameTheory3</span>
      </div>
      <h1 id="main-heading" tabindex="-1">翻硬币游戏与 Nimber 域 $\\mathbb{F}_{2^{64}}$</h1>

      <h2>4.1 一维翻硬币与子状态异或独立性</h2>
      <p>
        一排硬币（正面 <code>H</code> / 反面 <code>T</code>），每次可翻转若干枚硬币，要求<strong>最右边的被翻硬币必须由 <code>H</code> 翻到 <code>T</code></strong>，且允许同翻的其余硬币集合只取决于最右位置。
      </p>
      <p>
        <strong>核心性质</strong>：若当前处于 <code>H</code> 的硬币下标为 $x_1, x_2, \\dots, x_k$，则整局游戏的 SG 值等于各个单独在 $x_i$ 位置放一枚 <code>H</code> 的游戏 SG 值异或和：
        $$g(x_1, \\dots, x_k) = \\bigoplus_{i=1}^k g(x_i)$$
        原因在于两次翻转同一枚硬币相当于抵消（$\\mathbb{F}_2$ 线性性），单次把 $x_i$ 的 <code>H</code> 变为 $S$ 的 <code>H/T</code> 反转，恰好对应把单点 $x_i$ 转移到集合 $S$ 的析取和！
      </p>

      <h2>4.2 二维翻硬币：Turning Corners 与 Tartan 定理</h2>
      <p>
        二维棋盘上，每次选 $(x,y)$（必须为 <code>H</code>）作为矩形右下角并翻转四个顶点 $(a,b),(a,y),(x,b),(x,y)\\ (0 \\le a &lt; x, 0 \\le b &lt; y)$。其 SG 递推为：
        $$g(x,y) = \\operatorname{mex}\\{g(x,b) \\oplus g(a,y) \\oplus g(a,b) \\mid 0 \\le a &lt; x,\\ 0 \\le b &lt; y\\}$$
        这就是著名的 <strong>Nim 乘法（Nim Product）$x \\otimes y$</strong>！
      </p>
      <div class="callout theorem">
        <div class="callout-title">Tartan 定理与 Conway Nimber 域 $(\\mathbb{F}_{2^{2^n}}, \\oplus, \\otimes)$</div>
        <p>
          1. 若两个一维翻硬币游戏 $G_1, G_2$ 的直积游戏 $G_1 \\times G_2$ 每次同时执行 $G_1$ 的合法翻转集 $S_1$ 与 $G_2$ 的合法翻转集 $S_2$ 的笛卡尔积 $S_1 \\times S_2$，则 $g_{G_1 \\times G_2}(x,y) = g_1(x) \\otimes g_2(y)$。<br>
          2. 对任意非负整数，在 $(\\oplus, \\otimes)$ 下构成特征 $2$ 的代数闭域（称为 On2）；任意截断到 $P_{F_n} = [0, 2^{2^n})$ 都同构于有限域 $\\mathbb{F}_{2^{2^n}}$！
        </p>
      </div>
      ${DIAGRAMS.turningCorners()}

      <h2>4.3 费马 $2$-幂法则与 $O(1)$ 快速计算</h2>
      <p>
        记费马 $2$-幂 $F_n = 2^{2^n}$ ($2, 4, 16, 256, 65536, \\dots$)，$\\otimes$ 满足分配律、结合律，以及两条构造核心：
      </p>
      <ul>
        <li>若 $x &lt; F_n$，则 $x \\otimes F_n = x \\cdot F_n$（普通整数乘法！）；</li>
        <li>自乘降阶：$F_n \\otimes F_n = \\frac{3}{2} F_n = F_n \\oplus \\frac{F_n}{2}$。</li>
      </ul>
      <p>
        <strong>工程实现的两大巅峰</strong>：
      </p>
      <ul>
        <li><strong><code>hitonanode</code> 字节分块法</strong>：将 $64$ 位整数拆成 $8$ 个 $8$-bit 块，$x = \\bigoplus_{i=0}^7 2^{8i} \\otimes x_i$，预处理 $256 \\times 256$ 小表与 $8 \\times 8 \\times 256$ 的基块乘积表，每次乘法仅需 $64$ 次查表异或！</li>
        <li><strong><code>maspypy</code> $2^{16}$ 原根指数对数表 + Karatsuba 分治</strong>：预处理 $\\mathbb{F}_{2^{16}}$ 上原根 $10279$ 的 $\\exp/\\log$ 表，$32$-bit 与 $64$-bit 乘法做 $3$ 次半宽乘法递归，甚至还支持 <code>nimber_log</code>（Pohlig–Hellman + BSGS 求离散对数）与 <code>solve_quadratic</code>（利用特征 $2$ 下 $f(x)=x^2+x$ 线性映射与异或基在 $O(1)$ 查表解出 $x^2+x=a$）！</li>
      </ul>

      <p>
        <strong>经典实战题</strong>：<strong>HDU 6173 Boring Game</strong>（$M$ 个矩形区域的硬币初始为正面，每次翻转以 $(x,y)$ 为右下角的子矩形；二维前缀异或差分转化为 Turning Corners 后，求各矩形的区间 Nim 积贡献和）；<strong>Library Checker: Nim Product</strong>。
      </p>

      ${renderCodeBlock("cpp/nimber.hpp (hitonanode / ACL style, 含 x^2+x=a 求解)", `
#pragma once
#include <array>
#include <iostream>
#include <vector>

namespace cpgame {

struct Nimber64 {
    using ull = unsigned long long;
    ull v;

    constexpr Nimber64(ull val = 0) noexcept : v(val) {}
    constexpr ull val() const noexcept { return v; }
    explicit constexpr operator bool() const noexcept { return v != 0; }

    constexpr Nimber64 operator+(const Nimber64 &rhs) const noexcept { return Nimber64(v ^ rhs.v); }
    constexpr Nimber64 operator-(const Nimber64 &rhs) const noexcept { return Nimber64(v ^ rhs.v); }
    constexpr Nimber64 operator-() const noexcept { return *this; }
    constexpr Nimber64 &operator+=(const Nimber64 &rhs) noexcept { return v ^= rhs.v, *this; }
    constexpr Nimber64 &operator-=(const Nimber64 &rhs) noexcept { return v ^= rhs.v, *this; }

    friend constexpr bool operator==(const Nimber64 &a, const Nimber64 &b) noexcept { return a.v == b.v; }
    friend constexpr bool operator!=(const Nimber64 &a, const Nimber64 &b) noexcept { return a.v != b.v; }

    Nimber64 operator*(const Nimber64 &rhs) const noexcept {
        ull ret = 0;
        const auto &tbl = tables();
        for (int d = 0; d < 8; ++d) {
            const unsigned a = (v >> (d * 8)) & 255;
            if (!a) continue;
            for (int e = 0; e < 8; ++e) {
                const unsigned b = (rhs.v >> (e * 8)) & 255;
                if (!b) continue;
                ret ^= tbl.precalc[d][e][tbl.small_table[a][b]];
            }
        }
        return Nimber64(ret);
    }
    Nimber64 &operator*=(const Nimber64 &rhs) noexcept { return *this = *this * rhs; }

    Nimber64 pow(ull e) const noexcept {
        Nimber64 res(1), base(*this);
        while (e > 0) {
            if (e & 1) res *= base;
            base *= base;
            e >>= 1;
        }
        return res;
    }
    Nimber64 inv() const noexcept { return pow(~0ULL - 1); }
    Nimber64 sqrt() const noexcept { return pow(1ULL << 63); }

    // Solve x^2 + x = a over GF(2^64). Exists iff trace(a) == 0 (top bit == 0).
    static std::vector<Nimber64> solve_quadratic_monic(Nimber64 a) {
        if ((a.v >> 63) & 1) return {};
        const auto &q = quad_table();
        ull x = q[0][a.v & 65535] ^ q[1][(a.v >> 16) & 65535] ^
                q[2][(a.v >> 32) & 65535] ^ q[3][(a.v >> 48) & 65535];
        return {Nimber64(x), Nimber64(x ^ 1)};
    }
    // ... (internal precalculation tables; see cpp/nimber.hpp)
};

} // namespace cpgame
      `)}
    `
  },

  {
    id: "green-hackenbush",
    num: "05",
    title: "删边博弈：Green Hackenbush 与缩环",
    badge: "树上博弈 · Fusion 原则",
    summary: "从竹竿定理与树上 Colon Principle，到一般无向含环图的 Fusion Principle 与 Tarjan 边双缩点线性算法。",
    keywords: ["Green Hackenbush", "Colon", "Fusion", "树上删边", "AGC017", "Tarjan", "边双连通分量"],
    html: () => `
      <div class="chapter-meta">
        <span class="badge level-adv">图论删边 · 树与一般图</span>
        <span class="badge">参考：Ferguson Ch.6 · gameTheory1 · 洛谷专栏</span>
      </div>
      <h1 id="main-heading" tabindex="-1">删边博弈：Green Hackenbush 与缩环原理</h1>
      <p>
        给定一张含一个“地面”节点（Ground）的图，所有边均为绿色。每次玩家任选一条边删除，并移除所有不再与地面连通的部分，无法操作者输。
      </p>

      <h2>5.1 竹竿定理与 Colon Principle（树上删边）</h2>
      <ul>
        <li><strong>竹竿（链）</strong>：长为 $k$ 的链等价于大小为 $k$ 的 Nim 堆（因为删去第 $i$ 条边后，地面上方只剩长为 $i-1$ 的链）。</li>
        <li><strong>Colon Principle</strong>：在树上将某个顶点 $u$ 挂载的所有子树分别用等价长度（SG 值）的竹竿替换，整棵树的 SG 值不变！归纳即得树上经典公式（<strong>AGC017 D / HDU 3094</strong>）：
          $$g(u) = \\bigoplus_{v \\in \\text{child}(u)} \\big(g(v) + 1\\big)$$
        </li>
      </ul>

      <h2>5.2 Fusion Principle（一般有向/无向含环图缩环）</h2>
      <p>
        当图中出现环（甚至多个点同时接地，接地节点统一合并为一个超级地面节点 $0$）时，Colon 原则无法直接套用。这时需要 Conway–Berlekamp–Guy 的神级定理：
      </p>
      <div class="callout theorem">
        <div class="callout-title">Fusion Principle（融合/缩环定理）</div>
        <p>
          图上<strong>任意一个环（或边双连通分量）中的所有顶点可以融合缩成一个单点</strong>，原环中的每一条边都变成附着在这个单点上的自环；而每一个自环的 SG 值恰好为 $1$（相当于一根单独挂在该点上的长为 $1$ 的悬挂边），且不改变整张图的 SG 值！
        </p>
      </div>
      <p>
        由于两个自环的 SG 值为 $1 \\oplus 1 = 0$，缩完所有边双连通分量（2-ECC / Bridge-Block Tree）后：
      </p>
      <ol>
        <li>含有<strong>偶数条内部边</strong>的边双分量，其自环贡献异或和为 $0$（等价于无自环）；</li>
        <li>含有<strong>奇数条内部边</strong>的边双分量，等价于在该缩点上多挂一条长度为 $1$ 的叶边（初始贡献 $1$）；</li>
        <li>整张图退化为以 Ground 所在边双分量为根的一棵树，直接跑一遍树上 Colon Principle 即可！</li>
      </ol>
      <p>
        总时间复杂度仅 $O(V + E)$！这一结论极其适合结合例题思考：例如<strong>正方形</strong>（$4$-环 $\\implies 0$）、<strong>三角形</strong>（$3$-环 $\\implies 1$）、<strong>带屋顶和烟囱的房子</strong>等经典图（Ferguson Fig 6.5）。
      </p>
      ${DIAGRAMS.hackenbushFusion()}

      ${renderCodeBlock("cpp/green_hackenbush.hpp (Tarjan BCC + Colon Principle)", `
#pragma once
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

namespace cpgame {

struct GreenHackenbush {
    int n;
    struct RawEdge { int u, v; };
    std::vector<RawEdge> edges;

    explicit GreenHackenbush(int n_ = 0) : n(n_) {}
    void add_edge(int u, int v) {
        assert(0 <= u && u < n && 0 <= v && v < n);
        edges.push_back({u, v});
    }

    int grundy(int ground = 0) const {
        int m = static_cast<int>(edges.size());
        std::vector<std::vector<std::pair<int, int>>> g(n);
        for (int i = 0; i < m; ++i) {
            g[edges[i].u].push_back({edges[i].v, i});
            g[edges[i].v].push_back({edges[i].u, i});
        }
        std::vector<int> tin(n, -1), low(n, -1), comp(n, -1), stk;
        int timer = 0, comp_cnt = 0;
        auto dfs = [&](auto &self, int u, int peid) -> void {
            tin[u] = low[u] = timer++;
            stk.push_back(u);
            for (auto [v, eid] : g[u]) {
                if (eid == peid) continue;
                if (tin[v] != -1) low[u] = std::min(low[u], tin[v]);
                else {
                    self(self, v, eid);
                    low[u] = std::min(low[u], low[v]);
                }
            }
            if (low[u] == tin[u]) {
                while (true) {
                    int w = stk.back();
                    stk.pop_back();
                    comp[w] = comp_cnt;
                    if (w == u) break;
                }
                ++comp_cnt;
            }
        };
        dfs(dfs, ground, -1);

        std::vector<int> loop_parity(comp_cnt, 0);
        std::vector<std::vector<int>> tree(comp_cnt);
        for (const auto &e : edges) {
            int cu = comp[e.u], cv = comp[e.v];
            if (cu == -1 || cv == -1) continue;
            if (cu == cv) loop_parity[cu] ^= 1;
            else {
                tree[cu].push_back(cv);
                tree[cv].push_back(cu);
            }
        }
        auto calc = [&](auto &self, int u, int p) -> int {
            int res = loop_parity[u];
            for (int v : tree[u]) {
                if (v != p) res ^= (self(self, v, u) + 1);
            }
            return res;
        };
        return calc(calc, comp[ground], -1);
    }
};

} // namespace cpgame
      `)}
    `
  }
];
