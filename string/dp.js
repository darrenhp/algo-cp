// 主题、建模任务、状态与初值、转移、顺序与答案、例子与边界
const lessons = Object.fromEntries(
  `
字符统计与模拟|给定每种字母的数量上限，能拼出多少个长 k 的不同字符串？|处理完前 i 种字母后，f[j] 记录长 j 的串数。开始只有 f[0]=1。|g[j+t] += f[j] × C(j+t,t)，0 ≤ t ≤ min(cnt[i], k−j)|选择新字母占据的 t 个位置，剩下的位置按原顺序填入。每种字母用新表或按长度倒序更新，最后取 f[k]。预处理组合数后 O(σk²)。|两枚 a 和一枚 b 拼长 2 的串得到 aa、ab、ba。若再乘 t!，会把相同字母重复计数。
游程编码|每次删除一个连续同字符段，最少几次删空？|先做 RLE，只保留各段字符 a。f[l,r] 为删空闭区间的最小次数，空段为 0。|f[l,r] = min(1+f[l+1,r], minₖ(f[l+1,k−1]+f[k,r]))，其中 l<k≤r 且 a[l]=a[k]|按段数递增。单删左端，或先消掉中间，让左端与 k 一起删。m 段的答案为 f[0,m−1]，O(m³) 时间、O(m²) 空间。|aaabbaa 先删 bb 再删合并后的 a，只需 2 次。若得分依赖段长，必须保留合并过来的数量。
子串与子序列|统计 t 在 s 中有多少组下标不同的子序列匹配。|f[j] 表示已读文本中匹配 t 的前 j 位的方法数。f[0]=1，其余为 0。|若 s[i]=t[j−1]，则 f[j] += f[j−1]|每读一个字符，从 m 到 1 倒序更新。答案 f[m]，时间 O(nm)，空间 O(m)。|aaa 选 aa 有 3 种。正序会让同一个下标被选两次。按字符串内容去重时改用子序列自动机。
区间字符统计|每段最多含 k 个坏字符，求整个串的切分方案数。|f[r] 表示前 r 位的切分数，f[0]=1。P 为坏字符数前缀和。|f[r] = Σ f[l]，其中 0 ≤ l < r 且 P[l] ≥ P[r]−k|右端 r 递增，最小合法 l 只会右移。再维护 f 的前缀和，O(1) 取整段转移，答案 f[n]，总时间 O(n)。|k=0 且当前字符坏时，左端会等于 r，此时应该取空和 0，不能保留上一轮的值。
回文与字典序|允许在任意位置插入字符，最少几次可以得到回文？|f[l,r] 是闭区间所需最少插入次数，空串与单字符均为 0。|两端相同取 f[l+1,r−1]；否则取 1 + min(f[l+1,r], f[l,r−1])|按长度递增，答案为整段状态。时间和表空间 O(n²)。构造时从外向内回溯，代价相同优先选择较小的外侧字符。|ab 的两种最优解是 aba 和 bab，字典序最小的是 aba。空串直接返回 0。
括号匹配|把问号替换为左右括号，统计合法补全数。|f[i,b] 表示合法前缀长 i、未闭合数 b 的方案数。f[0,0]=1。|左括号转到 g[b+1]，右括号仅在 b>0 时转到 g[b−1]，两者都累加 f[b]|逐位滚动，问号尝试两种字符。若 b 超过剩余位置，已经无法闭合。答案 f[n,0]，O(n²) 时间、O(n) 空间。|???? 只有 (()) 和 ()()。已有括号摘要适合确定串的区间合并，问号补全要保留各个余额。
前缀函数与 KMP|选若干互不重叠的模式出现位置，最多能选多少个？|设非空模式长度 m。f[r] 为文本前 r 个字符可选的最大数量，f[0]=0。|f[r] = max(f[r−1], f[r−m]+1)；第二项仅限 r 处结束一次匹配|用 step 逐字扫描并同步更新 f。选择一段后，之前的可用文本正好是前 r−m 位。答案 f[n]，总时间 O(n+m)。|ababa 中 aba 命中两次，但最多选 1 次。给每个命中不同权重时，把加一改成加该位置的权重。
Z 函数|将文本分成模式 P 的若干非空前缀，求方案数。|在 P + 分隔符 + T 上算 Z，得到从 i 出发最长可取长度 L[i]。f[0]=1。|对 j ∈ [i+1,i+L[i]]，执行 f[j] += f[i]|按 i 递增，用差分数组维护所有未来位置上的贡献。在 i+1 加，在 i+L[i]+1 减。答案 f[n]，O(n+m)。|P=ab，T=aba，可取 ab 和 a。起点的初值只属于 0，不能让它作为差分一直延续。
滚动哈希|按字典切分文本，求最少单词数。|f[r] 表示恰好覆盖前 r 位的最小代价。f[0]=0，其余为 ∞。字典按词长分桶。|若 (d,H[r−d,r)) 在字典中，f[r] 取 min(f[r],f[r−d]+1)|从左到右枚举 r 和不同词长 d≤r。D 种词长，哈希查询平均 O(1) 时 DP 为 O(nD)，答案为 f[n]。|相同词长只查一次。需要完全确定的结果时，命中后校验原串或用 Trie 枚举可行边。
字典树|先手从根走，每步沿一个字符走向孩子，无法走者输。|win[v] 表示轮到当前玩家在 v 行动能否获胜。叶子没有出边，初值 false。|win[v] = OR₍v→u₎ ¬win[u]|Trie 的父亲先创建，按编号倒序处理即可。根的值是先手胜负。稠密表有 V 个节点，O(Vσ) 时间、O(V) 额外空间。|字典 a、ab 若允许经过单词终点，则从根只能走两步，先手输。终点强制结束时要截断该点的出边。多局博弈还要另算相反终局条件。
子序列自动机|按内容去重，有多少个不同的非空子序列？|f[i] 表示消费前 i 位后还能拼出的不同串数，允许立即停止，所以 f[n]=1。死状态 n+1 的值为 0。|f[i] = 1 + Σ_c f[next(i,c)]|枚举下一字符时只取最早可用下标，其他更晚匹配能接的后缀已包含在内。所有活边都指向更大的 i，倒序计算，答案 f[0]−1，O(nσ)。|aba 的不同非空子序列是 a、b、aa、ab、ba、aba，共 6 个。按下标计数则有 7 个。
序列动态规划|求两串的最长公共子序列，并还原一种方案。|f[i,j] 表示前 i 和前 j 位的 LCS 长度，任一前缀为空时为 0。|相同取 f[i−1,j−1]+1；不同取 max(f[i−1,j], f[i,j−1])|按行正序，长度答案为 f[n,m]。还原时相同就收下该字符并向左上走，否则走向等值前驱，最后反转。全表 O(nm) 时间与空间。|只求长度用一行，更新前保存旧左上角。若再要求不含某个模式，可加 KMP 状态并枚举跳过或匹配。
窗口与状态压缩|统计有多少子串能通过重排变成回文。|mask 记录各字母出现次数的奇偶性，freq[0]=1 表示空前缀。|mask ^= 1<<c；ans += freq[mask] + Σ_b freq[mask xor (1<<b)]|每步先查询再登记当前前缀。两个前缀异或至多一位为 1 即可。这里用前缀状态计数即可，时间 O(nσ)，稀疏存储 O(n)。|aaa 的 6 个非空子串都合法。若先登记当前状态，每个位置会额外计入空串。
字典与去重|统计不同非空子序列，字符集很大时如何省掉整张转移表？|f[i] 为前 i 位能生成的不同子序列数，含空串。f[0]=1，last[c] 保存字符上次出现前的方案数，初始 0。|f[i] = 2f[i−1] − last[c]，随后 last[c] = f[i−1]|追加和不追加分成两组，重复的恰是此前已经以 c 结尾的串。哈希表平均 O(n)，最终减掉空串。|aa 的 f 依次为 1、2、3。模数下做减法后记得规范到非负区间。
Manacher 算法|每段必须是回文，切一段的费用为 cost(l,r)，求最小总费用。|f[r] 是覆盖 [0,r) 的最小费用。f[0]=0，其余为 ∞。|f[r] = minₗ { f[l] + cost(l,r) }，要求 l<r 且 is_pal(l,r)|按右端点递增枚举前驱，Manacher 使每次判断 O(1)。费用查询 O(1) 时总时间 O(n²)，额外空间 O(n)，答案 f[n]。|abba 按长度平方计费时，整段费用 16，四个单字符只需 4。依赖段长的费用不能直接套等差链的同权合并。
Border 与周期|求每个前缀的所有非空真 Border 长度之和。|设 p[i]=pi[i−1]。f[i] 为前缀 i 的答案，f[0]=0。|f[i] = p[i] + f[p[i]]|最长真 Border 之外的所有候选恰好组成父亲的真 Border 链。长度从小到大，O(n) 得到所有前缀的答案，求和用 64 位。|ababa 的链为 5→3→1→0，故 f[5]=4。要同时查询两个前缀，可进一步在 Border 树上做 LCA。
KMP 自动机与 DP|替换文本中的问号，让一个模式的出现次数最大，允许重叠。|f[i,j] 为填完 i 位、匹配长度为 j 的最大得分。只有 f[0,0]=0 可达，其余设为 −∞。|u = go[j][c]，g[u] = max(g[u], f[j] + [u=m])|逐位置清空下一层。固定位只走一条边，问号枚举 σ 个字符。答案为最后一层最大值。q 个问号，转移 O((n+qσ)m)，额外空间 O(m)。|a?a?a 填成 ababa 时，模式 aba 在第 3、5 位各完成一次。保留接受态的后续转移，直接回到 0 会漏掉重叠。
最小表示与 Lyndon 分解|多个环串可任意旋转后拼接，依固定顺序最少删掉几个环串，使剩余的最小表示非降？|先用 min_rotation 规范化每个串。f[i] 为以第 i 个规范串结尾的最长非降子序列长度，初值 1。|f[i] = max(1, 1 + max₍j<i 且 key[j]≤key[i]₎ f[j])|用有序排名替代字符串比较，再用树状数组查前缀最大值。得到排名后 O(m log m)，答案 m−max f，空输入返回 0。|abc 和 bca 排名相同，非降允许相等。规范化本身是线性算法，DP 用来处理后续选择约束。
可持久化 01-Trie|给定一组 32 位数，选择 x 最小化 maxᵢ(aᵢ xor x)。|D(v,b) 只考虑节点下低 b+1 位，b<0 时为 0。|单支直接递归；双支取 2ᵇ + min(D(left,b−1),D(right,b−1))|两支都在时必有一支最高位异或为 1，它决定最大值。枚举让哪一支承担高位。按位递归，访问节点总数 O(32n)，根即答案。|区间查询时同步带两个版本，计数差为零的分支视为空。数值 0、3 可取 x=1，最大异或值为 2。
回文区间 DP|预处理每个区间内的回文子串出现次数。|闭区间 P[l,r] 为是否回文，F[l,r] 为出现总数。空段计 0，单字符计 1。|F[l,r]=F[l+1,r]+F[l,r−1]−F[l+1,r−1]+[P[l,r]]|按长度递增。两侧子区间都包含中间部分，减一次；整段则要另算。预处理 O(n²) 时间空间，每次直接读取 F。|aaa 得到 3+3−1+1=6。若按字符串内容去重，区间容斥无法这样合并。
多串拼接与重叠|给定 m 个串，求包含所有串的最短超级串长度。|去重并移除被别人包含的串。f[S,i] 为已经拼完集合 S、最后一个串为 i 的最小长度。单元素初值为其长度。|f[S∪{j},j] 取 min(f[S,i]+len[j]−overlap[i,j])，j 不在 S 中|用 Z 或 KMP 求两两最大后缀前缀重合。按集合大小递增，答案取全集所有终点最小值。DP 时间 O(2ᵐm²)，空间 O(2ᵐm)。|ab、bc、ca 可以拼成 abca。若没有去除内部包含串，要求它成为某一步的后缀会抬高答案。
后缀数组|每种不同子串按出现次数平方计分，总分是多少？|令 f[r] 为所有左端 l<r 的 LCP(sa[l],sa[r]) 之和，f[0]=0。h=height，p 为 r 左侧最近的严格更小值下标，没有时取 0。|f[r] = f[p] + (r−p) × h[r]；总分 = n(n+1)/2 + 2Σ f[r]|排名差对应一段 h 的最小值。左端在 [p,r) 时最小值统一为 h[r]，更早的部分复用 f[p]。按 r 递增，用单调栈弹掉大于等于当前值的项，建表后 O(n)。|aaa 的三种子串频次为 3、2、1，平方和 14。对角线贡献 6，两两 LCP 之和 4，每对有两个方向。注意答案量级可能到 n³。
后缀自动机|在所有重复子串中最大化 len × occ，要求至少出现两次。|每个状态 v 维护结束位置数 occ[v]。每读入一个真实前缀就在返回的 ids[i] 加一，其余点从 0 开始。|occ[link[v]] += occ[v]；若 occ[v]≥2，用 len[v] × occ[v] 更新最大值|先建完整个 SAM，再按 len 从大到小汇总，父亲代表更短的后缀。一个状态内出现次数相同，只需看最长长度。根跳过，无重复时返回 0。建好后 O(V)。|ababa 中 a 出现 3 次得 3 分，aba 出现 2 次得 6 分。克隆不额外打点。若要枚举不同子串，改沿 next 做 DAG DP，见第 k 小子串。
回文自动机|对每个前缀统计以当前位置结尾的回文数量，再求所有回文出现总数。|cnt[v] 是 v 对应回文有多少个非空回文后缀，含自身。两个虚根 cnt[0]=cnt[1]=0。|cnt[v]=1+cnt[link[v]]，每次 push 后 ans += cnt[last]|link 总指向更早创建的短回文，新节点出现时就能算好 cnt。固定字母表下总时间 O(n)，无需每次跳完整条链。|ababa 各位置贡献 1、1、2、2、3，共 9 次。问每种回文各出现几次，要把 hits 沿 link 反向相加，方向相反。
AC 自动机|给定若干禁词，统计长度 n 且不包含任何禁词的字符串数。|先标记禁词终点。BFS 正序做 bad[v] |= bad[fail[v]]。f[i,v] 记录合法前缀长 i、当前状态 v 的方案数。仅当根合法时 f[0,0]=1。|对每个字符 c 令 u=go[v][c]，若 !bad[u] 则 g[u] += f[v]，结果对 M 取模|补全的 go 可能有环，但每次读一个字符，位置增一，因此逐层滚动。最终对所有状态求和。V 个节点，时间 O(nVσ)，额外空间 O(V)。|二元长度 3 禁 aa，合法串是 aba、abb、bab、bba、bbb。禁词本身是某个状态的后缀时也要拦截。若求最高得分，改为累加 fail 链权重并取最大值。
广义后缀自动机|最多 64 篇文档中，求至少被 k 篇包含的最长子串。|mask[v] 是出现过该状态的文档集合。对第 d 篇返回的每个前缀状态打上第 d 位，新增克隆不单独贡献。|mask[link[v]] |= mask[v]；popcount(mask[v]) ≥ k 时用 len[v] 更新答案|全部插入后按 len 降序做按位或，根忽略，无解返回 0。构建后 O(S+V)，S 为总长。更多文档改用分块位集或集合合并。|文档 aaa 与 ba 中，a 出现 4 次但只属于 2 篇。若用加法代替按位或，重复出现会造成误判。
动态字符串哈希|单点改字符后，重新求最少回文划分时，哪些 DP 状态可以复用？|f[r] 是前 r 位最少回文段数，f[0]=0。修改下标 p 后，f[0..p] 仍有效。|f[r] = 1 + min₍l<r 且 H正(l,r)=H反(l,r)₎ f[l]|修改线段树后按 r=p+1 到 n 重算，每个状态先重置为 ∞。答案 f[n]，最坏 O(n² log n)。单次哈希更新的对数复杂度不适用于整个 DP。|aba 改成 abc，f[3] 从 1 变成 3。若每次都查询完整答案，直接重建回文树通常更快，且避免哈希碰撞。
位集匹配|允许至多 k 次替换，找模式的所有匹配终点。|D[e] 的第 j 位表示已读文本的某个后缀能否匹配模式前 j+1 位，至多错 e 位。全部初值 0。B[c] 标出模式中等于 c 的位。|新 D[e] = ((旧 D[e] << 1) OR 1) AND B[c]，若 e>0 再 OR ((旧 D[e−1] << 1) OR 1)|每读字符按 e 降序更新，截到模式长度 m，D[k] 的最高有效位给出是否命中。时间 O(n(k+1)⌈m/w⌉)。|模式 abc 在 axc 上 k=1 可命中。这里的位对应模式位置，模板 match 的位对应文本起点，两种索引不要混用。
失配树上的动态查询|给每个模式一个权值，求每个文本前缀结尾处所有匹配模式的总权。|w[v] 是恰好以 v 为终点的模式权重之和，重复词先相加。根为 0，假设模式非空。|score[v]=w[v]+score[fail[v]]|BFS 正序继承，文本走到 v 即输出 score[v]。静态建表后 O(V+n)。动态增量 Δ 会影响整个 fail 子树，DFS 序区间加，单点查询 O(log V)。|he 权 2，she 权 3，读完 she 得 5。若问题改为求每个词在文本出现次数，记录到访次数后逆 BFS 向父节点汇总。
最长公共子串|在最短串上建 SAM，求所有文本都包含的最长连续片段。|best[v] 初始为 len[v]。每处理一个其他串，清空 cur，调用 match，按返回的 (v,l) 对 cur[v] 取最大值。|cur[p] = max(cur[p], min(cur[v], len[p]))，p=link[v]；随后 best[v]=min(best[v],cur[v])|每篇扫描完都先按长度降序向父节点传播，之后才对各篇取交。最终 max best 即答案。固定字母表下 O(Σ长度 + 文档数 × V)。|abcd、xbc、bcy 的答案为 bc。匹配落在一个状态时可能只匹配了它代表的较短长度，不能总用 len[v]。
周期分组与可撤销 KMP|所有长度等差的一组可行末段，怎样快速统计切分方案？|f[i] 为覆盖前 i 位的方案数，f[0]=1。固定正步长 d，预处理 S[i]=f[i]+S[i−d]，负下标为 0。|末段长度为 a,a+d,…,b 时，整组贡献为 S[i−a]−S[i−b−d]|从小到大算完 f[i] 再登记 S[i]。每个固定 d 需要 O(n) 空间和维护时间，组和查询 O(1)。答案 f[n]。|i=10，长度 2、4、6 贡献 f[8]+f[6]+f[4]。若步长种类多，不能盲目为每个 d 开整张表。撤销时按版本恢复。
Height 全局统计|求每一对不同后缀的 LCP 之和，也可把贡献换成 LCP 的函数。|令 g[r] 为以排名 r 收尾的所有非空 height 区间最小值经过函数 F 后的总和。g[0]=0，忽略 h[0]。|g[r]=g[p]+(r−p)F(h[r])，p 是左侧最近严格更小项，不存在取 0|顺序扫描，栈中每组保存最小值和可选左端点数。弹出旧组时扣掉旧贡献，再加合并后的新贡献。答案 Σg[r]，O(n)。|取 F(x)=x 得模板 lcp_sum。取 F(x)=[x≥k] 则统计 LCP 至少为 k 的后缀对。相同高度合并时要累加组大小。
SAM 子串定位与合并|找最长出现两次且两次不重叠的子串。|对每个真实前缀终点存结束位置 i。lo 初始 +∞，hi 初始 −∞，克隆不打点。|向 link 父节点合并 min(lo)、max(hi)。候选 L=min(len[v],hi[v]−lo[v])|按 len 降序。若 L>len[link[v]]，则在该状态的长度区间内可行，取全局最大值。否则更短的候选留给祖先。固定字母表总时间 O(n)。|aaaa 最长可取 aa，两次结束下标 1、3。若只需极值，无需合并整棵位置线段树。
回文划分优化|把逐个枚举回文后缀的划分 DP 加速到 O(n log n)。|f[0]=0。对每个回文后缀长度 L，朴素方案取 f[i−L]+1。令 d[v]=len[v]−len[link[v]]，series 跳到下一组。|best[v]=f[i−len[series[v]]−d[v]]；若 d[v]=d[link[v]]，再与 best[link[v]] 取 min。f[i]=1+min best[v]|按 i 从小到大，沿 series 访问每组最长点。首项对应组内最短长度。其余项把回文长度和右端同时减 d，前驱下标不变，因此沿用旧缓存。答案 f[n]，空间 O(n)。|aaa 处理到 i=3 时，首项取 f[2]，旧 best[aa] 覆盖 f[1]、f[0]。不要清空 best。计数改用加法、空串 1、无贡献 0，最后不再加一。
在线多模式集合|模式动态插入或删除，查询一段文本中所有活跃模式的出现次数。|每个二进制桶独立建 AC。终点权 w 为重数，根权 0，删除桶使用负贡献。|score[v]=w[v]+score[fail[v]]；每消费一个字符，将各桶当前 score 加入答案|重建时 BFS 一次做完树 DP，查询只需逐桶扫描，文本长 n 时 O(n log Q)。每个字符参与 O(log Q) 次重建，Q 为更新次数。|两个 a 和一个 aa 在 aaa 中总计 8 次，删除一个 a 后为 5。若题意是集合，则先去掉重复插入。
卷积字符串匹配|每次选择一个与模式至多错 k 位的片段，求不重叠选择的最大总收益。|卷积求所有起点的 Hamming 距离 err[l]。f[r] 为前 r 位最高收益，f[0]=0，可跳过字符。|f[r]=max(f[r−1], f[r−m]+w[r−m])，取段分支要求 r≥m 且 err[r−m]≤k|按 r 递增。卷积先批量判断哪些边存在，再做 O(n) 前缀 DP，答案 f[n]。多种长度时分别加入候选边。|即使所有位置都能匹配，权重不同时贪心选最早位置也可能失败。允许不选时负收益自然被跳过。
周期引理与平方串|最少分成多少段，每段必须是单字符或相邻两份完全相同的串？|f[0]=0。默认在 r 前取一个字符，给出上界 f[r−1]+1。|若 LCE(r−2p,r−p)≥p，则 f[r] 取 min(f[r], f[r−2p]+1)|按 r 递增枚举 1≤p≤r/2，常数时间 LCE 下基线 O(n²)，答案 f[n]。对固定 p，合法终点可压成区间。|abab 是一个平方串，aba 只能拆成 3 个单字符。压缩枚举得到的是合法边集合，仍要考虑怎样聚合 f 的转移。
反串与后缀树|求每个后缀和其他所有后缀的 LCP 之和。|在反串 SAM 的链接树上，给每个原串后缀对应的前缀状态打点。cnt[v] 是子树打点数，根路径贡献 D[root]=0。|D[v]=D[p]+(len[v]−len[p])×cnt[v]，p=link[v]|先降序合并 cnt，再升序传播 D。每段边长都被子树内所有后缀共享。后缀 i 的答案为 D[ids[n−1−i]]−(n−i)，减去自身。两趟均为 O(V)。|aaa 的三个后缀答案是 3、3、2。终点可能落在内部节点，仅给叶子打点会漏计。
自动机计数与期望|从根开始独立均匀输入字符，求首次命中任一禁词的期望步数。|先沿 fail 传播终止标记。命中状态 E[v]=0，其余 E[v] 表示还需输入的期望字符数。|E[v] − Σ_c P(c) E[go[v][c]] = 1|go 有环且没有固定步数层，不能按 BFS 直接算 E。先检查从根可达的非吸收态都能经正概率边到达吸收态，再解线性方程，答案 E[0]。稠密消元 O(V³)。|公平二元流等 aa，E₀=1+(E₀+E₁)/2，E₁=1+E₀/2，得 E₀=6。若只问前 n 步存活率，用概率滚动 DP。
极大周期段|从所有完整 run 中选互不重叠的一组，使覆盖长度最大。|按开右端点 r 给每个 run [l,r) 分桶，f[r] 为前 r 位最多覆盖多少字符，f[0]=0。|f[r]=max(f[r−1], max₍l,r₎(f[l]+r−l))|按 r 从小到大处理同一终点的候选，答案 f[n]。得到 R 个 runs 后用桶 O(n+R) 时间，分数可替换为自定义权重。|允许任意截短 run 时，合法区间就不止枚举出的极大段，直接运行此转移会漏解。
在线后缀自动机|追加字符后随时查询一个非空模式出现次数，怎样动态维护静态树 DP？|静态 occ[v] 为链接子树的真实前缀数，初始根为 0。新前缀恰好对自身和祖先各贡献 1。|追加后 add_to_root(last,1)；查询模式路径终点 v 的 value(v)|拆点时先复制旧状态的当前点值，再改父边，最后给新路径加一。单次 LCT 树操作摊还 O(log V)，模式还需 O(m) 走边。|追加到 ababa 后查询 aba 得 2。普通状态的历史贡献不会自动搬到克隆上，漏掉继承就会少算。
串内模式匹配|固定非空模式 P 是文本中的一个子串，在指定区间内选最多个不相交出现。|将合法出现起点排为 x₁ 到 xₖ。f[i] 是前 i 个候选能选的最大数，f[0]=0。|f[i]=max(f[i−1], f[p(i)]+1)，p(i) 为最后一个满足 xⱼ+m≤xᵢ 的前驱，缺省 0|索引过滤起点后要按文本位置排序。等长区间用双指针维护 p，排序后 O(k) 求出 f[k]。加权时将 1 换成收益。|P=aa 在 aaaa 中起点 0、1、2，可选 0 和 2。按后缀排名处理会破坏先后顺序。
压缩与全文索引|文字与回溯引用有不同编码费用，如何最小化压缩长度？|f[i] 为编码完前 i 个字符的最小比特数。f[0]=0，其余为 ∞。索引提供从 i 开始的合法引用。|字面量更新 f[i+1]；引用 (距离 d,长度 L) 更新 f[i+L] 取 min(f[i+L],f[i]+cost(d,L))|以文本位置为 DAG 顶点，正序松弛所有编码边。答案 f[n]。已给 E 条引用时 O(n+E)，索引查询开销另计。|最长匹配不一定最省比特。禁止重叠引用时必须有 L≤d。若码本随解析方案变化，还要把码本状态纳入 DP。
近似匹配|判断两串的编辑距离是否不超过 k。|f[i,j] 表示两前缀的编辑距离。f[i,0]=i，f[0,j]=j，带外填 k+1。|f[i,j]=min(f[i−1,j]+1, f[i,j−1]+1, f[i−1,j−1]+[aᵢ≠bⱼ])|长度差超过 k 直接失败。只算满足 −k≤i−j≤k 的单元，因为每次插删最多改变一条对角线。答案检查 f[n,m]≤k，时间 O(n(k+1))，滚动空间 O(k+1)。|这是容易实现的带状 DP。Landau–Vishkin 进一步按编辑次数分层，每条对角线只保留最远可达点。
组合生成与项链计数|统计旋转等价的二元项链，要求环上相邻位置不能同时为 1。|先固定首位 a，f[i,b] 记录长度 i、末位 b 的合法路径数。f[1,a]=1，其他为 0。|g[0]=f[0]+f[1]，g[1]=f[0]。末位与首位兼容的计数之和记为 C(i)|每个长度保存首尾闭合的答案。旋转 d 位固定的串由长度 gcd(n,d) 的环重复得到。对 d=0…n−1 的 C(gcd(n,d)) 求和后除 n。|n=3 得 000 与 001 两类。周期 1 重复时首尾相邻，单个 1 不可选。仅生成 de Bruijn 序列不需要此 DP。
在线后缀树与线性建表|已建好显式后缀树，求至少出现 k 次的最长子串。|每条后缀末尾加唯一终止符对应一个后缀叶，叶子 cnt=1，内部点初值 0。depth 用路径字符总长度。|cnt[v]=Σ cnt[child]；cnt[v]≥k 时以 depth[v] 更新答案|对带唯一终止符的文本建树后做后序遍历。k≥2 时，边内所有隐式点与下端点共享叶集，检查显式点就足够。k=1 返回原串长。遍历 O(V)。|banana 中 ana 出现两次。建树算法负责生成索引，统计应在树完整可见时运行。
自相关与生成函数|公平字符流中，求模式 P 首次在第 n 步结束的概率。|f[i,j] 表示读完 i 位还没有命中、匹配长度 j 的概率。非空模式从 f[0,0]=1 开始。|对每个字符 c，若 go[j][c]=m，将 f[i,j]/σ 累加进 hit[i+1]，否则累加进下一层对应状态|按位置滚动，已命中的质量不再回流。答案 hit[n]，O(nmσ) 时间、O(m) 工作空间。前 n 步命中概率等于 1 减第 n 层存活概率。|二元流中 aa 首次在第 3 步命中只有 baa，概率 1/8。aaa 在第 2 步已命中，不能重复算。
第 k 小子串|沿 SAM 的字符边计算每个字典序分支能容纳多少个答案。|w[root]=0。其余状态去重时 w=1，保留重复时 w=occ。ways[v] 初值 w[v]，表示在此停下。|ways[v] = w[v] + Σ₍v→u₎ ways[u]|每条 next 边都增加 len，按长度降序计算。若 k 超过 ways[root] 则无解。按字符升序枚举出边，跳过整块就扣 ways[u]，进入块后先消费 w[u]。预处理 O(Vσ)。|aaa 的三个非根权重按出现次数为 3、2、1，逆推 ways 为 6、3、1。第 4 个是 aa。不能沿 link 当成字符边转移。
Border 树|对每个前缀，统计它在整串中作为子串出现的次数，允许重叠。|节点 i 表示长度 i 的前缀。把每个结束位置的贡献 1 放在对应的前缀节点上。根也放 1，代表开头的空串。|从 n 到 1 执行 f[parent[i]] += f[i]；反向做路径和时改为 f[i] += f[parent[i]]|所有祖先恰是该前缀的后缀中同时为整串前缀的串。父编号严格更小，倒序即可把子树全部收齐。f[i] 是长度 i 的答案，f[0]=n+1。O(n) 时间空间。|ababa 的父数组为 0、0、0、1、2、3，逆序得 f=[6,3,2,2,1,1]。若每个终点有权，将初值改成该位置的权即可；求最早结束位置则用 min。
Trie 树上背包|如何把任意两词间的 LCP 贡献变成一条树边的局部费用？|f[v,j] 为在 v 的子树选 j 个词，仅统计 v 以下边能产生的最大总分。对 0≤j≤end[v] 初始化为 0，其余为 −∞。|合并孩子 u 时，g[i+j] 取 max(g[i+j], f[v,i]+f[u,j]+j(j−1)/2)|从叶子到根，逐个加入孩子，每次写入新表，跳过不可达状态。数对在公共路径的每条边上恰好贡献一次。答案 f[root,k]，若仍为 −∞ 则词数不足。|aa、ab、b 中选 2 个，选 aa、ab 在根到 a 的边上贡献 1。若将选择数正序原地更新，同一个孩子可能被使用多次。
AC 自动机与状压|如何记住已经满足的模式，同时允许多个模式重叠出现？|out[v] 是终点集合，先执行 out[v] OR= out[fail[v]]。f[0,root,out[root]]=1，其他为 0。|u=go[v][c]，g[u,S OR out[u]] += f[v,S]|每步清空下一层，枚举状态、字符和集合，最后把全集掩码下所有点的值相加。时间 O(nVσ2ᵏ)，空间 O(V2ᵏ)。|二元串长 3，要求同时含 a 和 ba，共 4 种，即 aba、baa、bab、bba。读完 ba 时同时命中 a，少做一次 fail 传播会漏掉 bab。
SAM 与 AC 的乘积图|AC 的字符转移有环，为什么这里可以不加长度维度？|f[v,q] 表示从 SAM 节点 v 和安全 AC 状态 q 出发的合法续串数。初始化为 1，代表立即停止。|f[v,q] += f[u,p]，其中 u=next[v][c] 存在，p=go[q][c] 且 !bad[p]|按 SAM 的 len 降序处理 v，同一层内 q 任意。每个字符转移都令 SAM 长度严格增加，子问题已就绪。若根安全，取 f[0,0]−1 去空串，否则答案为 0。|ababa 有 9 个不同非空子串，禁 ab 后只剩 a、b、ba。不要用全局 visited 去重路径，同一状态的续串应为不同前缀分别贡献答案。
线段树维护自动机 DP|如何把原本每次 O(n) 的逐位递推改成可合并的区间信息？|M[i,j] 表示从状态 i 读完整段到 j 的最大命中数。叶子对每个允许字符 c 令 j=go[i][c]，写入 [j 为接受态]，无边设为 −∞。|C[i,j]=maxₖ(A[i,k]+B[k,j])，A 是左段，B 是右段|先建叶子，再从下往上合并。修改只需重算祖先，答案为根矩阵第 0 行最大值。排除不可达项再相加。交换左右会改变字符串。|模式 aa，文本 a?a 最多命中 2 次，中间改成 b 后为 0。只保存每段独立最优值无法处理越过区间边界的命中。
数位 DP 与禁串|如何处理前导零、上界和整数 0？|f[v,t,s] 是当前位数下的方案数，t 表示与上界前缀相等，s 表示出现过非零位。初始 f[root,1,0]=1。|枚举 d≤(t ? R[i] : 9)，令 t′=t 且 d=R[i]，s′=s 或 d≠0。若 s′，沿 d 转移并跳过 bad；否则留在根。|从最高位到最低位滚动。最终将 s=1 的计数求和，若单个 0 合法再加 1。σ=10，空间 O(V)。|R=12，禁词 0，合法正数是 1 到 9、11、12，共 11 个。若把 1 写成 01 再送入自动机，就会误删它。
SA-IS 诱导排序|建好 SA 后，如何在线性时间内求每个长度的不同子串数？|令 f[L] 为长度恰好为 L 的不同子串数。按后缀排名扫描，第 i 个后缀只新增长度从 height[i]+1 到 n−sa[i] 的前缀。差分数组 d 初始为 0。|对每个排名 i，令 d[height[i]+1] 加 1，d[n−sa[i]+1] 减 1。再从 f[0]=0 出发，累加 f[L]=f[L−1]+d[L]。|相同前缀在 SA 中连续，所以只需与上一行比较就能排除所有已出现的前缀。先标记每个贡献区间，再按长度递增做前缀和。建表后时间、额外空间均为 O(n)。|banana 的长度 1 到 6 分别有 3、3、3、3、2、1 种不同子串，总和为 15。f[0] 是差分累加的起点，未计入空串。
大字符集 AC 自动机|扫描整数流，每个位置结束的所有模式权重之和是多少？|w[v] 先累加所有终点为 v 的模式权重。构建转移后令 f[root]=w[root]。|f[v]=w[v]+f[fail[v]]。读入符号 x 后令 v=step(v,x)，累加 f[v]。|沿 BFS 序 fold_down 一次，随后每个符号查询一次持久化转移表。计入空模式时在扫描前还需累加一次根权重。若要分别统计每个模式的次数，改成记录访问次数并 fold_up。|模式 [7] 权重 2，模式 [−5,7] 权重 3。扫描 [−5,7,7] 时逐位贡献为 0、5、2，合计 7。未知符号会打断当前匹配。
可持久化字符串|每次编辑括号序列后，如何查询任意历史版一个区间的最长合法括号子序列？|每段记录已匹配对数 p、未匹配左括号 o、未匹配右括号 c。空段全零，单字符只给对应的未匹配数加一。|拼接 A 和 B 时，k=min(A.o,B.c)。新状态为 (A.p+B.p+k,A.o+B.o−k,A.c+B.c−k)。反向摘要按 B 的反向再接 A 的反向合并。|从下向上维护两份摘要，区间查询按逻辑顺序合并，答案为 2p。翻转不交换括号类型，不能直接把 o 和 c 对调。每次 prod 期望 O(log n)，不会创建新树节点。|版本一是 ()()，翻转中间两个字符得到 (())。两者全段答案都是 4，但前两个字符的答案从 2 变为 0。旧版本仍能继续分支编辑。
区间字典序后继|如何判定某个 SAM 路径在指定区间内出现？|令 E[v] 为状态 v 的结束下标集合。对每个前缀终点 ids[i] 放入单点 i，克隆节点不额外放点。|按 len 降序把 E[v] 持久化合并到 E[link[v]]。长度 d 的路径落到 u 时，查询 E[u] 与 [L+d−1,R) 的交集是否非空。|每条链接合并时保留子树根。查候选串时使用实际路径长度 d，同一状态可对应不同长度。只需对变大后的完整候选做区间检查。固定小字母表下预处理 O(n log n)，查询最坏 O((m+1)σ log n)。|文本 baa，区间 [0,2) 中 b 的后继为 ba，因为可以多接 a。查询 ba 时不能使用第三个字符，返回空。区间 [1,3) 中 a 的后继为 aa。
动态启停模式串|失配树上的祖先和随模式启停而改变，怎样避免每次重算整棵树？|令 w[u] 为终点 u 上启用的模式权重和，f[v] 为在当前状态结束的总权重。静态时 f[0]=w[0]。|f[v]=w[v]+f[fail[v]]。若 w[u] 增加 Δ，只有 u 的子树内每个 f[v] 增加 Δ。|逆 BFS 求子树大小，按 BFS 从父区间给孩子分配互不相交的连续段。树状数组在左端点加 Δ、右端点减 Δ，单点查询取前缀和。每篇新文本从根重新扫描，单次文本耗时 O(m log(V+1))。|模式 a、aa 同时启用，扫描 aaa 的三个位置贡献依次是 1、2、2。停用 aa 后三个位置都只贡献 1。若字典含空模式，记得另算读入首字符前的贡献。
版本树上的模式计数|怎样在不同版本间复用匹配状态，并保证兄弟分支不会互相影响？|state[0]=0，state[i] 是完整读完版本 i 后的 AC 状态。令 g[v] 为当前路径上恰好落在状态 v 的前缀数。|state[i]=step(state[parent[i]],label[i])。进入版本时 g[state[i]] 加一，退出时减一。模式 u 的答案为其失配子树内 g 之和。|版本编号已按父在前排列，先线性求出全部 state。再非递归遍历版本树，进入节点后回答挂在该点的全部查询，离开前回滚。空版本贡献根一次，空模式出现次数为串长加一。|从 a 分出 aa、ab 两个版本。查询模式 a 时答案依次是 1、2、1。若退出 aa 时没有回滚，ab 会错误继承另一条路径的第二次匹配。
镜像分块计数|如何只统计切点都为偶数的方案，又保留等差链优化？|交错串为 T。f[i] 是覆盖 T 前 i 个字符的方案数，f[0]=1，奇数位置的答案为零。|偶数 i 时，f[i] 为所有回文后缀长度 d 对应的 f[i−d] 之和。若 d 是奇数，前驱为奇数，自动贡献零。|沿 series link 枚举等差组。最短段长是 len[series[v]]+diff[v]，从对应前驱初始化组和。同差时加上此前保留的 link[v] 组和，复用前面位置的计算。所有位置都更新组和，只有最后写入 f 时检查奇偶。|abab 的左右两半都是 ab，交错串为 abba，只能整体取走，所以答案是 1。aaaa 的交错串可整体切或分成两个 aa，所以答案是 2。
不相交翻转与方案恢复|等差链合并后怎样找回是哪个前缀转移过来的？|f[r] 为匹配原串前 r 位的最少翻转数，初值 f[0]=0。交错串只在偶数位置 2r 存入有效状态 (f[r],r)，奇数位置存无穷大。|在所有交错回文后缀中取最小二元组 (f[l],l)，付费候选为 f[l]+1。若 A[r−1]=B[r−1]，再用 f[r−1] 免费转移。|先在等差组中按二元组取最小，再统一比较免费转移，记录 prev[r]。从 n 沿前驱回溯，费用下降时才输出区间，最后反转区间列表。由于每次只接在已处理前缀之后，各段不会重叠。|目标 abxcd，当前 baxdc。先翻转 [0,2)，中间的 x 免费通过，再翻转 [3,5)。如果只求最少回文段数，就会把中间的 x 也收费。
多文档区间最高词频|为什么线段树的叶子和内部节点需要两种不同的合并函数？|f[v,j] 是状态 v 代表的串在第 j 篇文档的出现次数。先给该文档每个前缀的终点加一。克隆点没有额外贡献，重复文档保留各自的编号。|按 len 降序把 f[v,j] 加给 f[link[v],j]。同一文档的叶子合并用加法，不同文档区间合并取次数最大者，平局取编号较小者。|每个状态保留持久化合并后的根。固定字母表下，文档总长 D 的建表时间和空间为 O(D log(m+1)+m)。扫描长度 n 的源串需要 O(n) 时间和空间。查询 [l,r) 时先检查匹配长度，再用重链定位状态，最后在文档树上查区间最优值。|文档 aaa、aa、aaa 中，aa 的重叠次数为 2、1、2。查全部文档返回编号 0 和次数 2，查后两篇返回编号 2 和次数 2。若叶子也取最大值，第一篇中的两次出现就会被合成一次。
最长重复包含链|每个节点有很多祖先，为什么只要检查一个候选链尾？|f[v] 为根到 v 路径能选出的最长链长度，tail[v] 是达到该长度时最短的链尾。根上两者均为 0。令 p=link[v]，u=tail[p]。|若 u 为空，或 u 的代表串在 v 中还存在一次非末尾出现，则令 f[v]=f[p]+1、tail[v]=v。否则继承父状态的长度和链尾。|同一路径上越短的候选是越长候选的后缀。如果最短链尾都无法出现两次，更长的同分链尾也不行。用更短的链再接 v 至多追平父答案，继承父链尾更短。取 v 的一次出现 [L,R)，后缀已贡献一次，另一次只需在 [L,R−1) 中完整出现。|ababa 的一条最优链是 a → aba → ababa。两个 aba 从下标 0 和 2 开始，共享中间的 a。只删最后一位再查仍能找到第一个 aba，若删去整个末尾 aba 会错误排除重叠。
不同公共子序列计数|如何同时去掉两条串中重复的下标选择？|f[i,j] 表示从两串分别消耗 i 和 j 位后能产生的不同公共后续串数。每个状态先放 1，代表立即停止。|对每种在两侧都能继续匹配的字符 c，令 u=nextA(i,c)、v=nextB(j,c)，则 f[i,j] 加上 f[u,v]。不同首字符的方案互不相交。|左侧每次转移都严格向后，因此按 i 降序即可，j 的遍历顺序不限。product_dp 自动跳过死状态。答案取 f[0,0] 减去空串，并在每次累加后取模。|aba 与 baa 的不同非空公共子序列是 a、b、aa、ba。若分别枚举两边的匹配下标，仅字符 a 就会被重复计算四次。
线性空间 RMQ|每次可删除整个剩余串，或在开头有两个相同块时只删第一块。最多能删几次？|f[i] 是从后缀 i 开始的最多操作数。空串为 0，非空串可一次删完。|枚举首块长度 p，要求 i+2p ≤ n。若 lcp(i,i+p) ≥ p，尝试用 1+f[i+p] 更新最大值。|按 i 递减。建表用 SA::sais(s) 再调 build_linear_rmq()。每次只查询两个起点，无需保存所有子串比较结果。|abab 可先删 ab，再删剩余 ab，答案 2。aaaa 可以每次删一个字符，答案 4。
双向最长公共扩展|有多少种把整串切成若干平方串的方案？|f[r] 统计前缀 [0,r) 的划分数，f[0]=1。一个平方串是两个连续相同的非空块。|枚举最后一段的半长 p，令 l=r−2p。若 period(l,r,p) 成立，将 f[l] 加入 f[r]。等价地可判断 lcs(r−p,r) ≥ p。|按 r 递增，逐项取模。这里只判断给定周期，不能要求它是最小周期。该例展示二次枚举，双向扩展还可用于批量寻找周期区间。|aaaa 可切成 aa 加 aa，也可以整个作为一个平方串。若只接受最小周期，会漏掉后一种。
Wavelet Matrix 区间定位|给定模式子串和窗口，最多可选多少次互不重叠的出现？|F[x] 为从位置 x 起还能选的最大次数。找不到完整匹配时为 0。|设 p 是起点不小于 x 的最早匹配。任何最优解的第一段都能换成 p，且后续仍合法，所以 F[x]=1+F[p+模式长]。|只沿这条转移链向右走，累计步数。用 interval 得到排名段，在其中跳过起点小于 x 的项。最后检查起点至多为 R−模式长。|aaaaa 内的 aa 有四次出现，按起点依次选 0 和 2，答案为 2。若下一次从 p+1 开始就会算入重叠。
位并行 LCS|如何用一次多字减法同时更新所有 LCS 长度的最早结束位置？|S 表示旧行差分，最低位对应第一串首字符。初始全零。M 是新字符在第一串的位置掩码。|令 X=S OR M，Y=(S 左移一位) OR 1。新行是 X AND NOT(X−Y)。Y 在每个候选区间开头置位，减法借位直到遇到 X 的首个 1，掩回 X 就只留下这个位置。|从低字到高字分别传递左移进位和减法借位。最后 popcount 得到长度，累加差分可还原所有前缀答案。|固定 abac，读入 ac 后差分在第 0 和 3 位为 1。包含空前缀的答案依次为 0、1、1、1、2。
可撤销 KMP|版本树的每个节点代表根到此的字符串。怎样统计每个版本有多少个非空真 border？|当前路径上 f[k] 表示长度 k 的前缀的非空真 border 数。f[0]=0。|追加字符得到最长真 border 长 p。若 p=0 则 f[k]=0，否则 f[k]=1+f[p]，因为其余真 border 恰好是长度 p 前缀的真 border。|进入节点时保存长度并更新当前深度。子树返回后恢复长度，同深度的旧值会被覆盖。示例用递归展示顺序，深链可改用显式进出栈。|aaa 有 a 和 aa 两个真 border。回退至 aa 后追加 b 得 aab，答案变成 0。
双端回文树|滑动窗口每次前进一位，怎样维护窗口内回文子串的总出现次数？|令 depth[v] 为从回文 v 沿 link 到空串前经过的非空节点数。两根深度为 0。窗口答案 A 初始为 0。|创建 v 时令 depth[v]=1+depth[link[v]]。右端插入后新增回文全部结束在新字符，故 A 加新最长回文后缀的深度。左端删除前，A 减旧最长回文前缀的深度。|两侧操作完全对称。统计不同回文时还要维护每个节点的端点贡献 hits 与活跃 link 子节点数。两者都归零才移除该种回文，历史节点仍可重用。|宽度 3 的窗口在 aaab 上依次为 aaa 和 aab，总出现次数为 6 和 4。两者都有 3 种不同回文。
可撤销后缀自动机|每个版本从父串追加一位，怎样增量计算版本的不同子串数？|F[v] 是版本 v 的非空不同子串数，空版本为 0。每次进入子树前保存路径长度。|追加后末状态为 u，新出现的子串一定是后缀。它们的长度范围是 len[link[u]]+1 到 len[u]，所以在父答案上加两端长度之差。副本只把原有长度区间切成两段，总贡献不变。|处理完子树后回退到父版本。distinct() 内部已经维护这个增量，若要按首字符分类可对 index() 的转移 DAG 做逆拓扑 DP。|从 ab 出发，追加 b 得 abb，新增 bb 和 abb。退回后追加 a 得 aba，新增 ba 和 aba。两个分支各有 5 个不同子串。
可编辑文本的自动机索引|翻转或替换一段文本后，怎样统计允许重叠的 aba 出现次数？|对每一段 X，F_X[v] 保存从状态 v 读完 X 后的状态和匹配次数。空段为 (v,0)。读一个字符时按 KMP 转移，到达状态 3 便加一。|设 F_A[v]=(u,x)，F_B[u]=(w,y)，则 F_AB[v]=(w,x+y)。右段必须从 u 开始。反向摘要按照反向 B 再反向 A 的顺序合并。|树上自底向上合并。查询片段内部匹配取 prod(root,l,r)[0].second。若已有前文状态，改用该状态下标即可统计跨界命中。|ababa 中有两次 aba，翻转前两位变为 baaba，只剩一次。旧根仍能返回 2。
短窗口 IPM|将一段里的所有匹配起点视为可选标记，相邻所选起点至少相距 g，能选出多少个不同的非空集合？|有 m 个匹配，f[i] 表示前 i 个起点的合法子集数，含空集。f[0]=1。若公差为 d，则所选下标至少相差 h=⌈g/d⌉。|跳过第 i 个起点贡献 f[i−1]。选它时，剩余选择只能来自前 max(0,i−h) 个起点。两项相加取模，最后减去空集。|要求 g 为正。只有一个匹配时直接令 h=1，避免除以零。这里限制起点间距，允许匹配串彼此重叠。|aaaaaaa 中 aaaa 的起点为 0、1、2、3。要求间距至少 2 时，有四个单点集合和三个双点集合，答案 7。
子串最小周期查询|如何把串切成尽量少的段，每段都由某个更短的串完整重复至少两次？|f[r] 为前 r 位的最少段数，f[0]=0，其余为不可达。枚举末段 [l,r)，取最小周期 p。|若 p 小于段长且整除段长，用 f[l]+1 更新 f[r]。若存在整除段长的真周期 q，则 q 至多为半长，由周期引理得 p 整除 q，所以只检查 p 即可。|查询内部对候选公差 d 计算 P=d+LCP(l,l+d)、T=末候选+d+LCP(末候选,末候选+d)。若 T 小于 r，两边首次失配必须对齐，只验 T−P。否则取第一个不小于 r−P 的候选。最终再用 LCP 验证。|ababaaa 可分为 abab 和 aaa。ababa 的周期为 2，但长度 5 不能被 2 整除，不能单独成段。
Lyndon 树与标准分解|只能选标准分解树中的节点覆盖所有字符，每块长度不超过 K，至少需要几块？|f[v] 为恰好覆盖节点 v 对应区间的最少块数。K 至少为 1，叶子的代价为 1。|若区间长度不超过 K，直接选整棵子树，代价为 1。否则任何合法选择都必须分别覆盖左右孩子，答案为两者之和。|fold 按节点编号递增计算。森林各根区间互不相交，将根答案相加。这里限制可选块必须来自这棵森林，任意 Lyndon 子串切分是另一个问题。|abac 的标准分解为 ab 和 ac。K=2 时可直接选两个孩子，K=1 时必须选四个叶子。
区间最小后缀|每次删去当前前缀的最小非空后缀，求所有前缀各需多少步删空。|f[r] 表示从 s[0,r) 开始的删除次数。f[0]=0。|令 i=query(a,0,r)，本次删除 [i,r)，剩余前缀长度恰为 i。所以 f[r]=1+f[i]。|按 r 从小到大计算。非空查询保证 i 小于 r。双向矩阵分别按排名找起点、按起点找排名，底层 SA 要先建 RMQ。|banana 依次删去 a、an、an、b，共四步。每一步都以剩余串的末端重新截断。
平方串压缩枚举|怎样得到每个前缀内平方串的总出现次数，而不展开每个起点？|end[r] 表示以开右端点 r 结束的平方数，f[r] 表示前缀 [0,r) 内的总数。初值皆为 0。|一组 (l,r,h) 覆盖起点 [l,r)，对应开右端点 [l+2h,r+2h)。在这段区间上加 1，用差分数组的两次修改完成。|第一次前缀和还原 end，第二次用 f[r]=f[r−1]+end[r] 累加。右端差分可能写到 n+1，要分配 n+2 个位置。|aaaa 中 aa 的起点为 0、1、2，aaaa 的起点为 0。含空前缀的累计答案依次为 0、0、1、2、4。
AC 自动机与线性递推|长度达到 10 的 18 次方时，怎样统计不含任何禁词的字符串？|f[i,v] 表示读完 i 位停在状态 v 且没有命中禁词的方案数。先沿 fail 树向下传播禁用标记。若根合法则 f[0,0]=1。|对每个字符转移到合法状态 u 时，f[i+1,u] 加上 f[i,v]。令 a[i] 为本层总和。由前 2S 项恢复递推 c 后，构造 Q=1−c[0]x−…−c[d−1]x^d，取前 d 项与 Q 之积的低 d 项作为 P。|Bostan–Mori 每轮让分子分母同乘 Q(−x)。分母只剩偶次项，分子按目标下标奇偶保留对应项，下标减半。直到 n=0，返回常数项之比。|二元字母表禁用 bb。以 a 结尾时前缀任意合法，以 b 结尾且长度至少 2 时末两位必须是 ab。前几项为 1、2、3、5、8，递推系数为 1、1。
自相关多项式与禁串计数|怎样从首次命中推导单禁串的生成函数？|令 F 统计不含模式的文本，H 统计第一次命中恰好发生在末尾的文本。模式非空时 F 的常数项为 1，H 的常数项为 0。|在合法文本后加一个字母，得到 F−1+H=σxF。在合法文本后拼接整个模式，第一次命中一定与末尾模式重叠。根据两次起点偏移唯一分解，得到 x^m F=HC。|消去 H 得 F=C/((1−σx)C+x^m)。用 coefficient 按下标奇偶反复缩小多项式。若需多个长度，可以复用同一对分子分母。|aba 允许位移 0 和 2，故 C=1+x²。二元长度 5 的文本中，两次命中可能重叠成 ababa，保留该重叠项得到 21 个合法文本。
字符串拓印与最短覆盖|有了候选印章，怎样在 O(1) 时间判断它能否继续覆盖当前前缀？|c[i] 为长度 i 的前缀的最短覆盖长度。last[k] 为此前满足 c[j]=k 的最大 j。初始全零，0 表示没有非空候选。|令 k=c[parent[i]]。长度 k 的印章必能盖住末尾 [i−k,i)。若 k>0 且 last[k] ≥ i−k，取 c[i]=k，否则 c[i]=i。随后令 last[c[i]]=i。|按 i 递增。为何只记录最短覆盖就够？若 k 覆盖 i，取末次盖印之前衔接的终点 j，则 j≥i−k 且 k 覆盖 j。若 j 还能被更短的 h 覆盖，h 也覆盖 j 的末尾 k（两者都是 Border），于是 k 本身能被缩短，与 k 最短矛盾。时间和空间均为 O(n)，无需建倍增表。|ababa 的 c 依次是 1、2、3、2、3。到 i=5 时 k=3，last[3]=3 ≥ 2，两个 aba 的起点是 0、2。abaca 也有长度 1 的 Border，但中间留洞，最短覆盖是 5。
星纹共鸣与前缀计分|同一个 KMP 状态的多种拼法，哪些可以合并？|f[v]=(最高分,方案数)，初始只有 f[0]=(0,1)。其余分数为 −1，所有权值非负。相同状态面对任意后续选择都得到相同增量，所以只需保留最高分和它的方案数。|每轮清空 g。对每个可达 v 分别扫描两段，从 v 开始，每读一位就令 u=go[u][c] 并加 depth[u]。在片段结束时更新 g[u]，分数更高则替换，平分就把方案数相加并对 998244353 取模。|两段都从上一层出发，整轮结束后交换 f 和 g。最终对所有状态按同样规则合并。不可用方案数是否为零判断可达性。额外空间 O(σm+m)，输入片段按轮读取。|模式 aba，拼成 ababa 后状态为 1、2、3、2、3，分数增量是 1、1、2、1、2。到达 3 时 aba 和 a 同时结束。两条不同路线拼成这个串，最高 7 分，共 2 种方案。
首尾与内部的第三次出现|怎样在一次树形 DP 后找最长合格 Border？|每个前缀长度 i 放一个标记，表示以 i 为开右端点的那次出现。occ[b] 表示整串前缀 b 的总出现次数。|按 i 从 n 到 1，将 occ[i] 加入 occ[parent[i]]。因为 b 是前缀 i 的后缀当且仅当 b 在 i 的含自身祖先链上，每个合法端点被计入恰好一次。|从 parent[n] 出发逐级回退，首个 occ[b] ≥ 3 的节点就是答案。若抵达根仍未找到则无解。只需要父指针，构造时不用开启倍增。|aaaa 的 aaa 只在 0、1 出现。aa 在 0、1、2 出现，起点 1 符合内部条件。若先施加 b ≤ n/3 的限制就会错误排除它。
最短未出现子串|如何同时保证长度最短和同长中字典序最小？|d[v] 表示从状态 v 出发至少再读几个字符才会第一次失配。pick[v] 记录一个最优首字符。每个状态至少还要读一位。|按字符升序试 c。缺边时代价为 1，存在到 u 的边时代价为 1+d[u]。只在严格变小时替换 pick[v]，遇到缺边可立即停止。|每条字符边都严格增加 len，按 len 降序即可。相同长度的答案先比首字符，首字符相同时后继唯一，故逐步选 pick 可以恢复最小答案。空间 O(V)，不需要给每个状态存字符串。|字母表为 a、b 时，abba 包含 a、b、ab、bb、ba，缺少 aa。若字母表扩大到 a 至 z，答案立即变为 c。原题每串长度至多 1000，也可枚举到长度 3，因为三元组有 26³ 种。
禁用结束位置与子串贡献|为什么可以删去不合法的贡献，却不能直接从文本中删掉禁用字符？|反转文本和标记。原结束位置允许时给对应的反串后缀叶子权重 1，否则为 0。内部节点起初为 0。|后序将子节点权重加到父亲。对每个节点 v，用路径长度 depth[v] 乘以子树权值 sum[v] 更新最大值。合法性只取决于终点，沿压缩边延长时不改变权值。|先做 SA-IS 和 Kasai，再用单调栈建树。全禁时答案为 0。若直接用原串 SAM，另一种写法是只给合法前缀终点打标，再沿 link 累加并取 len[v]×occ[v]。|ababa 标记 00100 时，aba 在下标 2 和 4 结束，只有后者合法。整串结束在 4，贡献 5。若删除中间字符就会凭空造出 bb。全放开时 aba 的两次出现贡献 6。
回文特征与半长祖先|怎样把按内容计算的等级转成按出现次数统计的答案？|令 level[v] 是回文节点的最高等级，缺失节点的等级为 0。path[h] 记录当前祖先链上长度为 h 的节点；长度零不参与升级。|对非空回文取 h=⌊len[v]/2⌋，则 level[v]=1+level[path[h]]。将 v 的出现次数加入桶 exact[level[v]]。子节点计算完成后清除当前节点的路径记录。|先沿失配边逆序汇总 hits 得到出现次数，再沿树自顶向下算等级。高一级必然也满足所有较低等级，所以最后对 exact 做后缀和。每个节点只入栈和出栈各一次。|abba 的最长真回文后缀是 a，长度 1 小于要求的 2，不能升级。bb 出现一次并且是二级。故答案为 6、1、0、0。直接取最长不超过半长的祖先会多算 abba。
Border 等差分组|求每个前缀的所有非空真 border 长度之和，如何让查询不依赖链长？|令 series[x] 指向第一位差值不同的祖先，空根为 0。|设 p=parent[x]。若 x−p=p−parent[p]，继承 series[p]，否则跳到 p。组内项数为 (x−series[x])/(x−p)。|预处理从短到长。单次从 parent[v] 开始，每组累加 (首项+末项)×项数/2。若只求全部前缀的和，直接用 F[v]=F[p]+p 在线性时间完成。|ababababa 的真 border 为 (7,5,3) 和 (1)，长度和 16。单字符的分组为空。
重复串块上的自动机倍增|给非空模式 aba，计算 (ab) 的 K 次重复中有多少次出现，允许重叠。|T[j,v] 为从 v 读 2 的 j 次方个块得到的终态及新增出现数。第 0 层逐字符模拟。|若 T[j,v]=(u,x)，T[j,u]=(w,y)，则 T[j+1,v]=(w,x+y)。读到完整匹配状态就贡献 1，下一字符照常走 DFA。|从低位到高位消费 K 的置位，起点可由上一次查询给出。S 为状态数，B 为块长。缓存最高位之后每次只用 O(log K)。|K=0 时状态不变。K=4 的命中结尾为第 3、5、7 个字符，终态为 2。
AC 失配树上的虚树|字典 a、aa、ba、a，查询 baaa，命中了几个模式编号？|w[v] 为在 v 结束的模式编号数。按 BFS 序算前缀和 F[v]=w[v]+F[fail[v]]，根只取自身。|虚树根贡献 F[root]；每条虚边 p→v 贡献 F[v]−F[p]。原树各段互斥，累加即路径并权值。|建表一次。每次扫描收集状态，建虚树后按边求和。虚树只有 O(m+1) 个点，无需按字典大小重置数组。|四个编号都出现过，答案 4。若要求不同内容，终点只置 1，答案 3。空文本只访问根。
广义 SAM 的文档覆盖数|统计长度落在闭区间 [L,R] 且至少在 k 篇文档出现的不同非空子串。|D 篇文档共用状态树，差分数组初值全零。每篇单独建虚树。|虚边 p→v 令 diff[v] 加一，diff[p] 减一，根再加一。沿 link 从长到短累加，得到每个状态的文档数。|遍历非根状态，达标时累加 [len[link[v]]+1,len[v]] 与 [L,R] 的交集大小。同一状态的所有长度共用出现位置集合。|aba、bab、aaa 中至少两篇含有的长度 2 到 3 的串仅 ab 和 ba。aa 出现两次，却只属于一篇。
回文等差链的缓存证明|同时求最少回文段数及达到该值的划分数，方案数模 998244353。|f[0]=(0,1)，不可达为 (∞,0)。合并取段数较小者，同值累加方案。best[v] 合并当前组全部切点的 f。|设 z=series[v]。最短项贡献 f[i−len[z]−d]。其余长度减 d 后恰好是 i−d 时 u 的一组，切点 (i−d)−(长度−d) 不变。仅当 diff 相等才合并 best[u]。|合并所有组后统一加一段。回文串的 border 也是回文，故每轮组数沿用 Border 分组的对数界。|ababa 在 i=5 时长度 5、3 同组。最短项取 f[2]，缓存来自 i=3 的长度 3，给出 f[0]。abab 则有 a+bab 和 aba+b 两种最优解。
SAM 与小波矩阵的区间查询|怎样求窗口内第 k 次完整出现的起点，允许重叠？|先理解子树 DP。每个前缀终态放 1，其他节点放 0。沿 link 从长到短求和就是全局次数。|把每个 1 换成对应的结束下标，合并子树等价于合并位置集合。利用 DFS 序连续性，用两个前缀计数定位集合，不实际复制列表。|先数小于 L+d−1 的位置数 skip，再选第 skip+k 小。若不存在或选到的位置至少为 R 则无解，否则减 d−1。这里 k 从 0 开始。|banana 的 ana 从 1、3 开始。窗口 [2,6) 只容纳起点 3；[2,5) 没有完整匹配。
Border 树动态权值|如何支持改一个前缀的权值，再询问两个前缀的全部公共真 border 权值和？|静态时 F[0]=0，F[v]=F[parent[v]]+w[v]。令 u=common_border(a,b)，答案为 F[u]。|w[d] 增加 x 等价于所有后代的 F 都增加 x。在 DFS 序的子树区间 [l,r) 上对差分数组做 l 加 x、r 减 x。|ActivePatterns 负责子树加、单点查。在同一棵静态树上反复操作，首次非平凡 LCA 自动建立倍增表。|ababa 的前缀 3、5 的公共真 border 只有 1。即使节点 3 的权值很大，也不能把它计入；若两端都是 5，长度 3 和 1 都要计入。
窗口内的前缀出现次数|多次改变窗口时，如何复用前缀出现次数的子树 DP？|定义 C(d,t) 为结束于前 t 个字符内的匹配数。若只求整串，可在每个位置放 1 后按子树汇总。|改成依次激活 1 到 n。扫描到 t 时，给节点 t 加 1，子树 d 当前的权值和就是 C(d,t)。非空模式的答案是 C(d,R)−C(d,L+d−1)。|每个询问拆成两个带符号事件并按端点分桶。先激活再回答同端点的询问，t=0 时无需激活。窗口更短时直接填 0。|aaaa 的 aa 在 [0,4) 内出现 3 次，在 [1,4) 内出现 2 次。空前缀在每个边界出现一次，包括空窗口中的唯一边界。
`
    .trim()
    .split("\n")
    .map((line) => {
      const [title, question, state, transition, order, example] =
        line.split("|");
      return [title, { question, state, transition, order, example }];
    }),
);

