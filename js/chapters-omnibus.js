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
        <button type="button" class="code-modal-trigger" data-cpp="cpp/surreal_tree_duels_bargaining.hpp">查看完整 C++20 实现（surreal_tree_duels_bargaining.hpp · 1144 行）</button>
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
        <button type="button" class="code-modal-trigger" data-cpp="cpp/surreal_tree_duels_bargaining.hpp">查看完整 C++20 实现（surreal_tree_duels_bargaining.hpp · 1144 行）</button>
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
        <button type="button" class="code-modal-trigger" data-cpp="cpp/cp_omnibus_algebra_search.hpp">查看完整 C++20 实现（cp_omnibus_algebra_search.hpp · 725 行）</button>
      </p>
    `
  }
];
