import { renderCodeBlock } from "./utils.js";
import { DIAGRAMS } from "./diagrams.js";

export const EPILOGUE_CHAPTERS = [
  {
    id: "onag-ww-ferguson-epilogue",
    num: "24",
    title: "ONAG 复合微小数 · WW3 硬币棋盘 · Ferguson 终局",
    badge: "原著补遗终章 · 理论闭环",
    summary:
      "补全《On Numbers and Games》第 14–15 章复合博弈（Conjunctive Remoteness / Continued Conjunctive Suspense / Selective）与非阿基米德微小数 Tiny (+_x) / Miny (-_x)；《Winning Ways Vol.3》Mock Turtles Odious 闭式、Acrostic Twins、Fox & Geese 有限步图极小极大、Magic 15 与 Lewthwaite 匹配奇偶；以及《Thomas S. Ferguson》Latin Square 零和闭式、TU 讨价还价、Shapley λ-Transfer NTU 解与 All-In 扑克终局。",
    keywords: [
      "ONAG",
      "Remoteness",
      "Suspense",
      "Conjunctive",
      "Selective",
      "Tiny",
      "Miny",
      "Mock Turtles",
      "Odious",
      "Acrostic Twins",
      "Fox and Geese",
      "Magic 15",
      "Lewthwaite",
      "Latin Square",
      "TU",
      "NTU",
      "Shapley Lambda Transfer",
      "All-In Endgame"
    ],
    html: () => `
      <div class="chapter-meta">
        <span class="badge level-adv">理论完备终章 · ONAG · WW3 · Ferguson</span>
        <span class="badge">参考：ONAG Ch.14–15 · WW Vol.3 Ch.14, 19–22 · Ferguson Part II §2.5 &amp; III §4.2–4.4</span>
      </div>
      <h1 id="main-heading" tabindex="-1">ONAG 复合规则、微小数序列、WW3 硬币棋盘与 Ferguson 终局</h1>
      <p>
        在标准析取和（Disjunctive Sum，每步任选一个分量走）之外，Conway <em>ONAG</em> 第 14 章完整刻画了 Steinhaus 提出的其余三大复合和规则；第 15 章给出了比所有 $\\uparrow, \\Uparrow$ 都“无穷小”的超微序列 $+_x$；<em>Winning Ways</em> 卷三补全了硬币翻面高阶棋盘与经典对抗游记；Ferguson 第 II–III 部分则以 Shapley $\\lambda$-Transfer 与德州扑克 All-In 残局收束非可转移效用（NTU）合作理论。
      </p>

      ${DIAGRAMS.epilogueCompoundAndBoards()}

      <section class="card">
        <h2>一、ONAG Ch. 14–15：三大复合博弈不变量与 Tiny/Miny 非阿基米德序</h2>
        <div class="table-wrap">
          <table>
            <thead>
              <tr>
                <th scope="col">复合和 / 游戏算子</th>
                <th scope="col">单步规则（$G = G_1 \\circ G_2$）</th>
                <th scope="col">核心不变量与胜负判定</th>
              </tr>
            </thead>
            <tbody>
              <tr>
                <td><strong>Conjunctive Normal (早停合取)</strong></td>
                <td>必须同时在<strong>所有</strong>尚非终局的分量各走一步；任意一个分量终止则全盘立即结束（无后续分胜负）</td>
                <td>Steinhaus Normal Remoteness $R_N(u)$：能必胜则取后继最小<strong>偶数</strong> $+1$（快胜），必败则取最大<strong>奇数</strong> $+1$（拖延）。多局合取 $R_N(G) = \\min_i R_N(G_i)$ 为奇先手胜。</td>
              </tr>
              <tr>
                <td><strong>Conjunctive Misère (早停反常合取)</strong></td>
                <td>同上同时各走一步，任一分量触底时<strong>反常判最后走者输</strong>（即停在终局的当前行动者胜）</td>
                <td>Misère Remoteness $R_M(u)$（终局置 $0$，胜者偏好偶数步数、负者偏好奇数步数）：$R_M(G) = \\min_i R_M(G_i)$ 为<strong>偶</strong>先手胜。</td>
              </tr>
              <tr>
                <td><strong>Continued Conjunctive (持续合取)</strong></td>
                <td>每个未结束的分量都必须各走一步，已终止的分量原地停表，直至<strong>全部</strong>分量皆终止（即竞赛中常见的 <strong>Every-SG</strong>）</td>
                <td>Suspense 数 $S_N(u) / S_M(u)$：全赢优先<strong>拖最长</strong>（后继奇/偶对应最大步数），全输优先<strong>速死</strong>（对应最小步数）；整体 $S(G) = \\max_i S(G_i)$。</td>
              </tr>
              <tr>
                <td><strong>Selective Normal (选择和)</strong></td>
                <td>每回合任选一个非空<strong>子集</strong>的分量同时走一步（可走 1 个或多个，不可 0 个）</td>
                <td>只要至少存在一个单分量可先手必胜（$\\exists i,\\ R_N(G_i) \\equiv 1 \\pmod 2$），先手把所有必胜分量一次走成必败态即可直接锁胜。</td>
              </tr>
              <tr>
                <td><strong>Tiny $+_x$ 与 Miny $-_x$（ONAG Ch. 15）</strong></td>
                <td>对正整数或二进有理数 $x \\gt 0$，定义 $+_x = \\{0 \\mid \\{0 \\mid -x\\}\\}$，$\\,-_x = -(+_x) = \\{\\{x \\mid 0\\} \\mid 0\\}$</td>
                <td>若 $0 \\lt x \\lt y$，则任意有限个 $k \\cdot +_y \\ll +_x \\ll \\uparrow \\ll 2^{-n}$！多重微小和胜负只取决于<strong>最小正/负索引 $x_{\\min}$ 的净重系数 $\\sum c_i$ 符号</strong>（首非零字典序）。</td>
              </tr>
            </tbody>
          </table>
        </div>
        <div class="callout info">
          <strong>精度防坑：</strong>在 <code>CompoundGameEngine</code> 中对多分量先做逆拓扑排序：对于有平局的公平 DAG 无环假设仅要求强连通先缩或无环；$O(V+E)$ 一次遍历即同时算出 Normal/Misère 两套 Remoteness 与 Suspense（共 4 个表）。
        </div>
      </section>

      <section class="card">
        <h2>二、Winning Ways Vol. 3：Mock Turtles、Acrostic Twins 与经典棋盘模型</h2>
        <ul>
          <li>
            <strong>Mock Turtles（$n$ 枚一维翻硬币，每次翻 $\\le 3$ 枚且最右枚必须由 H 翻 T，WW Vol. 3 Ch. 14）：</strong>位置 $n$（$0$-indexed）的单币 SG 值为严格精确的 <em>Odious 数</em>：$2n$ 与 $2n+1$ 中<strong>二进制 popcount 为奇数</strong>的那一个！（例如 $n=0 \\to 1$，$n=1 \\to 2$，$n=2 \\to 4$，$n=3 \\to 7$，$n=4 \\to 8 \\dots$）。只要所有正面（H）位置之 $g(n)$ 异或和非 $0$，先手必胜。
          </li>
          <li>
            <strong>Acrostic Twins（二维格点翻 2 枚且必须在同行左侧或同列上方）：</strong>由于合法操作永远等价于在一维行或一维列中把 $(r,c)$ 变为更小坐标的孪生硬币（无交叉斜翻），SG 值精准坍缩为 $g(r, c) = r \\oplus c$（可通过全盘状态掩码 DP 在 $3\\times 3$ 棋盘逐比特校验）。
          </li>
          <li>
            <strong>Fox and Geese（WW Vol. 3 Ch. 19，棋盘黑格困狐）：</strong>在 $N \\times N$（$N=4, 6$ 或规范残局）黑白棋盘上，底行一群鹅（每步只可向前斜走一格）围堵能四向斜走的单一狐狸；<code>FoxAndGeeseSolver</code> 以 <code>(rank_sum_cutoff + sorted_geese_mask + fox_cell + turn)</code> 状态做严格极小极大搜索，验证 $6\\times 6$ 下 $3$ 只鹅先行能否将底部狐狸彻底堵死。
          </li>
          <li>
            <strong>Magic 15 与 Lewthwaite's Game（WW Vol. 3 Ch. 22）：</strong>Magic 15（两人轮流从 $1\\dots 9$ 拿数先凑齐三数之和 $= 15$）通过洛书九宫格同构映射精确等价于 $3\\times 3$ 井字棋（先手最优必定和局 $=0$）；$n\\times n$ 网格 Lewthwaite 滑块空位博弈等价于二分棋盘删掉唯一初始空格后的最大匹配：偶数棋盘总为 $1$ 个偶分量，奇尺寸 $(2k+1)^2$ 在 $(r+c)$ 为<strong>偶</strong>（含中心）时余奇点数呈完美匹配（<strong>后手必胜</strong>），$(r+c)$ 为奇时余下孤立增广点（<strong>先手必胜</strong>）。
          </li>
        </ul>
      </section>

      <section class="card">
        <h2>三、Ferguson Part II §2.5 &amp; Part III §4.2–4.4：拉丁方零和、TU 与 Shapley $\\lambda$-Transfer NTU</h2>
        <ol>
          <li>
            <strong>Latin Square Theorem（Ferguson II §2.5）：</strong>若 $n\\times n$ 零和收益矩阵 $A$ 每一行与每一列均为同一集合 $\\{a_1,\\dots,a_n\\}$ 的排列，则其混合策略最优值精确等于算术平均 $v = \\frac{1}{n}\\sum_{k=1}^n a_k$，且双方均匀随机 $p^*=q^*=(1/n,\\dots,1/n)$ 即达 Saddle Point（无需运行 $O(n^3)$ 单纯形！）。
          </li>
          <li>
            <strong>TU 合作谈判解（Ferguson III §4.2）：</strong>对于双人一般和双矩阵 $(A, B)$，记最大联立总收益 $\\sigma = \\max_{i,j}(A_{ij}+B_{ij})$，威胁点由零和博弈 $\\delta = \\operatorname{Val}(A - B)$（采用各自零和最优混合威胁策略 $(d_1^*, d_2^*)$）定出，Nash–TU 公理解唯一定格在：
            $$\\phi^* = \\left(\\frac{\\sigma + \\delta}{2},\\quad \\frac{\\sigma - \\delta}{2}\\right)$$
            实现帕累托最优联合细胞后，一方只需向另一方支付边际转移赔付 $\\text{side} = \\phi_1^* - A_{i^* j^*}$。
          </li>
          <li>
            <strong>Shapley $\\lambda$-Transfer NTU 求解器（Ferguson III §4.3）：</strong>当无法直接用货币转移效用时，对 $\\lambda \\gt 0$ 求解缩放后的 TU 问题 $(\\lambda A, B)$，并在可实现凸包 $S = \\operatorname{conv}\\{(A_{ij}, B_{ij})\\}$ 的右上帕累托前沿（逐条斜边界线 $\\lambda = -\\Delta y/\\Delta x$ 及其顶点斜率区间 $\\lambda \\in [\\lambda_{\\text{lo}}, \\lambda_{\\text{hi}}]$ 上对 $u_1(\\lambda) - x_k$ 做保号二分）精确找出使 $\\phi(\\lambda) \\in S$ 的唯一无转移解。例如例 (11) $A=\\begin{pmatrix}-1&1\\\\0&3\\end{pmatrix}, B=\\begin{pmatrix}1&3\\\\0&-1\\end{pmatrix}$ 自动命中斜率 $\\lambda^*=2$，精准输出 $\\phi^* = (1.25, 2.5)$。
          </li>
          <li>
            <strong>All-In 扑克终局（Ferguson III §4.4）：</strong>主池 $A=100$、筹码下注 $B=10$、强牌胜率 $p=0.1$ 时，诚实/弃牌均衡给 Player I 仅 $pA = 10$；若诈唬频率低于阈值 $\\frac{pB}{(1-p)(A+B)} = \\frac{1}{99}$ 仍对双方无害；而若将“对全押第三家的公共抽水合作”（以虚张声势诱使 Fold 并事后分摊）建模进 $\\lambda$-Transfer，双方可在帕累托边上一致达成均衡 $(65/6, 535/6) \\approx (10.833, 89.167)$。
          </li>
        </ol>
      </section>

      ${renderCodeBlock("cpp/onag_ww_ferguson_epilogue.hpp（ONAG 复合微小数、WW3 棋盘与 Ferguson NTU 节选）", `struct CompoundGameEngine {
    // 一次逆拓扑同时计算 Normal/Misere Remoteness 与 Normal/Misere Suspense
    void build();
    bool conjunctive_normal_wins(const std::vector<int> &comps) const;
    bool continued_normal_wins(const std::vector<int> &comps) const;
    bool selective_normal_wins(const std::vector<int> &comps) const;
};

inline unsigned long long mock_turtles_sg(unsigned long long n) {
    // Winning Ways Vol.3 Ch.14: Odious number in {2n, 2n+1}
    return ((std::popcount(2ULL * n) & 1) ? 2ULL * n : 2ULL * n + 1ULL);
}

inline AllInEndgameSolution ferguson_all_in_endgame(double pot_A, double bet_B, double win_prob_p);`)}
      <p>
        <button type="button" class="code-modal-trigger" data-cpp="cpp/onag_ww_ferguson_epilogue.hpp">查看完整 C++20 实现（onag_ww_ferguson_epilogue.hpp · 612 行）</button>
      </p>
    `
  }
];