// 对应专题的调用示例，由 tests/check.sh 与页面共用。
const dpExamples = {
  "Border 树动态权值": `cp::BorderTree bo("ababa");
cp::ActivePatterns weight(bo);
auto query = [&](int a, int b) {
  return weight.query(bo.common_border(a, b));
};
weight.add(1, 7);
weight.add(3, 10);
assert(query(3, 5) == 7 && query(5, 5) == 17);
weight.add(1, -2);
assert(query(5, 5) == 15 && query(2, 5) == 0);`,
  "窗口内的前缀出现次数": `cp::BorderTree bo("aaaa");
// 每项为 {模式长度, 左端点, 开右端点}
auto ans = cp::prefix_occurrences(bo, {
  {2, 0, 4}, {2, 1, 4}, {2, 1, 2}, {0, 2, 2}
});
assert(ans == std::vector<int>({3, 2, 0, 1}));
assert(!bo.has_lifting());`,
  "SAM 与小波矩阵的区间查询": `cp::SAMIndex<> s("banana");
cp::SAMRange<cp::StringWaveletMatrix> q(s);
assert(q.count(1, 4, 0, 6) == 2);
assert(q.kth_occurrence(1, 4, 0, 6, 1) == 3);
assert(q.kth_occurrence(1, 4, 2, 6, 0) == 3);
assert(q.kth_occurrence(1, 4, 2, 5, 0) == -1);`,
  "Border 等差分组": `cp::BorderTree t("ababababa");
long long sum = 0;
for (auto g : t.groups(9))
  sum += (1LL * g.first + g.last()) * g.count / 2;
assert(sum == 16);`,
  "重复串块上的自动机倍增": `cp::KmpDfa<> a("aba");
cp::BlockJump<> j(a, "ab", [](int v) { return v == 3; });
auto [v, count] = j.apply(4);
assert(v == 2 && count == 3);
assert(j.apply(1000000000000000000LL).second == 999999999999999999LL);`,
  "AC 失配树上的虚树": `cp::AC<> ac;
std::vector<int> ids;
for (auto s : {"a", "aa", "ba", "a"}) ids.push_back(ac.insert(s));
ac.build();
auto tree = cp::LinkTree::from_ac(ac);
std::vector<int> f(ac.size());
for (int v : ids) ++f[v];
ac.fold_down(f, std::plus<>());
auto query = [&](std::string_view s) {
  std::vector<int> keys;
  ac.scan(s, [&](int v) { keys.push_back(v); });
  int ans = 0;
  for (auto [v, p] : tree.virtual_tree(std::move(keys)))
    ans += f[v] - (p < 0 ? 0 : f[p]);
  return ans;
};
assert(query("baaa") == 4 && query("") == 0);`,
  "广义 SAM 的文档覆盖数": `cp::SAM<> sam;
std::vector<std::vector<int>> docs;
for (auto s : {"aba", "bab", "aaa"}) docs.push_back(sam.insert(s));
cp::LinkTree tree(sam);
auto freq = tree.path_union_counts(docs);
auto query = [&](int l, int r, int k) {
  long long ans = 0;
  for (int v = 1; v < sam.size(); ++v) if (freq[v] >= k) {
    int lo = std::max(l, sam.len(sam.link(v)) + 1);
    ans += std::max(0, std::min(r, sam.len(v)) - lo + 1);
  }
  return ans;
};
assert(query(2, 3, 2) == 2);`,
  "回文等差链的缓存证明": `using P = std::pair<int, int>;
auto merge = [](P a, P b) {
  if (a.first != b.first) return a.first < b.first ? a : b;
  return P{a.first, (a.second + b.second) % 998244353};
};
auto f = cp::Eertree<>::partition_dp("abab", P{0, 1}, P{100, 0}, merge,
    [](P a, int) { return P{a.first + 1, a.second}; });
assert(f.back() == P(2, 2));`,
  "首尾与内部的第三次出现": `cp::BorderTree t("aaaa");
auto occ = t.counts();
assert(occ[3] == 2 && occ[2] == 3);
assert(t.frequent_border(3) == 2);
assert(cp::BorderTree("abcdabc").frequent_border(3) == 0);`,
  "最短未出现子串": `cp::SAM<2> binary("abba");
assert(binary.shortest_absent() == "aa");
assert(cp::SAM<>("abba").shortest_absent() == "c");`,
  "禁用结束位置与子串贡献": `std::string s = "ababa", mask = "00100";
std::ranges::reverse(s);
auto a = cp::SA::sais(s);
cp::SuffixTree tree(a.sa, a.height);
std::vector<int> weight;
for (char c : mask | std::views::reverse) weight.push_back(c == '0');
assert(tree.max_weighted_product(weight) == 5);
assert(tree.longest_disjoint() == 2);`,
  "回文特征与半长祖先": `cp::Eertree<> t("abba");
auto ans = t.characteristics();
assert(ans == std::vector<long long>({0, 6, 1, 0, 0}));`,
  "字符串拓印与最短覆盖": `cp::BorderTree tree("ababa");
auto c = tree.shortest_covers();
assert(c == std::vector<int>({0, 1, 2, 3, 2, 3}));
assert(cp::BorderTree("abaca").shortest_covers().back() == 5);`,
  "星纹共鸣与前缀计分": `std::string p = "aba";
cp::BorderTree tree(p);
cp::KmpChoiceDP dp(cp::KmpDfa<>(p), tree.depth);
dp.push({"a", "ab"});
dp.push({"ba", "a"});
dp.push({"a", "ba"});
auto [score, ways] = dp.best();
assert(score == 7 && ways == 2);`,
  "Lyndon 树与标准分解": `auto a = cp::SA::sais("abac");
cp::LyndonTree t(a.rank);
int k = 2, ans = 0;
auto f = t.fold<int>([](int) { return 1; },
    [&](const auto &v, int x, int y) { return v.r-v.l <= k ? 1 : x+y; });
for (int v : t.roots) ans += f[v];
assert(ans == 2);`,
  "区间最小后缀": `auto a = cp::SA::sais("banana");
a.build_linear_rmq();
cp::MinSuffixIndex index(a);
std::vector<int> f(a.n+1);
for (int r = 1; r <= a.n; ++r) f[r] = 1 + f[index.query(a, 0, r)];
assert(f.back() == 4);`,
  "平方串压缩枚举": `std::string s = "aaaa";
auto a = cp::SA::with_rmq(s), b = cp::SA::with_rmq(std::string(s.rbegin(), s.rend()));
auto ranges = cp::runs(s, a, b);
std::vector<long long> diff(a.n+2), f(a.n+1);
cp::square_groups(ranges, [&](int l, int r, int h) {
  ++diff[l+2*h];
  --diff[r+2*h];
});
for (int r = 1; r <= a.n; ++r) {
  diff[r] += diff[r-1];
  f[r] = f[r-1] + diff[r];
}
assert(f.back() == 4 && f.back() == cp::count_squares(ranges));`,
  "AC 自动机与线性递推": `using R = cp::StringRecurrence<>;
cp::AC<2> ac;
int bad = ac.insert("bb");
ac.build();
auto a = R::avoiding_prefix(ac, {bad});
auto c = R::berlekamp_massey(a);
assert(c == std::vector<int>({1, 1}));
assert(R::nth(a, c, 100) == 741707250);
auto ans = R::nth(a, c, 1000000000000000000ULL);
assert(ans == R::avoiding(ac, {bad}, 1000000000000000000ULL));`,
  "自相关多项式与禁串计数": `using R = cp::StringRecurrence<>;
auto z = cp::z_function(std::string("aba"));
assert(R::autocorrelation(z) == std::vector<int>({1, 0, 1}));
auto [p, q] = R::avoiding_fraction(z, 2);
assert(R::coefficient(p, q, 5) == 21);`,
  "双端回文树": `cp::DequeEertree<> d;
std::vector<long long> ans;
for (char c : std::string("aaab")) {
  d.push_back(c);
  if (d.size() > 3) d.pop_front();
  if (d.size() == 3) ans.push_back(d.occurrences());
}
assert(ans == std::vector<long long>({6, 4}));`,
  "可撤销后缀自动机": `cp::RollbackSAM<cp::SAM<>> d;
d.push('a');
d.push('b');
int mark = d.checkpoint();
for (char c : {'b', 'a'}) {
  long long prev = d.distinct();
  int v = d.push(c);
  const auto &a = d.index();
  assert(prev + a.len(v) - a.len(a.link(v)) == 5);
  assert(d.distinct() == 5);
  d.rollback(mark);
}`,
  "可编辑文本的自动机索引": `auto t = cp::indexed_string(cp::KmpDfa<>("aba"),
    [](int, char, int u) { return u == 3; });
int a = t.build("ababa"), b = t.reverse(a, 0, 2);
assert(t.prod(a, 0, 5)[0].second == 2);
assert(t.prod(b, 0, 5)[0].second == 1);`,
  "短窗口 IPM": `auto a = cp::SA::with_rmq("aaaaaaa");
cp::StringWaveletMatrix w(a.sa);
auto [x, d, m] = w.ipm(a, 0, 4, 0, 7);
int gap = 2, h = d ? 1 + (gap-1)/d : 1, mod = 1000000007;
std::vector<int> f(m + 1, 1);
for (int i = 1; i <= m; ++i)
  f[i] = (f[i-1] + f[std::max(0, i-h)]) % mod;
assert((f[m] + mod - 1) % mod == 7);`,
  "子串最小周期查询": `auto a = cp::SA::sais("ababaaa");
a.build_linear_rmq();
cp::StringWaveletMatrix w(a.sa);
std::vector<int> f(a.n+1, a.n+1);
f[0] = 0;
for (int r = 1; r <= a.n; ++r) {
  for (int l = 0; l < r; ++l) if (f[l] <= a.n) {
    int p = w.min_period(a, l, r);
    if (p < r-l && (r-l)%p == 0) f[r] = std::min(f[r], f[l]+1);
  }
}
assert(f.back() == 2);`,
  "线性空间 RMQ": `std::string s = "abab";
auto a = cp::SA::sais(s);
a.build_linear_rmq();
std::vector<int> f(a.n + 1);
for (int i = a.n - 1; i >= 0; --i) {
  f[i] = 1;
  for (int p = 1; p <= (a.n - i) / 2; ++p) if (a.lcp(i, i+p) >= p)
    f[i] = std::max(f[i], 1 + f[i+p]);
}
assert(f[0] == 2);`,
  "双向最长公共扩展": `cp::BidirectionalLCE<cp::SA> d("aaaa");
std::vector<int> f(d.size() + 1);
f[0] = 1;
for (int r = 2; r <= d.size(); ++r)
  for (int p = 1; p <= r/2; ++p) if (d.period(r-2*p, r, p))
    f[r] = (f[r] + f[r-2*p]) % 1000000007;
assert(f.back() == 2);`,
  "Wavelet Matrix 区间定位": `auto a = cp::SA::sais("aaaaa");
a.build_linear_rmq();
cp::StringWaveletMatrix w(a.sa);
int l = 0, r = 2, x = 0, R = a.n, ans = 0;
while (x < R) {
  int p = w.first(a, l, r, x, R);
  if (p < 0) break;
  x = p + (r - l);
  ++ans;
}
assert(ans == 2);`,
  "位并行 LCS": `cp::BitsetLCS dp("abac");
dp.push('a');
assert(dp.length() == 1);
dp.push('c');
assert(dp.prefix_lengths() == std::vector<int>({0, 1, 1, 1, 2}));`,
  "可撤销 KMP": `std::string edge = " aaab";
std::vector<std::vector<int>> tree{{1}, {2}, {3, 4}, {}, {}};
std::vector<int> f(tree.size()), ans(tree.size());
cp::RollbackKMP<2> kmp;
auto dfs = [&](auto &self, int v) -> void {
  for (int u : tree[v]) {
    int k = kmp.checkpoint(), p = kmp.push(edge[u]);
    ans[u] = f[k+1] = p ? 1 + f[p] : 0;
    self(self, u);
    kmp.rollback(k);
  }
};
dfs(dfs, 0);
assert(ans[3] == 2 && ans[4] == 0);`,
  "不同公共子序列计数": `cp::Subseq<2> a("aba"), b("baa");
constexpr int mod = 1000000007;
auto f = cp::product_dp(a, b,
  [](int, int) { return 1; },
  [](int, int, int, int, int, int &x, int y) { x = (x + y) % mod; });
assert((f[0][0] + mod - 1) % mod == 4);`,
  "多文档区间最高词频": `cp::DocumentIndex<> index({"aaa", "aa", "aaa"});
index.scan("zaaz");
auto a = index.query(1, 3, 0, 3);
auto b = index.query(1, 3, 1, 3);
auto c = index.query(0, 2, 1, 3);
assert(a.id == 0 && a.count == 2);
assert(b.id == 2 && b.count == 2);
assert(c.id == 1 && c.count == 0);`,
  "最长重复包含链": `std::string s = "ababa";
cp::SuffixAutomaton<> sam(s.size());
auto ids = sam.insert(s);
cp::EndposIndex index(sam, ids, cp::EndposTree(s.size()));
auto path = index.repetition_chain();
std::vector<std::string> chain;
for (auto [l, r] : path) chain.push_back(s.substr(l, r - l));
assert(chain == std::vector<std::string>({"a", "aba", "ababa"}));`,
  "动态启停模式串": `cp::AhoCorasick<> ac;
int a = ac.insert("a"), aa = ac.insert("aa");
ac.build();
cp::ActivePatterns live(ac);
live.add(a, 1); live.add(aa, 1);
auto score = [&](std::string_view text) {
  long long ans = live.query(0);
  ac.scan(text, [&](int v) { ans += live.query(v); });
  return ans;
};
assert(score("aaa") == 5);
live.add(aa, -1);
assert(score("aaa") == 3);`,
  "版本树上的模式计数": `cp::AhoCorasick<> ac;
int a = ac.insert("a"), aa = ac.insert("aa");
ac.build();
// 0 为空版本，1、2、3 分别为 a、aa、ab。
std::vector<int> parent{0, 0, 1, 1};
std::string label = " aab";
auto ans = cp::version_counts(ac, parent, label,
  {{1, a}, {2, a}, {3, a}, {2, aa}, {3, aa}});
assert(ans == std::vector<int>({1, 2, 1, 1, 0}));`,
  "镜像分块计数": `using PAM = cp::Eertree<>;
using Pair = cp::PairedPalindrome<PAM>;
auto s = Pair::weave("ab", "ba"); // 原串 abab，右半反转
auto f = PAM::partition_dp(s, 1, 0,
  [](int x, int y) { return (x + y) % 1000000007; },
  [](int sum, int i) { return i % 2 ? 0 : sum; });
assert(f.back() == 1);
assert(Pair::count_mirrored("aaaa") == 2);
assert(Pair::count_mirrored("abbababababbab") == 3);`,
  "不相交翻转与方案恢复": `using Pair = cp::PairedPalindrome<cp::Eertree<>>;
std::string goal = "abxcd", s = "baxdc";
auto plan = Pair::reversals(goal, s);
assert(plan && plan->size() == 2);
int last = 0;
for (auto [l, r] : *plan) {
  assert(last <= l && l < r);
  std::reverse(s.begin() + l, s.begin() + r);
  last = r;
}
assert(s == goal);
assert(!Pair::reversals("a", "b"));`,
  "大字符集 AC 自动机": `cp::SparseAC<int> ac;
int a = ac.insert(std::vector<int>{7});
int b = ac.insert(std::vector<int>{-5, 7});
ac.build();
std::vector<long long> f(ac.size());
f[a] += 2; f[b] += 3;
ac.fold_down(f, std::plus<long long>());
long long ans = f[0];
ac.scan(std::vector<int>{-5, 7, 7}, [&](int v) { ans += f[v]; });
assert(ans == 7);`,
  "可持久化字符串": `auto leaf = [](char c) { return cp::Brackets::scan(std::string_view(&c, 1)); };
cp::PersistentString tree(cp::Brackets{}, leaf);
int a = tree.build("()()");
int b = tree.reverse(a, 1, 3);
int c = tree.insert(a, 2, "()");
assert(tree.str(b) == "(())" && tree.str(c) == "()()()");
assert(tree.prod(a, 0, 2).pairs == 1);
assert(tree.prod(b, 0, 2).pairs == 0);
assert(tree.prod(c, 0, 6).pairs * 2 == 6);`,
  "区间字典序后继": `std::string s = "baa";
cp::SuffixAutomaton<> sam(s.size());
auto ids = sam.insert(s);
cp::RangeSuccessor idx(sam, ids, cp::EndposTree(s.size()));
int a = sam.go(0, 'a');
assert(idx.count(a, 1, 0, 2) == 1);
assert(idx.count(a, 1, 0, 3) == 2);
assert(idx.next(0, 2, "b") == "ba");
assert(idx.next(0, 2, "ba").empty());
assert(idx.next(1, 3, "a") == "aa");`,
  "SA-IS 诱导排序": `auto a = cp::SuffixArray::sais("banana");
std::vector<int> d(a.n + 2), f(a.n + 1);
for (int i = 0; i < a.n; ++i) {
  ++d[a.height[i] + 1];
  --d[a.n - a.sa[i] + 1];
}
for (int len = 1; len <= a.n; ++len) f[len] = f[len - 1] + d[len];
assert(f == std::vector<int>({0, 3, 3, 3, 3, 2, 1}));
assert(std::accumulate(f.begin(), f.end(), 0LL) == a.distinct());`,
  字符统计与模拟: `// 费用 O(σk²)，允许合数模数。倒序更新以免重复使用当前字母。
std::vector<int> freq{2, 1};
assert(cp::bounded_words(freq, 2) == 3); // aa、ab、ba
assert(cp::bounded_words(freq, 3, 10) == 3);
assert(cp::bounded_words(freq, 4) == 0);`,
  游程编码: `auto a = cp::rle("aaabbaa");
int m = a.size();
std::vector<std::vector<int>> f(m + 1, std::vector<int>(m + 1));
// 用半开区间 [l,r)，空段费用为 0。
for (int l = m - 1; l >= 0; --l) {
  for (int r = l + 1; r <= m; ++r) {
    f[l][r] = 1 + f[l + 1][r];
    for (int k = l + 1; k < r; ++k)
      if (a[l].first == a[k].first) f[l][r] = std::min(f[l][r], f[l + 1][k] + f[k][r]);
  }
}
assert(f[0][m] == 2);`,
  子串与子序列: `// 三种下标组合产生的字符串内容相同。
std::string s = "aaa", p = "aa";
assert(cp::subsequence_count(s, p) == 3);
assert(cp::subsequence_count(s, "") == 1);
// 对照按内容去重的结果：a、aa、aaa。
assert(cp::distinct_subsequences(s) == 3);`,
  区间字符统计: `auto bad = [](char c) { return c == 'b'; };
// bab 只有整段不合法，其余三种分法都合法。
assert(cp::count_splits("bab", 1, bad) == 3);
assert(cp::count_splits("bab", 0, bad) == 0);
assert(cp::count_splits("", 0, bad) == 1);`,
  回文与字典序: `auto [ops, answer] = cp::complete_palindrome("ab");
assert(ops == 1 && answer == "aba");
auto [cost, pal] = cp::complete_palindrome("race");
assert(cost == 3 && pal == "ecarace");`,
  括号匹配: `std::string s = "????";
int n = s.size(), mod = 998244353;
std::vector<int> f(n + 1), g(n + 1); f[0] = 1;
for (int i = 0; i < n; ++i) {
  std::ranges::fill(g, 0);
  auto add = [&](int b, int x) {
    if (b >= 0 && b <= n - i - 1) g[b] = (g[b] + x) % mod;
  };
  for (int b = 0; b <= i; ++b) {
    if (s[i] != ')') add(b + 1, f[b]);
    if (s[i] != '(') add(b - 1, f[b]);
  }
  f.swap(g);
}
assert(f[0] == 2);
assert(cp::Brackets::scan("(())").valid());`,
  "Z 函数": `// 第一个参数为文本，第二个参数为可取前缀的模式。
assert(cp::prefix_splits("aba", "ab") == 1);
// a+a+a、a+aa、aa+a
assert(cp::prefix_splits("aaa", "aa") == 3);
assert(cp::prefix_splits("", "abc") == 1);`,
  滚动哈希: `std::string s = "applepie";
using H = cp::RollingHash;
std::unordered_map<int, std::unordered_set<H::U>> dict;
for (std::string w : {"apple", "pie", "app", "le"}) {
  int d = w.size();
  if (d) dict[d].insert(H(w).get(0, d));
}
int n = s.size();
H h(s);
std::vector<int> f(n + 1, n + 1); f[0] = 0;
for (int r = 1; r <= n; ++r)
  for (const auto &[d, bucket] : dict)
    if (d <= r && bucket.count(h.get(r - d, r))) f[r] = std::min(f[r], f[r - d] + 1);
assert(f[n] == 2); // apple + pie`,
  序列动态规划: `std::string a = "axbyc", b = "abc";
auto common = cp::lcs(a, b); // 全表回溯
assert(common == "abc");
assert(cp::lcs_length(a, b) == int(common.size()));`,
  窗口与状态压缩: `// 统计子串出现次数，不对内容去重。
assert(cp::palindrome_permutations("aaa") == 6);
assert(cp::palindrome_permutations("ab") == 2);
// 改用二元数字字符集
assert((cp::palindrome_permutations<2, '0'>("010") == 4));`,
  字典与去重: `std::vector<int> a{1000000000, 7, 1000000000};
auto small = a | std::views::filter([](int x) { return x < 100; });
assert(cp::distinct_subsequences(small) == 1);
// 单元素 2 种，双元素 3 种，三元素 1 种。
assert(cp::distinct_subsequences(a) == 6);
assert(cp::distinct_subsequences(a, 5) == 1);`,
  "最小表示与 Lyndon 分解": `std::vector<std::string> words{"bca", "abc", "aaa", "cab"};
for (auto &s : words) {
  int p = cp::min_rotation(s);
  std::ranges::rotate(s, s.begin() + p);
}
// 排序后离散化；这里用非降子序列的 tails 做等价转移。
auto keys = words;
std::ranges::sort(keys);
std::vector<int> tails;
for (auto &s : words) {
  int x = std::ranges::lower_bound(keys, s) - keys.begin();
  auto pos = std::ranges::upper_bound(tails, x);
  if (pos == tails.end()) tails.push_back(x);
  else *pos = x;
}
assert(words.size() - tails.size() == 1);`,
  "可持久化 01-Trie": `cp::XorTrie t;
t.push(17);
t.push(0);
t.push(3);
auto [value, x] = t.minimax(1, 3);
assert(value == 2);
assert(t.max_xor(1, 3, x) == value);`,
  "回文区间 DP": `cp::PalindromeCounts pc("aaa");
// 接口使用 [l,r)，左闭右开。
assert(pc.count(0, 3) == 6);
assert(pc.count(1, 3) == 3);
assert(pc.count(2, 2) == 0);`,
  多串拼接与重叠: `std::vector<std::string> a{"ab", "bc", "ca", "a", "ab"};
std::ranges::sort(a);
a.erase(std::ranges::unique(a).begin(), a.end());
std::vector<std::string> w;
for (const auto &x : a) {
  bool covered = false;
  for (const auto &y : a)
    if (x != y && y.contains(x)) covered = true;
  if (!covered) w.push_back(x);
}
int m = w.size(); // 小规模例子，指数复杂度
assert(m > 0 && m <= 20);
std::vector<std::vector<int>> cost(m, std::vector<int>(m));
for (int i = 0; i < m; ++i)
  for (int j = 0; j < m; ++j) if (i != j) {
    // 输入只含小写字母，# 可用作分隔符。
    auto s = w[j] + "#" + w[i];
    auto z = cp::z_function(s);
    int d = w[j].size();
    for (int k = d + 1; k < int(s.size()); ++k) if (k + z[k] == int(s.size())) {
      d -= z[k];
      break;
    }
    cost[i][j] = d;
  }
std::vector<std::vector<int>> f(1 << m, std::vector<int>(m, 1000000000));
for (int i = 0; i < m; ++i) f[1 << i][i] = w[i].size();
for (int mask = 1; mask < (1 << m); ++mask)
  for (int i = 0; i < m; ++i) if (mask >> i & 1)
    for (int j = 0; j < m; ++j) if (!(mask >> j & 1)) {
      auto &x = f[mask | (1 << j)][j];
      x = std::min(x, f[mask][i] + cost[i][j]);
    }
assert(std::ranges::min(f.back()) == 4);`,
  动态字符串哈希: `cp::DynamicHash h("aba");
std::vector<int> f(h.n + 1);
auto rebuild = [&](int p) {
  for (int r = p + 1; r <= h.n; ++r) {
    f[r] = r;
    for (int l = 0; l < r; ++l)
      if (h.is_pal(l, r)) f[r] = std::min(f[r], f[l] + 1);
  }
};
rebuild(0);
assert(f.back() == 1);
h.set(2, 'c');
rebuild(2);
assert(f.back() == 3);`,
  位集匹配: `// 模板参数为最大模式长度，返回每个匹配的末位下标。
auto ends = cp::hamming_ends<64>("axcabc", "abc", 1);
assert(ends == std::vector<int>({2, 5}));
auto exact = cp::hamming_ends<64>("axcabc", "abc", 0);
assert(exact == std::vector<int>({5}));`,
  "周期分组与可撤销 KMP": `// 末段允许长度 2、4、6。S 为同余类上的前缀和。
constexpr int a = 2, b = 6, d = 2, mod = 998244353;
std::vector<int> f{1}, S{1};
auto sum = [&](int i) { return i < 0 ? 0 : S[i]; };
auto push = [&]() {
  int i = f.size();
  f.push_back((sum(i - a) - sum(i - b - d) + mod) % mod);
  S.push_back((f.back() + sum(i - d)) % mod);
};
auto pop = [&]() {
  f.pop_back();
  S.pop_back();
};
for (int i = 0; i < 10; ++i) push();
assert(f.back() == 13);
pop();
assert(f.back() == 0);
push();
assert(f.back() == 13);`,
  "Height 全局统计": `// height 对应 aaa；栈中等高组折叠为一组。
std::vector<int> h{0, 1, 2};
auto calc = [&](auto F) {
  std::vector<int> st{0};
  std::vector<long long> g(h.size());
  long long ans = 0;
  for (int r = 1; r < int(h.size()); ++r) {
    while (st.size() > 1 && h[st.back()] >= h[r]) st.pop_back();
    int p = st.back();
    g[r] = g[p] + 1LL * (r - p) * F(h[r]);
    ans += g[r];
    st.push_back(r);
  }
  return ans;
};
assert(calc([](int x) { return x; }) == cp::lcp_sum(h));
assert(calc([](int x) { return x >= 2; }) == 1);`,
  在线多模式集合: `// 同时引入 aho_corasick.hpp
cp::OnlineAC<cp::AhoCorasick<>> dict;
dict.add("a", 2);
dict.add("aa");
assert(dict.query("aaa") == 8);
dict.add("a", -1);
assert(dict.query("aaa") == 5);`,
  卷积字符串匹配: `std::string s = "abacaba", p = "aba";
auto err = cp::hamming_distances(s, p);
std::vector<int> weight{3, 1, 5, 1, 4};
int k = 1, m = p.size();
std::vector<long long> f(s.size() + 1);
for (int r = 1; r <= int(s.size()); ++r) {
  f[r] = f[r - 1];
  if (r >= m && err[r - m] <= k) f[r] = std::max(f[r], f[r - m] + weight[r - m]);
}
assert(f.back() == 7); // 起点 0、4
auto wild = cp::hamming_distances(s, "a?a", '?');
assert(wild[2] == 0);`,
  周期引理与平方串: `std::string s = "ababx";
cp::SuffixArray sa(s, true);
std::vector<int> f(s.size() + 1);
for (int r = 1; r <= sa.n; ++r) {
  f[r] = f[r - 1] + 1;
  for (int p = 1; 2 * p <= r; ++p)
    if (sa.lcp(r - 2 * p, r - p) >= p) f[r] = std::min(f[r], f[r - 2 * p] + 1);
}
assert(f.back() == 2); // abab + x`,
  自动机计数与期望: `// 公平二元流，求首次出现 aa 的期望。此例所有状态均可到达吸收态。
cp::AhoCorasick<2> ac;
int goal = ac.insert("aa");
ac.build();
int n = ac.t.size();
std::vector<int> bad(n); bad[goal] = 1;
ac.fold_down(bad, std::bit_or<>());
using Row = std::vector<long double>;
std::vector<Row> a(n, Row(n + 1));
for (int v = 0; v < n; ++v) {
  a[v][v] = 1;
  if (bad[v]) continue;
  a[v][n] = 1;
  for (int u : ac.t[v].go) a[v][u] -= 0.5L;
}
// 部分选主元的 Gauss-Jordan 消元
for (int j = 0; j < n; ++j) {
  int p = j;
  for (int i = j + 1; i < n; ++i)
    if (std::abs(a[i][j]) > std::abs(a[p][j])) p = i;
  std::swap(a[j], a[p]);
  long double pivot = a[j][j];
  assert(std::abs(pivot) > 1e-16L);
  for (int k = j; k <= n; ++k) a[j][k] /= pivot;
  for (int i = 0; i < n; ++i) if (i != j) {
    long double ratio = a[i][j];
    for (int k = j; k <= n; ++k) a[i][k] -= ratio * a[j][k];
  }
}
assert(std::abs(a[0][n] - 6) < 1e-10L);`,
  极大周期段: `// 同时引入 suffix_array.hpp
std::string s = "ababxccc";
cp::SuffixArray a(s, true);
cp::SuffixArray b(std::string(s.rbegin(), s.rend()), true);
std::vector<std::vector<int>> ends(s.size() + 1);
for (auto [l, r, p] : cp::runs(s, a, b)) ends[r].push_back(l);
std::vector<int> f(s.size() + 1);
for (int r = 1; r <= int(s.size()); ++r) {
  f[r] = f[r - 1];
  for (int l : ends[r]) f[r] = std::max(f[r], f[l] + r - l);
}
assert(f.back() == 7); // abab + ccc`,
  在线后缀自动机: `// 同时引入 sam.hpp，追加后必须重新沿字符边定位模式。
cp::SuffixAutomaton<26, 'a', cp::SamLctHook> sam;
int last = 0;
auto append = [&](char ch) {
  last = sam.extend(last, ch - 'a');
  sam.hook.add_to_root(last, 1);
};
auto count = [&](std::string p) -> long long {
  assert(!p.empty());
  int v = 0;
  for (char ch : p) {
    v = sam.go(v, ch);
    if (v < 0) return 0;
  }
  return sam.hook.value(v);
};
for (char c : std::string("aba")) append(c);
assert(count("aba") == 1);
append('b');
append('a');
assert(count("aba") == 2 && count("bb") == 0);`,
  串内模式匹配: `// 同时引入 suffix_array.hpp
cp::SuffixArray sa("aaaa", true);
cp::SubstringIndex index(sa.sa);
int m = 2;
auto x = index.occurrences(sa, 0, m, 0, 4);
assert(x == std::vector<int>({0, 1, 2}));
std::vector<int> f(x.size() + 1);
for (int i = 0, j = 0; i < int(x.size()); ++i) {
  while (j < i && x[j] + m <= x[i]) ++j;
  f[i + 1] = std::max(f[i], f[j] + 1);
}
assert(f.back() == 2);`,
  压缩与全文索引: `// 窗口 8，引用长度至少为 2，字面量费用 8，引用费用 11。
auto p = cp::LZParse::window("ababab", 8, 2, 8, [](int distance, int length) { return 11LL; });
auto tokens = p.tokens();
assert(p.dp.back() == 27);
assert(tokens.size() == 3);
assert(tokens.back().distance == 2);
assert(tokens.back().length == 4);
// 若已有索引，可直接提供可行边。
cp::LZParse q(6, [](int i, auto emit) {
  emit(0, 1, 8);
  if (i == 2) emit(2, 4, 11);
});
assert(q.dp.back() == 27);`,
  近似匹配: `// 距离在阈值内返回精确值，否则返回 k+1。
auto d = cp::bounded_edit_distance("kitten", "sitting", 3);
assert(d == 3);
int k = 1;
assert(cp::bounded_edit_distance("abc", "xyz", k) == k + 1);
assert(cp::bounded_edit_distance("abc", "abc", 0) == 0);`,
  组合生成与项链计数: `// 用小规模整数展示 Burnside 计数，n 大时需要大整数。
int n = 3;
std::vector<long long> C(n + 1);
for (int first : {0, 1}) {
  long long a = first == 0, b = first == 1;
  for (int len = 1; len <= n; ++len) {
    C[len] += a + (first ? 0 : b);
    long long x = a + b;
    b = a;
    a = x;
  }
}
long long fixed = 0;
for (int d = 0; d < n; ++d) fixed += C[std::gcd(n, d)];
assert(fixed / n == 2); // 000、001`,
  在线后缀树与线性建表: `// 同时引入 suffix_array.hpp。这里从 SA 离线建树。
cp::SuffixArray sa("banana");
cp::SuffixTree tree(sa.sa, sa.height);
assert(tree.longest_repeated(2) == 3); // ana
std::vector<int> cnt(tree.order.size());
for (int v : tree.order) cnt[v] = (tree.start[v] >= 0);
tree.fold_up(cnt, [](int parent, int child, int &x, int y) { x += y; });
assert(cnt[0] == 6);`,
  自相关与生成函数: `cp::KmpDfa<2> dfa("aa");
int m = dfa.go.size() - 1, n = 3;
std::vector<double> f(m), g(m), hit(n + 1); f[0] = 1;
for (int i = 1; i <= n; ++i) {
  std::ranges::fill(g, 0);
  for (int v = 0; v < m; ++v)
    for (int u : dfa.go[v]) {
      if (u == m) hit[i] += f[v] / 2;
      else g[u] += f[v] / 2;
    }
  f.swap(g);
}
assert(hit[2] == 0.25 && hit[3] == 0.125);`,

  "Trie 树上背包": `cp::Trie<> tr;
for (auto s : {"aa", "ab", "b"}) tr.insert(s);
int k = 2;
using Row = std::vector<long long>;
std::vector<Row> f(tr.t.size(), Row(k + 1, -1));
for (int v = 0; v < int(f.size()); ++v)
  for (int j = 0; j <= std::min(k, tr.t[v].end); ++j) f[v][j] = 0;
tr.tree_dp(f, [&](int, int, int, Row &a, const Row &b) {
  Row g(k + 1, -1);
  for (int i = 0; i <= k; ++i) if (a[i] >= 0)
    for (int j = 0; i + j <= k; ++j)
      if (b[j] >= 0) g[i + j] = std::max(g[i + j], a[i] + b[j] + 1LL * j * (j - 1) / 2);
  a.swap(g);
});
assert(f[0][k] == 1);`,
  "AC 自动机与状压": `cp::AhoCorasick<2> ac;
int a = ac.insert("a"), ba = ac.insert("ba");
ac.build();
std::vector<int> out(ac.t.size()); out[a] |= 1; out[ba] |= 2;
ac.fold_down(out, std::bit_or<>());
using Row = std::array<int, 4>;
std::vector<Row> init(ac.t.size()); init[0][out[0]] = 1;
auto f = ac.layers(3, init, Row{}, [&](int, int, int, int u, const Row &x, Row &y) {
  for (int s = 0; s < 4; ++s) {
    auto &z = y[s | out[u]];
    z = (z + x[s]) % 998244353;
  }
});
long long ans = 0;
for (auto &x : f) ans += x[3];
assert(ans % 998244353 == 4);`,
  "SAM 与 AC 的乘积图": `cp::SAM<2> sam("ababa");
cp::AC<2> ac;
int ab = ac.insert("ab"); ac.build();
std::vector<int> bad(ac.size()); bad[ab] = 1;
ac.fold_down(bad, std::bit_or<>());
auto f = cp::product_dp(sam, ac,
  [&](int, int q) { return bad[q] ? 0LL : 1LL; }, // 允许停止
  [&](int, int q, int, int, int, long long &x, long long y) {
    if (!bad[q]) x += y;
  });
long long ans = f[0][0] - !bad[0]; // 排除空串
assert(ans == 3);`,
  "线段树维护自动机 DP": `cp::KmpDfa<2> dfa("aa");
constexpr int m = 3, neg = -1000000000;
using Mat = std::array<std::array<int, m>, m>;
auto blank = []() {
  Mat a{};
  for (auto &row : a) row.fill(-1000000000);
  return a;
};
auto join = [&](const Mat &a, const Mat &b) {
  auto c = blank();
  for (int i = 0; i < m; ++i)
    for (int k = 0; k < m; ++k)
      for (int j = 0; j < m; ++j)
        if (a[i][k] != neg && b[k][j] != neg) c[i][j] = std::max(c[i][j], a[i][k] + b[k][j]);
  return c;
};
auto unit = blank();
for (int i = 0; i < m; ++i) unit[i][i] = 0;
std::vector<Mat> t(8, unit); // 4 个叶子
auto set = [&](int pos, char ch) {
  int v = pos + 4;
  t[v] = blank();
  for (int i = 0; i < m; ++i)
    for (char c : {'a', 'b'}) if (ch == '?' || c == ch) {
      int j = dfa.step(i, c);
      t[v][i][j] = (j == m - 1);
    }
  while (v /= 2) t[v] = join(t[2 * v], t[2 * v + 1]);
};
auto ans = [&]() { return std::ranges::max(t[1][0]); };
set(0, 'a');
set(1, '?');
set(2, 'a');
assert(ans() == 2);
set(1, 'b');
assert(ans() == 0);`,
  "数位 DP 与禁串": `cp::AhoCorasick<10, '0'> ac;
int zero = ac.insert("0");
ac.build();
std::vector<int> bad(ac.t.size()); bad[zero] = 1;
ac.fold_down(bad, std::bit_or<>());
std::string R = "12";
constexpr int mod = 998244353;
using Row = std::array<std::array<int, 2>, 2>;
std::vector<Row> f(ac.t.size()); f[0][1][0] = 1;
for (char ch : R) {
  std::vector<Row> g(f.size());
  for (int v : ac.order) {
    for (int t : {0, 1}) {
      int limit = t ? ch - '0' : 9;
      for (int s : {0, 1}) {
        for (int d = 0; d <= limit; ++d) {
          bool start = s || d;
          int u = start ? ac.t[v].go[d] : 0;
          if (bad[u]) continue;
          auto &x = g[u][t && d == limit][start];
          x = (x + f[v][t][s]) % mod;
        }
      }
    }
  }
  f.swap(g);
}
int ans = !bad[ac.step(0, '0')];
for (auto &row : f)
  for (int t : {0, 1}) ans = (ans + row[t][1]) % mod;
assert(ans == 11);`,

  "Border 树": examples.border_tree,
  "Border 与周期": `cp::KMP k("ababa");
std::vector<long long> f(k.pi.size() + 1);
for (int i = 1; i < (int)f.size(); ++i) {
  int p = k.pi[i - 1];
  f[i] = p + f[p];
}
assert(f[5] == 4);`,
  "前缀函数与 KMP": `std::string s = "ababa";
cp::KMP k("aba");
int m = k.pattern.size(), j = 0;
std::vector<int> f(s.size() + 1);
for (int r = 1; r <= int(s.size()); ++r) {
  j = k.step(j, s[r - 1]);
  f[r] = f[r - 1];
  if (j == m) f[r] = std::max(f[r], f[r - m] + 1);
}
assert(f.back() == 1);`,
  字典树: `cp::Trie<> t;
t.insert("a");
t.insert("ab");
std::vector<int> win(t.t.size());
t.tree_dp(win, [](int v, int c, int u, int &parent, int child) { parent |= !child; });
assert(!win[0]);`,
  子序列自动机: `cp::SubsequenceAutomaton<> a("aba");
assert(a.distinct_count() == 6);
assert(a.distinct_count(998244353, true) == 7);
// 每条边代表选择一个字符。仅计含偶数个 a 的子序列，含空串。
using State = std::array<int, 2>;
std::vector<State> f(a.size() + 1, State{1, 0});
a.dag_dp(f, [](int, int c, int, State &x, const State &y) {
  int flip = c == 0;
  for (int i = 0; i < 2; ++i) x[i] += y[i ^ flip];
});
assert(f[0][0] == 4); // 空串、b、aa、aba`,
  "KMP 自动机与 DP": `cp::KmpDfa<2> dfa("aba"); // a、b
assert(dfa.max_matches("a?a?a") == 2);
assert(dfa.max_matches("a*a*a", '*') == 2);
// 只保留从未命中 aba 的路径，统计合法替换方案
std::vector<int> f(dfa.size()); f[0] = 1;
f = dfa.layers("a?a?a", f, 0, [&](int, int, int, int u, int x, int &y) {
  if (u != dfa.size() - 1) y += x;
});
assert(std::accumulate(f.begin(), f.end(), 0) == 1);`,
  后缀自动机: `cp::SuffixAutomaton<> sam;
auto ids = sam.insert("ababa");
cp::LinkTree tree(sam);
std::vector<long long> occ(sam.size());
for (int v : ids) ++occ[v];
tree.fold_up(occ, std::plus<long long>());
long long ans = 0;
for (int v = 1; v < sam.size(); ++v)
  if (occ[v] >= 2) ans = std::max(ans, occ[v] * sam.len(v));
assert(ans == 6);`,
  "第 k 小子串": `cp::SuffixAutomaton<> sam;
auto ids = sam.insert("aaa");
std::vector<long long> ways(sam.size(), 1); ways[0] = 0; // 根不表示非空子串
sam.dag_dp(ways, [](int v, int c, int u, long long &x, long long y) { x += y; });
assert(ways[0] == 3);
cp::SubstringOrder ranked(sam, ids);
assert(ranked.size() == 6 && ranked.kth(4) == "aa");`,
  广义后缀自动机: `cp::SuffixAutomaton<> sam;
auto a = sam.insert("aaa");
auto b = sam.insert("ba");
std::vector<unsigned long long> mask(sam.size());
for (int v : a) mask[v] |= 1ULL;
for (int v : b) mask[v] |= 2ULL;
cp::LinkTree tree(sam);
tree.fold_up(mask, std::bit_or<>());
int ans = 0;
for (int v = 1; v < sam.size(); ++v)
  if (__builtin_popcountll(mask[v]) >= 2) ans = std::max(ans, sam.len(v));
assert(ans == 1);`,
  最长公共子串: `assert(cp::longest_common_substring({"abc", "xab", "aby"}) == "ab");
// 展开写法，演示每个状态如何向父亲传播
cp::SAM<> sam;
sam.insert("abc");
auto order = sam.order(), best = sam.lens();
for (std::string s : {"xab", "aby"}) {
  std::vector<int> cur(sam.size());
  for (auto [v, l] : sam.match(s)) cur[v] = std::max(cur[v], l);
  for (int i = sam.size() - 1; i > 0; --i) {
    int v = order[i], p = sam.link(v);
    cur[p] = std::max(cur[p], std::min(cur[v], sam.len(p)));
    best[v] = std::min(best[v], cur[v]);
  }
}
assert(std::ranges::max(best) == 2);`,
  "SAM 子串定位与合并": `cp::SuffixAutomaton<> sam;
auto ids = sam.insert("aaaa");
cp::LinkTree tree(sam);
std::vector<int> lo(sam.size(), ids.size()), hi(sam.size(), -1);
for (int i = 0; i < int(ids.size()); ++i) lo[ids[i]] = hi[ids[i]] = i;
tree.fold_up(lo, [](int a, int b) { return std::min(a, b); });
tree.fold_up(hi, [](int a, int b) { return std::max(a, b); });
int ans = 0;
for (int v = 1; v < sam.size(); ++v) {
  int len = std::min(sam.len(v), hi[v] - lo[v]);
  if (len > sam.len(sam.link(v))) ans = std::max(ans, len);
}
assert(ans == 2);`,
  "AC 自动机": `cp::AhoCorasick<2> ac;
int aa = ac.insert("aa");
ac.build();
assert(ac.count_avoiding(3, {aa}, 998244353) == 5);
// 自定义转移，统计所有长 3 的串中最多命中几次
std::vector<int> init(ac.t.size(), -1); init[0] = 0;
auto f = ac.layers(3, init, -1, [aa](int i, int v, int c, int u, int x, int &y) {
  if (x >= 0) y = std::max(y, x + (u == aa));
});
assert(std::ranges::max(f) == 2);`,
  失配树上的动态查询: `cp::AhoCorasick<> ac;
int a = ac.insert("he"), b = ac.insert("she");
ac.build();
std::vector<long long> w(ac.t.size()); w[a] = 2; w[b] = 3;
ac.fold_down(w, std::plus<long long>());
assert(w[b] == 5);
std::vector<int> hits(ac.t.size()); hits[b] = 1;
ac.fold_up(hits, std::plus<int>());
assert(hits[a] == 1);`,
  回文自动机: `cp::Eertree<> pam;
std::vector<int> cnt(2);
long long ans = 0;
for (char c : std::string("ababa")) {
  int v = pam.push(c);
  if (v == int(cnt.size())) cnt.push_back(1 + cnt[pam.t[v].link]);
  ans += cnt[v];
}
assert(ans == 9);`,
  "Manacher 算法": `cp::Manacher m("abba");
auto f = m.partition_dp(0LL, (1LL << 60), [](int l, int r, long long x, long long &y) {
  y = std::min(y, x + 1LL * (r - l) * (r - l));
});
assert(f.back() == 4);`,
  回文划分优化: `using PAM = cp::Eertree<>;
assert(PAM::min_parts("aaa") == 1);
assert(PAM::count_parts("aaa", 998244353) == 4);
// 求所有前缀的最少段数
auto f = PAM::partition_dp(
    "abac", 0, 100, [](int a, int b) { return std::min(a, b); },
    [](int x, int i) { return x + 1; });
assert(f == std::vector<int>({0, 1, 2, 1, 2}));`,
  后缀数组: `cp::SuffixArray sa("aaa");
std::vector<int> st{0};
std::vector<long long> f(sa.n);
long long ans = 1LL * sa.n * (sa.n + 1) / 2;
for (int r = 1; r < sa.n; ++r) {
  int h = sa.height[r];
  while (st.size() > 1 && sa.height[st.back()] >= h) st.pop_back();
  int p = st.back();
  st.push_back(r);
  f[r] = f[p] + 1LL * (r - p) * h;
  ans += 2 * f[r];
}
assert(ans == 14);`,
  反串与后缀树: `std::string s = "ababa";
cp::SuffixAutomaton<> sam;
auto ids = sam.insert(s | std::views::reverse);
cp::LinkTree tree(sam);
std::vector<long long> cnt(sam.size()), d(sam.size());
for (int v : ids) ++cnt[v];
tree.fold_up(cnt, std::plus<long long>());
for (int v = 1; v < sam.size(); ++v) d[v] = cnt[v] * (sam.len(v) - sam.len(sam.link(v)));
tree.fold_down(d, std::plus<long long>());
assert(d[ids.back()] - 5 == 4); // 与 aba、a 分别共享 3、1 位`,
};

