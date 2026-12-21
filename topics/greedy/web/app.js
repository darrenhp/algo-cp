const $ = (s) => document.querySelector(s),
  main = $("main");
const menu = {
  library: "算法库",
  theory: "证明方法",
  practice: "训练题单",
  lab: "推演实验",
  code: "模板库",
  guide: "学习路线",
};
const bands = ["≤ 1400", "1400–1900", "1900–2300", "2300–2600", "2600–3000+"];
const groups = [...new Set(lessons.map((x) => x.group))];
const done = new Set(JSON.parse(localStorage.getItem("greedy-read") || "[]")),
  selected = new Set();
const filters = { library: {}, practice: {}, code: {} };
const link = (path, label, active) =>
  '<a href="#' +
  path +
  '" class="' +
  (active ? "active" : "") +
  '">' +
  label +
  "</a>";
const heading = (name, sub) =>
  '<div class="heading"><h1>' + name + "</h1><p>" + sub + "</p></div>";
const esc = (s) =>
  s
    .replaceAll("&", "&amp;")
    .replaceAll("<", "&lt;")
    .replaceAll(">", "&gt;")
    .replaceAll('"', "&quot;");
const badge = (x) =>
  '<span class="badge b' + x.band + '">' + bands[x.band] + "</span>";

const tasks = lessons.filter((x) => x.task);
const notes = {
  allocate:
    "原题每种防晒霜有多份。小规模可展开，大批量时按 SPF 排序后从堆中至多弹出对应份数。",
  plantCycle: "原题无解时输出 Error!，需要先检查可行性。",
  rooms: "原题同日退房和入住也需分开。把复用判断改为严格小于。",
  smith: "原题还要求输出顺序与平均等待时间，相同工期按题意处理编号。",
  team: "原题是至多 k 人。速度与质量为正，在每个前缀用 min(k,当前人数) 人更新答案。",
  minMNonAdjacentSum:
    "先将相邻办公楼的距离作为数组元素，再恰选 k 个不相邻的间隔。",
  huffman: "原题使用二叉合并。",
  snowLimited: "此处只给出单次询问的贪心基线。",
};
const deeper = {
  matroidIntersection:
    "记最短路为 x₀、y₁、x₁、…、yₜ、xₜ，x 在集合外，y 在集合内。在 A 中先加 x₀，再按 i 递增把 yᵢ 换成 xᵢ。原集合加 xᵢ 的基本回路含 yᵢ，却不含更早的 y，否则可以走捷径。它在第 i 步仍完整存在，删 yᵢ 就能恢复独立。B 从另一端反向同理。无路时，若外部 x 不可达，其 A 回路不含任何可达 y，故补集内已选元素张成整个补集。可达部分对 B 同理。",
  weightedIntersection:
    "例题主程序同时使用 matroid.hpp 和 intersection.hpp。先读 n 和颜色数，再读每项的零起颜色、二进制向量的十进制表示和权重。输入三项 (0,1,10)、(0,2,4)、(1,1,3) 时，先选择价值 10 的单项，再经过换出它的增广路得到规模 2、权值 7 的解。这里使用带权增广定理，完整证明见证明方法页的组合优化讲义。",
  fuelCost:
    "虚拟补满不会产生真正的采购浪费。把每次消耗标回所属批次，按购买日汇总后，真实订单恰好只买以后会用掉的那部分。另一种实现 fuelCostLookahead 在站点供应无限时直接决定当场买多少。两种写法都是线性时间。",
  andByIncrements:
    "3 的二进制为 011。若目标是置上 100，直接设位会得到 111，而加一进位只得到 100。前者保留两枚低位，后者必须重新付费，所以两道题无法共用按位缺口计数。",
  overlap:
    "设还要各取 t 项。有余量时，最优续选只需保证至多 t−1 个新增同位。固定这些同位后，每列至少还有一个可替换的名额，能依次换入两列最大值。余量为零时，任何可行续选都能整理成 t 步，每步新增至少一个同位。先将全新同位配好，剩下的两列中，能补旧的项总数至少是剩余步数，因此可把不能补旧的项分别配给另一侧能补旧的项。现在看贪心首步。若最优续选已含两项，先取它们即可。若一项也不含，替换任意一步。若只含一项，替换包含该项的那一步。新步仍补足至少一个同位，其余步依然合法，且费用比较保证收益不降。",
  trading:
    "用一个更强的不变量验证双入堆。把堆升序记为 c，清仓最优利润为 P，保留 h 件时的最大现金是 P 减去最小 h 项之和。新价格为 x 时，分别考虑不动、从 h−1 买入、从 h+1 卖出。若 x≥最小费用，卖出不会更好，将 x 插入费用表即可。若 x 更小，清仓收益增加 c₁−x，持有 h≥1 时最优是从 h−1 买入，故新费用表去掉 c₁ 再放两份 x。初始空堆只可能买入。",
  minMNonAdjacentSum:
    "每次替换后只可能在栈顶形成新谷底。左侧无穷与右侧无穷都不能选，因此端点收缩只需留下不可选的边界。遇到相等平台，左侧严格、右侧非严格的判断会选中平台首项。若最后仍有有限项，取其中最小值第一次出现的位置，两侧必然满足谷底条件，矛盾。每次收缩缩短两项，线性次栈操作后再用 nth_element 分割。",
  snowJump:
    "为何相邻待定起点优先连直线？若两条分别从相邻位置起跳，可以把它们交错覆盖的共同部分换成一条直线，较长的尾巴仍用一次跳跃，操作数不增。冲突时，直线数可在 max(0,u−B) 与 min(A,u) 之间取任意整数，区间宽度正是暂缓决定方向的份数。代码中 flexible 记录该宽度，pending 还包括没有被覆盖的新起点。",
  garsiaWachs:
    "对每个内部节点，把合并代价分摊给下面的叶子。同一个叶子在每一层恰好被收一次费，这解释了为何只算费用时可以省略建树和恢复叶序。最左三元组与重插位置的正确性依赖重排定理，此处不展开定理证明。可以用 tests/check.cpp 中的小规模区间划分穷举核对结果。",
};
const examples = {
  P1016: "p1016",
  P2209: "p2209",
  CF1903D1: "cf1903d1",
  P3620: "p3620",
  P1484: "p1484",
  P1792: "p1792",
  P5470: "p5470",
  P3045: "p3045",
  P6631: "p6631",
  CF865D: "cf865d",
  ATDP_N: "dp_n",
};
function complexity(x) {
  const m = x.cost.match(/^(平均|期望) (.*)$/);
  return m ? m[1] + " O(" + m[2] + ")" : "O(" + x.cost + ")";
}
function problem(id) {
  if (id === "LC2429") return "https://leetcode.com/problems/minimize-xor/";
  if (id.startsWith("P")) return "https://www.luogu.com.cn/problem/" + id;
  if (id.startsWith("CF"))
    return (
      "https://codeforces.com/problemset/problem/" +
      id.slice(2).replace(/([A-Z])/, "/$1")
    );
  if (id.startsWith("CSES"))
    return "https://cses.fi/problemset/task/" + id.slice(4);
  if (id === "LC871")
    return "https://leetcode.com/problems/minimum-number-of-refueling-stops/";
  if (id === "LC502") return "https://leetcode.com/problems/ipo/";
  if (id === "ABC102C")
    return "https://atcoder.jp/contests/abc102/tasks/arc100_a";
  if (id === "ATDP_N") return "https://atcoder.jp/contests/dp/tasks/dp_n";
  throw Error(id);
}
const task = (x) =>
  '<a target="_blank" rel="noopener" href="' +
  problem(x.task) +
  '">' +
  x.task +
  " ↗</a>";
