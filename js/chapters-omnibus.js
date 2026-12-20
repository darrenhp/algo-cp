import { renderCodeBlock } from "./utils.js";
import { DIAGRAMS } from "./diagrams.js";

export const OMNIBUS_CHAPTERS = [
  {
    id: "du-surreal-trees-cutcake",
    num: "21",
    title: "万级树上超现实数、超限括号串、Cutcake 与纸带双格 Col",
    badge: "大结局扩展 · 杜瑜皓集训讲义 & Winning Ways",
    summary: "针对 N ≤ 10^5 蓝红树 Hackenbush 的稀疏 dyadic 惰性平移启发式归并、u(v)w 超限序列 (ω, c, 1/ω) 三阶精算、Cutcake O(1) 位运算闭式，以及纸带双格 Col / Seating Couples Canonical 求值。",
    keywords: ["BlueRedTreeHackenbush", "DyadicSparseVal", "超限括号串", "Cutcake", "SeatingCouples", "杜瑜皓", "Winning Ways", "Colon Principle"],
    html: () => `
      <div class="chapter-meta">
        <span class="badge level-adv">大结局 Omnibus · 杜瑜皓 OI 超现实数讲义补全</span>
        <span class="badge">对应模板：<code>cpp/surreal_tree_duels_bargaining.hpp</code></span>
      </div>
      <h1 id="main-heading" tabindex="-1">万级树上超现实数、超限括号串、Cutcake 与纸带双格 Col</h1>
      <p>
        在第六章我们用通用递归 <code>PartizanArena</code> 和有限分母 <code>DyadicRational</code> 求解了中小规模不平等博弈。但在 <em>杜瑜皓《OI 中的超现实数和不平等博弈问题》</em> 与 <em>Conway《Winning Ways》</em> 中，竞赛常把树规模推到 $N \\le 10^5$（深链分母可达到 $2^{10^5}$），或引入带有无穷重复括号的 <code>u(v)w</code> 超限字符串。此时必须采用<strong>稀疏二进制集合 + 惰性指数偏移</strong>与<strong>三阶序数层级算术</strong>。
      </p>

      ${DIAGRAMS.treeHackenbushAndOrdinal()}

      <section class="card">
        <h2>一、$O(N \\log^2 N)$ 万级蓝红树上 Hackenbush（<code>DyadicSparseVal</code>）</h2>
        <p>
          根向树的每棵子树互为独立分量（Colon Principle），对子树数值 $x$ 在底端串联一条蓝边 $L$ 或红边 $R$ 满足 Conway 精确映射：
        </p>
        <div class="formula-box">
          $$f_L(x) = \\begin{cases} x + 1, & x \\ge 0 \\\\ \\dfrac{x + k + 1}{2^k} = \\dfrac{1}{2^k} + \\dfrac{F}{2^k}, & x = -k + F \\lt 0 \\ (k = \\lceil -x \\rceil, \\ 0 \\le F \\lt 1) \\\\ \\dfrac{1}{2^{k-1}} + \\dfrac{F'}{2^k}, & x = -(k-1) + F', \\ -1 \\lt F' \\lt 0 \\end{cases}$$
          <div class="formula-caption">蓝边作用分情况讨论；红边只需取反共轭 $f_R(x) = -f_L(-x)$，零精度损失、无 $2^{10^5}$ 溢出</div>
        </div>
        <ul>
          <li><strong>数据结构不变量：</strong>将实数存为 $x = \\text{int\\_part} + \\sum_{b \\in \\text{pos}} 2^{b + \\text{offset}} - \\sum_{b \\in \\text{neg}} 2^{b + \\text{offset}}$，保证 <code>pos_bits</code> 与 <code>neg_bits</code> 严格不相交且真指数均 $\\lt 0$。</li>
          <li><strong>操作复杂度：</strong>整体除以 $2^k$ 仅需 $O(1)$ 执行 <code>offset -= k</code> 并插入至多 1 个高位比特；多叉树孩子归并采取小到大（Small-to-Large）插入消元进位，总均摊复杂度 $O(N \\log^2 N)$；主遍历使用迭代 BFS 拓扑逆序，彻底避免 $N = 10^5$ 长链栈溢出。</li>
        </ul>
      </section>

      <section class="card">
        <h2>二、超限序数括号串 <code>u(v)w</code>（杜瑜皓 P28–29）</h2>
        <p>
          考虑有限个由字符 <code>L/1</code>（Alice 可删并丢弃后续）和 <code>R/0</code>（Bob 可删并丢弃后续）构成、且至多含一对循环节括号的串 $u(v)w$（其中 $(v)$ 可展开任意多次，相当于 Hackenbush 无穷茎 $uv^\\omega$ 上再接尾部 $w$）：
        </p>
        <div class="formula-grid">
          <div class="formula-item">
            <h3>情况 1：纯色无限前缀</h3>
            <p>若 $u + v$ 全为 <code>L</code>（或全为 <code>R</code>），则前缀值为 $\\pm\\omega$；后缀 $w$ 处于序数位 $\\omega + i$，按有限串 Berlekamp 规则计为有限有理常数 shift，总值 $\\pm\\omega + \\text{Berlekamp}(w)$。</p>
          </div>
          <div class="formula-item">
            <h3>情况 2：混色有限收敛</h3>
            <p>若 $u + v$ 在索引 $\\text{sw}$ 处发生首次变色，有限头 <code>finite_head</code> 给出基准，循环节旋转后变为无穷等比级数 $\\dfrac{\\sum v_{\\text{rot}}}{(2^{|v|}-1)\\cdot 2^{\\text{shift}_0-1}}$；末尾 $w$ 仅占无穷小量级 $\\frac{1}{\\omega}$。</p>
          </div>
        </div>
        <div class="callout callout-warn">
          <strong>工程防溢出要点：</strong>当 $|s| \\le 50$ 且有多条互素循环节 $L_i \\in \\{31,37,41,43,47\\}$ 求和时，分母 $\\prod (2^{L_i}-1)$ 可突破 200 bit（超过 <code>__int128</code>）。模板库在单串求值保持 <code>__int128</code> 的同时，在 <code>solve_sum</code> 内嵌高精度 <code>BigFrac</code> 精准比较 $\\omega \\succ c \\succ \\frac{1}{\\omega}$ 符号。
        </div>
      </section>

      <section class="card">
        <h2>三、Cutcake $O(1)$ 位运算闭式与纸带双格 Col / Seating Couples</h2>
        <div class="table-wrap">
          <table>
            <thead>
              <tr><th>模型</th><th>规则精要</th><th>精确求值核心结论</th></tr>
            </thead>
            <tbody>
              <tr>
                <td><strong>Cutcake ($h \\times w$)</strong></td>
                <td>Left 只能横切，Right 只能竖切；$1 \\times 1$ 值为 $0$（可至 $10^{18}$）</td>
                <td>令 $k = \\lfloor \\log_2 \\min(h,w) \\rfloor$。若 $h \\le w$ 返回 $-(\\lfloor w / 2^k \\rfloor - 1)$；若 $h \\gt w$ 返回 $+(\\lfloor h / 2^k \\rfloor - 1)$（Left 只能横分故窄高占优）。</td>
              </tr>
              <tr>
                <td><strong>纸带双格 Col (Du P17)</strong></td>
                <td><code>lr_couples = false</code>：<code>LnL / LnR / RnR</code> 放 <code>LL/RR</code>，禁止同色邻接（<code>no-same</code>）</td>
                <td>精确匹配讲义：$R5R = \\{R3L+L0R,\\ R2L+L1R \\mid R1R+R2R\\} = \\{*, 0 \\mid 1\\} = +\\tfrac{1}{2}$，$L3R = *$，周期 6 降阶至 $N \\le 10^5$。</td>
              </tr>
              <tr>
                <td><strong>Seating Couples (WW / P33–34)</strong></td>
                <td><code>lr_couples = true</code>：Left 放 <code>LR</code>、Right 放 <code>RL</code>，禁异性外部邻接 <code>L–R</code>（<code>no-diff</code>）</td>
                <td>同性可相邻而异性边界禁止；不对称左右段需独立维护 <code>RnL[n] = -LnR[n]</code> 与镜像自由端。求解得原壁符号表：<code>LnR[2]=LnR[3]=1</code>、<code>LnR[4]=*</code>、<code>LnR[5]=\\tfrac{1}{2}</code>、<code>LnL[7]=LnR[7]=0</code>，完全等价 Conway Table 6。</td>
              </tr>
            </tbody>
          </table>
        </div>
      </section>

      ${renderCodeBlock("cpp/surreal_tree_duels_bargaining.hpp（Cutcake、稀疏树上 Hackenbush 与超限括号串节选）", `inline long long cutcake_value(long long h, long long w) {
    int k = 0;
    long long m = std::min(h, w);
    while ((1ULL << (k + 1)) <= static_cast<unsigned long long>(m)) ++k;
    return (h <= w) ? -((w >> k) - 1) : ((h >> k) - 1);
}

struct BlueRedTreeHackenbush {
    // 迭代 BFS 逆序 + Small-to-Large + offset -= k 惰性移位，O(N log^2 N) 支持 10^5 链与树
    DyadicSparseVal evaluate(int ground = 0) const;
};

struct OrdinalBracketHackenbush {
    // (omega, rational constant via BigFrac, 1/omega tail) 三级精确胜负判定
    static int solve_sum(const std::vector<std::string> &strings, char l_ch = 'L', char r_ch = 'R');
};`)}
      <p>
        <button type="button" class="code-modal-trigger" data-cpp="cpp/surreal_tree_duels_bargaining.hpp">查看完整 C++20 实现（surreal_tree_duels_bargaining.hpp · 1032 行）</button>
      </p>
    `
  },

  {
    id: "ferguson-duels-bargaining-penney",
    num: "22",
    title: "Timing 决斗、Colonel Blotto、相关均衡、议价与 Penney 领数",
    badge: "大结局扩展 · Ferguson 全书补全 & Winning Ways 概率竞价",
    summary: "补齐 Ferguson《Game Theory》全部连续时机博弈（有声/静默 Duel）、Colonel Blotto、Aumann 相关均衡两阶段 LP、Nash/Rubinstein 议价、ESS 演化稳定、投票权 DP 与匹配机制，以及 Conway Richman 竞价、Penney 硬币领数与 Conway's Soldiers。",
    keywords: ["Timing Duel", "Colonel Blotto", "相关均衡", "Nash Bargaining", "Rubinstein", "ESS", "Shapley-Shubik", "TTC", "Richman", "Penney"],
    html: () => `
      <div class="chapter-meta">
        <span class="badge level-adv">大结局 Omnibus · Ferguson &amp; Winning Ways 概率竞价收官</span>
        <span class="badge">对应模板：<code>cpp/surreal_tree_duels_bargaining.hpp</code></span>
      </div>
      <h1 id="main-heading" tabindex="-1">Timing 决斗、Colonel Blotto、相关均衡、议价与 Penney 领数</h1>
      <p>
        第十四至十九章覆盖了矩阵 Nash、Stochastic Shapley 与 Sequence Form 扩展树，而在 <em>Thomas S. Ferguson《Game Theory》</em> 的后半程及 <em>Conway《Winning Ways》</em> 中，还有一系列极其优美的连续时间决斗、多战线分配、社会选择与随机组合博弈模型。本章一次性全部模板化落地。
      </p>

      ${DIAGRAMS.duelsCorrelatedVotingLayer()}

      <section class="card">
        <h2>一、Timing 决斗与 Colonel Blotto 多战线零和求解</h2>
        <div class="formula-grid">
          <div class="formula-item">
            <h3>有声决斗（Noisy Duel）</h3>
            <p>双方在 $t \\in [0, 1]$ 逼近，命中率函数 $p_1(t), p_2(t)$ 单调增且 $p(0)=0, p(1)=1$。开枪声会立刻通知对手（未中则对手可直接拖到 $t=1$ 必杀）。独特最优开枪时刻 $t^*$ 满足：</p>
            <p>$$p_1(t^*) + p_2(t^*) = 1, \\quad v = 2p_1(t^*) - 1$$</p>
          </div>
          <div class="formula-item">
            <h3>静默决斗（Silent Duel）&amp; Blotto</h3>
            <p>静默开枪对手不知情。在离散网格 $\\{\\frac{i}{n-1}\\}$ 上 $i \\lt j$ 的收益为 $a - (1-a)b$；混合最优分布可借 <code>solve_matrix_game_full</code> 精确算出。<code>colonel_blotto_solve</code> 则枚举带权战场全部分配。</p>
          </div>
        </div>
      </section>

      <section class="card">
        <h2>二、相关均衡、Nash/Rubinstein 议价与 ESS 演化稳定</h2>
        <ul>
          <li><strong>Aumann 相关均衡（Correlated Equilibrium）：</strong>可信中介按联合分布 $z_{ij} \\ge 0$ 私密建议双方策略。激励相容（IC）要求收到 $i$ 时改选 $i'$ 不赚：$\\sum_j (A_{ij} - A_{i'j}) z_{ij} \\ge 0$。两阶段单纯形 <code>solve_correlated_equilibrium</code> 直接求最大福利解——在胆小鬼博弈（Chicken）上可实现总福利 $5.25 + 5.25 = 10.5$，严格超越纯/混合 Nash。</li>
          <li><strong>Nash 公理化议价与 Rubinstein 交替出价：</strong><code>nash_bargaining_solution</code> 先提取上凸 Pareto 前沿再三分搜索最大化 $(u_1-d_1)^\\alpha(u_2-d_2)^{1-\\alpha}$；无穷期折现因子 $(\\delta_1, \\delta_2)$ 下唯一子博弈精炼均衡份额为 $\\left(\\frac{1-\\delta_2}{1-\\delta_1\\delta_2}, \\frac{\\delta_2(1-\\delta_1)}{1-\\delta_1\\delta_2}\\right)$。</li>
          <li><strong>演化稳定策略（ESS）：</strong>不仅要求满足 Nash（$(Ap)_i \\le p^T A p$），且所有最优反应切空间 $T = \\{v : \\sum_{i \\in B} v_i = 0\\}$ 上对称矩阵 $-\\frac{1}{2}(A+A^T)$ 严格正定（通过 Cholesky 分解检查，故石头剪刀布 $(1/3,1/3,1/3)$ 返回 <code>false</code> 而鹰鸽混策返回 <code>true</code>）。</li>
        </ul>
      </section>

      <section class="card">
        <h2>三、加权投票权 DP、机制设计与 Winning Ways 硬币/竞价/士兵</h2>
        <div class="grid-cards">
          <div class="mini-card">
            <h3>投票权力指数 $O(n^2 \\sum w)$</h3>
            <p><code>weighted_voting_power_indices(quota, w)</code> 用子集背包计数跳过第 $i$ 人，多项式时间精算 <strong>Shapley–Shubik</strong> 与 <strong>归一化 Banzhaf</strong> 指数（避开 $O(n \\cdot 2^n)$ 限制）。</p>
          </div>
          <div class="mini-card">
            <h3>TTC Core 与 Gale–Shapley</h3>
            <p><code>top_trading_cycles</code> 在 $O(N^2)$ 内求房屋交换唯一核心解（满足个体理性与 Pareto 最优）；<code>gale_shapley_stable_matching</code> 求提议方最优无阻塞对稳定匹配。</p>
          </div>
          <div class="mini-card">
            <h3>Richman 竞价图博弈</h3>
            <p>总预算 $1$ 竞拍单步移动权，不动点迭代求解 $R(u) = \\frac{1}{2}(\\min_{v \\in L(u)} R(v) + \\max_{w \\in R(u)} R(w))$；若 $u$ 对手边集对称退化则光滑衔接零和与组合图。</p>
          </div>
          <div class="mini-card">
            <h3>Penney 领数 &amp; 士兵势能</h3>
            <p>一般不等长 Conway–Li 相关性定义 $X * Y = \\sum_{m=1}^{\\min(|X|,|Y|)} \\mathbf{1}[X_{\\text{suf}(m)} = Y_{\\text{pre}(m)}] 2^m$（非对称长度不可再除以 $2^{|Y|}$！），精确输出任意双模式先到胜率及非传递反制串 $(A[1]\\text{取反}) + A[0..L-2]$。</p>
          </div>
        </div>
      </section>

      ${renderCodeBlock("cpp/surreal_tree_duels_bargaining.hpp（CE、议价、ESS、投票 DP、Richman 与 Penney 领数接口）", `// 相关均衡：最大化加权社会福利 sum (w1*A + w2*B) z_ij，满足所有偏离 IC 约束
CorrelatedEquilibrium ce = solve_correlated_equilibrium(A, B, 1.0, 1.0);

// 加权投票表决 [quota; w_0..w_{n-1}] 的 Shapley-Shubik 与 Banzhaf 指数 O(n^2 sum_w)
VotingPowerIndices idx = weighted_voting_power_indices(51, {49, 49, 2});

// Penney's Ante 任意不等长模式领数相关公式（保证 HHT -> THH 达 3/4，HT -> THH 精确 1/4）
double p_b_wins = penney_win_prob("HT", "THH"); // == 0.25
std::string counter = penney_optimal_counter("HHT"); // -> "THH"`)}
      <p>
        <button type="button" class="code-modal-trigger" data-cpp="cpp/surreal_tree_duels_bargaining.hpp">查看完整 C++20 实现（surreal_tree_duels_bargaining.hpp · 1032 行）</button>
      </p>
    `
  },

  {
    id: "cp-omnibus-complement-ulam",
    num: "23",
    title: "补图 DAG、层级 XOR 构造、Nimber 矩阵与 Spencer 谎言 / k-警察追逃",
    badge: "大结局扩展 · 高阶 ICPC / CF / 国赛高频工程收官",
    summary: "一站式打通五大竞赛杀手锏：NC 15916 补图 DAG O(N+M) 与区间 mex 扫描线、CF1149E 拓扑层异或必胜构造、GDOI2022 F_{2^64} 行列式、AGC017D 全树换根、HDU 6173 lowbit 矩阵扫描线、CF1527B2、Ulam–Rényi Spencer 筹码平衡与一般图 k-Cops & Robber。",
    keywords: ["NC 15916", "CF1149E", "GDOI2022", "AGC017D", "HDU 6173", "CF1527B2", "Ulam-Renyi", "Spencer", "Cops and Robbers"],
    html: () => `
      <div class="chapter-meta">
        <span class="badge level-adv">大结局 Omnibus · 竞赛核心算法模板集终篇</span>
        <span class="badge">对应模板：<code>cpp/cp_omnibus_algebra_search.hpp</code></span>
      </div>
      <h1 id="main-heading" tabindex="-1">补图 DAG、层级 XOR 构造、Nimber 矩阵与 Spencer 谎言 / k-警察追逃</h1>
      <p>
        本终篇汇总高阶区域赛、Codeforces 2400–2900 及国内省选中最常令选手“理论想得出、模板写不顺”的关键算法：从稠密补图上的线性时间 $\\text{mex}$ 追踪，到 $\\mathbb{F}_{2^{64}}$ 行列式消元、交互式谎言搜索的 Spencer 筹码精算，以及一般无向图多警察最小捕获回合数的分层同步逆推。
      </p>

      ${DIAGRAMS.omnibusComplementUlamCops()}

      <section class="card">
        <h2>一、补图 DAG 线性 SG 与区间 <code>mex</code>（<code>[NC 15916] 下棋</code>）</h2>
        <p>
          图顶点为 $0 \\dots N-1$，除 $M$ 条禁用边 $(u \\to v)$（满足 $u \\gt v$）外其余所有 $u \\gt v$ 均连边。朴素构建全图边数可达 $O(N^2)$。利用计数不变量可在 $O(N+M)$ 纯线性时间精准计算全部 <code>sg[0..n-1]</code>：
        </p>
        <ul>
          <li><strong>全球缺失指针：</strong>维护前驱计数 <code>total_cnt[g]</code> 与最小空缺 <code>global_mex</code>；由于 $g$ 只能从小变大，<code>while (total_cnt[global_mex] &gt; 0) ++global_mex</code> 总计至多走 $O(N)$ 步。</li>
          <li><strong>禁边局部覆盖检验：</strong>若某 $g \\lt \\text{global\\_mex}$ 未出现在允许后继中，则必然是所有值为 $g$ 的前驱全落入禁用邻接表 <code>forb[u]</code>，故仅扫描 $v \\in \\text{forb}[u]$ 统计 <code>bad_cnt[sg[v]] == total_cnt[sg[v]]</code> 即可 $O(N+M)$ 求出所有 <code>sg[u]</code>！</li>
          <li><strong>盘外棋子区间进入：</strong>第 $i$ 枚盘外棋子可在 $[l_i, r_i]$ 任选起点，等价 SG 为区间 $\\text{mex}\\{sg[v] : v \\in [l_i, r_i]\\}$。离线按右端点排序配合维护最小 <code>last_pos[g]</code> 的线段树，单次查询只需 $O(\\log N)$ 线段树二分。</li>
        </ul>
      </section>

      <section class="card">
        <h2>二、代数不变量四连：<code>CF1149E</code> · <code>GDOI2022</code> · <code>HDU 6173</code> · <code>AGC017D</code> · <code>CF1527B2</code></h2>
        <div class="table-wrap">
          <table>
            <thead>
              <tr><th>题目 / 模型</th><th>数学不变量与归约洞察</th><th>复杂度与模板符号</th></tr>
            </thead>
            <tbody>
              <tr>
                <td><strong>CF1149E</strong><br>Election Promises</td>
                <td>令 $\\text{color}(u) = \\text{mex}\\{\\text{color}(v) : (u \\to v)\\}$，定义层异或 $X_c = \\bigoplus_{\\text{color}(u)=c} h_u$。若全 $0$ 必败；否则找最高非零层 $c_{\\max}$ 中满足 $(h_u \\oplus X_{c_{\\max}}) \\lt h_u$ 的节点调低，并把所有后继层 $d \\lt c_{\\max}$ 顺带异或 $X_d$ 归零。</td>
                <td>$O(N + M)$ 构造<br><code>dag_layer_xor_invariant</code></td>
              </tr>
              <tr>
                <td><strong>GDOI2022 划愤</strong><br>全排列元组矩阵</td>
                <td>删去正元组并生成 $2^N-1$ 个子元组等价于 Tartan 多维翻币游戏 $\\text{SG}(x) = \\bigotimes_{j=1}^N x_j$。特数域 $\\text{char}=2$ 下 $+1 = -1$，故所有排列求和 $\\bigoplus_P \\bigotimes_j A_{j,P_j}$ 恰好等于 Nimber 矩阵行列式 $\\det_{\\mathbb{F}_{2^{64}}}(A)$！</td>
                <td>$O(N^3)$ 消元<br><code>nimber_matrix_rank_det</code></td>
              </tr>
              <tr>
                <td><strong>HDU 6173</strong><br>Boring Game 矩形并</td>
                <td>一维带边界翻转 SG 为 $\\text{lowbit}(x)$，二维为 $\\text{lowbit}(x) \\otimes \\text{lowbit}(y)$。因 Nim 乘积对异或满足双线性分配律，可用扫描线合并相邻 $x$ 条带并集之 <code>lowbit</code> 异或前缀！</td>
                <td>$O(M \\log M)$（$N \\le 10^9$）<br><code>boring_game_rectangle_xor</code></td>
              </tr>
              <tr>
                <td><strong>AGC017D</strong><br>全树换根绿 Hackenbush</td>
                <td>以 $0$ 根自底向上求 <code>down[u]</code>，再自顶向下扣掉子树并 $+1$ 递推父侧贡献 <code>up[v] = (ans[u] ^ (down[v]+1)) + 1</code>，一次得出全树每个点作根时的胜负态。</td>
                <td>$O(N)$ 迭代 BFS<br><code>tree_hackenbush_all_roots</code></td>
              </tr>
              <tr>
                <td><strong>CF1527B2</strong><br>非回文翻串控场</td>
                <td>回文串 $0$ 个数 $>1$ 且为奇则胜；非回文仅当长度奇、中心为 <code>0</code>、总 $0$ 数 $=2$ 且不对称对数为 $1$ 时平手，否则先手利用免费翻转强制对称必胜。</td>
                <td>$O(|s|)$（已通过 4094 全串 DP 校验）<br><code>palindrome_game_winner</code></td>
              </tr>
            </tbody>
          </table>
        </div>
      </section>

      <section class="card">
        <h2>三、Spencer $k$-谎言交互搜索与一般图 $k$-警察追逃</h2>
        <ul>
          <li><strong>Ulam–Rényi 谎言二分与奇偶修正（<code>UlamLiarSearcher</code>）：</strong>当对手最多说 $K$ 次谎时，剩余 $q$ 次询问下还剩 $b$ 条命的候选值占据的权重为二项球体积 $w(q, b) = \\sum_{j=0}^b \\binom{q}{j}$。每步用 <code>choose_balanced_split</code> 让 YES/NO 两支的势能严格维持在 $\\le 2^{q-1}$。<strong>关键陷阱：</strong>体积下界 $N \\cdot w(q, k) \\le 2^q$ 对小规模或奇偶分拆有时偏松（经典例：$N=3, k=1$ 体积给出 $4$，实际第一步 $1$ 对 $2$ 必迫使 2 项侧仍持 1 条命导致 $1+4+4=9 \\gt 8$，真正最紧下界是 $5$！），模板内置首轮奇偶验证与 <code>alive == 2</code> 最优专杀（$b_0 + b_1 + 1$ 步），保证对任意最坏对抗器必胜。</li>
          <li><strong>一般无向图多警察追逃（<code>GeneralCopsAndRobbers</code>）：</strong>在允许原地停驻的一般无向图上同时编码 $(c_1,\\dots,c_k, r)$ 状态（$k \\in \\{1, 2\\}$）。采用<strong>分层同步 Retrograde BFS</strong>（先固定回合数 $d$ 扩展警察待命节点收紧歹徒自由度为 $0$，再推送至 $d+1$ 的警察出招集合），避免普通队列混入 0/1 边长差导致的步数偏大误差：准确判出树图 $c=1$、$C_5$ 单警必平双警必胜、围长 5 的 3-正则 <strong>Petersen 图双警必定抓不住</strong>（即 $c(\\text{Petersen}) = 3$）。</li>
        </ul>
      </section>

      ${renderCodeBlock("cpp/cp_omnibus_algebra_search.hpp（补图 DAG、层级 XOR、Spencer 平衡拆解与多警察追逃核心节选）", `struct ComplementDAGSG {
    static std::vector<int> compute(int n, const std::vector<std::pair<int, int>> &forbidden_edges);
    static bool solve_ranges(int n,
                             const std::vector<std::pair<int, int>> &forbidden_edges,
                             const std::vector<std::pair<int, int>> &ranges);
};

// CF1149E: 返回必胜判定、修改节点 u 与修改后能令所有后手必败的新权值数组
DAGLayerMove dag_layer_xor_invariant(int n, const std::vector<std::vector<int>> &adj,
                                     const std::vector<uint64_t> &h);

// GDOI2022: F_{2^64} 高斯消元判行列式非零；HDU 6173: O(M log M) lowbit 双线性矩形并
NimberLinAlg nimber_matrix_rank_det(std::vector<std::vector<Nimber64>> A);
bool boring_game_rectangle_xor(const std::vector<std::array<long long, 4>> &rects);

// Ulam-Renyi 精确最小查询步数与平衡查询集切分 + k in {1,2} 一般图追逃
int q_exact = UlamLiarSearcher::min_queries(3, 1); // 返回 5（体积界为 4，实测需 5 步）
GeneralCopsAndRobbers cnr(10, 2);
auto res = cnr.solve();`)}
      <p>
        <button type="button" class="code-modal-trigger" data-cpp="cpp/cp_omnibus_algebra_search.hpp">查看完整 C++20 实现（cp_omnibus_algebra_search.hpp · 688 行）</button>
      </p>

      <section class="card">
        <h2>四、经典高阶竞赛真题精解补遗（CF · AtCoder · 洛谷 6 题实战）</h2>
        <p>
          下面精选 6 道未在前面章节单列、但极能代表“<strong>博弈归约 + 结构不变量 + 计数 DP</strong>”思想的高频真题，全部映射至站内已通过 <code>clang++ -std=c++20 -Werror</code> 验证的既有头文件：
        </p>
        <div class="table-wrap">
          <table>
            <thead>
              <tr><th>题目 / 难度</th><th>破局核心与不变量证明</th><th>复杂度 &amp; 模板映射</th></tr>
            </thead>
            <tbody>
              <tr>
                <td><strong>AGC016F</strong><br>Games on DAG<br><small>★2500</small></td>
                <td>正难则反，统计 $\\text{SG}(0) = \\text{SG}(1)$ 的边集数再从 $2^M$ 减去。枚举集合 <code>mask</code> 中 $\\text{SG}=0$ 的独立集 <code>S</code>（须满足 <code>(mask &amp; 3) != 3</code> 时随意，否则 <code>0,1</code> 同属 <code>S</code> 或同属 <code>T = mask ^ S</code>）：<code>S</code> 内边全不选，<code>S→T</code> 任选，<code>T</code> 中每个点至少连一条边到 <code>S</code>，<code>T</code> 内部按 SG 整体减 $1$ 递归 <code>dp[T]</code>。</td>
                <td>$O(N \\cdot 3^N)$<br><button type="button" class="code-modal-trigger" data-cpp="cpp/cp_ultimate_ext.hpp">cp_ultimate_ext.hpp</button></td>
              </tr>
              <tr>
                <td><strong>ARC105D</strong><br>Let's Play Nim<br><small>★1900</small></td>
                <td>放满 $N$ 袋到 $N$ 个盘子（可叠放）后，轮到下一位先手玩 Nim。<strong>$N$ 奇</strong>时后手先走 Nim，每次把最大剩余袋堆到最大盘上，必迫使总异或 $\\neq 0$ 而<strong>后手必胜</strong>；<strong>$N$ 偶</strong>时先手先走 Nim，若袋子可两两配对相等则后手把盘子配对镜像放置迫使异或 $=0$（后手胜），否则先手同样可支配最大盘令异或 $\\neq 0$（先手胜）。</td>
                <td>$O(N \\log N)$<br><button type="button" class="code-modal-trigger" data-cpp="cpp/cp_matrix_solutions.hpp">cp_matrix_solutions.hpp</button></td>
              </tr>
              <tr>
                <td><strong>CF1110G</strong><br>Tree-Tac-Toe<br><small>★2600</small></td>
                <td>把每个初始白点 <code>v</code> 挂接辅助三叶爪 <code>v-x</code>（<code>x</code> 再连两叶），归约为全空树且结果仅可能 <code>White</code> 或 <code>Draw</code>。白必胜充要条件三选一：① 存在 $\\deg(u) \\ge 4$；② 存在 $\\deg(u)=3$ 且至少 $2$ 个邻点度数 $\\ge 2$；③ 恰有两个度 $3$ 点 $u,v$ 且边距离 <code>dist(u,v)</code> 为<strong>偶数</strong>（先手沿路径交替逼守，末步同时双威胁）。</td>
                <td>$O(N)$<br><button type="button" class="code-modal-trigger" data-cpp="cpp/cp_advanced_games.hpp">cp_advanced_games.hpp</button></td>
              </tr>
              <tr>
                <td><strong>CF1194D</strong><br>1-2-K Game<br><small>★1700</small></td>
                <td>每步取 $1, 2, k\\ (k \\ge 3)$ 的减法博弈：若 $k \\not\\equiv 0 \\pmod 3$，周期仍为 $3$（必胜当且仅当 $n \\bmod 3 \\neq 0$）；若 $k \\equiv 0 \\pmod 3$，周期变为 $k+1$，令 $r = n \\bmod (k+1)$，仅当 $r \\equiv 0 \\pmod 3$ 且 $r \\neq k$ 时为必败态（$r = k$ 可一步直达 $0$）。</td>
                <td>$O(1)$<br><button type="button" class="code-modal-trigger" data-cpp="cpp/take_break_sg.hpp">take_break_sg.hpp</button></td>
              </tr>
              <tr>
                <td><strong>CF1363C</strong><br>Game On Leaves<br><small>★1600</small></td>
                <td>若初始 $\\deg(x) \\le 1$，先手一步直接摘掉 $x$ 获胜；否则双方都不会主动把 $x$ 暴露成叶子，必然一直摘掉其余点直至仅剩 $x$ 与两邻点（$n=3$）后对手被迫暴露。因此先手必胜当且仅当 $\\deg(x) \\le 1$ 或 $n$ 为<strong>偶数</strong>。</td>
                <td>$O(N)$<br><button type="button" class="code-modal-trigger" data-cpp="cpp/cp_matrix_solutions.hpp">cp_matrix_solutions.hpp</button></td>
              </tr>
              <tr>
                <td><strong>洛谷 P1288</strong><br>取数游戏 II<br><small>普及+ / 提高</small></td>
                <td>环上从起点沿正权边移动并严格减小边权，无法移到 $0$ 边。只要某方向到首个 $0$ 边的连续正权边数为<strong>奇数</strong>，先手走入该方向并将当前边清 $0$（堵死退路；若后手不清 $0$ 则先手折返清 $0$），最终必迫使后手撞死在 $0$ 边。故当且仅当顺逆两向连续正边数之一为奇时先手胜。</td>
                <td>$O(N)$<br><button type="button" class="code-modal-trigger" data-cpp="cpp/graph_game.hpp">graph_game.hpp</button></td>
              </tr>
            </tbody>
          </table>
        </div>
        ${renderCodeBlock("CF / AtCoder / 洛谷 6 题压行实战核心实现（ACL / hitonanode 风格）", `// AGC016F: 补集状压 DP 统计 SG(0) != SG(1) 的 DAG 子图数 (out[u] 为出边位掩码)
int solve_agc016f(int n, int m, const std::vector<int> &out, long long mod = 1000000007LL) {
    std::vector<long long> pw2(m + 1, 1), dp(1 << n, 0);
    for (int i = 1; i <= m; ++i) pw2[i] = pw2[i - 1] * 2 % mod;
    dp[0] = 1;
    for (int mask = 1; mask < (1 << n); ++mask) if ((mask & 3) == 0 || (mask & 3) == 3) {
        for (int s = mask; s; s = (s - 1) & mask) {
            if ((mask & 3) == 3 && ((s & 1) != ((s >> 1) & 1))) continue;
            int t = mask ^ s;
            long long ways = dp[t];
            for (int x = s; x; x &= x - 1) {
                int u = std::countr_zero(static_cast<unsigned>(x));
                ways = ways * pw2[std::popcount(static_cast<unsigned>(out[u] & t))] % mod;
            }
            for (int x = t; x && ways; x &= x - 1) {
                int u = std::countr_zero(static_cast<unsigned>(x));
                ways = ways * (pw2[std::popcount(static_cast<unsigned>(out[u] & s))] - 1) % mod;
            }
            dp[mask] = (dp[mask] + ways) % mod;
        }
    }
    return static_cast<int>((pw2[m] - dp[(1 << n) - 1] + mod) % mod);
}

// ARC105D: 返回 true 表示 Second 必胜（N 奇或所有袋子两两配对）
bool arc105d_second_wins(std::vector<long long> a) {
    int n = static_cast<int>(a.size());
    if (n & 1) return true;
    std::sort(a.begin(), a.end());
    for (int i = 0; i < n; i += 2) if (a[i] != a[i + 1]) return false;
    return true;
}

// CF1110G: 初始白点挂接三叶爪后判 White 必胜（否则 Draw）
bool cf1110g_white_wins(int n, const std::vector<std::pair<int, int>> &edges, const std::string &color) {
    int tot = n;
    std::vector<std::vector<int>> g(n + 3 * std::count(color.begin(), color.end(), 'W'));
    auto ae = [&](int u, int v) { g[u].push_back(v); g[v].push_back(u); };
    for (auto [u, v] : edges) ae(u, v);
    for (int u = 0; u < n; ++u) if (color[u] == 'W') {
        int x = tot++, y = tot++, z = tot++;
        ae(u, x); ae(x, y); ae(x, z);
    }
    std::vector<int> deg3;
    for (int u = 0; u < tot; ++u) {
        if (g[u].size() >= 4) return true;
        if (g[u].size() == 3) {
            int big = 0;
            for (int v : g[u]) if (g[v].size() >= 2) ++big;
            if (big >= 2) return true;
            deg3.push_back(u);
        }
    }
    if (deg3.size() != 2) return false;
    std::vector<int> dist(tot, -1); std::queue<int> q;
    dist[deg3[0]] = 0; q.push(deg3[0]);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : g[u]) if (dist[v] == -1) { dist[v] = dist[u] + 1; q.push(v); }
    }
    return dist[deg3[1]] % 2 == 0;
}

// CF1194D / CF1363C / 洛谷 P1288 闭式判定
bool cf1194d_first_wins(long long n, long long k) {
    if (k % 3 != 0) return n % 3 != 0;
    long long r = n % (k + 1);
    return r == k || r % 3 != 0;
}
bool cf1363c_first_wins(int n, int deg_x) { return deg_x <= 1 || n % 2 == 0; }
bool p1288_first_wins(const std::vector<int> &w) {
    int n = static_cast<int>(w.size()), cw = 0, ccw = 0;
    while (cw < n && w[cw] > 0) ++cw;
    while (ccw < n && w[n - 1 - ccw] > 0) ++ccw;
    return (cw & 1) || (ccw & 1);
}`)}
      </section>

      <section class="card">
        <h2>五、高阶数论 / 约束 SG 与阈值区间 DP 五大经典（ARC091F · ABC255G · CF768E · CF812E · P2599）</h2>
        <p>
          最后补全五道代表“<strong>商跳跃 SG 加速、偏置双射约束 Nim、三角数状态压缩、叶距阶梯配对与边界唯一阈值 DP</strong>”的竞赛里程碑级真题，站点真题矩阵由此完整扩充至 <strong>90 题</strong>：
        </p>
        <div class="table-wrap">
          <table>
            <thead>
              <tr><th>题目 / 难度</th><th>核心不变量与加速推导</th><th>复杂度 &amp; 模板映射</th></tr>
            </thead>
            <tbody>
              <tr>
                <td><strong>ARC091F</strong><br>Strange Nim<br><small>★2400</small></td>
                <td>单堆每次可取 $1 \\dots \\lfloor A/K \\rfloor$ 颗。当 $K \\mid A$ 时 $\\text{SG}(A)=A/K$；否则令 $q = \\lfloor A/K \\rfloor,\\ r = A \\bmod K$，连续滑动窗口保证 $\\text{SG}(A) = \\text{SG}(A - (q+1))$，一次跨步减去 $\\max(1, \\lfloor r / (q+1) \\rfloor) \\cdot (q+1)$ 即可将 $10^9$ 值域降至 $O(\\sqrt{A})$。</td>
                <td>$O(N\\sqrt{A})$<br><button type="button" class="code-modal-trigger" data-cpp="cpp/take_break_sg.hpp">take_break_sg.hpp</button></td>
              </tr>
              <tr>
                <td><strong>ABC255G</strong><br>Constrained Nim<br><small>★2400</small></td>
                <td>带 $M$ 条禁用转移 $(X_j \\to Y_j)$ 的大值域 Nim（$A_i \\le 10^{18}$）。正常情况下 $\\text{SG}$ 与下标双射，仅当某阈值 $X$ 封死了某个 SG 值 $v$ 的<strong>全部</strong>既有前驱（<code>blocked[v] == 1 + extra[v]</code>）时才会复用旧值 $v$ 并令后续全局偏移减 $1$；按 $X$ 升序扫过即可 $O(\\log M)$ 查询任意 $A_i$。</td>
                <td>$O((N+M)\\log M)$<br><button type="button" class="code-modal-trigger" data-cpp="cpp/take_break_sg.hpp">take_break_sg.hpp</button></td>
              </tr>
              <tr>
                <td><strong>CF768E</strong><br>Game of Stones<br><small>★2100</small></td>
                <td>同一堆石子每次取走的个数不可重复（$s_i \\le 60$）。因为总和 $\\sum_{j=1}^k j = \\frac{k(k+1)}{2} \\le s$ 至多支撑 $k$ 步不同增量，严格归纳可得每堆精确 SG 值等于满足 $\\frac{k(k+1)}{2} \\le s_i$ 的最大整数 $k$（序列 <code>0,1,1,2,2,2,3,3,3,3,…</code>）。</td>
                <td>$O(N)$<br><button type="button" class="code-modal-trigger" data-cpp="cpp/take_break_sg.hpp">take_break_sg.hpp</button></td>
              </tr>
              <tr>
                <td><strong>CF812E</strong><br>Sagheer and Apple Tree<br><small>★2000</small></td>
                <td>所有叶子同奇偶深度的苹果树上向叶移动（叶可直接删减）。所有到叶距离为<strong>偶数</strong>的点 $B$ 等价于阶梯 Nim 有效堆，移动奇数层 $R$ 点必能立刻被对手推入或删出；开局前交换一对点令 $\\bigoplus_{u\\in B} a_u = 0$，分 $X=0$（同组任换 + 异组等值）与 $X\\neq 0$（查 $a_r = a_b \\oplus X$）统计方案。</td>
                <td>$O(N \\log N)$<br><button type="button" class="code-modal-trigger" data-cpp="cpp/cp_matrix_solutions.hpp">cp_matrix_solutions.hpp</button></td>
              </tr>
              <tr>
                <td><strong>洛谷 P2599</strong><br>[ZJOI2009] 取石子游戏<br><small>省选 / NOI-</small></td>
                <td>双端取任意石子（<code>AGC048D</code> 前辈母题）。设 $L_{l,r}, R_{l,r}$ 分别为置于区间 $[l,r]$ 左/右端使其成 $\\mathscr{P}$ 态的<strong>唯一非负石子数</strong>。对左端接数 $x$ 与 $[l,r-1]$ 对比 <code>ll, rr</code> 与 $v=a_r$ 导出五条闭式：$v=rr \\Rightarrow 0$、双小/双大 $\\Rightarrow v$、$ll \\le v &lt; rr \\Rightarrow v+1$、$rr &lt; v \\le ll \\Rightarrow v-1$，终判 $a_0 \\neq L_{1,n-1}$。</td>
                <td>$O(N^2)$<br><button type="button" class="code-modal-trigger" data-cpp="cpp/cp_advanced_games.hpp">cp_advanced_games.hpp</button></td>
              </tr>
            </tbody>
          </table>
        </div>
        ${renderCodeBlock("ARC091F · ABC255G · CF768E · CF812E · 洛谷 P2599 核心实现（ACL / hitonanode 风格）", `// ARC091F Strange Nim: O(sqrt(A)) 商跳跃 SG 递推
long long arc091f_sg(long long a, long long k) {
    while (a >= k) {
        if (a % k == 0) return a / k;
        long long q = a / k, r = a % k, step = q + 1;
        a -= std::max(1LL, r / step) * step;
    }
    return 0;
}

// ABC255G Constrained Nim: M 个禁用转移下的 O((N+M) log M) 双射偏移 SG
bool abc255g_first_wins(const std::vector<long long> &a, std::vector<std::pair<long long, long long>> forb) {
    std::sort(forb.begin(), forb.end());
    std::vector<long long> dup_x;
    std::map<long long, long long> special, extra;
    auto query = [&](long long x) {
        if (auto it = special.find(x); it != special.end()) return it->second;
        return x - static_cast<long long>(std::lower_bound(dup_x.begin(), dup_x.end(), x) - dup_x.begin());
    };
    for (int i = 0; i < static_cast<int>(forb.size());) {
        long long X = forb[i].first, def_v = X - static_cast<long long>(dup_x.size());
        std::map<long long, long long> blk;
        int j = i;
        while (j < static_cast<int>(forb.size()) && forb[j].first == X) {
            if (j == i || forb[j].second != forb[j - 1].second) ++blk[query(forb[j].second)];
            ++j;
        }
        long long gx = def_v;
        for (auto [v, c] : blk) if (v < def_v && c == 1 + extra[v]) { gx = v; break; }
        if (gx < def_v) { ++extra[gx]; dup_x.push_back(X); special[X] = gx; }
        i = j;
    }
    long long xsum = 0;
    for (long long v : a) xsum ^= query(v);
    return xsum != 0;
}

// CF768E Game of Stones & CF812E Leaf-Parity Staircase Nim Swaps
int cf768e_sg(int s) {
    int k = 0;
    while ((k + 1) * (k + 2) / 2 <= s) ++k;
    return k;
}

long long cf812e_swaps(int n, const std::vector<int> &a, const std::vector<std::vector<int>> &ch) {
    std::vector<int> par(n, 0);
    auto dfs = [&](auto &self, int u) -> void {
        for (int v : ch[u]) { self(self, v); par[u] = par[v] ^ 1; }
    };
    dfs(dfs, 0);
    long long xr = 0, cb = 0, cr = 0, ans = 0;
    std::map<int, long long> cnt_r;
    for (int u = 0; u < n; ++u) {
        if (par[u] == 0) { xr ^= a[u]; ++cb; }
        else { ++cnt_r[a[u]]; ++cr; }
    }
    if (xr == 0) ans += cb * (cb - 1) / 2 + cr * (cr - 1) / 2;
    for (int u = 0; u < n; ++u) if (par[u] == 0) ans += cnt_r[a[u] ^ xr];
    return ans;
}

// 洛谷 P2599 [ZJOI2009] 取石子游戏: 区间左右唯一必败阈值 O(N^2) DP
bool p2599_first_wins(const std::vector<long long> &a) {
    int n = static_cast<int>(a.size());
    if (n <= 1) return n == 1 && a[0] > 0;
    std::vector<std::vector<long long>> L(n, std::vector<long long>(n)), R = L;
    for (int i = 0; i < n; ++i) L[i][i] = R[i][i] = a[i];
    auto step = [](long long ll, long long rr, long long x) {
        if (x == rr) return 0LL;
        if (x < ll && x < rr) return x;
        if (ll <= x && x < rr) return x + 1;
        if (rr < x && x <= ll) return x - 1;
        return x;
    };
    for (int len = 2; len <= n; ++len) {
        for (int l = 0; l + len - 1 < n; ++l) {
            int r = l + len - 1;
            L[l][r] = step(L[l][r - 1], R[l][r - 1], a[r]);
            R[l][r] = step(R[l + 1][r], L[l + 1][r], a[l]);
        }
    }
    return a[0] != L[1][n - 1];
}`)}
      </section>
    `
  }
];