// 与稳定的文章链接编号一一对应，支持按递推类型检索。
const dpTypes = [
  "组合计数",
  "区间 DP",
  "子序列计数",
  "滑动窗口",
  "区间 DP",
  "余额 DP",
  "前缀 DP",
  "差分优化",
  "字典切分",
  "树上博弈",
  "DAG 计数",
  "方案还原",
  "奇偶掩码",
  "去重计数",
  "回文划分",
  "树上路径和",
  "分层 DP",
  "非降子序列",
  "树上最值",
  "区间容斥",
  "状压 DP",
  "单调栈",
  "子树汇总",
  "路径计数",
  "分层 DP",
  "集合合并",
  "增量重算",
  "位并行",
  "祖先继承",
  "多串取交",
  "等差前缀和",
  "单调栈",
  "子树极值",
  "等差链",
  "二进制分组",
  "区间选择",
  "前缀 DP",
  "双向树 DP",
  "期望方程",
  "区间选择",
  "动态树",
  "区间选择",
  "DAG 最短路",
  "带状 DP",
  "环形计数",
  "子树汇总",
  "概率 DP",
  "DAG 计数",
  "子树汇总",
  "树上背包",
  "状压 DP",
  "乘积图",
  "矩阵合并",
  "数位 DP",
  "差分递推",
  "失配树继承",
  "区间合并",
  "结束位置合并",
  "祖先和维护",
  "版本树回滚",
  "等差链计数",
  "最优方案恢复",
  "文档频次合并",
  "链接树贪心",
  "乘积 DAG",
  "后缀 DP", "平方串划分", "贪心转移", "行差分", "版本树 DP",
  "回文链接 DP", "版本树增量", "自动机函数复合", "等差位置 DP", "周期划分",
  "森林覆盖", "前缀删除", "差分与前缀 DP", "线性递推", "首次命中",
  "最短覆盖", "最优值与方案数",
  "子树计数", "最短失配路径", "叶权汇总", "路径精确查找",
  "等差链跳转", "带权函数复合", "路径并求和", "文档差分", "最优划分计数", "子树位置集合", "动态祖先和", "离线子树计数",
];