let timer;
function toast(t) {
  $("#notice").textContent = t;
  clearTimeout(timer);
  timer = setTimeout(() => ($("#notice").textContent = ""), 2500);
}
const paths = [
  "M4 6h16M4 12h16M4 18h16",
  "M5 6h14M5 12h10M5 18h6",
  "M4 18l5-5 4 3 7-10M14 6h6v6",
  "M4 7v10M20 7v10M4 12h16M8 9v6M16 9v6",
  "M3 7h17l-4-4M21 17H4l4 4",
  "M5 19v-6h5V8h5V3M10 16l5 5 6-9",
  "M3 7h11a7 7 0 1 1-6 11M8 2 3 7l5 5",
  "M12 2v20M3 7l18 10M3 17 21 7M9 4l3 3 3-3M9 20l3-3 3 3",
  "M4 5h16v14H4zM8 9h8M8 15h8",
  "M3 5h18M3 12h18M3 19h18M8 5v7M16 12v7",
  "M4 4h16v16H4zM4 12h16M12 4v16",
  "M3 6h14l-3-3M21 18H7l3 3M17 6l-10 12",
];
const icon = (d) =>
  '<svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"><path d="' +
  d +
  '"/></svg>';
function hero() {
  return (
    '<div class="hero">' +
    heading(
      "贪心算法库",
      "从题面找出可交换的选择，用证明判断每一步是否安全。",
    ) +
    '<div class="metrics"><b>' +
    lessons.length +
    "</b> 篇讲解 <i></i><b>" +
    Object.keys(sources).length +
    "</b> 份 C++23 模板 <i></i><b>" +
    tasks.length +
    "</b> 道练习</div>" +
    '<a class="preview" href="#lab/valley"><span>非相邻选取 <em>逐步推演 ↗</em></span><div><s>4</s><s class="hit">1</s><s>3</s><s>2</s><s>6</s><strong>→</strong><s class="new">6</s><s>2</s><s>6</s></div></a></div>'
  );
}
function progress() {
  return (
    "<b>学习进度</b><span>" +
    done.size +
    " / " +
    lessons.length +
    '</span><progress value="' +
    done.size +
    '" max="' +
    lessons.length +
    '"></progress>'
  );
}
function catalog(mode) {
  const blind = mode === "practice",
    code = mode === "code",
    f = filters[mode];
  const all = blind ? tasks : lessons;
  main.innerHTML =
    (blind
      ? heading(
          "训练题单",
          "先读原题，卡住时展开提示。分段仅表示模型训练建议。",
        )
      : code
        ? heading(
            "C++23 模板库",
            "勾选多个头文件即可合并，重复的标准头只保留一次。",
          )
        : hero()) +
    '<div class="layout"><aside><div class="side"><div class="sidehead">专题目录</div><div id="groups"></div></div><div class="side" id="progress">' +
    progress() +
    '</div></aside><section class="content">' +
    '<div class="controls"><label class="search">' +
    icon("M16 16l5 5M18 10a8 8 0 1 1-16 0 8 8 0 1 1 16 0") +
    '<input type="search" aria-label="搜索" placeholder="' +
    (blind ? "搜索题号或平台" : "搜索算法、题号、接口名…") +
    '" value="' +
    esc(f.q || "") +
    '"><kbd>/</kbd></label>' +
    (code
      ? '<a class="btn" href="cp-greedy-snippets.zip" download>↓ 全部模板</a>'
      : '<label class="toggle"><input type="checkbox" ' +
        (f.todo ? "checked" : "") +
        ">只看未掌握</label>") +
    '</div><div class="tabs" id="bands"></div>' +
    (code ? '<div class="actions" id="merge"></div>' : "") +
    '<div id="results"></div></section></div>';
  const search = $("input[type=search]");
  search.oninput = () => {
    f.q = search.value;
    update();
  };
  if (!code)
    $(".toggle input").onchange = (e) => {
      f.todo = e.target.checked;
      update();
    };
  function update() {
    $("#progress").innerHTML = progress();
    $("#groups").innerHTML = ["全部专题", ...groups]
      .map((g, i) => {
        let n = all.filter((x) => !i || x.group === g).length;
        return n
          ? '<button data-g="' +
              i +
              '" class="' +
              ((f.g || 0) === i ? "active" : "") +
              '">' +
              icon(paths[i]) +
              g +
              "<small>" +
              n +
              "</small></button>"
          : "";
      })
      .join("");
    $("#bands").innerHTML = ["全部分段", ...bands]
      .map(
        (b, i) =>
          '<button data-b="' +
          i +
          '" class="' +
          ((f.b || 0) === i ? "active" : "") +
          '">' +
          b +
          "</button>",
      )
      .join("");
    const rows = all
      .filter(
        (x) =>
          (!f.g || x.group === groups[f.g - 1]) &&
          (!f.b || +x.band === f.b - 1) &&
          (!f.todo || !done.has(x.id)) &&
          (blind
            ? x.task
            : Object.values(x).join(" ") +
              " " +
              (deeper[x.id] || "") +
              " " +
              (notes[x.id] || "")
          )
            .toLowerCase()
            .includes((f.q || "").trim().toLowerCase()),
      )
      .sort((x, y) => x.band - y.band);
    const dest = $("#results");
    if (!rows.length)
      dest.innerHTML =
        '<div class="empty">没有匹配结果 <button id="reset">清空条件</button></div>';
    else if (code)
      dest.innerHTML = [...new Set(rows.map((x) => x.file))]
        .map(
          (file) =>
            '<div class="module"><label><input type="checkbox" data-pick="' +
            file +
            '" ' +
            (selected.has(file) ? "checked" : "") +
            "> " +
            file +
            ".hpp</label><p>" +
            lessons
              .filter((x) => x.file === file)
              .map((x) => link("read/" + x.id, x.name))
              .join("　") +
            "</p>" +
            source(file) +
            "</div>",
        )
        .join("");
    else
      dest.innerHTML =
        '<div class="row th"><span>' +
        (blind ? "题目" : "算法与模型") +
        " · " +
        rows.length +
        "</span><span>建议分段</span><span>" +
        (blind ? "提示" : "时间复杂度") +
        "</span><span>掌握</span></div>" +
        rows
          .map(
            (x) =>
              '<div class="row">' +
              (blind
                ? task(x)
                : '<a class="lesson" href="#read/' +
                  x.id +
                  '"><b>' +
                  x.name +
                  "</b><small>" +
                  x.group +
                  "<i>·</i>" +
                  x.id +
                  "</small></a>") +
              badge(x) +
              (blind
                ? link("hint/" + x.id, "查看提示 →")
                : "<code>" + complexity(x) + "</code>") +
              check(x) +
              "</div>",
          )
          .join("");
    if (code) bundleBar();
  }
  main.onclick = (e) => {
    const t = e.target.closest("button,input");
    if (!t) return;
    if (t.dataset.g !== undefined) f.g = +t.dataset.g;
    else if (t.dataset.b !== undefined) f.b = +t.dataset.b;
    else if (t.dataset.done) toggle(t.dataset.done);
    else if (t.id === "reset") {
      filters[mode] = {};
      catalog(mode);
      return;
    } else if (t.dataset.pick) {
      t.checked
        ? selected.add(t.dataset.pick)
        : selected.delete(t.dataset.pick);
      bundleBar();
      return;
    } else if (t.id === "bundle") {
      showBundle();
      return;
    } else return;
    update();
  };
  update();
}
function check(x) {
  return (
    '<button class="check ' +
    (done.has(x.id) ? "checked" : "") +
    '" data-done="' +
    x.id +
    '" aria-label="标记掌握" aria-pressed="' +
    done.has(x.id) +
    '">✓</button>'
  );
}
function toggle(id) {
  if (done.has(id)) done.delete(id);
  else done.add(id);
  localStorage.setItem("greedy-read", JSON.stringify([...done]));
}
function source(file, open = false) {
  const html = esc(sources[file]).replace(
    /(\/\/[^\n]*)|(#\w+|\b(?:namespace|using|struct|inline|const|auto|if|else|for|while|break|return|throw|int|long|void|bool|std|unsigned)\b)/g,
    (m, c) => '<span class="' + (c ? "comment" : "kw") + '">' + m + "</span>",
  );
  return (
    "<details " +
    (open ? "open" : "") +
    "><summary>" +
    file +
    '.hpp</summary><div class="actions"><button data-copy="' +
    file +
    '">复制代码</button><a download href="snippets/' +
    file +
    '.hpp">下载 .hpp ↓</a></div><pre><code>' +
    html +
    "</code></pre></details>"
  );
}
function bundleBar() {
  $("#merge").innerHTML =
    "<span>已选 " +
    selected.size +
    ' 份</span><button id="bundle" class="solid" ' +
    (!selected.size ? "disabled" : "") +
    '>合并模板</button><a download href="cp-greedy-examples.zip">下载例题 ↓</a>';
}
let merged = "";
function showBundle() {
  const headers = new Set();
  const body = [...selected]
    .map((f) =>
      sources[f]
        .replace(/^#(?:pragma once|include .*)$/gm, (line) => {
          if (line.startsWith("#include")) headers.add(line);
          return "";
        })
        .trim(),
    )
    .join("\n\n");
  merged = ["#pragma once", ...Array.from(headers).sort(), "", body, ""].join(
    "\n",
  );
  const d = document.createElement("dialog"),
    url = URL.createObjectURL(new Blob([merged]));
  d.innerHTML =
    '<div class="actions"><button data-copy="all">复制代码</button><a download="cp_greedy.hpp" href="' +
    url +
    '">下载 cp_greedy.hpp</a><button id="close">关闭</button></div><pre>' +
    esc(merged) +
    "</pre>";
  main.append(d);
  d.onclose = () => {
    URL.revokeObjectURL(url);
    d.remove();
  };
  $("#close").onclick = () => d.close();
  d.showModal();
}
document.addEventListener("click", async (e) => {
  const f = e.target.dataset.copy;
  if (!f) return;
  try {
    const t = e.target;
    await navigator.clipboard.writeText(f === "all" ? merged : sources[f]);
    t.textContent = "已复制";
    setTimeout(() => (t.textContent = "复制代码"), 1600);
  } catch {
    toast("无法访问剪贴板，请手动复制代码");
  }
});
function read(x, hint) {
  const lab = Object.entries(labs).find(([, v]) => v[3] === x.id);
  const parts = (t, p) => "<h3>" + t + "</h3><p>" + p + "</p>";
  if (hint) {
    main.innerHTML =
      '<article class="panel narrow">' +
      link("practice", "← 返回题单") +
      "<h1>" +
      task(x) +
      "</h1>" +
      badge(x) +
      "<details><summary>提示一 · 从哪里入手</summary><p>" +
      x.hint +
      "</p></details><details><summary>提示二 · 手算一组数据</summary><p>" +
      x.sample +
      "</p></details>" +
      link("read/" + x.id, "展开完整讲解 →") +
      "</article>";
    return;
  }
  const example =
    x.id === "weightedIntersection" ? "color_basis" : examples[x.task];
  const same = lessons.filter((y) => y.group === x.group);
  main.innerHTML =
    '<div class="crumb">' +
    link("library", "算法库") +
    " / " +
    x.group +
    '</div><div class="reading"><article class="panel">' +
    badge(x) +
    " <code>" +
    complexity(x) +
    "</code><h1>" +
    x.name +
    "</h1><p>" +
    x.question +
    "</p><blockquote>" +
    x.hint +
    "</blockquote>" +
    parts("推导与正确性", x.proof) +
    (deeper[x.id] ? parts("再推一步", deeper[x.id]) : "") +
    parts("手算一例", x.sample) +
    parts("适用边界", x.pitfall) +
    (notes[x.id] ? parts("原题适配", notes[x.id]) : "") +
    '<div class="actions">' +
    check(x) +
    "掌握" +
    (x.task ? task(x) : "") +
    (example
      ? '<a href="examples/' + example + '.cpp" download>主程序 ↓</a>'
      : "") +
    (lab ? link("lab/" + lab[0], "逐步推演 →") : "") +
    (x.group.startsWith("拟阵") ? link("theory", "证明与出处 →") : "") +
    "</div><h3>同专题</h3>" +
    same.map((y) => link("read/" + y.id, y.name, x === y)).join("　") +
    '</article><section class="panel source">' +
    (example
      ? '<p>主程序依赖 snippets 目录。<a href="cp-greedy-examples.zip" download>下载含依赖的例题包 ↓</a></p>'
      : "") +
    source(x.file, true) +
    "</section></div>";
  main.onclick = (e) => {
    if (e.target.dataset.done) {
      toggle(x.id);
      e.target.outerHTML = check(x);
    }
  };
}
function guide() {
  main.innerHTML =
    heading(
      "学习路线",
      "分段按发现和证明的难度估计，与原题的官方评分可能不同。",
    ) +
    '<article class="panel narrow"><h2>从 2100 到 3000</h2><p>从第三档开始盲做。先写出交换前后哪些量不变，再试着删去一个前提找反例。每周挑一道没通过的题，隔两天重写证明和对拍。</p>' +
    [
      "找出一次局部交换，说明为何剩余问题不变。",
      "分别构造可行解和下界，检查两者能否同时取等。",
      "证明首次违规时删掉哪个元素，再处理反悔后的状态。",
      "练习把一次选择拆成基础收益和替换代价。",
      "写出多条引理，分开验证建模、最优性和维护开销。",
    ]
      .map(
        (p, i) =>
          "<h3>" +
          bands[i] +
          "</h3><p>" +
          p +
          "</p>" +
          lessons
            .filter((x) => +x.band === i)
            .map((x) => link("read/" + x.id, x.name))
            .join("　"),
      )
      .join("") +
    '<h2>模板与来源</h2><p>使用 GCC 或 Clang 的 C++23 模式。函数在 cp 命名空间下，下标从 0 开始。除特别说明外请保证中间值和答案不溢出，部分比较与收缩使用 __int128。掌握进度保存在本浏览器。</p><p>选题参考 <a href="https://www.luogu.com.cn/article/g8tpeakq">stripe_python《十二重铲雪法》</a>。这里只讲序列和环上的贪心，原文已标注基环树方案存在反例。</p><p><a href="https://www.algowiki.cn/competitions?tab=tricks">AlgoWiki Tricks</a> 可按 #104、#152、#173、#198、#219 交叉阅读。#219 给出的升序选取对应最小和，最大和接口先取负。</p><p>相邻合并使用 <a href="https://en.wikipedia.org/wiki/Garsia%E2%80%93Wachs_algorithm">Garsia–Wachs 算法</a>的费用阶段。更多专题见 <a href="https://darrenhp.github.io/cp_dp/">CP DP</a> 和 <a href="https://darrenhp.github.io/cp_comb/">CP Comb</a>。</p></article>';
}
let previous = "",
  positions = {};
