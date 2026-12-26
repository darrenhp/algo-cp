import { DIAGRAMS } from "./diagrams.js";
import { renderProblemMatrixHtml } from "./lab-play-problems.js";

export const ULTIMATE_CHAPTERS = [
  {
    id: "sequence-lemke-everett",
    num: "18",
    title: "信息集与序列式线性规划",
    summary: "玩家看到对方下注，却看不到对方拿了什么牌。要写出一个真正能执行的策略，必须让他在无法区分的两个节点上做出相同的随机选择。",
    keywords: ["Sequence Form", "Realization Plan", "Lemke-Howson", "Everett", "递归博弈", "连续扑克", "la relance", "对称群约简", "Ferguson"],
    html: example => String.raw`
      <h2>从完整计划到行动序列</h2>
      <p>假设对手拿到强牌或弱牌后都可能下注。你看到下注才决定跟还是弃。这两个决策节点属于同一个<strong>信息集</strong>，共享一组动作概率。即使程序内部知道真实手牌，也不能让策略偷看。</p>
      <p>若一名玩家有 10 个信息集，每处有两种选择，预先写好所有应答就有 $2^{10}$ 种纯策略。序列式只给空序列和每个信息集的每个动作建变量，这里是 $1+10\times2=21$ 个。适用的关键是<strong>完美回忆</strong>，同一信息集内，玩家记得自己此前获得的信息和做过的选择。</p>
      <p>令 $x(\sigma)$ 表示沿自身行动序列 $\sigma$ 走下来的概率乘积，不含发牌和对方行动的概率。空序列的值为 1。若到达信息集 $h$ 之前的自身序列为 $\sigma$，就有</p>
      $$\sum_{a\in A(h)}x(h,a)=x(\sigma).$$
      <details class="checkpoint"><summary>父序列权重是 0.6，跟和弃的权重是 0.15 和 0.45。实际怎样随机？</summary>
        <p>跟的条件概率是 $0.15/0.6=0.25$，弃的概率是 0.75。只有父序列权重为正时才能做这个除法。若它为 0，该信息集在当前计划下不会被自己走到，可以另选一份合法分布。</p>
      </details>

      <h2>把零和游戏树交给求解器</h2>
      <p>把行方的流量等式写成 $Ex=e$，列方写成 $Fy=f$。按双方到达叶子的最后行动序列，把叶子收益乘上沿途机会概率，累加到矩阵 $A$ 中。给定列方计划 $y$ 后，行方求 $\max_x x^\top Ay$。把这个内层规划对偶化就可以一次求解。</p>
      $$\begin{aligned}
      &amp;\min_{y,p}\ e^\top p\\
      &amp;E^\top p\ge Ay,\quad Fy=f,\quad y\ge0.
      \end{aligned}$$
      <p>这里 $p$ 是行方等式约束对应的对偶变量，不是策略概率，可以为负。模板会从实现计划中恢复行为策略。节点、信息集和动作都从 0 编号。同一玩家的同一信息集要使用相同的动作顺序。下面先建两个终局，最后才建根，因此不能默认 0 是根。</p>
      ${example("从游戏树求最优行为策略", {sequence_lemke_recursive: "序列式博弈"}, `
cp::SequenceFormGame game;
int a = game.add_terminal(3), b = game.add_terminal(7);
// 玩家一在编号为 0 的信息集选择一个分支。传入实际根编号。
int root = game.add_decision(true, 0, {a, b});
auto sol = game.solve(root);
assert(std::abs(sol.value - 7) < 1e-9);
assert(sol.behavioral_p1[0][1] > 1 - 1e-9);`)}
      <p>变量数量随行动序列数增长，但矩阵仍可能很大。只想在小树上核对结果时，可与<a href="#ferguson-zero-sum-complete">枚举纯策略的版本</a>比较。</p>

      <h2>同一框架里哪些步骤可以简化</h2>
      <ul>
        <li><strong>对角矩阵。</strong>正对角线之外都是 0 时，给每个动作分配与对角元倒数成比例的概率，使对手各动作收益相同。对角元为 2 和 1 时，概率为 $1/3,2/3$。</li>
        <li><strong>非奇异方阵或三角阵。</strong>可以先解所有动作等收益的线性方程，再检查概率和最优性。不满足时回到通用矩阵求解器。矩阵可逆本身不能保证所有动作都应使用。</li>
        <li><strong>行列有对称性。</strong>先证明置换保持收益，再按轨道压缩。压缩后把每条轨道的总概率平分回原动作。不能只按相同的行和分组。</li>
      </ul>
      ${DIAGRAMS.sequenceAndLoopyPartizan()}
      <h2>一般和均衡与不保证停止的游戏</h2>
      <p>双矩阵中的两方各有自己的目标，不能继续用一方收益的线性规划。Lemke–Howson 方法利用互补条件，若某个动作有正概率，它就必须是最佳应答。算法通过换基交替恢复两边的条件，尝试找到一组均衡。</p>
      <aside class="lesson-note"><code>lemke_howson_nash</code> 的数值路径可能失败，回退结果未必满足原双矩阵的均衡条件。先分别算双方当前收益，再枚举单方改成任一纯动作能增加多少。最大增益超过允许误差时，不应接受该候选。</aside>
      <p>Everett 递归博弈中，只有停止时才结算，永不停止的收益为 0。<code>EverettRecursiveGame</code> 的即时收益应包含终止概率的权重。允许某些动作对以概率 1 继续时，普通值迭代不再自动收缩。接口有迭代上限，返回的是候选策略。</p>

      <h2>用一个参数区分两种下注规则</h2>
      <p>两人牌力独立且在 $[0,1]$ 上均匀分布。按模板的收益约定，下注额取 2。若第一人只能弃牌或下注，<code>solve_uniform_poker_check_bet</code> 给出的跟注阈值是 $2/(2+2)=1/2$，第一人的博弈值为 $-1/4$。</p>
      <p>若改成不下注也可以直接比牌，<code>solve_uniform_poker_check_or_bet</code> 得到的值是 $2/(3\times6)=1/9$。两种规则的保底收益不同。多轮加注时可用 <code>ContinuousPokerDiscretized</code> 划分牌力区间，再用 <code>max_exploitability</code> 检查离散模型内的单边改进空间。</p>
      <p class="lesson-ref">延伸阅读　<a href="https://www.cambridge.org/core/books/abs/game-theory/behavior-strategies-and-kuhns-theorem/8CF3A6CC31B4607E24CB286D0E82ABB3">行为策略与 Kuhn 定理</a>，以及<a href="https://ai.stanford.edu/~koller/Papers/Koller%2BMegiddo%3AGEB92.pdf">扩展式博弈的计算表示</a>。</p>
    `
  },

  {
    id: "mixed-hackenbush-tartan-loopy",
    num: "19",
    title: "混色砍枝、图染色与有环博弈",
    summary: "蓝边只能由左方砍，红边只能由右方砍，绿边双方都能砍。先比较两条边并排与上下相接的区别，再决定用分数、完整局面还是图上逆推。",
    keywords: ["Mixed Hackenbush", "Berlekamp", "Overheating", "Col", "Snort", "Tartan", "Turning Corners", "Sidling", "Sylver Coinage", "Misere Welter", "Abacus", "Epstein", "Brussels Sprouts", "Hare and Hounds"],
    html: example => String.raw`
      <h2>同样是一蓝一红，连接方式很重要</h2>
      <p>蓝、红两条边分别连到地面时，两边独立，贡献是 $1+(-1)=0$。谁先砍，另一方都能砍掉剩下的一条。把红边接在蓝边上方就不同了。左方砍底边能直接清空，右方砍顶边却会留下一条蓝边。所以这根链的值是 $\{0\mid1\}=1/2$。</p>
      <p><code>berlekamp_lr_string</code> 按<strong>从地面到顶端</strong>的顺序读红蓝串。首段同色有 $k$ 条，若全串同色就给出带正负号的整数 $k$。否则从带符号的 $k-1/2$ 开始，首次变色之后的下一条边权重为 $1/4$，其后每条减半，蓝加红减。</p>
      <details class="checkpoint"><summary>把 LR 改成 LRL，值会变成多少？</summary>
        <p>在 $1/2$ 上加 $1/4$，得到 $3/4$。也可列后继检查。左方可以得到 0 或 $1/2$，右方只能得到 1。最简数落在 $1/2$ 和 1 之间。</p>
      </details>
      <p>连成一般图或加入绿边时，可让 <code>MixedHackenbush</code> 枚举合法删边，清除悬空部分，再交给 <code>PartizanArena</code> 求标准形。下面三条边分别接地，蓝红互相抵消，剩下的绿边就是星号。</p>
      ${example("化简混色砍枝局面", {loopy_partizan_tartan_hackenbush: "混色砍枝", partizan_thermograph: "规范形与温度图"}, `
cp::PartizanArena arena;
cp::MixedHackenbush g(4, {0});
g.add_edge(0, 1, 'G');
g.add_edge(0, 2, 'L');
g.add_edge(0, 3, 'R');
// 左右各一条专用边抵消，剩下双方均可砍的绿色边。
assert(arena.equiv(g.to_game(arena), arena.STAR));`)}
      <aside class="lesson-note">位掩码最多表示 60 条边，枚举子局面的开销可能是指数级。全绿图优先看<a href="#green-hackenbush">缩环算法</a>，只有红蓝的树优先看<a href="#du-surreal-trees-cutcake">稀疏二进制表示</a>。短串公式要求中间分母能放入 <code>long long</code>。</aside>

      <h2>两种染色游戏，只差一次掩码更新</h2>
      <p>给图上的空点分别涂蓝、红。用两个集合记录左方和右方仍能落子的点。无论谁走，已经占用的点都要从两个集合删掉。区别在于哪些邻居也要删掉。</p>
      <ul>
        <li><strong>Col 禁止同色相邻。</strong>左方落子后，只从左方集合中删掉邻居。两个点之间只有一条边时，右方可以在另一点回应。</li>
        <li><strong>Snort 禁止异色相邻。</strong>左方落子后，从右方集合中删掉邻居。同样的一条边，右方这次已经无路可走。</li>
      </ul>
      <p><code>solve_col_or_snort</code> 的顶点从 0 开始，最多 30 个。可分别缓存互不相邻的连通块，再用游戏加法合并。若轮到某方时它没有合法位置，就立即按规则判断结果。</p>

      <h2>翻转矩形与过热变换</h2>
      <p>多维翻币遵循另一种组合规则。选择各坐标轴的翻转集合后，翻转它们的笛卡尔积。单枚正面的贡献按各维做尼姆连乘，多枚之间再异或。<code>turning_corners_sg</code> 按 0 基行列统计奇数格，具体推导见<a href="#nimber-field">四角翻转</a>。</p>
      ${DIAGRAMS.mixedHackenbushAndTartan()}
      <p>混色游戏使用局面加法，矩形翻转的坐标贡献使用尼姆乘法。要从非零异或 $X$ 找到必胜矩形，必须使翻转的四个角的贡献异或恰好为 $X$，并确认右下角原本朝上。</p>
      <p>另一种变换 <code>overheat(arena,g,X,s)</code> 把整数局面 $n$ 替换为 $n$ 份 $s$ 的和，再递归变换非整数局面的选项。左步额外加 $X$，右步额外减 $X$。例如 $X=1$ 时，星号变成 $\{1\mid-1\}$。这里的参数是局面编号，要先在同一个 arena 中构造。</p>

      <h2>允许循环时先约定无限对局的结果</h2>
      <p>如果左方和右方的走法不同，状态仍需加上行动方。<code>LoopyPartizanSolver</code> 的 <code>solve_draw_loopy</code> 将无限对局判和。也可以分别假定无限对局判左胜、右胜，比较两种边界。合并两图时每次只走一边，展开状态编号为 $u\,n_2+v$。</p>
      <dl class="model-guide">
        <dt>Sylver Coinage 与反常 Welter</dt>
        <dd>前者只处理已报数非空、最大公约数为 1 且不小于 2 的缺口至多 62 个的情形。后者需区分无路可走的胜负，并检查镜像占位条件。普通移币的推导见<a href="#moore-welter-misere">跳子游戏</a>。</dd>
        <dt>Epstein 加减平方数</dt>
        <dd>模板在有上界的区间内迭代，最多 40 轮。未决状态会区分能否沿未决路径走出边界。截断图里的分类不自动证明无限图的答案。</dd>
        <dt>Brussels Sprouts 与 Hare and Hounds</dt>
        <dd>前者从 $n\ge1$ 个十字开始，标准平面规则下总步数固定为 $5n-2$，正常玩法看奇偶即可。后者按 11 个顶点的棋盘与行动方展开状态，再从终局逆推。</dd>
      </dl>
    `
  },

  {
    id: "cp-ultimate-dp-positional",
    num: "20",
    title: "博弈计数、占点策略与区间 Nim",
    summary: "已经知道一局怎样判胜负，题目又要求统计所有初始局面、支持在线修改，或者直接输出下一步。先找出完成这些操作真正需要保留的信息。",
    keywords: ["DP套博弈", "DP of Games", "Maker-Breaker", "Erdos-Selfridge", "势能法", "线段树 Nim", "Lazy SegTree", "Pass Nim", "Alpha-Beta", "Zobrist"],
    html: example => String.raw`
      <h2>在区间里找出能赢的一步</h2>
      <p>区间中有 3、4、5 三堆石子，异或和为 $X=2$。要把总异或变为 0，只需把某个堆 $a$ 改成 $a\oplus X$。但只能减少，不能增加，所以要找一堆在 $X$ 的最高有效位上也为 1 的石子。这里选 3，改成 $3\oplus2=1$，得到 $1\oplus4\oplus5=0$。</p>
      <p>在 <code>SegTreeNim</code> 中，节点记录区间长度、总异或，以及每一位是否出现过 0 和 1。后两项用来定位能减小的堆。整段都异或同一个值 $v$ 时，只对 $v$ 中为 1 的位交换“出现过 0”和“出现过 1”的标记。只有区间长度是奇数时，总异或才跟着异或 $v$。</p>
      <details class="checkpoint"><summary>整段有 4 堆，异或和不变，为什么还要更新标记？</summary>
        <p>例如把 $[1,2,4,8]$ 全部异或 8，最高位上为 1 的位置从最后一堆变成了前三堆。即使总异或不变，寻找合法首步和查询更小区间时也需要新信息。</p>
      </details>
      <p>所有区间使用 0 基半开区间 $[l,r)$。<code>find_winning_move</code> 返回堆下标和<strong>操作后的大小</strong>，不会修改树。无解返回 $(-1,0)$。若要继续模拟，再调用单点赋值。固定字长时，修改、查询和查找一步均为 $O(\log n)$。</p>
      ${example("还原必胜操作与判定矩形游戏", {cp_ultimate_ext: "区间尼姆与计数", advanced_search_cfr: "矩形博弈与搜索"}, `
cp::SegTreeNim tree({5, 9, 12, 3, 7, 15});
tree.range_xor(1, 5, 6); // 对 0 基半开区间 [1,5) 整体异或 6。
auto [i, value] = tree.find_winning_move(0, 6);
assert(i >= 0 && value < tree.point_get(i));
assert((tree.range_xor_sum(0, 6) ^ tree.point_get(i) ^ value) == 0);

// 矩形切分游戏，两块对称子局面相互抵消。
assert(!cp::cf138d_first_wins({"LL"}));`)}

      <h2>能跳过一回合时，谁拥有机会</h2>
      <p>两种规则都约定空局面不能跳过。先把零堆去掉，只剩一堆时可以直接取完。</p>
      <ul>
        <li><strong>双方各有次数。</strong>至少两堆时，若次数不同，有更多次的一方占优。次数相同时，回到普通 Nim 的异或判据。调用 <code>individual_pass_wins</code> 时把当前行动方的次数放在前面。</li>
        <li><strong>双方共享一次机会。</strong>若当前非空且异或已经为 0，就跳过，让对方面对普通 Nim 的必败局面。有两堆并且机会尚在时，排序后的必败对是 $(1,2),(3,4),\ldots$。更多堆由 <code>shared_pass_wins</code> 做记忆化搜索，适合小局面。</li>
      </ul>

      <h2>把胜负递推变成计数状态</h2>
      <p>设长度为 $N$ 的串由 A、B 和空格组成。每步前进一格或两格，左方路径上只能经过 A 或空格，右方只能经过 B 或空格。长度 1 时，A 和空格都允许左方先走获胜，所以答案为 2。</p>
      <p>对一个确定的串，从终点向前递推，分别询问左右方先走时能否获胜。因为最多走两格，只需保留之后两个位置的胜负和判断跨两格所需的字符信息。把相同的记录合并成一个状态，新加一个字符就对应一次转移。</p>
      <p>外层只统计每种状态有多少个串，不再逐个枚举。<code>DPofGamesCounter</code> 在有 $q$ 个可达状态、字母表大小为 $s$ 时逐步递推需要 $O(Nqs)$。若 $q$ 很小而 $N$ 很大，构造计数矩阵后可用 $O(q^3\log N)$ 的快速幂。</p>
      ${DIAGRAMS.dpOfGamesAndMakerBreaker()}

      <p>用长度 2 的全部 9 个串检查状态。用点号表示空格。左方先走能赢的串为 <code>AA</code>、<code>A.</code>、<code>.A</code>、<code>..</code>，因为可以一步走完。<code>AB</code> 和 <code>BA</code> 则是谁先走谁输。例如在 <code>AB</code> 上，左方先走只能走一格，右方走完最后一格。换右方先走，连第一格也过不去。</p>
      ${example("区分左方先走能赢和左方总能赢", {cp_ultimate_ext: "区间尼姆与计数"}, `
auto c = cp::dp_of_games_ab_dot(2);
assert(c.left_wins_first == 4 && c.right_wins_first == 4);
assert(c.p_positions == 2);       // AB 和 BA
assert(c.l_strictly_better == 3); // 排除双方先走都能赢的 ..`)}

      <h2>用势能证明占点游戏可以防住</h2>
      <p>Maker 只要占满任意一个目标集合就赢。Breaker 只需在每个集合里占到至少一点。对尚未被防住的集合，若还缺 $r$ 个点，就计入势能 $2^{-r}$。占满时会出现一项 1，所以只要势能一直小于 1 就安全。</p>
      <p>防守方每轮选一个能删去最多总权重的空点。下一步进攻方落子会让相关项翻倍，增量不会超过刚删去的权重。若进攻方先走，第一手最多让初始势能翻倍。于是初始势能严格小于 $1/2$ 就足以保证防守成功。若防守方先走，阈值为 1。</p>
      <aside class="lesson-note">这是充分条件。比如只有一个两点目标，势能为 $1/4$，防守方照着占另一点就能防住。有两个互不相交的两点目标时势能恰为 $1/2$，仍能通过配对回应防住。<code>MakerBreakerSolver</code> 的精确搜索最多支持 18 个点。</aside>

      <p>配对法在每个目标集合里各选一对点，不同目标选的点互不重叠。进攻方占到一对中的一个点，就占另一个点。这样每组总有一点不会被进攻方占到。<code>find_disjoint_pairing</code> 最多搜索 16 组，找不到配对时仍可能存在其他防法。</p>
      ${example("势能刚好等于界时，尝试配对防守", {cp_ultimate_ext: "区间尼姆与计数"}, `
cp::MakerBreakerSolver game(4, {{0, 1}, {2, 3}});
assert(!game.breaker_guaranteed_by_erdos_selfridge(true));
auto [ok, pairs] = game.find_disjoint_pairing();
assert(ok && pairs.size() == 2);

// 0 基编号。进攻方刚占了 0，防守方尚未落子。
assert(game.choose_breaker_move(1ULL << 0, 0) == 1);`)}

      <h2>没有闭式时，用搜索验证小局面</h2>
      <p><code>AlphaBetaSearcher</code> 要求从当前行动方的视角估值，换手后分数取反。状态要包含行动方、剩余跳过次数等会影响后继的信息。置换表中的值分精确值、下界和上界，剪枝得到的界不能一律当成精确分数。</p>
      <p>限时迭代加深会保留最后完整搜索的一层。读取走法前先检查 <code>has_move</code>。若搜索还没有到达所有终局，结果取决于估值函数，适合用小规模全搜索作对照。</p>
    `
  },

  {
    id: "problem-index",
    num: "26",
    title: "博弈论真题索引",
    summary: "按平台、专题、题号或关键词筛选题目。点击章节查看推导，点击文件名查看模板。",
    keywords: ["真题", "题单", "例题", "题号"],
    html: (_, titles) => renderProblemMatrixHtml(titles)
  }
];
