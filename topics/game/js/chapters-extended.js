import { DIAGRAMS } from "./diagrams.js";

export const EXTENDED_CHAPTERS = [
  {
    id: "moore-welter-misere",
    num: "09",
    title: "Moore Nimₖ、Welter、点格棋与一般 Misère",
    badge: "进阶专题 · ONAG / Winning Ways",
    summary: "突破单堆异或限制：Moore's Nim_k 的 (k+1) 进制平衡、Silver Dollar vs Welter 跳子配对定理、点格棋 Double-Cross 与一般反常博弈商幺半群。",
    keywords: ["Moore Nim", "Welter", "Silver Dollar", "点格棋", "Dots and Boxes", "Nimstring", "Misere Quotient", "Double Cross"],
    html: example => `
      <div class="chapter-meta">
        <span class="badge level-adv">高阶专题 · 经典博弈论深化</span>
        <span class="badge">参考：ONAG Ch.12–13 · Winning Ways Vol.3 Ch.15–16</span>
      </div>
      <h1 id="main-heading" tabindex="-1">Moore's $\\text{Nim}_k$、Welter、点格棋与一般 Misère</h1>
      <p>
        标准 Nim 每次只能动<strong>一堆</strong>。当规则允许“一次同时修改多堆”“硬币在轨道上互斥移动不能叠加”或“允许分裂的反常规则”时，单纯的二元异或不再直接生效，需要更丰富的组合代数不变量。
      </p>

      <h2>9.1 Moore's $\\text{Nim}_k$（一次最多动 $k$ 堆）</h2>
      <div class="callout theorem">
        <div class="callout-title">Moore 定理（1910）</div>
        <p>
          有 $n$ 堆石子，每回合允许选择<strong>至多 $k$ 个不同的堆</strong>并各自取走任意正整数颗石子（至少动 $1$ 堆，$k=1$ 即普通 Nim）。该局为 $\\mathscr{P}$ 态（先手必败）当且仅当：将各堆石子数写成二进制后，<strong>对每一个二进制位 $b \\ge 0$，第 $b$ 位为 $1$ 的堆数之和都能被 $(k+1)$ 整除</strong>。
        </p>
      </div>
      <p>
        <strong>证明直觉</strong>：从 $\\mathscr{P}$ 态出发最多同时改 $k$ 堆，故对最高被改变的二进制位 $b$，至多有 $k$ 个堆在该位发生变化，不可能保持模 $(k+1)$ 余 $0$；反过来从非 $\\mathscr{P}$ 态出发，从最高不满足整除的位 $b_{\\max}$ 开始贪心挑选要修改的堆集合（数量一定 $\\le k$），低位在已选中的堆内自由调整以恢复全部模 $(k+1)$ 平衡。
      </p>

      <h2>9.2 轨上硬币互斥：Silver Dollar vs Welter's Game</h2>
      <p>
        一维格子 $0, 1, 2, \\dots$ 上有 $n$ 枚互异硬币，每格至多放 $1$ 枚，每次选一枚硬币向左移动，不能落入已有硬币的格子：
      </p>
      <ul>
        <li><strong>不可越过邻居（Silver Dollar Game）</strong>：相邻两枚硬币间距形成阶梯，右端硬币左移等价向下一级阶梯推石子！因此其 SG 值等于<strong>从最右侧硬币开始两两配对的间距异或和</strong>：$(p_{n-1}-p_{n-2}-1) \\oplus (p_{n-3}-p_{n-4}-1) \\oplus \\dots$。</li>
        <li><strong>可以越过邻居（Welter's Game）</strong>：因为允许跳跃，直接把两枚硬币按 <strong>Conway 配对定理（Mating Theorem）</strong>配对——优先把最低不同二进制位（$\\operatorname{ctz}(x_i \\oplus x_j)$）最大的一对配对，每对 $[a \\mid b] = (a \\oplus b) - 1$，再全部异或即得全局精确 SG 值！（已在本站 C++23 中通过 5 枚硬币全状态暴力 DP 对拍验证）。</li>
      </ul>

      ${DIAGRAMS.mooreWelterDots()}

      <h2>9.3 点格棋（Dots-and-Boxes）与 Nimstring</h2>
      <p>
        在点格棋中谁围成方格就得 $1$ 分并<strong>继续行动</strong>（看似不是正常规则的组合游戏）。然而在高手残局中，一旦棋盘退化为若干条“只差两条边即可连环吃掉的长链”，控制权（Control）决定一切：
      </p>
      <p>
        若你被迫开启一条长链（至少 $3$ 格），对手可以一直吃到还剩最后两格时，使用 <strong>Double-Cross（留两格故意给你吃）</strong>从而自己拿到下一条长链的首切权！利用 <strong>Nimstring</strong> 对偶图化简，除掉让出两分的终结成本外，整局谁掌控最后一条长链完全等价于图的 SG 值计算。
      </p>

      <h2>9.4 超越 SJ 定理：一般 Misère Quotient</h2>
      <p>
        第 01 章的 SJ 定理仅在“所有操作均只作用于单堆、不改变堆数”时成立。若规则允许分裂（Take-and-Break，如 Dawson's Kayles / Grundy's Game 的反常版），两个各自有特定 SG 值的分量组合后行为不再仅由 SG 值决定。Plambeck 与 Siegel 证明：可将合法移动封闭集抽象成一个<strong>可交换半群商结构 $\\mathcal{Q}(G)$（Misère Quotient）</strong>以及对应的“二元指示集合（Indistinguishability Kernel）”，在算法竞赛中通常表现为对小堆打表观察有限状态机商同态。
      </p>

      ${example("判定多堆取石与棋子移动的胜负", {moore_nim: "多堆取石"}, `
// 一次至多改变两堆，相同三堆的逐位计数都能被 3 整除。
assert(cp::is_moore_nim_k_losing({5, 5, 5}, 2));
assert(!cp::is_moore_nim_k_losing({5, 5, 4}, 2));

// 同样的起始位置，允许越过棋子与否会改变 SG 值。
assert(cp::welter_grundy({1, 2}) == 2);
assert(cp::silver_dollar_grundy({1, 2}) == 0);`)}
    `
  },

  {
    id: "algebraic-counting",
    templates: {nimber_log: "尼姆数"},
    num: "10",
    title: "Nimber 离散对数、SG 周期与 FWT 计数",
    badge: "代数求解 × 博弈计数",
    summary: "maspypy::nimber_log 求解 𝔽₂₆₄× 离散对数、SG 序列最终周期自动探测（Octal Games）与 FWT 异或卷积 / 线性基博弈方案计数。",
    keywords: ["nimber_log", "Pohlig-Hellman", "BSGS", "FWT", "异或卷积", "线性基", "SG周期", "Octal Games", "博弈计数"],
    html: example => `
      <div class="chapter-meta">
        <span class="badge level-adv">高阶代数 × 计数融合</span>
        <span class="badge">参考：maspypy/nt/nimber/nimber_log.hpp · Winning Ways Ch.4</span>
      </div>
      <h1 id="main-heading" tabindex="-1">Nimber 离散对数、SG 周期与 FWT 博弈计数</h1>

      <h2>10.1 $\\mathbb{F}_{2^{64}}^\\times$ 上的离散对数（<code>nimber_log</code>）</h2>
      <p>
        在 <code>maspypy/library/nt/nimber/nimber_log.hpp</code> 中，Nimber 不仅支持四则运算与二次方程 $x^2+x=a$，还可以高速求乘法群离散对数：给定 $x, y \\in \\mathbb{F}_{2^{64}}^\\times$，求最小非负整数 $n$ 使得 $x^{\\otimes n} = y$。
      </p>
      <p>
        其数学威力在于群阶的极优光滑分解：
        $$2^{64} - 1 = (2^{32} - 1)(2^{32} + 1) = 65535 \\times 65537 \\times 641 \\times 6700417$$
        因为最大素因子仅 $6700417$，对每个费马因子分别执行查表（$16$-bit 整表、$641$ 表）或极小步长 <strong>BSGS</strong>（步长仅 $200$ 与 $2000$！），最后用 <strong>中国剩余定理（CRT）</strong> 合并即可！
      </p>

      ${DIAGRAMS.nimberLogAndFwt()}

      <h2>10.2 FWT 异或卷积与线性基博弈计数</h2>
      <p>
        近几年区域赛与 AtCoder/CF 极高频把“博弈论”当成“计数题的外壳”：题目不问谁赢，而是问“有多少种初始局面的选法/修改方式使得总 SG 值为 $0$ 或非 $0$”：
      </p>
      <ul>
        <li><strong>FWT 异或卷积</strong>：若游戏由 $k$ 个子位置构成，每个位置的 SG 值分布多项式为 $P_i(x)$，用快速沃尔什变换（Walsh–Hadamard）在 $O(V \\log V)$ 内求点值乘积，逆变换后的 $C[0]$ 即先手必败方案数！若所有位置对称（$k$ 堆各自独立选 $0 \\dots M$），甚至只需对单个阵列做 FWT 后直接点值求 $k$ 次幂！</li>
        <li><strong>XOR 线性基</strong>：若给出一组石子堆 $a_1,\\dots,a_n$，问选出非空子集使得先手必败的方案数，等价于计数异或和为 $0$ 的子集数 $= 2^{n - r} - 1$（$r$ 为线性基秩）；若要求必选某些堆或先手第一步方案计数，只需按高位逐一枚举。</li>
      </ul>

      <h2>10.3 Take-and-Break 的最终周期性（Octal Games）</h2>
      <p>
        对任意有限集合减法游戏或部分 Take-and-Break（八进制博弈 Octal Games，如 <strong>Dawson's Kayles</strong>），当 $n$ 超过阈值 $\\mu$ 后，SG 序列往往严格呈现<strong>周期 $\\lambda$</strong>（或算术周期 $g(n+\\lambda) = g(n) + d$）。在 $N \\le 10^{18}$ 的题目中，先算出前数千项，再用后缀匹配/KMP 探测 $(\\mu, \\lambda)$ 后直接 $O(1)$ 取模求 $g(N)$。
      </p>

      ${example("统计两个独立局面的异或结果", {game_counting: "博弈计数"}, `
// a、b 分别记录各个 SG 值出现的次数，下标从 0 开始。
std::vector<long long> a{1, 1, 0, 0}, b{1, 0, 1, 0};
cp::fwt_xor(a, false);
cp::fwt_xor(b, false);
for (int i = 0; i < 4; ++i) a[i] = a[i] * b[i] % 998244353;
cp::fwt_xor(a, true);
assert((a == std::vector<long long>{1, 1, 1, 1}));`)}
    `
  },

  {
    id: "stochastic-nonzerosum",
    num: "11",
    title: "随机期望博弈、非零和双矩阵与树形对抗 DP",
    badge: "概率 × 非零和 · Ferguson II–III",
    summary: "含概率转移或环状期望博弈的高斯消元与值迭代、Kuhn 扩展式博弈树逆向归纳、非零和双矩阵策略均衡以及连续扑克无差异原理。",
    keywords: ["随机博弈", "概率博弈", "期望", "高斯消元", "非零和", "双矩阵", "Kuhn", "Ferguson", "Poker", "Stackelberg"],
    html: example => `
      <div class="chapter-meta">
        <span class="badge level-adv">概率博弈 × 非零和建模</span>
        <span class="badge">参考：Thomas S. Ferguson Part II Ch.6–7 &amp; Part III</span>
      </div>
      <h1 id="main-heading" tabindex="-1">随机期望博弈、非零和双矩阵与树形对抗 DP</h1>

      <h2>11.1 有环随机博弈：高斯消元与 Bellman Minimax 值迭代</h2>
      <p>
        当博弈引入随机事件（掷骰、等概率转移或随机先手权）且状态图存在环时，期望步数或胜率不再是整数 $0/1$，而是满足图上的线性/极小极大方程组：
      </p>
      <ul>
        <li><strong>纯随机或固定策略下的期望/胜率</strong>：每个状态列出 $p_u = c_u + \\sum_v P(u\\to v)\\, p_v$，直接用部分主元<strong>高斯消元</strong>求解；若局部转移依赖节点拓扑（如分层 DAG + 层内有环），只需层内消元、层间 DP。</li>
        <li><strong>Shapley 随机博弈（每节点有可控决策）</strong>：若节点 $s$ 双方可同时选混合策略 $(p, q)$，则值函数满足不动点方程 $v(s) = \\operatorname{Val}(M_s(v))$，可用<strong>值迭代（Value Iteration）</strong>或二分博弈值配合 Minimax LP 收敛求解。</li>
      </ul>

      ${DIAGRAMS.stochasticKuhn()}

      <h2>11.2 非零和扩展式博弈（Bimatrix &amp; Kuhn 树）</h2>
      <p>
        在零和博弈中 $u_1 + u_2 = 0$，但近年 ICPC / CCPC 常出现“玩家 A 与玩家 B 各自拥有独立得分矩阵 $(A, B)$，且都在合理策略下最大化自己的期望得分”（非零和博弈）：
      </p>
      <ul>
        <li><strong>序贯树形非零和（Subgame Perfect Equilibrium）</strong>：绝对不能把对方得分取反当零和！而必须在博弈树上自底向上维护<strong>二元组收益 $(u_1, u_2)$</strong>：轮到 A 选时在所有子节点中取 $u_1$ 最大者，轮到 B 选时取 $u_2$ 最大者（并严格按照题目约定的平局破缺规则，例如“得分相同时偏爱更快结束/字典序小”）。</li>
        <li><strong>连续扑克模型（<code>Uniform[0,1]</code> Poker）</strong>：双方手牌 $x, y \\sim U(0,1)$ 独立抽取，先手可选择弃牌（Fold）或加注（Bet $\\beta$）。根据<strong>无差异原理（Indifference Principle）</strong>，后手选择阈值 $b$（仅当 $y &gt; b$ 时跟注），恰使先手在边缘弱牌 $x &lt; b$ 时加注虚张声势（Bluff）与弃牌期望相同：$2b - \\beta(1-b) = 0 \\implies b = \\frac{\\beta}{\\beta+2}$！</li>
      </ul>

      ${example("解两个相互转移状态的胜率", {stochastic_game: "随机博弈"}, `
// 状态 0 一半直接胜，一半转到 1。状态 1 一半直接负，一半转回 0。
auto p = cp::solve_linear_system({{1, -0.5}, {-0.5, 1}}, {0.5, 0});
assert(std::abs(p[0] - 2.0 / 3) < 1e-9);
assert(std::abs(p[1] - 1.0 / 3) < 1e-9);`)}
    `
  },

  {
    id: "constructive-modeling",
    num: "12",
    title: "去博弈化构造：对称模仿、不变量与交互对抗",
    badge: "CF / AGC 高频思维方法论",
    summary: "大多数中高分 Codeforces / AtCoder 博弈题不用 SG 函数！掌握对称配对模仿、单调势能不变量、区间博弈 DP 优化与自适应交互对抗。",
    keywords: ["构造博弈", "对称模仿", "Mirror", "不变量", "势能", "自适应交互", "Adversary", "区间博弈DP"],
    html: example => `
      <div class="chapter-meta">
        <span class="badge level-adv">高分段实战方法论</span>
        <span class="badge">参考：AGC045 A · CF Div1 博弈构造 · maspypy 竞赛笔记</span>
      </div>
      <h1 id="main-heading" tabindex="-1">去博弈化构造：对称模仿、不变量与交互对抗</h1>
      <p>
        在 Codeforces Div.1 或 AtCoder ARC/AGC 中，很多博弈题的 SG 状态空间是指数级的，无法计算 SG 值。破局关键在于“<strong>去博弈化（De-gamification）</strong>”——用结构对称、守恒不变量或信息势能直接锁定必胜者。
      </p>

      <h2>12.1 对称模仿与配对策略（Mirror / Tweedledum–Tweedledee）</h2>
      <ul>
        <li><strong>几何中心对称</strong>：在网格/圆桌/对称图形上放互不相交图形，先手占据中心位置（若允许），此后无论后手在 $p$ 处操作，先手都在中心对称点 $\\bar{p}$ 执行同构操作，保证自己永远有路可走。</li>
        <li><strong>二分图 / 局部配对</strong>：把全局棋盘划分为两两互不相交的 $2$ 元组配对 $(x_i, y_i)$，若每次对手破坏一个未受损配对中的一员，你立刻响应另一员，从而强制把“主动权奇偶”固定在自己手里（如梯子配对、<strong>AGC / CF 经典偶步模仿题</strong>）。</li>
      </ul>

      ${DIAGRAMS.mirrorAndAdversary()}

      <h2>12.2 不变量与单调势能法（Invariant &amp; Monovariant）</h2>
      <p>
        当你怀疑题目结论只跟几个极简单的统计量有关时，立刻从<strong>终局形态</strong>倒推不变量（正如 maspy 在 AGC045 感想中所言：“从最后一步往回推，先看最后一步谁能决定胜负”）：
      </p>
      <div class="table-wrap">
        <table>
          <caption>表 12.1：竞赛常见博弈不变量与势能速查</caption>
        <thead>
          <tr>
            <th scope="col">游戏操作特征</th>
            <th scope="col">优先检查的不变量 / 势能</th>
            <th scope="col">典型效应</th>
          </tr>
        </thead>
        <tbody>
          <tr>
            <td>每次把一个大数拆分或合并两数</td>
            <td>总操作次数 / 连通块数 $\\pm$ 边数</td>
            <td>总步数恒定 $\\implies$ <strong>只取决于总步数奇偶</strong>，双方策略毫无影响！</td>
          </tr>
          <tr>
            <td>交换相邻元素 / 消去逆序对</td>
            <td>逆序对数奇偶性 / 置换环数奇偶性</td>
            <td>每次操作奇偶必翻转，终点状态决定胜负</td>
          </tr>
          <tr>
            <td>棋子在网格上每步曼哈顿移动 $1$ 格</td>
            <td>黑白染色（$x+y$ 奇偶）或曼哈顿距离奇偶</td>
            <td>决定谁在有限无回步棋盘中能抢到最后一步</td>
          </tr>
          <tr>
            <td>数列两端取数 / 删减</td>
            <td>奇偶下标和差 / 前缀最小值 / 区间凸包</td>
            <td>利用 $\\sum_{\\text{odd}} a_i$ vs $\\sum_{\\text{even}} a_i$ 构造不败下界</td>
          </tr>
        </tbody>
        </table>
      </div>

      <h2>12.3 自适应交互对抗（Adaptive Adversary）</h2>
      <p>
        在交互式问题（Interactive Problems）中，如果评测机是<strong>自适应（Adaptive）</strong>的——即隐藏答案并不在开局固定，而是在满足历史所有回答的前提下动态挑最难猜的那条路径——这就等价于你与评测机进行一场<strong>零和信息博弈</strong>：
      </p>
      <p>
        每次询问 $Q$ 将当前仍合法的候选答案集合 $S$ 划分为 $S_1, S_2, \\dots, S_k$，评测机一定会返回使得 $\\max_i |S_i|$ 最大的那个分支。你的最优策略是构造 $Q$ 以<strong>极小化最坏分支基数 $\\max_i |S_i|$</strong>（信息熵势能 $\\Phi = \\log |S|$ 单调加速收缩），并在设计反例测试时用同样思路验证询问次数下界 $\\lceil \\log_k |S_0| \\rceil$！
      </p>
    `
  }
];