function route() {
  positions[previous] = scrollY;
  main.onclick = null;
  let [mode, id] = location.hash.slice(1).split("/");
  const x = lessons.find((x) => x.id === id);
  if (
    !Object.hasOwn(menu, mode) &&
    !((mode === "read" && x) || (mode === "hint" && x?.task))
  )
    mode = "library";
  let tab = mode === "read" ? "library" : mode === "hint" ? "practice" : mode;
  $("nav").innerHTML = Object.entries(menu)
    .map(([k, v]) => link(k, v, k === tab))
    .join("");
  document.title = (mode === "read" ? x.name : menu[tab]) + " · CP Greedy";
  if (mode === "lab") lab(Object.hasOwn(labs, id) ? id : "valley");
  else if (mode === "theory") theory();
  else if (mode === "guide") guide();
  else if (mode === "read" || mode === "hint") read(x, mode === "hint");
  else catalog(mode);
  previous = mode;
  scrollTo(0, positions[mode] && filters[mode] ? positions[mode] : 0);
}
history.scrollRestoration = "manual";
window.onhashchange = route;
window.onkeydown = (e) => {
  if (
    e.key === "/" &&
    $("input[type=search]") &&
    e.target.tagName !== "INPUT"
  ) {
    e.preventDefault();
    $("input[type=search]").focus();
  }
};
route();