// 这里列页面任务的时间界，和索引本身的建表、单次查询分开。
const dpCosts = [
  "O(σk²)",
  "O(m³)，m 为段数",
  "O(nm)",
  "O(n)",
  "O(n²)",
  "O(n²)",
  "O(n+m)",
  "O(n+m)",
  "平均 O(nD)，D 为不同词长数，不含建表",
  "O(Vσ)",
  "O(nσ)",
  "O(nm)",
  "平均 O(nσ)",
  "平均 O(n)",
  "O(n²)",
  "O(n)",
  "O((n+qσ)m)，q 为通配符数，不含建表",
  "排名后 O(m log m)",
  "最多访问 O(32n) 个节点",
  "O(n²)",
  "重叠预处理后 O(2ᵐm²)",
  "SA 建表后 O(n)",
  "建表后 O(V)",
  "固定字母表 O(n)",
  "O(nVσ)",
  "建表后 O(S+V)，文档数 ≤ 64",
  "单次修改最坏 O(n² log n)",
  "O(n(k+1)⌈N/w⌉)，N 为位集容量",
  "建表后 O(V+n) 静态汇总",
  "固定字母表 O(总长 + 文档数 × V)",
  "固定步长每组查询 O(1)",
  "O(n)",
  "建表后 O(V)",
  "固定字母表 O(n log n)",
  "每次查询 O(n log(Q+1))",
  "O(σN log N)，N 为变换长度",
  "LCE 建表后 O(n²)",
  "建表后 O(V)",
  "稠密消元 O(V³)",
  "枚举后 O(n+R)，R 为 run 数",
  "每次树操作摊还 O(log V)",
  "按起点排好序后 O(occ)",
  "给定 E 条引用边 O(n+E)，窗口枚举最坏 O(n²w)",
  "O((n+1)(k+1))，n 为较长串长度",
  "逐次求 gcd 为 O(n log n)",
  "给定 SA 与 height 后 O(n)",
  "O(nmσ)",
  "O(Vσ) 预处理，查询 O(答案长度 × σ)",
  "O(n)",
  "O(Vk² + Vσ)",
  "O(nVσ2ᵏ)",
  "O(VWσ)",
  "单改 O(m³ log n)",
  "O(LVσ)",
  "SA-IS 建表 O(n+σ)，差分统计 O(n)",
  "建表后 O(V + n log(σ+2))",
  "查询期望 O(log n)",
  "O(n log n) 建表，O((m+1)σ log n) 查询",
  "启停 O(log(V+1))，扫描 O(m log(V+1))",
  "建 AC 后 O(V+(N+Q) log(V+1))",
  "O(n log n)",
  "O(n log n)，回溯 O(n)",
  "查询 O(log(V+1) + log(m+1))",
  "O(n log n) 时间与空间",
  "O((n+1)(m+1)σ)",
  "O(n²) 时间，O(n) 空间", "O(n²) 时间，O(n) 空间", "建表 O(n log n)，查询 O((答案+1) log n)", "建掩码后 O(m⌈n/64⌉)", "O(节点数 × σ)",
  "O(nσ)", "取决于各版本的改写总量", "翻转期望 O(S log n)", "建表后 O(log n + m)", "O(n² log² n)",
  "O(n)", "O(n log² n)", "给定 runs 后 O(n+G)", "O(σS² + d² log(n+1))", "O(m² log(n+2))",
  "O(n)", "O(σm + mL)",
  "O(n)", "O(σV)", "O(n)", "O(n) 固定字母表",
  "预处理 O(n)，单次 O(log n)", "O(S(B+log(K+1)))", "单次 O(1+m log(m+V))", "覆盖统计后单次 O(V)", "O(n log n)", "建表 O(n log n)，查询 O(log n)",
  "含倍增预处理 O((n+q) log(n+2))", "O((n+q) log(n+2))，空间 O(n+q)",
];
