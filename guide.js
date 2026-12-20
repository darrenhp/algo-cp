const coreGuide = {
  lyndon_tree: [
    ["怎样取出最长 Lyndon 前缀？", "length(i) 返回从 i 开始的最长 Lyndon 词的长度。longest[i] 是对应的节点编号。t[v].l 和 t[v].r 给出半开区间，根的 parent 为 −1。"],
    ["怎样自定义 DP？", "fold<T>(leaf,join) 对单字符调用 leaf(i)，对内部节点调用 join(node,leftValue,rightValue)，返回全部节点的结果。空串没有根节点。"],
  ],
  linear_recurrence: [
    ["怎样复用同一条递推？", "先用 avoiding_prefix(ac,ends) 生成初始项，再用 berlekamp_massey(a) 求系数 c。每次 nth(a,c,n) 允许 64 位无符号下标。只查一次可直接用 avoiding(ac,ends,n)。"],
    ["怎样从 Z 数组转成生成函数？", "对非空模式用 avoiding_fraction(z,sigma) 取得分子与分母。coefficient(p,q,n) 求第 n 项，要求 q[0] 非零。空模式返回零生成函数。"],
    ["如何更换模数和卷积？", "LinearRecurrence<Mod> 默认使用质数 998244353，输入元素需已归一化。nth 和 coefficient 的第四个参数可传卷积函数，模数为 998244353 时可引入 hamming_ntt.hpp，调用 R::nth(a,c,n,cp::convolution998)。其他卷积也要保持模数一致并保留末尾零。"],
  ],
  deque_eertree: [
    ["何时可以 pop_front 或 pop_back？", "只要 size() 非零，可从任意一端删除。longest_prefix 与 longest_suffix 返回长度，prefix_count 与 suffix_count 返回非空回文边界的数量，空串均返回 0。"],
    ["distinct 和 occurrences 的区别", "前者按内容去重，后者按区间计数并允许重叠。默认字符集为小写字母，全字节可用 <256,0> 并传 unsigned char。"],
  ],
  rollback_sam: [
    ["如何复用现有 SAM 算法？", "用 index() 取得当前版本只读核心。size() 是文本长度，index().states() 是状态数。回退后已截去的状态编号不可再用。"],
    ["如何处理整数序列？", "用 RollbackSAM<cp::sparse_suffix_automaton> 和 push_code(x) 追加非负整数。稀疏表需计入映射查找和副本复制成本。checkpoint 只记录当前深度。"],
  ],
  bidirectional_lce: [
    ["lcp(i,j) 和 lcs(i,j)", "i 和 j 都是切点，范围为 0 到 n。向右从 i、j 开始，向左从 i−1、j−1 开始。这里的 lcs 指最长公共后缀。"],
    ["extend(i,j) 与 period(l,r,p)", "前者要求 i < j，返回极大半开区间。后者检查指定周期，非正周期或周期超过串长时返回 false。"],
  ],
  wavelet_matrix: [
    ["MinSuffixIndex(a) 怎样用？", "构造时同时给 a.sa 和 a.rank 建表。query(a,l,r) 返回最小非空后缀在原串中的起点，空区间返回 r。查询时传入同一份开启 RMQ 的后缀数组。"],
    ["ipm 和 min_period 的边界", "ipm(a,l,r,L,R) 要求模式非空且 R−L < 2(r−l)，返回 first、step、count。min_period(a,l,r) 对空串返回 0。a 须启用 RMQ，矩阵按 a.sa 构造。"],
    ["kth(l,r,k) 与 range_freq(l,r,lo,hi)", "下标和值域都用半开区间。k 从零开始且必须合法。允许带负数、重复值的 int 数组，值域边界可以用 long long。"],
    ["怎样按文本位置查第 k 次出现？", "用 w(a.sa) 建表，a 开启 RMQ。kth_occurrence(a,l,r,L,R,k) 在窗口 [L,R) 中找完整匹配，允许重叠。k 从零开始，不足时返回 −1。"],
  ],
  bitset_lcs: [
    ["同一底串有很多查询怎么办？", "solve(t) 先清空上一行再扫描 t，字符掩码可反复使用。流式处理用 push(c)，新一轮前调用 reset()。"],
    ["怎样取回 DP 行？", "length() 扫描机器字求末项，prefix_lengths() 花 O(n) 时间返回 n+1 个前缀答案。恢复具体子序列还需额外记录或分治。"],
  ],
  rollback_kmp: [
    ["push(c) 返回什么？", "返回新模式最长真 border 的长度。step(v,c) 只查询匹配状态。默认小写字母，字节串用 <256,0> 并传入 unsigned char。"],
    ["checkpoint() 能切换到兄弟版本吗？", "保存的是路径长度。rollback(k) 只保留当前路径前 k 个字符。离开分支前先回退到公共祖先，再逐个追加另一条路径上的字符。"],
  ],
  trie: [
    ["删除后怎样判断单词还在？", "erase 每次只删一份，节点编号保留。find 能找到旧节点，判断成员用 count，判断前缀仍有效用 prefix_count。三个查询均按串长线性执行。"],
    ["for_each_edge(v, visit) 与 tree_dp", "前者扫描 σ 个槽，只对活跃孩子调用 visit(c, u)。后者按编号逆序合并，时间 O(节点数 × σ)。求子树单词数时用 end 初始化，不能再把已汇总的 pass 加一遍。"],
  ],
  aho_corasick: [
    ["怎样只处理本次访问过的分支？","搭配 link_tree 模块，在 build 后构造 LinkTree::from_ac(ac)。virtual_tree(keys) 自动加入根，返回先序的 (节点, 虚父) 原编号对，根的虚父为 −1。"],
    ["分块匹配 scan(chunk, visit, state)", "先插完模式再 build。build 会补全转移，之后 go 中的边可能来自失配跳转。首块从 0 开始，每读一个字符调用 visit(v)，把返回状态传给下一块，单块耗时 O(块长)。"],
    ["怎样统计跨块出现次数？", "回调里只做 hits[v]++，所有块读完后统一 fold_up 求和。要统计空模式时，最初给 hits[0] 加 1。多组数据用 clear 重建。"],
  ],
  eertree: [
    ["partition_dp 能否求最优解个数？","把值设为 (最少段数, 方案数)。merge 在段数相同时合并计数，lift 在全部组归并后统一增加段数。"],
    ["characteristics()", "返回 n+1 项，索引 1 到 n 表示等级至少为该值的回文出现数。第 0 项为占位零。用相邻两项相减可得恰好某一级的次数。"],
    ["后缀链接上的两种传播", "fold_down 从短回文向长回文继承，fold_up 反向汇总，均为 O(节点数)。两者都按 op(父值, 子值) 调用。节点 0 是虚根，1 是空串根，实际回文从 2 开始。"],
    ["整数序列怎样接入划分 DP？", "用 Eertree<K, 0, int> 处理 [0,K) 编号，push、min_parts、count_parts 和 partition_dp 共用这个字母表。每个节点分配 K 个转移槽，适合小字母表。"],
  ],
  sam: [
    ["怎样在 link 树上按文档去重？","每篇保存一次 insert 的返回值。全部插完构造 LinkTree tree(sam)，调用 tree.path_union_counts(docs)。根统计所有文档，含空文档。"],
    ["shortest_absent()", "固定稠密字母表中最短、同长字典序最小的缺失子串。空文本返回字母表首字符。稀疏整数模式没有预设的有限字母表，因此不提供该入口。"],
    ["能直接插入视图吗？", "可以。sam.insert(s | std::views::reverse) 按反序读取，无需构造反串。char 使用字母表偏移，int 视作已编码的转移编号。insert_range 接受单遍输入，返回前缀状态数组。原生字符数组用 insert 自动排除末尾终止符。"],
    ["只需要 SAM 核心？", "cp::SAM<> sam(s) 直接建表，build(s) 清空后重建。需要保留前缀编号时用空构造再 insert(s)。fold_up、fold_down 直接沿后缀链接传播，for_each_desc 按长度降序访问，for_each_edge 枚举实际转移。"],
    ["如何组合树和自动机？", "cp::LinkTree tree(sam) 提供 jump、subtree、lca 和重链路径分解，也能用 from_ac、from_pam、from_border 构造。cp::product_dp 左侧接受 SAM 或子序列自动机，右侧可用同字母表的 AC、KMP DFA、SAM 或子序列自动机。空间是两边状态数的乘积。"],
    ["多串最长公共子串", "cp::longest_common_substring(words) 在最短串上建 SAM，返回任一最长公共子串。固定字母表时总时间与输入总长成正比。空集合或含空串时返回空串。"],
    ["固定数组还是稀疏转移？", "小写字母用 suffix_automaton<>，单步查询 O(1)。稀疏非负整数用 sparse_suffix_automaton，按有序 map 存边，单步 O(log(出度 + 2))。第 k 小整数序列用 kth_codes，选边时会顺序扫描出边。"],
    ["怎样避免保存整段匹配结果？", "scan(chunk, visit, state) 回调 visit(v, len)，返回的状态包含节点与实际匹配长度。两者都要传给下一块。整数流可逐个调用 advance(state, c)。"],
    ["计数走哪张图？", "出现次数用 counts(ids)，把每次 insert 返回的前缀编号拼起来，沿后缀链接向上累加。不同子串数直接用 distinct()。自定义字典序统计走 dag_dp，先算后继再更新当前点。"],
  ],
  suffix_array: [
    ["怎样把 RMQ 空间降到线性？", "先用 SA::sais(s) 构造，再调用 build_linear_rmq()。lcp、compare 和 interval 接口不变。两种表可以互相替换。"],
    ["整数序列怎样选构造器？", "编号紧凑且在 [0,U] 内用 sais(a,U)，耗时 O(n + U)。含负数或值域很大时用 compressed(a)，保序离散化后再做 SA-IS，总计 O(n log n)。"],
    ["compare(l, r, a, b)", "构造时启用 RMQ 或补调 build_rmq()，花费 O(n log n) 时间和空间。之后 O(1) 比较两个半开子串，返回 −1、0 或 1。允许空串。公共部分覆盖较短者时按长度判断，否则比较两个后缀的排名。"],
  ],
  border_tree: [
    ["groups(v, include_self=false)","按长度降序给出非空 border 等差组。g.first 是最大长度，g.last() 是最小长度，共 g.count 项，每次减 g.step。不依赖倍增表。"],
    ["frequent_border(k)", "整串的最长非空真 Border 中，要求出现至少 k 次，允许相交。返回长度，无解为 0。每次查询 O(n)，若要多次查询可先缓存 counts()。"],
    ["怎样计算最短印章长度？", "shortest_covers() 一次求出所有前缀的最短覆盖，返回 n+1 项，空前缀为 0。取 back() 是整串答案，允许相交，不允许越界。"],
    ["前缀有权值怎么办？", "令 w[0]=0，执行 fold_down(w,std::plus<>())，得到包含节点自身的祖先权值和。KMP 每走到 u 就加 w[u]，全取单位权值时直接用 depth[u]。"],
    ["区分原序列和前缀函数", "BorderTree(pi) 接受已算好的零下标前缀函数。整数原序列用 BorderTree::from_sequence(a, true)，末参数开启倍增。"],
    ["首尾不能重叠怎么查？", "longest_at_most(v, limit) 包含 v 自身。找前缀 v 的最长不重叠 border 时令 limit = v / 2。无解返回 0。开启倍增后每次 O(log n)，否则沿父链查找。"],
  ],
  kmp: [
    ["find_all 与 counts 的区别", "find_all(text) 返回全部起点。counts(text)[k] 统计模式前 k 个字符在文本中的出现次数，含重叠，k=0 时是文本长度加一。省略文本时统计模式自身。"],
    ["scan 分块处理", "把 scan(chunk, visit, j) 的返回值作为下块的 j，首块从 0 开始。回调接收当前匹配长度。若长度等于模式长度，下一步仍可直接转移。整段扫描均摊线性，单步最坏可能回退整条失配链。"],
  ],
  kmp_dfa: [
    ["BlockJump<> jump(dfa, block, weight)","weight(v) 在每个字符转移之后调用。jump.apply(k, start) 返回终态和新增权值，start 默认为根。建好后无需保留原 DFA。"],
    ["片段二选一，如何保留最优方案数？", "KmpChoiceDP dp(dfa,reward,mod) 按到达状态累加非负整数权值。每轮调用 dp.push({a,b})，也可传更多选项。best() 返回最高分和方案数。默认模数 998244353，重复选项独立计数。"],
    ["什么时候要把失配链展开？", "同一状态会反复接收不同字符时，预处理 O(mσ) 的 go 表。step(v,ch) 接收原字符，go[v][c] 接收零起编号。接受态 m 也有完整转移，能继续找重叠匹配。"],
    ["layers(text, f, zero, relax, wildcard)", "每层以 zero 清空下一行，再调用 relax(i,v,c,u,from,to)。回调要处理不可达状态。禁串计数跳过 u=m，最大命中数则累加 [u=m]。默认 ? 为通配符，传 −1 关闭。滚动数组占 O(m)，每个通配位置需要 O(mσ) 时间。"],
  ],
  subsequence_automaton: [
    ["如何跳过查询中的分隔符？", "把查询串经 std::views::filter 过滤后直接交给 is_subsequence。查询只遍历一次，遇到死状态会提前退出。"],
    ["与另一台自动机同步转移", "cp::Subseq<> 是子序列自动机短名。size() 保留原序列长度，states() 包含初始状态。用 cp::product_dp 连接两台相同字母表的子序列自动机时，状态数为两侧 states() 的乘积。"],
    ["状态表示已消耗的字符数", "next(u,ch) 接收原字符，返回选中位置加一，失败返回 n+1。状态 n 合法。is_subsequence 支持字符串字面量，含末尾零字节的原始数据请显式传 string_view 和长度。"],
    ["dag_dp(f, merge)", "给 n+1 个有效状态赋初值，从后往前调用 merge(v,c,u,f[v],f[u])，c 为零起编号。每种字符只保留最早可选位置，因此按内容去重。建表时空均为 O(nσ)，若只求总数可用 counting_dp 的 distinct_subsequences。"],
  ],
  bitset_match: [
    ["匹配起点还是终点？", "BitsetMatch<N> 的 N 是文本容量，match(p) 返回起点位集。默认 ? 匹配一个字符，传 −1 关闭。hamming_ends<N> 的 N 是模式容量，返回结束下标，起点需减去 m−1。两者都要求模式非空。"],
    ["修改和近似匹配", "set(i,ch) 先清除所有字符在 i 的标记，耗时 O(σ)。一次 match 对每个实字符移动整个位集。允许 k 个替换时按错误数降序更新，避免重复消费当前字符。大容量位集注意栈空间。"],
  ],
  counting_dp: [
    ["先确定相同内容算几次", "subsequence_count(s,p) 按下标计数，倒序更新模式位置，耗时 O(nm)。distinct_subsequences(s) 按内容去重，记录每个符号上次扩展前的方案数，期望 O(n)。"],
    ["有限库存与分段", "bounded_words(freq,k,mod) 通过 Pascal 表支持合数模数，空间 O(k²)，最坏时间 O(σk²)。count_splits 用单调左边界维护合法前驱和，要求 bad 对同一字符的判断稳定。"],
  ],
  dynamic_hash: [
    ["set 与 get", "单点替换、查询半开区间都为 O(log n)。join(a,b) 对应 a 后接 b，拼接顺序不可交换。用 is_pal 比较同一段的正反哈希，空串也成立。"],
    ["修改后的 LCP", "lcp(i,j,limit) 在长度不超过 limit 的范围二分，省略上限即比较到串尾。耗时 O(log² n)。相等判断有碰撞风险，两个不同哈希模板独立选底数，结果不能混用。"],
  ],
  rolling_hash: [
    ["追加、撤销和重用", "push 和 pop 均摊 O(1)，pop 要求非空。可提前 reserve(n)。clear 保留容量，便于多测或 DFS 回溯。get(l,r) 按半开区间取值。"],
    ["跨串 LCP", "a.lcp(i,b,j) 在两个后缀中二分，耗时 O(log n)。同一进程的 RollingHash 共享底数。判等时也要比较长度，哈希仍有碰撞概率。需要确定性结果且文本固定时可选 SA 加 RMQ。"],
  ],
  lyndon: [
    ["因子边界", "lyndon(s) 返回不增序 Lyndon 因子的半开区间，相同因子重复列出。若要按连续相同因子分组，可以先比较长度再比较内容。比较顺序按无符号字节定义。"],
    ["循环移位", "min_rotation(s) 返回最小循环移位的起点，空串返回 0。按这个位置切成两段即可拼接。时间 O(n)，额外空间 O(1)，无需显式构造双倍串。"],
  ],
  lz_parse: [
    ["只负责最短路与恢复", "构造 LZParse(n, edges)，在 edges(i, emit) 中枚举从 i 出发的合法编码并调用 emit(距离,长度,费用)。每条边前进至少一位，按位置顺序松弛，时间 O(n+边数) 加上找边的成本。"],
    ["无解和空串怎样区分？", "先查 reachable()，再用 tokens() 恢复。费用非负，超过 long long 的路径被跳过。window 允许重叠引用，最坏 O(n²w)，大数据应自行生成候选引用。"],
  ],
  manacher: [
    ["半径与完整长度", "odd[i] 包含中心，even[i] 的中心在 i−1 和 i 之间。lengths() 将两者按中心位置交错展开，非空时长度为 2n−1。is_pal(l,r) 为 O(1)，允许空区间。"],
    ["回文分段的代价能否随区间改变？", "partition_dp(empty,zero,relax) 按右端点枚举回文前驱，回调可读取左右端点，耗时 O(n²)。若每段统一计费，可改用回文树的等差组转移。"],
  ],
  substring_index: [
    ["只求次数或首次出现", "用同一文本的 SA 建索引并开启 RMQ。count(sa,l,r,L,R) 统计 [l,r) 在 [L,R) 内完整出现的次数，first 返回最早起点或 −1。两者 O(log² n)，要求模式非空。"],
    ["如何给每次出现加权？", "visit_ranges 回调接收若干段有序迭代器，各段之间无序。可以逐段累加或取端点。需要全局有序列表用 occurrences，另花 O(occ log(occ+1)) 排序。索引空间 O(n log n)。"],
  ],
  suffix_tree: [
    ["max_weighted_product(weight) 与 longest_disjoint()", "前者按原文起点传入 n 个非负权值，计算长度乘以出现权重和的最大值。后者直接求出现两次且互不相交的最长子串长度。两者均在建树后线性计算。"],
    ["从 SA 建树", "SuffixTree(sa,height) 在线性时间构造压缩树，start[v]≥0 的叶子代表原后缀起点。一个后缀是另一个的前缀时允许零长度终止边，统计叶子不能漏掉它。"],
    ["先汇总再下传", "fold_up 与 fold_down 都调用回调 (父编号,子编号,父值,子值)。先从叶子向上统计出现次数，再向下传递满足频次阈值的最大深度。两遍各 O(n)，节点编号本身不保证拓扑序。"],
  ],
  xor_trie: [
    ["区间顺序统计", "push 按顺序加入无符号 32 位数。kth(l,r,x,k) 的 k 从 0 开始，结果是异或值。再异或 x 可以还原元素。count_less 统计严格小于阈值的个数，阈值可传 1ULL<<32。"],
    ["空间和 minimax", "每次插入复制 33 个节点，reserve(n) 按元素数预留。顺序统计只走 32 层，minimax 可能同时遍历两个子树，最坏 O(32×区间长度)。空区间只能做计数。"],
  ],
  brackets: [
    ["线段树怎样合并？", "单字符用 Brackets::scan 初始化。左段加右段时，只让左边剩余的左括号匹配右边剩余的右括号。空节点是单位元，合并 O(1)，查询时要保持左右顺序。"],
    ["能读出哪些答案？", "valid() 判断整段是否合法。2×pairs 是最长合法括号子序列长度，open+close 是补成合法串所需的最少插入数。只支持单种圆括号。"],
  ],
  de_bruijn: [
    ["循环序列怎样线性输出？", "de_bruijn(k,n) 返回 kⁿ 个零起符号编号。要在线性文本中看到所有长度 n 的窗口，末尾再循环追加前 n−1 个字符。k=1 时也要按下标取模。"],
    ["输出规模", "递归维护当前 Lyndon 候选的周期 p，只有 p 整除 n 才输出前 p 位。结果占 O(kⁿ) 空间，工作数组和递归深度为 O(n)。只需写出时可将 out.insert 改为逐项输出。"],
  ],
  hamming_ntt: [
    ["怎样单独调用 NTT？", "convolution998(a,b) 返回模 998244353 的完整卷积。系数先归一化，输出长度不能超过 2 的 23 次方。任一输入为空时返回空数组。"],
    ["需要每次对齐的失配数", "hamming_distances(text,pattern,wildcard) 返回各起点的替换距离。通配符仅作用于模式，默认 −1 关闭。空模式给出 n+1 个零。筛选距离 ≤k 的位置即可做近似匹配。"],
    ["卷积的边界", "令 L 为覆盖 n+m−1 的最小二次幂，要求 L≤2²³。按模式中实际出现的 d 种普通字节分别做变换，频域求和后只反变换一次，耗时 O((d+1)L log L)，空间 O(L)。"],
  ],
  online_ac: [
    ["插入、删除和重复串", "OnlineAC<AhoCorasick<>> 把 add(s,w) 当作带权事件。删除一份用权重 −1，需自行保证净重数合法。query(text) 累加所有重叠命中的权重。模式不能为空。"],
    ["为何查询前不用再传播？", "桶重建时通过 fail 树继承终点权重，扫描时直接累加状态分数。q 次更新后至多 O(log(q+1)) 个非空桶。单次更新可能重建整个字典，历史删除事件也占空间。"],
  ],
  palindrome_dp: [
    ["恢复字典序最小的补全结果", "complete_palindrome(s) 同时返回最少插入数和对应回文。两端不同时先比较剩余代价，平局选字节较小的一端。恢复路径依赖区间表，时空均 O(n²)。"],
    ["按位置统计区间回文", "PalindromeCounts 用三角表存每个区间的答案。预处理 O(n²)，count(l,r) 为 O(1)。相同内容的不同出现分别计数，空区间返回 0。只查某段是否回文可改用 Manacher。"],
  ],
  rle: [
    ["rle_view 与 rle 如何选择？", "只遍历一次时用 rle_view(s)，通过 views::chunk_by 惰性分组，支持字符和整数。传入左值时需保持底层序列有效。要随机访问或存下结果，字符序列用 rle(s)，通用视图可接 std::ranges::to<std::vector>()。"],
    ["游程和原坐标", "rle(s) 返回相邻同字符的 (字符,次数)，耗时 O(n)。维护前面各段次数和 l，当前长度为 k 的段就对应原串 [l,l+k)。空串返回空数组。"],
    ["什么时候能压缩 DP？", "若一个游程内的重复操作可一次结算，可按段长更新状态。若允许从游程中间切开，还需保留段内位置或枚举切分长度。最坏有 n 段。"],
  ],
  runs: [
    ["square_groups(ranges,visit)", "传入 runs 的去重结果。回调 visit(l,r,h) 给出起点半开区间和半长，完整平方长度为 2h。count_squares 返回含重叠出现的总数，使用 long long。"],
    ["两个 LCP 索引的方向", "runs(s,fwd,rev) 需要原串和反串各自的 LCP 索引，使用 SuffixArray 时两边均启用 RMQ。反向延伸位置 i 映射到 n−i，索引要支持空后缀。"],
    ["怎样使用结果？", "按 (l,r,p) 返回去重后的左闭右开区间和最小周期。长度 2p 的平方串可从 l 到 r−2p 开始。若题目按周期优先排序需重新排。常数时间 LCP 下扫描线性，排序去重 O(n log n)。"],
  ],
  sam_lct_hook: [
    ["什么时候更新路径？", "将 sam_lct_hook 作为 SAM 第三个模板参数。每次真实追加后对 extend 返回的状态调用 add_to_root(v,1)，不要对克隆额外加一。value(u) 查询当前权值，单次路径操作均摊 O(log n)。"],
    ["克隆和改父为什么都要处理？", "clone_node 继承旧状态已经累积的出现次数，set_link 先断旧边再连新边。该实现维护有根树的路径加和点查询。若只做最终统计可直接对前缀编号调用 counts。"],
  ],
  sequence_dp: [
    ["需要长度还是具体方案？", "lcs_length 和 edit_distance 都用滚动行，时间 O(nm)，额外空间 O(min(n,m))。lcs 保留整张表并回溯任意一组最长公共子序列，不保证字典序最小。"],
    ["编辑距离只关心是否超过 k", "bounded_edit_distance 只更新主对角线附近的格子，超限返回 k+1。长度差超过 k 时直接退出。小 k 时用 O((k+1)×较长串长) 时间和 O(k+1) 空间。"],
  ],
  suffix_stats: [
    ["lcp_sum 的输入是什么？", "传入相邻后缀的 LCP 数组 height，首项为 0。返回不同起点的无序后缀对的 LCP 总和。若计有序对乘二，若允许相同起点再加 n(n+1)/2。"],
    ["怎样改贡献函数？", "单调栈维护以当前排名结尾的区间最小值及其重数。若需统计 LCP 的平方和，保留原高度比较，入栈和出栈的贡献同时改为高度平方乘重数。原算法 O(n)，高次贡献要检查溢出。"],
  ],
  z_function: [
    ["同前缀能匹配多长？", "z_function(s) 接受支持 size 和下标的序列，字面量可先转成 string_view。非空序列 z[0]=n。i>0 且 i+z[i]=n 时，n−i 是真 border 长度。"],
    ["用模式前缀切分文本", "prefix_splits(text,p,mod) 用字节范围外的哨兵连接模式和文本。若当前位置最长能取 k 个字符，所有长度 1 到 k 都能取。差分一次加到整个后继区间，总耗时 O(n+m)。"],
  ],
  sparse_ac: [
    ["SparseAC<Symbol> 支持哪些字符？", "按默认小于关系比较的符号均可，例如 long long 编号和字符串词元。insert 返回终点，重复插入返回同一编号。build 后可用 scan、step、counts 和双向传播，clear 后重新建字典。"],
    ["和稠密 AC 如何取舍？", "模式中只有 σ 种不同符号时，按实际出现情况分配 O(V log(σ+2)) 空间。每次 step 需 O(log(σ+2))，符号比较本身另计。child 的键是内部编号，不能当作原符号或字典序排名。"],
  ],
  persistent_string: [
    ["AC 如何统计同时命中的多个模式？", "给终点加上各模式的权值，build 后用 ac.fold_down(score, std::plus<int>()) 沿 fail 树下传。weight 返回 score[u]，即可累加所有以当前位置结尾的非空模式。"],
    ["indexed_string(dfa, weight)", "传入已建好的 KmpDfa 或 AhoCorasick，weight(v,c,u) 返回从 v 读字符 c 到 u 的整数得分。prod 返回按进入状态索引的终态与 long long 总分，空段保持原状态且得分为零。"],
    ["用自己的 DP 替换括号状态", "构造 PersistentString tree(id, lift, join)。id 是空段，lift(c) 返回单字符摘要，join 左右合并且满足结合律，默认用加法。摘要很大时，需将复杂度乘上复制和合并开销。"],
    ["版本编号怎样保存？", "build、insert、erase、replace、reverse 均返回根编号，必须保存返回值。0 表示空版本，负值也是合法版本。prod(root,l,r) 查询半开区间，str(root) 在线性时间导出。reserve 按节点数预留，nodes 返回实际分配量。"],
  ],
  range_successor: [
    ["两种结束位置索引", "EndposIndex 提供 first_end(v)、count(v,d,L,R) 和 repetition_chain()。RangeSuccessor 在此基础上支持字典序后继，需要按编号有序的稠密字母表。两者都在单个静态文本上建立。"],
    ["先插入再冻结", "只向 SAM 插入一次完整文本，保存前缀编号 ids，再传入空的 cp::endpos_tree(n)。索引引用原 SAM，使用期间不要销毁或修改它。位置树的合并版本共享节点，不能再做原地单点修改。"],
    ["查询接口", "next(L,R,x) 返回严格后继，空串表示无解。count(v,d,L,R) 要求 link[v] 的最大长度小于 d 且 d 不超过 len[v]。下标均从零开始，R 不包含在区间内。完整评测程序见仓库 verify/cf1037h.cpp。"],
  ],
  fail_index: [
    ["先明确 add 和 query 的方向", "ActivePatterns 对模式终点做子树加，扫描时查当前状态。PrefixVisits 对访问状态做单点加，查询时对模式终点求子树和。两者默认用 long long，构造只需 O(V) 时间和空间，可配合稠密或稀疏 AC。"],
    ["version_counts(ac, parent, label, queries)", "parent 和 label 都要为版本 0 留一位。版本 i 的父编号必须小于 i。查询填入版本号与模式终点，返回值按原查询顺序排列。先把所有模式插入并 build。静态索引在重建 AC 后需要重新创建。"],
  ],
  paired_palindrome: [
    ["分清两个交错方向", "count_mirrored(s,mod) 自行将右半反转，支持正整数模数。reversals(a,b) 直接交错两串，把 b 变为 a。返回 optional，先判断有无解，再遍历半开区间。"],
    ["如何添加自己的免费转移？", "Eertree::partition_dp 的 lift 可以接收第三个参数 const vector<T>& dp，用已处理的前缀补充其他转移。例如交错串免费跳过一对字符时读取 dp[i−2]。组内仍须使用统一代价，不能逐个段长定价。"],
  ],
  document_index: [
    ["DocumentIndex 的输入和生命周期", "传入 vector<string> 即可建索引。默认使用小写字母，可传入自定义的 cp::suffix_automaton 类型。scan 会替换源串的匹配记录，原文档索引保持不变。"],
    ["query(l,r,L,R) 与自定义合并", "前两个参数选择源串子串，后两个选择非空文档区间，返回 {id,count}。cp::merge_segtree 的第四个模板参数 combine_leaf 负责同一位置的累加。省略时沿用区间合并函数，已有计数树的调用不变。"],
  ],
};
