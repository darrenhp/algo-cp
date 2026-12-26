import { DIAGRAMS } from "./diagrams.js";

export const OMNIBUS_CHAPTERS = [
  {
    id: "du-surreal-trees-cutcake",
    num: "21",
    title: "红蓝树的精确求值与 Cutcake",
    summary: "底边是蓝色、上面接一条红边时，局面值是二分之一。把树加深，分母会越来越大。若只想判断谁赢，怎样在不丢掉最后一位的情况下比较大小？",
    keywords: ["BlueRedTreeHackenbush", "DyadicSparseVal", "超限括号串", "Cutcake", "SeatingCouples", "杜瑜皓", "Winning Ways", "Colon Principle"],
    html: example => String.raw`
      <h2>先从两条边算起</h2>
      <p>在<a href="#mixed-hackenbush-tartan-loopy">红蓝砍枝</a>里，左方只能砍蓝边，右方只能砍红边。砍断后悬空的部分全部消失。把蓝边记为 L，红边记为 R。地面往上是 LR 时，左方能清空整根链，右方只能留下蓝边，所以值为 $\{0\mid1\}=1/2$。</p>
      <p>独立的两根树枝按普通加法合并。例如地面上分别接出 L 和 RL，值是 $1+(-1/2)=1/2$。合并时可以先把所有孩子的贡献相加，再处理它们下方连向父亲的边。</p>
      <details class="derivation"><summary>下方新添一条蓝边，怎样更新子树值？</summary>
        <p>设原值为 $x$。非负时直接加 1。负数时令 $k=\lceil-x\rceil$，写成 $x=-k+f$，其中 $0\le f&lt;1$。添上蓝边后得到 $(1+f)/2^k$。例如原来一条红边为 −1，取 $k=1,f=0$，新值就是 $1/2$。</p>
        <p>若添的是红边，把原值取反，使用同一套蓝边变换，再把结果取反。这对应于交换两人的权限。</p>
      </details>
      ${DIAGRAMS.treeHackenbushAndOrdinal()}
      <h2>长链为什么需要稀疏二进制</h2>
      <p>一条有 $k$ 条红边的链值为 $-k$。在它的底部接上一条蓝边，代入上面的公式就得到 $2^{-k}$。若它要与另一棵树几乎相反的贡献相加，浮点近似会把决定胜负的一位舍掉。</p>
      <p><code>DyadicSparseVal</code> 把整数和小数分开，用两个集合记录正负的非零二进制位。真实指数等于集合中的键加一个公共偏移量。除以 $2^k$ 时整体移动偏移量，不必逐位修改。合并时把较小集合中的项并入较大集合，碰到异号抵消，同号则进位。</p>
      <p><code>BlueRedTreeHackenbush::evaluate(ground)</code> 从唯一地面出发，按广搜的逆序合并子树。顶点从 0 开始。判胜读 <code>sign()</code>，正值左方胜，负值右方胜，零值后手胜。转成近似小数只适合显示。</p>

      <h2>无限重复的括号串</h2>
      <p>约定 <code>u(v)w</code> 表示先读有限前缀 $u$，再将非空块 $v$ 无限重复，最后才接有限后缀 $w$。若整个无限前缀始终同色，先记录正或负的 $\omega$。若发生变色，后续二进制贡献按等比级数相加。两种情况都要处理重复部分之后的后缀。</p>
      <p>模板按 $\omega$ 的系数、有理常数项、无穷小项的次序比较。把每条边的颜色互换就得到相反数。示例中的两条串正好互为相反数，三部分都相消。</p>
      <aside class="lesson-note">多串求和用大整数合并分母，但单串构造仍有范围限制。混色无限前缀的循环节长度至多 50，移位量加周期至多 110，后缀长度至多 100。中间项须能放进有符号 128 位整数。</aside>

      <h2>切蛋糕先看短边的二次幂</h2>
      <p>左方只能沿格线横切，右方只能竖切。每步选已有的一块切成两个非空矩形。对高 $h$、宽 $w$ 的正整数矩形，令 $s$ 是不超过短边的最大二次幂。以 $s$ 为单位，长边能装下几段，就给长边方向的玩家贡献段数减 1 的优势。</p>
      $$G(h,w)=\begin{cases}
      \lfloor h/s\rfloor-1 &amp; h>w,\\
      1-\lfloor w/s\rfloor &amp; h\le w.
      \end{cases}$$
      <details class="checkpoint"><summary>2 × 3 和 2 × 4 都是宽大于高，胜负相同吗？</summary>
        <p>两者的 $s$ 都是 2。宽 3 只能放下一段，所以值为 0，后手赢。宽 4 能放两段，所以值为 −1，右方赢。右方先走时也能直接把它切成两个相同的正方形。</p>
      </details>
      ${example("判断切蛋糕与红蓝树的优势方", {surreal_tree_duels_bargaining: "超现实数与树"}, `
assert(cp::cutcake_value(2, 4) == -1);
cp::BlueRedTreeHackenbush tree(3);
tree.add_edge(0, 1, 'L');
tree.add_edge(1, 2, 'R');
assert(tree.evaluate(0).sign() == 1);
// 互为相反数的两条括号串相加为零。
assert(cp::OrdinalBracketHackenbush::solve_sum({"LR(LLLL)L", "RL(RRRR)R"}) == 0);`)}

      <h2>纸带座位题还要记住两端</h2>
      <p>在一段连续空位里放相邻的一对棋子，会把纸带拆成左右两段。两段的长度不足以决定下一步能不能贴边放，还得记住各自两端是 L、R 或没有限制。<code>SeatingCouplesSolver</code> 按长度预处理这些边界组合，表里存的是局面编号。</p>
      <p>默认模式下分别放 LL 和 RR，禁止与外侧已有的同色棋子紧邻。设置 <code>lr_couples=true</code> 后，双方分别放 LR 和 RL，贴到外侧邻居时要同色。不要把这两套边界条件混用。</p>
      <p class="lesson-ref">延伸阅读　杜瑜皓的组合博弈讲义，红蓝树、括号串与纸带模型。</p>
    `
  },

  {
    id: "ferguson-duels-bargaining-penney",
    num: "22",
    title: "硬币模式、决斗与议价",
    summary: "预测一串硬币结果时，先公布目标的人可能吃亏。另一些博弈里，决定结果的则是何时行动、能看到什么信息，或能否在两份方案之间随机选择。",
    keywords: ["Timing Duel", "Colonel Blotto", "相关均衡", "Nash Bargaining", "Rubinstein", "ESS", "Shapley-Shubik", "TTC", "Richman", "Penney"],
    html: example => String.raw`
      <h2>连续抛硬币，哪个模式先出现</h2>
      <p>每次独立地抛一枚公平硬币，H 表示正面，T 表示反面。甲选 HHT，乙选 THH。两个模式在固定的三次投掷中概率都是 $1/8$，但问谁先出现，乙却有 $3/4$ 的胜率。</p>
      <ol>
        <li>如果前两次是 HH，那么接下来第一次出现 T 时，HHT 就赢了。这种开局的概率为 $1/4$。</li>
        <li>否则，等到第一次出现连续的 HH。它前一位必定是 T，因为再往前一位若也是 H，就已经更早出现 HH 了。于是 THH 先出现。</li>
      </ol>
      <p>差别来自前后缀重叠。<code>penney_win_prob(A,B)</code> 算的是<strong>第二个模式 B</strong> 先出现的概率。对长度至少为 3 的 H/T 串，<code>penney_optimal_counter(A)</code> 求同长度的最优反制串。两个函数的时间和空间都与输入总长度成正比。</p>
      <details class="checkpoint"><summary>如果一方选 HT，另一方选 THH，谁先出现的概率是多少？</summary>
        <p>THH 要先出现，开头必须是一个或多个 T，接着第一次 H 后还要再来一个 H，否则会先形成 HT。这两个条件各有一半机会，所以 THH 的胜率是 $1/4$，HT 的胜率是 $3/4$。</p>
      </details>
      ${DIAGRAMS.duelsCorrelatedVotingLayer()}
      <p>图中硬币环的箭头从更占优势的模式指向被它克制的模式。沿环走一圈可以回到起点，说明模式之间没有一条从强到弱的统一排序。</p>

      <h2>议价先找双方都接受的区间</h2>
      <p>可行的两个端点是 $(0,1)$ 和 $(1,0)$，允许随机化，所以每个 $(x,1-x)$ 都能实现。谈不拢时，双方各自有 0.8 和 0.01 的保底收益。第一方要求 $x\ge0.8$，第二方要求 $x\le0.99$。两个端点都不可接受，但中间仍有解。</p>
      <p>等权纳什议价最大化双方相对保底收益的增量之积，即 $(x-0.8)(0.99-x)$。它在两个根的中点 $x=0.895$ 处最大，第二方得到 0.105。</p>
      ${example("求议价解与最优反制串", {surreal_tree_duels_bargaining: "决斗与议价"}, `
// 允许在两个端点间随机化，双方最低收益分别为 0.8 和 0.01。
auto [x, y] = cp::nash_bargaining_solution({{0, 1}, {1, 0}}, {0.8, 0.01});
assert(std::abs(x - 0.895) < 1e-9 && std::abs(y - 0.105) < 1e-9);

// 第二个参数是反制串，函数返回它先出现的概率。
auto b = cp::penney_optimal_counter("HHTH");
assert(b == "HHHT");
assert(std::abs(cp::penney_win_prob("HHTH", b) - 2.0 / 3) < 1e-9);
assert(cp::penney_win_prob("HT", "THH") == 0.25);`)}
      <p><code>nash_bargaining_solution</code> 先构造可行收益的上凸边界，再在每条线段的可接受部分求最优解。若第一方权重为 $\alpha$，就用幂次 $\alpha$ 和 $1-\alpha$ 加权。若设定为双方无限轮交替出价，Rubinstein 模型中先报价者的份额则为</p>
      $$\frac{1-\delta_2}{1-\delta_1\delta_2}.$$
      <p>这里 $\delta_i$ 是玩家 $i$ 的折现因子，必须在 $[0,1)$ 内。当两人都取 $0.9$ 时，第一人能得到 $1/1.9$，略多于一半。</p>

      <h2>能听到对方行动，结论为何不同</h2>
      <p>双方各有一次机会，越晚行动，命中率越高。若能听到对方行动且对方失手后自己能等到必中，抢先一方的期望是 $2p_1(t)-1$，等对方先行动则为 $1-2p_2(t)$。两者相等时得到临界条件 $p_1(t)+p_2(t)=1$。例如 $p_1(t)=p_2(t)=t$ 时，临界时刻为 $1/2$。</p>
      <p>这要求命中率连续递增且和跨过 1。若对手行动时没有任何信号，就不能按是否失手临时调整。<code>ferguson_silent_duel_discretized</code> 在时间网格上构造收益矩阵，得到离散模型的解。在 Colonel Blotto 模型中，<code>colonel_blotto_solve</code> 把每种整数兵力分配视为一个动作。例如 2 个单位分到两处就有 (0,2)、(1,1)、(2,0) 三种选择。按各处的胜负加减战场权重，平手计零，就得到一张零和收益矩阵。战场数较多时先估算分配方案数。</p>

      <h2>相关均衡与投票权</h2>
      <p>若有中介按联合分布 $z_{ij}$ 私下建议各自的动作，收到建议 $i$ 的行玩家应当不愿改成 $i'$。将条件期望乘上收到建议的概率，就得到线性约束</p>
      $$\sum_j(A_{ij}-A_{i'j})z_{ij}\ge0.$$
      <p>给列玩家也列出对应约束，加上概率非负且总和为 1，就能用 <code>solve_correlated_equilibrium</code> 寻找加权总收益最大的相关均衡。演化稳定性还要问少量偏离者能否扩张。<code>is_evolutionary_stable</code> 的判据可能保守地拒绝边界策略。</p>
      <dl class="model-guide">
        <dt>加权投票和稳定匹配</dt>
        <dd>投票权要看某人加入时是否恰好让联盟达标。Shapley–Shubik 按加入顺序统计，Banzhaf 按联盟统计。住房交换可用 TTC 沿偏好找交易环。人数相等、双方都有完整偏好表时，<code>gale_shapley_stable_matching</code> 求对提议方最优的稳定匹配。双方各用 0 基编号，结果第 $i$ 项是提议者 $i$ 匹配到的接收者。</dd>
        <dt>Richman 竞价和康威士兵</dt>
        <dd>前者用资金占比表示还能否买到足够的行动权，从后继的最低和最高门槛迭代估计。后者为每枚棋子赋予随距离衰减的权重，若初始总势能达不到目标所需的 1，就能排除可达性。</dd>
      </dl>
      <p class="lesson-ref">延伸阅读　<a href="https://www.combinatorics.org/ojs/index.php/eljc/article/download/v13i1r35/pdf/">Daniel Felix 关于 Penney 最优反制串的论文</a>，以及 Ferguson《Game Theory》中的决斗和谈判模型。</p>
    `
  },

  {
    id: "cp-omnibus-complement-ulam",
    num: "23",
    title: "补图 SG、分层异或与竞赛题解",
    summary: "一张有向图几乎连满了，输入只给出缺失的边。求每个点的 SG 值时，怎样跳过那些根本没写在输入里的边？",
    keywords: ["NC 15916", "CF1149E", "GDOI2022", "AGC017D", "HDU 6173", "CF1527B2", "AGC016F", "ARC105D", "CF1110G", "CF1194D", "CF1363C", "P1288", "ARC091F", "ABC255G", "CF768E", "CF812E", "P2599", "Ulam-Renyi", "Spencer", "Cops and Robbers"],
    html: example => String.raw`
      <h2>补图上只数被禁掉的后继</h2>
      <p>点从 0 开始编号。默认允许 $u$ 走到所有 $v&lt;u$ 的点，另外给出不能走的边。取 5 个点，禁掉 $1\to0$ 和 $3\to2$。先按编号从小到大算一遍。</p>
      <div class="table-wrap"><table class="numeric">
        <thead><tr><th>点</th><th>允许的后继</th><th>后继的值</th><th>mex</th></tr></thead>
        <tbody>
          <tr><td>0</td><td>无</td><td>无</td><td>0</td></tr>
          <tr><td>1</td><td>无</td><td>无</td><td>0</td></tr>
          <tr><td>2</td><td>0，1</td><td>0</td><td>1</td></tr>
          <tr><td>3</td><td>0，1</td><td>0</td><td>1</td></tr>
          <tr><td>4</td><td>0，1，2，3</td><td>0，1</td><td>2</td></tr>
        </tbody>
      </table></div>
      <p>点 3 是关键。若所有边都能走，已经出现的值有 0 和 1，全局 mex 为 2。禁掉点 2 后，值 1 的唯一来源消失，所以当前 mex 降到 1。若只禁掉点 0，另一个点 1 还提供值 0，当前 mex 就不会下降。</p>
      <ol>
        <li>维护已处理点中每个值的出现次数 <code>total[g]</code>，以及它们的全局 mex。</li>
        <li>对当前点，只扫描禁边，临时统计每个值被禁的次数 <code>bad[g]</code>。若它等于 <code>total[g]</code>，说明这个值已经完全不可达。</li>
        <li>在全局 mex 和这些完全不可达的值中取最小值，清空本轮碰过的计数，再加入新点。</li>
      </ol>
      <p>全局 mex 只会向右移动，所有临时计数总共只处理 $m$ 条禁边，所以时间和空间都是 $O(n+m)$。输入的同一条禁边不得重复。</p>
      <details class="checkpoint"><summary>还没入场的棋子可以先选点 1 到 3 中的一个。它的 SG 值是多少？</summary>
        <p>选择起点本身算一步。后继的值为 0、1、1，mex 是 2。<code>solve_ranges</code> 接收 0 基闭区间 $[l,r]$，内部按右端点离线处理。对每个 SG 值记录最近出现位置，找第一个位置小于 $l$ 的值即可。</p>
      </details>

      <h2>按 SG 分层构造一步</h2>
      <p>CF 1149E 允许降低某一点的权值，并调整它直接指向的点。先按后继颜色的 mex 给每个点染色，在每种颜色内部异或权值。相同颜色的点之间没有边，颜色为 $c$ 的点对每个更低颜色都至少有一条出边。</p>
      <p>因此可以选异或非零的最高颜色层，在这层按普通 Nim 找一个能降低的点，使本层异或归零。对每个更低层各找一个直接后继，用它抵消这一层的异或。高层原来已经平衡，保持不动。反过来，若原来每层都平衡，降低某一点时无法同时调整另一个同色点，必定打破平衡。</p>
      ${example("在补图上批量求 SG 值", {cp_omnibus_algebra_search: "补图与搜索"}, `
// 点从 0 编号，默认从大编号连向所有较小编号，列出两条缺失的边。
auto sg = cp::ComplementDAGSG::compute(5, {{1, 0}, {3, 2}});
assert((sg == std::vector<int>{0, 0, 1, 1, 2}));

// 在另一张 DAG 上还原一步必胜操作，再检查对手面对的是败态。
std::vector<std::vector<int>> edges{{1, 2}, {2, 3}, {3}, {}};
auto ans = cp::dag_layer_xor_invariant(4, edges, {5, 3, 2, 1});
assert(ans.first_wins);
assert(!cp::dag_layer_xor_invariant(4, edges, ans.new_h).first_wins);`)}
      ${DIAGRAMS.omnibusComplementUlamCops()}
      <h2>四种容易混淆的异或</h2>
      <dl class="model-guide">
        <dt>GDOI 2022 · 划愤</dt>
        <dd>每个排列对应一项尼姆积，所有排列的贡献再异或。由于尼姆数的加法就是异或，加减相同，行列式展开里的正负号恰好不再有区别。<code>nimber_matrix_rank_det</code> 用消元在 $O(n^3)$ 次域运算内求出方阵的行列式。</dd>
        <dt>HDU 6173 · Boring Game</dt>
        <dd>格点贡献为两个坐标最低位权值的尼姆积。<code>boring_game_rectangle_xor</code> 用扫描线统计矩形并，重复覆盖的点只算一次。参数顺序是 <code>{x1,x2,y1,y2}</code>，两维从 1 开始，均为闭区间。</dd>
        <dt>AGC017 D · 树上删边</dt>
        <dd>先按<a href="#green-hackenbush">绿色砍枝</a>自底向上求值。把根从父亲 $u$ 移到孩子 $v$，先从 $u$ 的总值里异或掉 $v$ 的贡献，再给剩余部分加 1 作为父侧贡献。<code>tree_hackenbush_all_roots</code> 两遍遍历得到所有根的答案。</dd>
        <dt>CF 1527B2 · 回文串</dt>
        <dd>先统计零的总数和不相等的对称位置对数。回文串中零的数量大于 1 且为奇数时先手赢。非回文串还要特判中心为 0、共两个 0 且只有一对不对称的平局。<code>palindrome_game_winner</code> 用 1、0、−1 分别表示先胜、平、先负。</dd>
      </dl>

      <h2>允许说谎时，平分人数还够吗</h2>
      <p>候选值还容许 $b$ 次谎言，剩下 $q$ 次是非询问。对一个固定候选，选出哪些位置说谎就能生成一串回答，它占用的回答串数量为</p>
      $$w(q,b)=\sum_{j=0}^{\min(q,b)}\binom qj.$$
      <p>所有候选的权重和不能超过 $2^q$。例如有 3 个候选，允许说谎一次，问 4 次的总容量是 16，初始权重是 $3\times5=15$，看似刚好够。但首问分成 1 个和 2 个后，较大分支的权重至少为 $4+4+1=9$，已经超过剩下三问的容量 8。因此至少需要 5 问。</p>
      <aside class="lesson-note"><code>spencer_volume_bound</code> 是容量下界。<code>choose_balanced_split</code> 尝试平衡两个分支，<code>min_queries</code> 还会对小规模模拟分割。候选策略不保证在任意规模上都达到最少询问次数。</aside>
      <p>这个例子还可以直接证明 5 问足够。先问两遍“是第一个数吗”。若都答是，就确定是第一个数。若都答否，就把第二个数问三遍，按多数决定。若前两次回答不同，说谎机会已经用完，只需两次诚实回答就能区分三个数。</p>
      ${example("区分询问下界和实际可行的问数", {cp_omnibus_algebra_search: "补图与搜索"}, `
using Search = cp::UlamLiarSearcher;
assert(Search::spencer_volume_bound(3, 1) == 4);
assert(Search::min_queries(3, 1) == 5);`)}

      <p>类似地，问警察最少几轮抓到逃犯时，不能把每次换手都算成一轮。<code>GeneralCopsAndRobbers</code> 支持一名或两名警察，双方均可停留，距离只按警察行动次数计，−1 表示无法保证抓到。基本逆推见<a href="#cat-and-mouse">猫鼠追逐</a>。</p>

      <h2>六道图与取石题怎样选模板</h2>
      <dl class="model-guide">
        <dt><a href="https://atcoder.jp/contests/agc016/tasks/agc016_f">AGC016 F · Games on DAG</a></dt>
        <dd>总共 $2^m$ 个选边方案。先计数两个起点 SG 值相同的方案，再取补集。子集 DP 枚举值为 0 的点集，出邻居用位掩码表示。<button type="button" class="template-link" data-cpp="game/cp_ultimate_ext.hpp">solve_agc016f</button></dd>
        <dt><a href="https://atcoder.jp/contests/arc105/tasks/arc105_d">ARC105 D · Let’s Play Nim</a></dt>
        <dd>先摆放再玩 Nim。袋数为奇数时后手赢。偶数时排序检查相邻两两能否配成等量袋，能全部配对时后手赢。接口判断后手。<button type="button" class="template-link" data-cpp="game/cp_matrix_solutions.hpp">arc105d_second_wins</button></dd>
        <dt>CF 1110G · 树上井字棋</dt>
        <dd>先把预先染白的点改写成局部树结构，再检查白方能否制造无法同时阻断的威胁。保留初始颜色，不能只看原树度数。<button type="button" class="template-link" data-cpp="game/cp_advanced_games.hpp">cf1110g_white_wins</button></dd>
        <dt>CF 1194D · 每次取 1、2 或 k</dt>
        <dd>若 $k$ 不是 3 的倍数，3 的倍数仍是必败点。否则先取 $r=n\bmod(k+1)$，$r=k$ 可以直接取掉 $k$，其余看 $r$ 是否为 3 的倍数。<button type="button" class="template-link" data-cpp="game/take_break_sg.hpp">cf1194d_first_wins</button></dd>
        <dt>CF 1363C · 摘叶子</dt>
        <dd>目标点的度数不超过 1 时可以先手直接摘掉。否则看总点数，偶数时先手胜。接口只需要点数和目标点的初始度数。<button type="button" class="template-link" data-cpp="game/cp_matrix_solutions.hpp">cf1363c_first_wins</button></dd>
        <dt>洛谷 P1288 · 取数游戏 II</dt>
        <dd>沿环从起点向两个方向数连续正权边，到首条零权边停止。任一方向的长度为奇数就能选到必胜的开局。<button type="button" class="template-link" data-cpp="game/graph_game.hpp">p1288_first_wins</button></dd>
      </dl>
      ${example("验证六种图与取石游戏", {cp_ultimate_ext: "博弈DP", cp_matrix_solutions: "竞赛题解", cp_advanced_games: "树上博弈", take_break_sg: "取石与拆分", graph_game: "一般图博弈"}, `
// 每个出边集合为位掩码，三点 DAG 的边为 0→1、0→2、1→2。
assert(cp::solve_agc016f(3, 3, {6, 4, 0}) == 6);
assert(cp::arc105d_second_wins({5, 2, 5, 2}));
assert(cp::cf1110g_white_wins(3, {{0, 1}, {1, 2}}, "WNW"));

// 注意接口名里的 first 和 second 表示要判断哪一方获胜。
assert(cp::cf1194d_first_wins(1, 3));
assert(!cp::cf1363c_first_wins(3, 2));
assert(cp::p1288_first_wins({2, 0, 3}));`)}
      <h2>五道取石变体怎样压缩状态</h2>
      <dl class="model-guide">
        <dt>ARC091 F · Strange Nim</dt>
        <dd>每步最多取 $\lfloor a/k\rfloor$。若 $a&lt;k$ 已经无路可走。若 $k$ 整除 $a$，单堆 SG 值为 $a/k$。其他情况按商相同的一段跳过重复递推。<button type="button" class="template-link" data-cpp="game/take_break_sg.hpp">arc091f_sg</button></dd>
        <dt><a href="https://atcoder.jp/contests/abc255/tasks/abc255_g">ABC255 G · Constrained Nim</a></dt>
        <dd>只有某个 SG 值的所有来源都被禁用时，mex 才会退回到这个值。原题给的是从 $X$ 颗中<strong>禁止取走</strong> $Y$ 颗，模板要传禁止转移到的<strong>剩余数量</strong>，即 <code>{X,X-Y}</code>。<button type="button" class="template-link" data-cpp="game/take_break_sg.hpp">abc255g_first_wins</button></dd>
        <dt>CF 768E · 每种取量只能使用一次</dt>
        <dd>从未操作过的大小为 $s$ 的堆开始，取最大的 $k$ 使 $k(k+1)/2\le s$。例如 $s=12$ 时，10 可以达到，15 达不到，所以初始 SG 值为 4。已经取过的中间状态还依赖历史。<button type="button" class="template-link" data-cpp="game/take_break_sg.hpp">cf768e_sg</button></dd>
        <dt>CF 812E · 苹果树交换</dt>
        <dd>利用所有叶子深度同奇偶的条件，异或到叶子距离为偶数的点。跨组交换时，两点的值异或必须等于原总异或。同组交换只有原值为 0 时才有用。传入从父亲指向孩子的邻接表，根为 0。<button type="button" class="template-link" data-cpp="game/cp_matrix_solutions.hpp">cf812e_swaps</button></dd>
        <dt>洛谷 P2599 · 两端取石</dt>
        <dd>双方都能从任一端取。维护闭区间 $[l,r]$ 两端各接一堆时构成必败态的数量，按区间长度递增转移。共 $O(n^2)$ 个状态。<button type="button" class="template-link" data-cpp="game/cp_advanced_games.hpp">p2599_first_wins</button></dd>
      </dl>
      ${example("比较不同规则下的 SG 值", {take_break_sg: "取石与拆分", cp_matrix_solutions: "竞赛题解", cp_advanced_games: "树上博弈"}, `
// ARC091F 每次最多取当前堆大小除以 3 向下取整的数量。
assert(cp::arc091f_sg(12, 3) == 4);
assert(cp::cf768e_sg(12) == 4);
assert(!cp::abc255g_first_wins({3}, {{3, 0}}));

// CF812E 给定的是从父亲指向孩子的邻接表。
assert(cp::cf812e_swaps(3, {3, 2, 3}, {{1, 2}, {}, {}}) == 1);
assert(cp::p2599_first_wins({3, 5}));`)}
    `
  }
];
