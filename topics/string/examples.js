const examples = {
  lyndon_tree: `auto a = cp::SA::sais("banana");
cp::LyndonTree t(a.rank);
assert(t.length(1) == 2 && t.roots.size() == 4);
assert(t.t[t.longest[1]].r == 3);`,
  linear_recurrence: `using R = cp::StringRecurrence<>;
std::vector<int> a{0, 1, 1, 2, 3, 5};
auto c = R::berlekamp_massey(a);
assert(R::nth(a, c, 10) == 55);`,
  deque_eertree: `cp::DequeEertree<> d;
d.push_front('b');
d.push_back('a');
d.push_front('a');
assert(d.longest_prefix() == 3 && d.distinct() == 3);
d.pop_back();
assert(d.longest_suffix() == 1 && d.occurrences() == 2);`,
  rollback_sam: `cp::RollbackSAM<cp::SAM<>> d;
for (char c : std::string("abb")) d.push(c);
assert(d.distinct() == 5);
d.pop();
assert(d.index().distinct() == 3);`,
  bidirectional_lce: `cp::BidirectionalLCE<cp::SA> d("zababax");
assert(d.lcp(1, 3) == 3 && d.lcs(3, 5) == 2);
assert(d.extend(2, 4) == std::make_pair(1, 6));`,
  wavelet_matrix: `auto a = cp::SA::with_rmq("banana");
cp::StringWaveletMatrix w(a.sa);
assert(w.count(a, 1, 4, 0, 6) == 2);
assert(w.kth_occurrence(a, 1, 4, 0, 6, 1) == 3);
assert(w.first(a, 1, 4, 2, 5) == -1);`,
  bitset_lcs: `cp::BitsetLCS dp("banana");
assert(dp.solve("anna") == 4);
assert(dp.solve("bb") == 1);`,
  rollback_kmp: `cp::RollbackKMP<> k;
k.push('a');
int mark = k.checkpoint();
assert(k.push('a') == 1);
k.rollback(mark);
k.push('b');
assert(k.period() == 2 && k.step(2, 'a') == 1);`,
  counting_dp: `assert(cp::bounded_words({2, 1}, 2) == 3);
assert(cp::subsequence_count("aaa", "aa") == 3);`,
  palindrome_dp: `auto [cost, pal] = cp::complete_palindrome("ab");
assert(cost == 1 && pal == "aba");
assert(cp::PalindromeCounts("aaa").count(0, 3) == 6);`,
  online_ac: `// 同时引入 aho_corasick.hpp
cp::OnlineAC<cp::AhoCorasick<>> dict;
dict.add("he");
assert(dict.query("she") == 1);`,
  hamming_ntt: `assert(cp::convolution998({1,2}, {3,4}) == std::vector<int>({3,10,8}));
auto d = cp::hamming_distances("abcabc", "a?c", '?');
assert(d[0] == 0 && d[3] == 0);`,
  substring_index: `// 同时引入 suffix_array.hpp
cp::SuffixArray sa("banana", true);
cp::SubstringIndex idx(sa.sa);
assert(idx.count(sa, 1, 4, 0, 6) == 2);
assert(idx.first(sa, 1, 4, 2, 6) == 3);
assert(idx.occurrences(sa, 1, 4, 0, 6).size() == 2);`,
  lz_parse: `auto p = cp::LZParse::window("ababab", 8, 2, 8, [](int, int) { return 11LL; });
assert(p.reachable() && p.dp.back() == 27);`,
  suffix_tree: `// 同时引入 suffix_array.hpp
cp::SuffixArray sa("banana");
cp::SuffixTree tree(sa.sa, sa.height);
assert(tree.longest_repeated(2) == 3);`,
  border_tree: `cp::BorderTree t("ababa");
assert(t.period(5) == 2 && t.exponent(5) == 1);
assert(t.border_count(5) == 2 && t.kth_border(5, 1) == 3);
assert(t.is_border(1, 5) && t.frequent_border(3) == 1);
assert(t.lca(3, 5) == 3);
assert(t.common_border(3, 5) == 1);
assert(t.jump(5, 2) == 1);
assert(t.longest_at_most(5, 5 / 2) == 1); // 首尾不重叠
auto raw = cp::BorderTree::from_sequence(std::vector<int>{9, -1, 9});
assert(raw.parent[3] == 1);
assert(t.borders(5) == std::vector<int>({3, 1}));
assert(t.counts()[3] == 2);
std::vector<long long> weight{0, 1, 2, 3, 4, 5};
t.fold_up(weight, std::plus<long long>());
assert(weight[3] == 8); // 结束位置 3、5（从 1 开始）`,
  suffix_array: `using cp::SA;
SA old("banana");                  // 保留倍增构造
// 首次非平凡 LCP 自动建立线性空间 RMQ
assert(old.lcp(1, 3) == 3);
auto a = SA::sais("banana", true); // SA-IS + RMQ
assert(a.sa == old.sa && a.height == old.height);
assert(a.lcp(1, 3) == 3);
assert(a.interval(1, 4) == std::make_pair(1, 3));
assert(a.distinct() == 15);
assert(a.compare(1, 4, 3, 6) == 0); // ana == ana
auto z = SA::compressed(std::vector<int>{-7, 42, -7}, true);
assert(z.compare(0, 2, 2, 3) > 0);
// 整数序列，最大允许值为 2，无需手动加哨兵
std::vector<int> s{2, 0, 2, 0};
auto b = SA::sais(s, 2);
assert(b.sa == std::vector<int>({3, 1, 2, 0}));`,
  sam: `cp::SAMIndex<> s("ababa");
assert(s.contains("aba") && s.count("aba") == 2);
assert(s.first_pos("aba") == 0 && s.last_pos("aba") == 2);
assert(s.locate(0, 3) == s.core().find("aba"));
assert(s.distinct_substrings() == 9 && s.kth_substring(2) == "ab");
assert(s.longest_common_substring("cabb") == 2);

// 需要继续插入或自定义 DP 时使用核心
cp::SAM<> sam;
auto ids = sam.insert("ababa");
cp::LinkTree tree(sam);
auto count = sam.counts(ids);
int v = tree.locate(sam, ids[2], 3); // [0,3)
assert(count[v] == 2);
cp::SubstringOrder unique_words(sam);
cp::SubstringOrder by_occurrence(sam, ids);
assert(unique_words.kth(2) == "ab");
assert(by_occurrence.kth(2) == "a");
cp::SparseSuffixAutomaton sparse;
sparse.insert(std::vector<int>{7, 1000000000, 7});
cp::SubstringOrder seq(sparse);
assert(seq.kth_codes(2) == std::vector<int>({7, 1000000000}));`,
  sam_lct_hook: `// 同时引入 sam.hpp
cp::SuffixAutomaton<26, 'a', cp::SamLctHook> sam;
int v = 0;
for (char c : std::string("aba")) {
  v = sam.extend(v, c - 'a');
  sam.hook.add_to_root(v, 1);
}
assert(sam.hook.value(sam.next(0, 0)) == 2);`,
  eertree: `cp::PAM<> pam("ababa");
assert(pam.t.size() - 2 == 5);
assert(pam.counts()[pam.last] == 1);
assert(pam.min_parts("abac") == 2);
std::vector<int> depth(pam.size(), 1); depth[1] = 0;
pam.fold_down(depth, [](int x, int y) { return x + y; });
assert(depth[pam.last] == 3); // a、aba、ababa
using IntPAM = cp::Eertree<3, 0, int>;
assert(IntPAM::min_parts({2, 0, 2}) == 1);`,
  aho_corasick: `cp::AC<> ac;
int a = ac.insert("he"), b = ac.insert("she");
ac.build();
auto f = ac.counts("shehe");
assert(f[a] == 2 && f[b] == 1);
// 分块输入，跨块的 she 也会计入
std::vector<int> hits(ac.size()); hits[0] = 1;
auto add = [&](int v) { ++hits[v]; };
int state = ac.scan("sh", add);
ac.scan("ehe", add, state);
ac.fold_up(hits, [](int x, int y) { return x + y; });
assert(hits == f);`,
  z_function: `auto z = cp::z_function(std::string("ababa"));
assert(z[2] == 3);`,
  kmp: `cp::KMP p("aba");
assert(p.find_all("ababa") == std::vector<int>({0, 2}));
assert(p.counts()[1] == 2);
assert(p.counts("ababa")[3] == 2);
int hits = 0;
auto visit = [&](int j) { hits += j == 3; };
int state = p.scan("ab", visit);
p.scan("aba", visit, state);
assert(hits == 2);`,
  kmp_dfa: `cp::KmpDfa<> dfa("aba");
int j = 0;
for (char c : std::string("ababa")) j = dfa.step(j, c);
assert(j == 3);`,
  rolling_hash: `cp::RollingHash h("banana");
assert(h.get(1, 4) == h.get(3, 6));
assert(h.lcp(1, h, 3) == 3);
h.pop();
assert(h.size() == 5);`,
  dynamic_hash: `cp::DynamicHash h("abc");
h.set(2, 'a');
assert(h.is_pal(0, 3));
assert(h.lcp(0, 2) == 1);`,
  trie: `cp::Trie<> t;
t.insert("app");
t.insert("apple");
assert(t.prefix_count("app") == 2);
t.erase("app");
assert(t.count("app") == 0);
int children = 0;
t.for_each_edge(t.find("app"), [&](int, int) { ++children; });
assert(children == 1); // apple 仍在`,
  xor_trie: `cp::XorTrie t;
t.push(3);
t.push(6);
assert(t.max_xor(0, 2, 1) == 7);
assert(t.min_xor(0, 2, 1) == 2);
assert(t.count_less_xor(0, 2, 1, 3) == 1);`,
  lyndon: `assert(cp::min_rotation("baca") == 3);
auto parts = cp::lyndon("abab");
assert(parts.size() == 2);`,
  sequence_dp: `assert(cp::lcs_length("abc", "ac") == 2);
assert(cp::edit_distance("abc", "ac") == 1);`,
  subsequence_automaton: `cp::Subseq<> a("abc");
assert(a.is_subsequence("ac"));
std::string query = "a-c";
auto letters = query | std::views::filter([](char c) { return c != '-'; });
assert(a.is_subsequence(letters));
assert(a.next(0, 'c') == 3);`,
  manacher: `cp::Manacher m("abba");
assert(m.lengths() == std::vector<int>({1, 0, 1, 4, 1, 0, 1}));
assert(m.even[2] == 2 && m.is_pal(0, 4));`,
  bitset_match: `cp::BitsetMatch<1000> b("ababa");
assert(b.match("a?a").count() == 2);
b.set(0, 'b');
assert(b.match("a?a").count() == 1);`,
  brackets: `auto s = cp::Brackets::scan("(()") + cp::Brackets::scan(")");
assert(s.valid() && s.pairs == 2);`,
  rle: `auto a = cp::rle("aaabb");
assert(a[0].second == 3);
std::string s = "aaabb";
int longest = 0;
for (auto [c, len] : cp::rle_view(s | std::views::reverse))
  longest = std::max(longest, len);
assert(longest == 3);`,
  suffix_stats: `assert(cp::lcp_sum({0, 1, 2}) == 4); // aaa`,
  runs: `// 同时引入 suffix_array.hpp
std::string s = "ababa";
cp::SuffixArray a(s, true);
cp::SuffixArray b(std::string(s.rbegin(), s.rend()), true);
auto res = cp::runs(s, a, b);
assert(res.size() == 1 && res[0][2] == 2);`,
  de_bruijn: `auto seq = cp::de_bruijn(2, 3);
assert(seq.size() == 8);`,
  sparse_ac: `cp::SparseAC<long long> ac;
int v = ac.insert(std::vector<long long>{-1, 10000000000LL});
ac.build();
auto f = ac.counts(std::vector<long long>{-1, 10000000000LL, -1});
assert(f[v] == 1);`,
  persistent_string: `// 用加法维护字符 a 的数量
cp::PersistentString t(0, [](char c) { return int(c == 'a'); });
int v = t.build("aba");
int w = t.replace(v, 1, 2, "aa");
int u = t.erase(w, 1, 3);
assert(t.str(v) == "aba" && t.str(u) == "aa");
assert(t.prod(w, 0, 4) == 4);`,
  range_successor: `cp::SuffixAutomaton<> sam;
auto ids = sam.insert("banana");
cp::RangeSuccessor idx(sam, ids, cp::EndposTree(6));
assert(idx.next(0, 6, "ana") == "anan");
assert(idx.next(0, 3, "ba") == "ban");
assert(idx.next(0, 6, "z").empty());`,
  fail_index: `cp::AC<> ac;
int a = ac.insert("a"), ba = ac.insert("ba");
ac.build();
cp::ActivePatterns live(ac);
live.add(a, 5);
assert(live.query(ba) == 5);
cp::PrefixVisits visits(ac);
visits.add(ba, 1);
assert(visits.query(a) == 1);`,
  paired_palindrome: `using Pair = cp::PairedPalindrome<cp::Eertree<>>;
assert(Pair::count_mirrored("abcdcdab") == 1);
auto ans = Pair::reversals("abc", "cba");
assert(ans && ans->size() == 1 && ans->front() == std::make_pair(0, 3));`,
  document_index: `cp::DocumentIndex<> docs({"banana", "ana", "apple"});
docs.scan("banana");
auto [id, count] = docs.query(1, 4, 0, 3); // ana
assert(id == 0 && count == 2);
docs.scan("apple");
assert(docs.query(0, 5, 0, 3).id == 2);`,
};
