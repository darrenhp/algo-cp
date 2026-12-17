import { renderCodeBlock } from "./utils.js";
import { DIAGRAMS } from "./diagrams.js";

export const COMPLETE_CHAPTERS = [
  {
    id: "thermography-canonical",
    num: "13",
    title: "热图、降温与原子权：Partizan 正则全书",
    badge: "Winning Ways I–II 完全体",
    summary: "一般不平等博弈的正则形式化简（劣选项与可逆步）、Thermograph 热图轨迹与 Thermostrat、Heating/Cooling 算子、Snort/Domineering 以及 All-Small 原子权（Atomic Weight）。",
    keywords: ["Thermography", "Cooling", "Heating", "Thermostrat", "Atomic Weight", "All-Small", "Domineering", "Toads-and-Frogs", "可逆步"],
    html: () => `
      <div class="chapter-meta">
        <span class="badge level-adv">完全体 · Winning Ways Vol. 1–2</span>
        <span class="badge">参考：WW Ch. 1–6, 8, 9–10 · ONAG Part I</span>
      </div>
      <h1 id="main-heading" tabindex="-1">热图、降温与原子权：Partizan 正则全书</h1>
      <p>
        第 06 章只用 <code>NumberAndStar</code> 覆盖了退化为数字 $a + *b$ 的情形。要想彻底打通 <em>Winning Ways</em> 卷 1–2 构造的完整组合博弈代数，任意有限不平等博弈 $G = \\{G^L \\mid G^R\\}$ 必须支持：<strong>任意部分和比较 $\\le$、唯一正则化简、开关热图冷却（Thermography）、以及微扰无穷小原子权（Atomic Weights）</strong>。
      </p>

      <h2>13.1 任意博弈偏序与唯一正则化简（Canonical Form）</h2>
      <p>
        由 Conway 归纳定义，两博弈满足偏序 $G \\le H$ 当且仅当：
        $$\\forall G^L,\\ H \\not\\le G^L \\qquad\\text{且}\\qquad \\forall H^R,\\ H^R \\not\\le G$$
        由此即可对任意节点集合化简为<strong>全局唯一的最简正则形式</strong>：
      </p>
      <ul>
        <li><strong>删去劣选项（Dominated Options）</strong>：若 $G^{L_1} \\le G^{L_2}$，则在 $G^L$ 中保留更优的 $G^{L_2}$ 即可（Right 对称保留极小元）。</li>
        <li><strong>绕过可逆步（Reversible Moves）</strong>：若存在 $G^L$ 的一个右后继 $G^{LR} \\le G$，说明 Left 只要走这步、Right 立即可以反制到不优于原局面 $G$ 的 $G^{LR}$，于是可直接用 $G^{LR}$ 的全部左选项替换 $G^L$；对 Right 对称若 $\\exists G^{RL} \\ge G$ 则替换为 $R(G^{RL})$，迭代直至不动点！</li>
      </ul>

      <h2>13.2 热图（Thermographs）、Cooling 与 Thermostrat</h2>
      <div class="callout theorem">
        <div class="callout-title">Conway 冷却公式与 Thermograph 边界递归</div>
        <p>
          给定温度税收 $t \\ge 0$，冷却博弈 $G_t$ 对数字维持不变 $x_t = x$，否则：
          $$G_t = \\left\\{ G^L_t - t \\;\\middle|\\; G^R_t + t \\right\\}$$
          直到最小的冻结温度 $t = t(G)$ 时 $G_t$ 无穷接近某个数字 $m(G)$（称均值 Mean Value），之后所有 $t &gt; t(G)$ 均冻结为垂直桅杆 $m(G)$。左边界 $L_G(t) = \\max_{G^L}(R_{G^L}(t) - t)$，右边界 $R_G(t) = \\min_{G^R}(L_{G^R}(t) + t)$。
        </p>
      </div>
      ${DIAGRAMS.coolingAndAtomic()}
      <ul>
        <li><strong>Thermostrat 复合博弈逼近</strong>：面对很多热博弈求和 $\\sum G_i$，先合成右墙总和 $\\sum R_i(t)$ 与最大宽度 $W(t) = \\max_i (L_i(t)-R_i(t))$，取使 $R(t) + W(t)$ 最大的最小环境温度 $T$，并在该温度下挑出<strong>宽度最宽的热分支</strong>出招，理论保证与绝对最优终值的误差严格 $\\le \\max_i t(G_i)$。</li>
        <li><strong>Heating（升温逆算子）与热粒分解</strong>：对非数字博弈定义 $\\int^t G = \\{\\int^t G^L + t \\mid \\int^t G^R - t\\}$，例如 $\\frac{1}{2} + \\int^{3/2} * = \\{2 \\mid -1\\}$，将高温局面的温度临界相变拆解为粒子和（Norton Thermal Dissociation）。</li>
      </ul>

      <h2>13.3 全小博弈（All-Small）与 Norton 原子权</h2>
      <p>
        当每一非终态双方都有步可走（如 Mixed Hackenbush 花园、Toads-and-Frogs、Turn-and-Eatcake）时，局面全属无穷小，均值均为 $0$，普通热图失效。<strong>原子权（Atomic Weight, 记作 $\\operatorname{aw}(g)$）</strong>把局面按 $\\uparrow$ 的倍数精确度量化：
        $$\\operatorname{aw}(g) = \\text{“}\\{\\operatorname{aw}(G^L) - 2 \\mid \\operatorname{aw}(G^R) + 2\\}\\text{”}$$
        若按单纯规则算出的值为<strong>整数</strong>，还需与一个不在 $g$ 子局面中出现的<strong>远程星 $\\bigstar = *M$</strong> 比较偏心性（Eccentric Cases）：若 $g &gt; \\bigstar$，取严格不 $\\ge$ 所有 $\\operatorname{aw}(G^R)+2$ 的最大整数（如 $\\uparrow = \\{0\\mid *\\}$ 算出 $1$）；若 $g &lt; \\bigstar$，取严格不 $\\le$ 所有 $\\operatorname{aw}(G^L)-2$ 的最小整数。
      </p>

      ${renderCodeBlock("cpp/partizan_thermograph.hpp (核心片段：正则化简、Thermograph 冻结温度与原子权)", `
// 1. Conway 偏序 G <= H 记忆化判定
bool PartizanArena::leq(int g, int h) {
    if (g == h) return true;
    auto key = std::make_pair(g, h);
    if (auto it = leq_cache.find(key); it != leq_cache.end()) return it->second;
    for (int gl : nodes[g].L) if (leq(h, gl)) return leq_cache[key] = false;
    for (int hr : nodes[h].R) if (leq(hr, g)) return leq_cache[key] = false;
    return leq_cache[key] = true;
}

// 2. Thermograph、Cooling、Heating 与 Atomic Weight（以精确有理数 Rational 求解，完整实现见弹窗）
int PartizanArena::cool(int g, Rational t) {
    g = canonicalize(g);
    if (as_number(g).first) return g;
    auto tg = thermograph(g);
    if (t > tg.temperature) return from_rational_dyadic(tg.mean);
    int t_game = from_rational_dyadic(t);
    std::vector<int> L, R;
    for (int gl : nodes[g].L) L.push_back(sub(cool(gl, t), t_game));
    for (int gr : nodes[g].R) R.push_back(add(cool(gr, t), t_game));
    return make_canonical(std::move(L), std::move(R));
}

int PartizanArena::atomic_weight(int g) {
    g = canonicalize(g);
    if (g == ZERO) return ZERO;
    int far_star = nimber(remote_m_absent_from(g));
    int two = integer(2);
    std::vector<int> a_m2, d_p2;
    for (int gl : nodes[g].L) a_m2.push_back(sub(atomic_weight(gl), two));
    for (int gr : nodes[g].R) d_p2.push_back(add(atomic_weight(gr), two));
    int g0 = make_canonical(a_m2, d_p2);
    if (!as_integer(g0).first) return g0;
    if (gt(g, far_star)) return largest_int_not_geq_all(d_p2);
    if (lt(g, far_star)) return least_int_not_leq_all(a_m2);
    return g0;
}
      `)}
      <p>
        查看完整可编译模板：
        <button type="button" class="code-modal-trigger" data-cpp="cpp/partizan_thermograph.hpp">弹窗查看 cpp/partizan_thermograph.hpp 完整源码</button>
      </p>
    `
  },

  {
    id: "smith-octal-nimstring",
    num: "14",
    title: "广义无偏完全体：Smith 有环、八进制、Misère 商与 Nimstring",
    badge: "Winning Ways + Ferguson I 完全体",
    summary: "覆盖 Take-and-Break 八进制/十六进制算术周期、C.A.B. Smith 有环图广义 SG 定理与和游戏合成、Plambeck-Siegel 反常商幺半群以及完整 Nimstring 点格棋求解。",
    keywords: ["Octal", "Arithmetic Period", "Smith", "Loopy", "Misere Quotient", "Nimstring", "Dots and Boxes", "Dawson", "Kayles"],
    html: () => `
      <div class="chapter-meta">
        <span class="badge level-adv">完全体 · ICG 深水区</span>
        <span class="badge">参考：WW Ch. 4, 11–16 · Ferguson I.3.4</span>
      </div>
      <h1 id="main-heading" tabindex="-1">广义无偏完全体：Smith 有环、八进制、Misère 商与 Nimstring</h1>

      <h2>14.1 八进制博弈（Octal Games）与算术周期</h2>
      <p>
        在 <em>Winning Ways</em> Ch. 4 中，所有从单堆取走 $k$ 颗后允许分裂为 $0\\dots 3$ 堆的规则统称为八进制博弈 $d_0.d_1 d_2\\dots$（$d_k$ 的第 $j$ 二进制位为 $1$ 表示可留下 $j$ 个非空堆）：如 <strong>Dawson's Chess</strong> $= 0.137$（周期 $34$，预周期 $\\le 52$）、<strong>Kayles</strong> $= 0.77$（周期 $12$）、<strong>Guiles</strong> $= 0.6$。若允许堆数不减反增（如 Lasker's Nim），周期规律进一步推广为<strong>算术周期（Arithmetic Periodicity）</strong>：$g(n + \\lambda) = g(n) + d\\ (\\forall n \\ge \\mu)$。
      </p>

      <h2>14.2 C.A.B. Smith 有环广义 SG 定理（Ferguson I.3.4 / WW Ch. 12）</h2>
      ${DIAGRAMS.smithLoopyAndQuotient()}
      <p>
        第 07 章针对单局有环图使用三色逆推；若要把<strong>多个允许无限绕圈（平局）的无偏有向图博弈求和</strong>，必须使用 C.A.B. Smith 定理为每个顶点赋予有限值 $g(u) \\in \\mathbb{Z}_{\\ge 0}$ 或带逃生集合的无限标号 $\\infty(S)$（其中 $S$ 为一步可达的有限 SG 值集合）：
      </p>
      <ul>
        <li><strong>分层核不动点求解</strong>：按 $m = 0, 1, 2, \\dots$ 逐层筛选已涵盖 $\\{0\\dots m-1\\}$ 后继的未定节点；只有当某个节点的所有仍未定后继都已具备通往“本层确定为 $m$ 的节点”的退路（<code>EscapedToM</code>）时，该节点才能安全赋予 $g(u) = m$，严格避免伪周期死循环。</li>
        <li><strong>复合和规则</strong>：两个有限值直接异或；$\\infty(S) + *k$ 对先手<strong>必胜当且仅当 $k \\in S$</strong>（否则为平局 Draw）；两个以上无限分量相加 $\\infty(S_1) + \\infty(S_2)$ 恒为<strong>平局</strong>。</li>
      </ul>

      <h2>14.3 Plambeck–Siegel 一般 Misère Quotient 商幺半群</h2>
      <p>
        当反常规则下允许分裂成多堆（如反常版 Kayles / Dawson）时，第 01 章的 SJ 定理失效。我们根据 Plambeck–Siegel 不可区分性（Indistinguishability）：定义 $X \\equiv Y \\iff \\forall$ 上下文残局 $Z$，Misère 胜负 $o^-(X+Z) = o^-(Y+Z)$，将全部局面压缩为有限可交换商幺半群 $\\mathcal{Q}(G)$ 与必败核 $\\mathcal{P}$。
      </p>

      <h2>14.4 点格棋（Dots-and-Boxes）与 Nimstring 完整求解</h2>
      <p>
        利用边对偶映射把棋盘变成若干带“通向地面弦”的硬币节点图，捕捉任意硬币的最后一条弦即可获得连续出手权。在长链较多的高手残局中适用 Double-Cross 奇偶制御律；在小残局上直接按连击状态拓展回溯即可算出<strong>精确分差</strong>与 <strong>Nimstring 正常 SG 值</strong>。
      </p>

      ${renderCodeBlock("cpp/misere_loopy_octal.hpp (核心片段：Smith 有环 SG 与 Octal 算术周期探测)", `
// 1. SmithLoopySG: 按 mex m = 0, 1, 2... 逐层求可逃逸核不动点（sg[u] = -1 表示 infinity）
void SmithLoopySG::solve() {
    sg.assign(n, -1);
    std::vector<std::vector<int>> radj(n);
    for (int u = 0; u < n; ++u) for (int v : adj[u]) radj[v].push_back(u);
    for (int m = 0;; ++m) {
        std::vector<bool> has_all(n, false), in_final(n, false), escaped(n, false);
        std::vector<int> rem_unassigned(n, 0);
        for (int u = 0; u < n; ++u) if (sg[u] == -1) {
            std::vector<bool> seen(m, false); int cnt = 0;
            for (int v : adj[u]) {
                if (sg[v] >= 0 && sg[v] < m && !seen[sg[v]]) { seen[sg[v]] = true; ++cnt; }
                else if (sg[v] == -1) ++rem_unassigned[u];
            }
            if (cnt == m) has_all[u] = true;
        }
        std::queue<int> q;
        for (int u = 0; u < n; ++u) if (sg[u] == -1 && has_all[u] && rem_unassigned[u] == 0) {
            in_final[u] = true; q.push(u);
        }
        int added = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop(); sg[u] = m; ++added;
            for (int p : radj[u]) if (sg[p] == -1 && !in_final[p] && !escaped[p]) {
                escaped[p] = true;
                for (int pp : radj[p]) if (sg[pp] == -1 && !in_final[pp] && !escaped[pp]) {
                    if (--rem_unassigned[pp] == 0 && has_all[pp]) { in_final[pp] = true; q.push(pp); }
                }
            }
        }
        if (added == 0) break;
    }
}
      `)}
      <p>
        <button type="button" class="code-modal-trigger" data-cpp="cpp/misere_loopy_octal.hpp">弹窗查看 cpp/misere_loopy_octal.hpp 完整源码</button>
      </p>
    `
  },

  {
    id: "ferguson-zero-sum-complete",
    num: "15",
    title: "完全矩阵、行为策略与随机递归博弈（Ferguson II 完全体）",
    badge: "Ferguson Part II + App. 2 完全体",
    summary: "涵盖原对偶混合策略向量 (p*, q*) 抽取、2×n 下包络 O(n log n)、Brown-Robinson 虚拟对弈、不完全信息 Kuhn 树行为策略、Shapley 随机博弈 Bellman 压缩及 Concave-Convex 连续博弈。",
    keywords: ["Simplex", "Mixed Strategy", "2xn Envelope", "Fictitious Play", "Kuhn Tree", "Behavioral Strategy", "Shapley Stochastic", "Concave-Convex"],
    html: () => `
      <div class="chapter-meta">
        <span class="badge level-adv">完全体 · 连续与随机零和</span>
        <span class="badge">参考：Ferguson Part II Ch. 2–7 &amp; Appendix 2</span>
      </div>
      <h1 id="main-heading" tabindex="-1">完全矩阵、行为策略与随机递归博弈（Ferguson II 完全体）</h1>

      <h2>15.1 完整原对偶混合策略抽取与 $2 \\times n$ 几何包络</h2>
      <p>
        第 08 章的 <code>matrix_game_simplex.hpp</code> 只返回了博弈值 $V$。利用 Ferguson II.4.5 的<strong>全交换基底单纯形表格（Exchange-Pivot Tableau）</strong>，每次旋转交换 <code>row_var</code> 与 <code>col_var</code> 基标签后，可以直接同时从右侧常数列与底部检验行一次抽取出<strong>行玩家最优混合策略 $\\mathbf{p}^*$ 与列玩家最优混合策略 $\\mathbf{q}^*$</strong>（并预处理鞍点直解与迭代严格/弱支配消去）。对仅 $2$ 行或 $2$ 列的矩阵，直接通过三分/包络交点公式即可求解。
      </p>

      <h2>15.2 Brown–Robinson 虚拟对弈与行为策略（Kuhn Tree）</h2>
      ${DIAGRAMS.fergusonShapleyBehavioral()}
      <ul>
        <li><strong>Fictitious Play（虚拟对弈，II.4.7）</strong>：双方每轮都把对手历史上各纯策略出现的经验频率作为对方混合策略的预测，并选出自己的最优纯策略回应。经验分布向量以次线性速率收敛至 Nash 均衡，无需显式构造大矩阵 LP。</li>
        <li><strong>不完全信息 Kuhn 树与行为策略（II.5.8）</strong>：在扑克等博弈中，玩家无法分辨自己处于同一**信息集（Information Set）**中的哪个实际节点（例如图 15.1 右侧不知 P1 是好牌还是差牌在加注）。枚举信息集决策映射将其化归策略矩阵即可精准解出最佳诈唬（Bluff）与跟注（Call）混合比例；只要游戏具备完美记忆（Perfect Recall），行为策略与全局混合策略等价。</li>
      </ul>

      <h2>15.3 Shapley 随机博弈与连续凹凸（Concave–Convex）博弈</h2>
      <ul>
        <li><strong>Shapley 随机博弈（II.6 + Appendix 2）</strong>：状态图中每个状态 $k$ 内包含一个局部零和矩阵博弈，选出 $(i, j)$ 后获得即时收益 $r_{ij}^{(k)}$ 并以概率 $P_{ij}^{(k)}(\\ell)$ 转移到下一个状态 $\\ell$（满足正停机概率 $s &gt; 0$ 或贴现因子 $\\gamma &lt; 1$）。Bellman 算子 $T(v)_k = \\operatorname{Val}(M_k(v))$ 在 $\\|\\cdot\\|_\\infty$ 范数下压缩因子至多为 $1 - s &lt; 1$，由 Banach 压缩映像原理从 $v^{(0)}=0$ 值迭代必指数级收敛到唯一解！</li>
        <li><strong>Concave–Convex 连续核函数（II.7.3）</strong>：若收益核 $A(x,y)$ 在紧区间上关于 $x$ 严格凹、关于 $y$ 严格凸，由 Sion 极小极大定理双方均存在<strong>纯策略最优解</strong>，可用内外双层三分直接锁定鞍点。</li>
      </ul>

      ${renderCodeBlock("cpp/zero_sum_complete.hpp (核心片段：Shapley 随机收缩迭代与 Brown–Robinson Fictitious Play)", `
// 1. Shapley 随机零和博弈 Bellman 收缩迭代 (v_k <- Val(M_k(v)))
std::pair<std::vector<double>, std::vector<MatrixGameSolution>>
ShapleyStochasticGame::solve(double tol, int max_iter) const {
    std::vector<double> v(n_states, 0.0), nv(n_states, 0.0);
    std::vector<MatrixGameSolution> sols(n_states);
    for (int it = 0; it < max_iter; ++it) {
        double max_diff = 0.0;
        for (int k = 0; k < n_states; ++k) {
            const auto &st = states[k];
            std::vector<std::vector<double>> mat(st.m, std::vector<double>(st.n, 0.0));
            for (int i = 0; i < st.m; ++i)
                for (int j = 0; j < st.n; ++j) {
                    mat[i][j] = st.reward[i][j];
                    for (int nxt = 0; nxt < n_states; ++nxt) mat[i][j] += st.trans[i][j][nxt] * v[nxt];
                }
            sols[k] = solve_matrix_game_full(mat);
            nv[k] = sols[k].value;
            max_diff = std::max(max_diff, std::abs(nv[k] - v[k]));
        }
        v = nv;
        if (max_diff < tol) break;
    }
    return {v, sols};
}
      `)}
      <p>
        <button type="button" class="code-modal-trigger" data-cpp="cpp/zero_sum_complete.hpp">弹窗查看 cpp/zero_sum_complete.hpp 完整源码</button>
      </p>
    `
  },

  {
    id: "nash-coalitional-solitaire",
    num: "16",
    title: "一般和均衡、寡头、联盟核心/Shapley 与谜题（Ferguson III–IV & WW IV）",
    badge: "Ferguson III–IV + Winning Ways III–IV 完全体",
    summary: "涵盖双矩阵严格劣策略迭代消去 IESDS、纯/混合 Nash 均衡、Cournot/Bertrand/Stackelberg 寡头、TU/NTU 谈判、Core/Shapley Value/Nucleolus，以及 Shannon Switching、Peg Solitaire、DLX 与 Game of Life。",
    keywords: ["Nash Equilibrium", "IESDS", "Cournot", "Stackelberg", "Core", "Shapley Value", "Nucleolus", "Shannon Switching", "Peg Solitaire", "DLX", "Game of Life"],
    html: () => `
      <div class="chapter-meta">
        <span class="badge level-adv">完全体 · 非合作/合作与谜题代数</span>
        <span class="badge">参考：Ferguson III–IV, App. 1 &amp; 3 · WW Vol. 3 Ch. 17–22 &amp; Vol. 4</span>
      </div>
      <h1 id="main-heading" tabindex="-1">一般和均衡、寡头、联盟核心 / Shapley 与谜题</h1>

      <h2>16.1 双矩阵 Nash 均衡、IESDS 与双寡头经济学模型（Ferguson Part III）</h2>
      <p>
        在两人一般和博弈 $(A, B)$ 中，由 Brouwer 不动点定理（Ferguson Appendix 3）有限博弈必至少存在一个混合策略 Nash 均衡；并可按以下精确方法求取与筛选（收益尺度均由 Appendix 1 <strong>vNM 期望效用公理</strong>支撑）：
      </p>
      <ul>
        <li><strong>严格劣策略迭代消去（IESDS）与安全水平（Safety Levels）</strong>：反复删除对己方严格更差的纯策略（不损害理性纳什结果），并用各自零和矩阵算出保证底线 $\\operatorname{Val}(A), \\operatorname{Val}(B^\\top)$。</li>
        <li><strong>支撑集枚举求所有纯/混合 Nash 均衡</strong>：遍历大小相等的策略支撑子集 $(I, J)$，列写无差异线性方程组 $\\sum_{j\\in J} A_{ij} q_j = v_1$ 与 $\\sum_{i\\in I} p_i B_{ij} = v_2$ 并校验非负性及所有越界纯策略无利可图。</li>
        <li><strong>寡头竞争与 Nash 谈判</strong>：一键解析求解同时定产的 <strong>Cournot 均衡</strong>、先发领导者占优的 <strong>Stackelberg 模型</strong>、差异化定价 <strong>Bertrand 模型</strong> 以及满足公理最大积 $\\max (u_1 - d_1)(u_2 - d_2)$ 的 <strong>NTU 合作谈判解</strong>。</li>
      </ul>

      <h2>16.2 多人联盟博弈：Core 核心、Shapley Value 与 Nucleolus 核仁（Ferguson Part IV）</h2>
      ${DIAGRAMS.nashCoalitionShapley()}
      <p>
        当 $n$ 名玩家形成联盟 $S \\subseteq N$ 拥有特征函数收益 $v(S)$ 时（也可由任意多人策略式通过联盟安全值 $v(S) = \\operatorname{Val}(\\sum_{i\\in S} u_i)$ 转化而来），三大核心解概念各有通用算法：
      </p>
      <ul>
        <li><strong>Shapley Value 与 Shapley–Shubik 权力指数</strong>：按玩家边际加入顺序全排列期望，在 $O(n\\cdot 2^n)$ 内精准算出唯一满足对称、哑元、可加性与效率公理的分配 $\\phi_i = \\sum_{S\\not\\ni i}\\frac{|S|!(n-1-|S|)!}{n!}(v(S\\cup\\{i\\})-v(S))$（竞赛期望贡献拆分亦可直接套用其结构）。</li>
        <li><strong>Core（核心）判定</strong>：寻找总和 $x(N)=v(N)$ 且无人联盟反叛 $\\forall S,\\ x(S) \\ge v(S)$ 的分配向量。极大极小化最大不满 $\\max_S (v(S)-x(S))$ 本质上正好等价于一个联盟-玩家<strong>两人零和矩阵博弈</strong>（可直接用矩阵单纯形求极小核心点并判定非空性！）。</li>
        <li><strong>Nucleolus（核仁）</strong>：在核心上按降序<strong>字典序极小化全部 $2^n-2$ 个联盟的不满度向量 $e(S, x) = v(S) - x(S)$</strong>，无论核心是否为空均唯一存在。</li>
      </ul>

      <h2>16.3 <em>Winning Ways</em> Vol. 3–4 专属图论与单人谜题算法补全</h2>
      <ul>
        <li><strong>Shannon Switching Game（拟阵开关抢边，WW Ch. 22）</strong>：Connection 试图连通 $(s, t)$，Cut 试图断绝之。由 Lehman 定理，后手 Connection 必胜当且仅当图中存在包含 $\\{s, t\\}$ 的子图能<strong>边不交地分解为两棵生成树（2-tree clump）</strong>；通过 Edmonds 双森林拟阵交增广算法探测虚拟边 $(s, t)$ 能否增广即可多项式级精准判定先/后手胜负！</li>
        <li><strong>Chomp!（WW Ch. 18）</strong>：除通用策略窃取存在性外，内置矩形网格状压精确胜步枚举器。</li>
        <li><strong>独立钻石棋 Pagoda 势能与双向 BFS（WW Vol. 4 Ch. 23）</strong>：自动校对任意 Pagoda 单调不等式 $p_a + p_b \\ge p_c$ 以毫秒级证伪不可达布局，并用双向 BFS 搜索可行最短跳棋路径。</li>
        <li><strong>Soma 方块多联骨牌精确覆盖（DLX, WW Vol. 4 Ch. 24）&amp; Conway 生命游戏（WW Vol. 4 Ch. 25）</strong>：附带 Knuth Dancing Links 通用精确覆盖框架及生命游戏振荡器/飞船周期判环器。</li>
      </ul>

      ${renderCodeBlock("cpp/general_sum_coalitional.hpp & cpp/puzzles_solitaire.hpp (核心片段：Shapley 值与极限核心/开关博弈)", `
// 1. O(n * 2^n) 计算多人联盟博弈 Shapley Value
std::vector<double> CoalitionalGame::shapley_value() const {
    std::vector<double> fact(n + 1, 1.0), phi(n, 0.0);
    for (int i = 1; i <= n; ++i) fact[i] = fact[i - 1] * i;
    int full = (1 << n) - 1;
    for (int mask = 0; mask <= full; ++mask) {
        int sz = __builtin_popcount(static_cast<unsigned>(mask));
        double w = fact[sz] * fact[n - 1 - sz] / fact[n];
        for (int i = 0; i < n; ++i)
            if (!((mask >> i) & 1)) phi[i] += w * (v[mask | (1 << i)] - v[mask]);
    }
    return phi;
}

// 2. Core 非空性与最小超额分配（归约到矩阵博弈）+ ShannonSwitchingGame / PegSolitaireSolver / DLX
//    auto [in_core, pt] = cg.least_core_or_nucleolus_init();
//    ShannonSwitchingGame sh(n); sh.short_wins_second(s, t); sh.short_wins_first(s, t);
//    PegSolitaireSolver peg(cells); peg.solve(start_mask, goal_mask);
      `)}
      <p>
        <button type="button" class="code-modal-trigger" data-cpp="cpp/general_sum_coalitional.hpp">弹窗查看 cpp/general_sum_coalitional.hpp</button>
        &nbsp;
        <button type="button" class="code-modal-trigger" data-cpp="cpp/puzzles_solitaire.hpp">弹窗查看 cpp/puzzles_solitaire.hpp</button>
      </p>
    `
  },

  {
    id: "cp-contest-advanced",
    num: "17",
    title: "CF / AtCoder / 洛谷竞赛高阶实战模型全录",
    badge: "Codeforces · AtCoder · 洛谷/NOI 专题",
    summary: "补齐全部三大 OJ 高分博弈模型：Every-SG、CF455B 双状态串联、01-Trie 全局异或 MEX、AGC048D 阈值区间 DP、P3210 单调栈消峰、P4363 轮廓线 DP、Mousetrap 堵边捉鼠、AGC014D 匹配染色、AGC045A 线性基、P2490 数位 DP 计数与多人对抗。",
    keywords: ["Every-SG", "01Trie", "P6665", "AGC048D", "P3210", "P4363", "Mousetrap", "CF1404B", "CF455B", "AGC045A", "AGC014D", "AGC002E", "P1290", "P2490"],
    html: () => `
      <div class="chapter-meta">
        <span class="badge level-adv">完全体 · 竞赛真题大满贯</span>
        <span class="badge">参考：Codeforces Div.1 · AtCoder AGC/ARC · 省选 / 集训队</span>
      </div>
      <h1 id="main-heading" tabindex="-1">CF / AtCoder / 洛谷竞赛高阶实战模型全录</h1>
      <p>
        把教材理论搬到限时评测赛场时，出题人最常把博弈论与<strong>数据结构、树形 DP、区间消去、状压与数位 DP</strong>深度耦合。本专题集中梳理各大 OJ 中高频考察却容易遗漏的 14 种高阶实战模型，并全部配套即插即用 C++20 模板（<button type="button" class="code-modal-trigger" data-cpp="cpp/cp_advanced_games.hpp">cpp/cp_advanced_games.hpp</button>）。
      </p>

      ${DIAGRAMS.cpAdvancedVisuals()}

      <h2>17.1 SG 变体双星：Every-SG 与 Win/Lose 多轮串联</h2>
      <ul>
        <li><strong>Every-SG（同时推进所有未结束的子游戏，HDU 3595）</strong>：胜者希望尽快在<strong>奇数步</strong>取胜、负者希望把终局拖长但仍被迫使<strong>必胜分量拉最长、必败分量放最短</strong>。全剧先后手由各独立分量最优步数最大值 $\\max_i \\text{step}_i$ 的奇偶性决定！</li>
        <li><strong>Win / Lose 双状态机串联（CF455B <em>A Lot of Games</em>）</strong>：玩 $K$ 局且败者下局先手。在 Trie / DAG 上同时递推 <code>can_force_win</code> 与 <code>can_force_lose</code>：若两者皆真，先手前 $K-1$ 局全故意自杀保留先手权，第 $K$ 局直接收割必胜；若仅可必胜不可必败，则随 $K$ 奇偶交替。</li>
      </ul>

      <h2>17.2 01-Trie 合并 + 全局异或懒标记求树上 MEX（洛谷 P6665 / COT3）</h2>
      <p>
        在树上删点并剪除到根路径的问题中，兄弟子树的独立 SG 异或和需要直接整体注入后继集合中。利用 <strong>01-Trie</strong> 的 <code>apply_xor</code> 懒标记（某位为 1 时下传交换左右儿子）、<code>merge</code> 合并所有子树的后继 SG 集合，并在 $O(\\log V)$ 内通过判断左子树叶节点数是否已满 $2^b$ 查找<strong>全局 <code>mex</code></strong>（注意避免动态扩容引用失效！）。
      </p>

      <h2>17.3 区间 / 序列 / 轮廓线博弈优化</h2>
      <ul>
        <li><strong>阈值对调区间 DP（AGC048D <em>Pocky Game</em>）</strong>：面对左右端取任意正数石子的序列，状态值域 $10^9$ 无法存下。反设 $f_{l,r}$ 为区间 $[l,r]$ 使先手必胜<strong>所需左侧最小石子数</strong>（对称设 $g_{l,r}$），仅以 $O(n^2)$ 即可判定全局胜负。</li>
        <li><strong>双向栈与双端队列单调消峰（P3210 [HNOI2010] 取石头游戏）</strong>：数列中的 $0$ 将残局切成封闭端栈与双端自由队列；对局部上凸峰 $x \\le y \\ge z$，双方最优取舍必然先后绑定拿走，等价坍缩为单点 $x + z - y$，配合栈边残留配对一次扫平。</li>
        <li><strong>轮廓线状压 Minimax DP（P4363 [九省联考 2018] 一双木棋）</strong>：用长度为 $h+w$ 的二进制轮廓串（<code>0</code>=上移，<code>1</code>=右移）刻画全部阶梯合法棋盘状态（总数仅 $\\binom{h+w}{h}$），把合法凹角落子精确对应为把相邻 bit 串 <code>01</code> 翻转为 <code>10</code>。</li>
      </ul>

      <h2>17.4 树上追逃、堵边、半径压制与匹配染色</h2>
      <ul>
        <li><strong>堵边捉鼠树形 DP + 二分（P4654 / CEOI2017 Mousetrap）</strong>：老鼠走脏走廊不能回头，管理员按操作步数限制二分阈值 $T$，结合子树次大值转移 $f[u] = \\text{smx} + \\text{deg}[u] - 1$ 检验能否用沿途剩余堵路机会挡死所有高代价分支。</li>
        <li><strong>树上双半径追捕（CF1404B <em>Tree Tag</em>）</strong>：若初始距离 $\\le d_a$、树直径 $\\le 2d_a$ 或 $d_b \\le 2d_a$，追捕者均可靠中心半径覆盖直接锁死对方。</li>
        <li><strong>树上黑白染色完美匹配（AGC014D）</strong>：后手（Black）能否完全消除白方孤立连通块，充要条件正是整棵树存在<strong>完美匹配</strong>（后手对每条匹配边对称回应即可）。</li>
      </ul>

      <h2>17.5 高维构造不变量、欧几里得、数位 DP 计数与多人对抗</h2>
      <ul>
        <li><strong>倒序线性基（AGC045A <em>Xor Battle</em>）</strong>：从最后一个操作者倒序维护保证能稳住 XOR=0 的线性空间基，遇想破坏者若向量不在空间张成内则破坏者直接获胜。</li>
        <li><strong>Young 图与欧几里得博弈</strong>：<strong>AGC002E <em>Candy Piles</em></strong> 把删最大堆/全体减 $1$ 化为网格右上行走到主对角线前沿奇偶判断；<strong>P1290 欧几里得博弈</strong> 利用 $a \\ge 2b$ 控余数奇偶在 $O(\\log a)$ 递归求解。</li>
        <li><strong>数位 DP $k$-Nim 组合计数（P2490 / P5363）</strong>：将黑白棋/移动金币间隔转化为 Moore $\\text{Nim}_k$，按二进制低位到高位做背包计数每位选中 $\\equiv 0 \\pmod{k+1}$ 堆并乘以组合数。</li>
        <li><strong>多人向量归纳（$K$-Player Tuple DAG）</strong>：多人非零和树/DAG 自底向上维护 $K$ 维收益向量，当前行动者从子节点选自己分量最大者即可。</li>
      </ul>

      ${renderCodeBlock("cpp/cp_advanced_games.hpp (核心片段：01-Trie 全局 MEX · AGC048D 阈值 DP · P4363 轮廓线)", `
// 1. 01-Trie 全局异或 MEX (避免 vector 扩容引用失效，insert/merge 均返回新根 ID)
int global_mex(int u, int bit = MAX_BITS - 1) {
    if (u == -1 || bit < 0) return 0;
    push_down(u, bit);
    int left_full = 1 << bit;
    int c0 = (pool[u].ch[0] != -1) ? pool[pool[u].ch[0]].cnt : 0;
    if (c0 < left_full) return global_mex(pool[u].ch[0], bit - 1);
    return left_full + global_mex(pool[u].ch[1], bit - 1);
}

// 2. AGC048D Pocky Game 阈值对调区间 DP
inline bool pocky_game_first_wins(const std::vector<long long> &a) {
    int n = static_cast<int>(a.size());
    std::vector<std::vector<long long>> f(n, std::vector<long long>(n, 1)), g = f;
    for (int len = 2; len <= n; ++len) {
        for (int l = 0; l + len - 1 < n; ++l) {
            int r = l + len - 1;
            f[l][r] = (a[r] < g[l][r - 1]) ? 1 : f[l + 1][r] + (a[r] - g[l][r - 1] + 1);
            g[l][r] = (a[l] < f[l + 1][r]) ? 1 : g[l][r - 1] + (a[l] - f[l + 1][r] + 1);
        }
    }
    return a[0] >= f[0][n - 1];
}
// 其余 12 个模型（Every-SG, CF455B, P3210, P4363, Mousetrap, AGC045A, P2490 等）完整模板见下方弹窗
      `)}
      <p>
        <button type="button" class="code-modal-trigger" data-cpp="cpp/cp_advanced_games.hpp">弹窗查看 cpp/cp_advanced_games.hpp 完整 450+ 行源码</button>
      </p>
    `
  }
];
