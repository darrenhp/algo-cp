const $ = (q) => document.querySelector(q);
const main = $("#catalog"),
  reader = $("#reader"),
  siteTitle = document.title;
history.scrollRestoration = "manual";
let listOffset = 0,
  opener;
const entries = (basic + "\n" + advanced + "\n" + training)
  .split("\n")
  .map((line, id) => {
    const [key, name, time, hint, idea, pit, src = "", task = ""] =
      line.split("|");
    return {
      id,
      b: +key[0],
      g: +key[1],
      name,
      time,
      hint,
      idea,
      pit,
      src,
      task,
      local: !!usage[src],
      program: programs[id],
    };
  })
  .sort((x, y) => x.b - y.b);
const templates = entries.filter(
  (e, i) => e.local && entries.findIndex((a) => a.src === e.src) === i,
);
const tasks = entries.filter((e) => e.task);
const rated = tasks
  .filter((e) => ratings[e.task])
  .sort((a, b) => ratings[a.task].score - ratings[b.task].score);
const scoreBands = [
  "≤1200",
  "1201–1599",
  "1600–1899",
  "1900–2199",
  "2200–2499",
  "2500–2799",
  "≥2800",
];
const scoreBand = (e) =>
  [1201, 1600, 1900, 2200, 2500, 2800, Infinity].findIndex(
    (x) => ratings[e.task].score < x,
  );
const progress = trainingProgress(entries, () => localStorage);
let actual = true,
  blind = true;
function practiceRow(e, i) {
  const cf = ratings[e.task];
  const caption = label(e.task) + (cf ? " · " + cf.title : "");
  return `<div class="row practice-row"><span class="num">${String(i + 1).padStart(2, "0")}</span>
 <div><strong>${link(problem(e.task), caption)}</strong>
 ${blind ? "" : "<p>" + e.name + "</p>"}</div>
 ${actual ? '<span class="badge b' + scoreBand(e) + '">CF ' + cf.score + "</span>" : badge(e)}
 <a data-id="${e.id}" href="#practice/${e.id}">提示</a><select aria-label="${label(e.task)} 训练状态" data-task="${e.task}" class="${progress.status(e.task)}">${Object.entries(
   progress.labels,
 )
   .map(
     ([key, text]) =>
       '<option value="' +
       key +
       '" ' +
       (progress.status(e.task) === key ? "selected" : "") +
       ">" +
       text +
       "</option>",
   )
   .join("")}</select></div>`;
}
function practiceOptions() {
  return `<div class="flex practice-options"><button data-type="rated" class="${actual ? "primary" : ""}">CF 题目评分 · ${rated.length}</button>
 <button data-type="all" class="${actual ? "" : "primary"}">全平台 · ${tasks.length}</button>
 <label><input type="checkbox" id="blind" ${blind ? "checked" : ""}> 隐藏算法提示</label></div>
 <p class="muted">${actual ? "评分来自 " + link("https://codeforces.com/api/problemset.problems", "Codeforces API") + "，采集于 " + ratingDate + "。" : "分档按专题的建议学习顺序排列。"} 点击题名打开原题，做题进度保存在本机。</p>
 <div class="practice-bar flex"><button class="primary" id="draw">随机抽题</button><span id="practice-count"></span>
 <button id="export-progress">导出进度</button><button id="import-progress" title="合并记录，保留本机已有状态">导入进度</button>
 <input hidden type="file" id="progress-file" accept=".json,application/json"></div>
 <p role="status" id="progress-message"></p><div id="drawn"></div>`;
}
function mountPractice() {
  const message = $("#progress-message");
  message.textContent = progress.warning;
  $("#blind").onchange = () => {
    blind = $("#blind").checked;
    results();
  };
  $("#export-progress").onclick = () => {
    const a = document.createElement("a");
    a.href = URL.createObjectURL(
      new Blob([progress.dump()], { type: "application/json" }),
    );
    a.download = "cp-dp-progress.json";
    a.click();
    setTimeout(() => URL.revokeObjectURL(a.href), 1000);
  };
  $("#import-progress").onclick = () => $("#progress-file").click();
  $("#progress-file").onchange = async (ev) => {
    const f = ev.target.files[0];
    if (!f) return;
    ev.target.value = "";
    try {
      if (f.size > 1000000) throw Error("文件过大。");
      const added = progress.merge(await f.text());
      message.textContent =
        "新增 " + added + " 条记录，已保留本机已有状态。" + progress.warning;
      if (page === "practice") results();
    } catch {
      message.textContent = "导入失败。请选择 CP DP 导出的有效 JSON 进度文件。";
    }
  };
  $("#results").onchange = (ev) => {
    const t = ev.target.dataset.task;
    if (!t) return;
    progress.record(t, ev.target.value);
    message.textContent = progress.warning;
    results();
    const row = [...document.querySelectorAll("[data-task]")].find(
      (x) => x.dataset.task === t,
    );
    row?.focus({ preventScroll: true });
  };
}
function openReader(e, hints = false) {
  const a = $("article");
  const title = hints ? label(e.task) : e.name;
  document.title = title + " · CP DP";
  const parent = { practice: "训练题单", library: "算法库", code: "模板库" }[
    page
  ];
  const section = entries.filter(
    (x) => x.g === e.g && (page !== "practice" || x.task),
  );
  const toc = $(".toc");
  toc.innerHTML =
    `<a id="back" href="#${page}">← 返回${parent}</a>` +
    (hints
      ? ""
      : `<h3>${groups[e.g]}</h3><div>${section
          .map(
            (x) =>
              `<a href="#${page}/${x.id}" ${x === e ? 'aria-current="page"' : ""}>${x.name}</a>`,
          )
          .join("")}</div>`);
  reader.classList.toggle(
    "with-source",
    !hints && Boolean(e.local || e.program),
  );
  a.replaceChildren();
  a.className = reader.classList.contains("with-source") ? "" : "panel";
  a.focus({ preventScroll: true });
  const current = toc.querySelector("[aria-current]");
  if (current) current.scrollIntoView({ block: "center", inline: "center" });
  scrollTo(0, 0);
  return a;
}

function stepHint(e, step) {
  const steps = [
    ["识别状态", e.hint],
    ["选择算法", e.name + " · " + complexity(e)],
    ["推导与转移", e.idea],
    ["边界与反例", e.pit],
  ];
  const a = step === 1 ? openReader(e, true) : $("article");
  a.innerHTML =
    '<span class="tag">' +
    label(e.task) +
    "</span><h2>分步提示</h2>" +
    steps
      .slice(0, step)
      .map(([title, body]) => "<h3>" + title + "</h3><p>" + body + "</p>")
      .join("") +
    '<div class="flex">' +
    (step < steps.length
      ? '<button class="primary" id="next-hint">下一步 · ' +
        steps[step][0] +
        "</button>"
      : "") +
    '<button id="full-hint">查看完整讲解</button></div>';
  if ($("#next-hint")) $("#next-hint").onclick = () => stepHint(e, step + 1);
  $("#full-hint").onclick = () => detail(e);
  ($("#next-hint") || $("#full-hint")).focus();
}

function problem(t) {
  if (t.startsWith("CF:"))
    return (
      "https://codeforces.com/problemset/problem/" +
      t.slice(3).replace(/([A-Z])/, "/$1")
    );
  if (t.startsWith("cs:"))
    return "https://cses.fi/problemset/task/" + t.slice(3);
  if (t.startsWith("lc:"))
    return "https://judge.yosupo.jp/problem/" + t.slice(3);
  const [contest, letter] = t.includes(":") ? t.split(":") : ["dp", t];
  return (
    "https://atcoder.jp/contests/" +
    contest +
    "/tasks/" +
    contest +
    "_" +
    letter.toLowerCase()
  );
}
function source(s) {
  if (s.startsWith("@"))
    return "https://maspypy.github.io/library/" + s.slice(1) + ".hpp";
  let [repo, ...parts] = s.split("/");
  return (
    "https://github.com/darrenhp/cp_" +
    repo +
    "/blob/main/" +
    (repo === "game" ? "cpp" : "snippets") +
    "/" +
    parts.join("/") +
    ".hpp"
  );
}
function art() {
  let cells = "",
    path = "";
  const cols = [0, 1, 1, 2, 4, 4, 5, 7, 7, 8, 9, 11];
  for (let i = 0; i < 12; i++) {
    for (let j = 0; j < 8; j++) {
      const x = 55 + 33 * i,
        y = 13 + 25 * j,
        d = Math.abs(j - Math.floor(cols[i] * 0.6));
      cells +=
        '<rect x="' +
        x +
        '" y="' +
        y +
        '" rx="4" width="27" height="19" fill="' +
        (d === 0 ? "#79e3b2" : "#8ecdc3") +
        '" opacity="' +
        (d === 0 ? 0.94 : 0.33 / (d + 0.35)) +
        '"/>';
    }
    path +=
      (i ? " L" : "M") +
      (68 + 33 * i) +
      " " +
      (22 + 25 * Math.floor(cols[i] * 0.6));
  }
  return (
    '<svg aria-hidden="true" viewBox="0 0 480 218"><g transform="translate(10 0) skewX(-6)">' +
    cells +
    '<path d="' +
    path +
    '" fill="none" stroke="#f9d17e" stroke-width="3" stroke-linejoin="round"/><circle cx="431" cy="172" r="6" fill="#ffda87" stroke="#143e40" stroke-width="2"/></g></svg>'
  );
}
function hero(k, title, desc, extra = "") {
  return (
    '<section class="hero"><div><small>' +
    k +
    "</small><h1>" +
    title +
    "</h1><p>" +
    desc +
    "</p>" +
    extra +
    "</div>" +
    art() +
    "</section>"
  );
}
const coverage = (e) =>
  e.local ? "本地模板" : e.src ? "跨库组件" : e.program ? "完整程序" : "仅讲解";
const coverageTag = (e) =>
  '<span class="coverage ' +
  (e.local ? "own" : e.src ? "linked" : e.program ? "program" : "notes") +
  '">' +
  coverage(e) +
  "</span>";
const badge = (e) =>
  '<span class="badge b' + e.b + '">' + bands[e.b] + "</span>";
const link = (url, title) =>
  '<a href="' + url + '" target="_blank" rel="noopener">' + title + " ↗</a>";
let band = -1,
  group = -1,
  query = "",
  mode = "",
  page = "";
const done = progress.done;
function library() {
  const practice = page === "practice";
  main.innerHTML =
    (practice
      ? hero(
          "PRACTICE",
          "训练题单",
          "先独立推导状态，再打开提示核对转移和边界。",
        )
      : hero(
          "COMPETITIVE PROGRAMMING",
          "动态规划与最优化",
          "从状态设计到转移优化，按 Codeforces 难度分段学习。",
          '<div class="stats"><span><b>' +
            entries.length +
            "</b>篇讲解</span><span><b>" +
            templates.length +
            "</b>份独立模板</span><span><b>" +
            tasks.length +
            "</b>道训练题</span></div>",
        )) +
    (practice ? practiceOptions() : "") +
    '<div class="layout"><aside></aside><section><div class="tools"><input aria-label="搜索" type="search" placeholder="搜索算法、题号或关键词…" /><select aria-label="筛选">' +
    (practice
      ? '<option value="">全部题目</option><option value="new">未做</option><option value="done">已做</option><option value="independent">独立完成</option><option value="review">待复习</option><option value="retry">待重做</option>'
      : '<option value="">全部内容</option><option value="new">未掌握</option><option value="done">已掌握</option><option value="local">本地模板</option><option value="linked">跨库组件</option><option value="program">完整程序</option><option value="task">附训练题</option>') +
    '</select></div><div class="chips"></div><div id="results"></div></section></div>';
  if (practice) mountPractice();
  const input = $(".tools input"),
    select = $("select");
  input.value = query;
  select.value = mode;
  input.oninput = () => {
    query = input.value;
    results();
  };
  select.onchange = () => {
    mode = select.value;
    results();
  };
  results();
}
function results() {
  const practice = page === "practice",
    byScore = practice && actual;
  const pool = practice ? (actual ? rated : tasks) : entries;
  const finished = (e) =>
    practice ? progress.solved(e.task) : done.has(e.name);
  const hidden = practice && blind;
  $("aside").hidden = hidden;
  $(".layout").classList.toggle("blind", hidden);
  $("aside").innerHTML =
    "<strong>专题分类</strong>" +
    ["全部专题", ...groups]
      .map(
        (g, i) =>
          '<button data-group="' +
          (i - 1) +
          '" class="' +
          (group === i - 1 ? "active" : "") +
          '">' +
          g +
          "<small>" +
          pool.filter((e) => !i || e.g === i - 1).length +
          "</small></button>",
      )
      .join("");
  $(".chips").innerHTML = ["全部难度", ...(byScore ? scoreBands : bands)]
    .map((b, i) =>
      byScore && i && !rated.some((e) => scoreBand(e) === i - 1)
        ? ""
        : '<button data-band="' +
          (i - 1) +
          '" class="' +
          (band === i - 1 ? "active" : "") +
          '">' +
          b +
          "</button>",
    )
    .join("");
  const list = pool.filter(
    (e) =>
      (band < 0 || (byScore ? scoreBand(e) : e.b) === band) &&
      (hidden || group < 0 || e.g === group) &&
      (!mode ||
        {
          new: practice ? progress.status(e.task) === "new" : !finished(e),
          done: finished(e),
          independent: progress.status(e.task) === "independent",
          review: progress.review(e.task),
          retry: progress.status(e.task) === "retry",
          local: e.local,
          linked: !e.local && !!e.src,
          program: !!e.program,
          task: e.task,
        }[mode]) &&
      [
        e.task,
        label(e.task),
        ratings[e.task]?.title,
        ratings[e.task]?.score,
        ...(hidden
          ? []
          : [
              e.name,
              e.hint,
              e.idea,
              e.src,
              e.pit,
              groups[e.g],
              ...(api[e.src] || []),
            ]),
      ]
        .join(" ")
        .toLowerCase()
        .replace(/[ :]/g, "")
        .includes(query.toLowerCase().replace(/[ :]/g, "")),
  );
  if (practice) {
    $("#drawn").replaceChildren();
    $("#practice-count").textContent =
      "当前筛选 " +
      list.length +
      " 题 · 独立完成 " +
      list.filter((e) => progress.status(e.task) === "independent").length +
      " · 待复习 " +
      list.filter((e) => progress.review(e.task)).length;
    const draw = $("#draw");
    draw.disabled = !list.length;
    let last = -1;
    draw.onclick = () => {
      let i = Math.floor(
        Math.random() * (list.length - (last >= 0 && list.length > 1 ? 1 : 0)),
      );
      if (last >= 0 && list.length > 1 && i >= last) ++i;
      last = i;
      const e = list[i];
      $("#drawn").innerHTML =
        '<div class="flex"><b>本次抽题</b>' +
        link(
          problem(e.task),
          label(e.task) + " · " + (ratings[e.task]?.title || "打开题面"),
        ) +
        `<a data-id="${e.id}" href="#practice/${e.id}">提示</a><button id="locate-task">定位记录</button></div>`;
      $("#locate-task").onclick = () =>
        document.querySelector('[data-task="' + e.task + '"]').focus();
    };
  }
  $("#results").innerHTML =
    '<div class="title"><h2>' +
    ((!hidden && groups[group]) || (practice ? "训练题目" : "全部专题")) +
    " <small>· " +
    list.length +
    "</small></h2><small>" +
    (practice ? "已做 " : "已掌握 ") +
    pool.filter(finished).length +
    " / " +
    pool.length +
    '</small></div><div class="list">' +
    (list
      .map((e, i) =>
        practice
          ? practiceRow(e, i)
          : `<a class="row" data-id="${e.id}" href="#library/${e.id}"><span class="num">` +
            String(i + 1).padStart(2, "0") +
            "</span><div><strong>" +
            (done.has(e.name) ? "✓ " : "") +
            e.name +
            "</strong>" +
            coverageTag(e) +
            "<p>" +
            e.hint +
            '</p></div><span class="cost">' +
            complexity(e) +
            "</span>" +
            badge(e) +
            '<span class="arr">›</span></a>',
      )
      .join("") ||
      '<div class="panel">没有匹配的条目。<button data-reset>清空筛选</button></div>') +
    "</div>";
}
const label = (t) =>
  t.length === 1
    ? "AtCoder DP " + t
    : t
        .replace("lc:", "Library Checker · ")
        .replace("cs:", "CSES ")
        .replace(":", " ");
const complexity = (e) =>
  /依|一次|最小割/.test(e.time) ? e.time : "O(" + e.time.trim() + ")";
async function detail(e) {
  const a = openReader(e);
  a.innerHTML =
    badge(e) +
    coverageTag(e) +
    "　" +
    groups[e.g] +
    " · " +
    complexity(e) +
    "<h2>" +
    e.name +
    '</h2><p class="muted">' +
    e.hint +
    "</p><h3>推导与转移</h3><p>" +
    e.idea +
    '</p><div class="warn"><b>边界与反例　</b>' +
    e.pit +
    '</div><div class="flex">' +
    (e.task
      ? link(
          problem(e.task),
          label(e.task) +
            (ratings[e.task] ? " · CF " + ratings[e.task].score : ""),
        )
      : "") +
    (e.src && !e.local
      ? link(
          source(e.src),
          e.src.startsWith("@") ? "maspypy 参考实现" : "相关模板 · cp_" + e.src,
        )
      : "") +
    '<button id="mark">' +
    (done.has(e.name) ? "✓ 已掌握" : "标为已掌握") +
    "</button></div>";
  if (shared.sharedNames.includes(e.src)) {
    a.insertAdjacentHTML(
      "beforeend",
      '<div class="flex"><a href="#code?module=' +
        encodeURIComponent(e.src) +
        '">在组合器中打开此模板 →</a></div>',
    );
  }
  for (const [key, r] of Object.entries(shared.recipes)) {
    if (r.task && e.task ? r.task === e.task : r.names.includes(e.src))
      a.insertAdjacentHTML(
        "beforeend",
        '<a href="#code?recipe=' +
          key +
          '">运行示例源码 · ' +
          r.title +
          " →</a> ",
      );
  }
  if (walkthrough[e.task]) {
    a.insertAdjacentHTML(
      "beforeend",
      walkthrough[e.task]
        .map(([title, body]) => "<h3>" + title + "</h3><p>" + body + "</p>")
        .join(""),
    );
  }
  if (e.src === "isotonic_l1")
    a.insertAdjacentHTML(
      "beforeend",
      '<div class="flex"><a href="#fit">打开带权保序回归实验 →</a></div>',
    );
  if (e.src === "aliens")
    a.insertAdjacentHTML(
      "beforeend",
      '<div class="flex"><a href="#wqs">打开 WQS 罚金实验 →</a></div>',
    );
  $("#mark").onclick = () => {
    if (done.has(e.name)) done.delete(e.name);
    else done.add(e.name);
    progress.save();
    if (progress.warning) $("#mark").title = progress.warning;
    $("#mark").textContent = done.has(e.name) ? "✓ 已掌握" : "标为已掌握";
    if ($("#results")) results();
  };
  if (!e.local && !e.program) return;
  const file = e.program
    ? "examples/" + e.program.file + ".cpp"
    : "snippets/" + e.src + ".hpp";
  if (e.program) {
    a.insertAdjacentHTML(
      "beforeend",
      '<h3>完整程序 · C++17</h3><p id="spec"></p><div class="io"><div><h3>示例输入</h3><pre id="stdin"></pre></div><div><h3>示例输出</h3><pre id="stdout"></pre></div></div>',
    );
    $("#spec").textContent =
      e.program.title || "按原题格式读写标准输入输出。以下数据用于本地测试。";
    $("#stdin").textContent = e.program.input;
    $("#stdout").textContent = e.program.output;
  } else {
    a.insertAdjacentHTML(
      "beforeend",
      '<h3>接口</h3><pre id="sig"></pre><p id="contract"></p><h3>调用示例</h3><pre id="example"></pre>',
    );
    $("#sig").textContent = api[e.src][0];
    $("#contract").textContent = api[e.src][1];
    $("#example").textContent = usage[e.src];
  }
  const guide = document.createElement("section");
  guide.className = "guide panel";
  guide.setAttribute("aria-label", "推导与用法");
  guide.append(...a.childNodes);
  const sourcePane = document.createElement("section");
  sourcePane.className = "source-pane panel";
  sourcePane.setAttribute("aria-label", "C++ 源码");
  a.append(guide, sourcePane);
  $("#mark").insertAdjacentHTML(
    "afterend",
    '<button id="to-source">源码 ↓</button>',
  );
  $("#to-source").onclick = () => sourcePane.scrollIntoView();
  sourcePane.innerHTML =
    '<div class="flex"><b>' +
    file.split("/").pop() +
    " · C++" +
    shared.standardFor([e.src]) +
    '</b><button class="primary" disabled id="copy">复制' +
    (e.program ? "程序" : "模板") +
    '</button><a download href="' +
    file +
    '">下载 ' +
    (e.program ? ".cpp" : ".hpp") +
    ' ↓</a></div><pre id="src" tabindex="0">加载中…</pre>';
  const pre = $("#src"),
    btn = $("#copy");
  try {
    const response = await fetch(file);
    if (!response.ok) throw Error();
    pre.textContent = await response.text();
    btn.disabled = false;
    btn.onclick = () => copySource(btn, pre);
  } catch {
    pre.textContent = "未能读取，请点击下载链接。";
  }
}
// Preserve every use of a shared header, including secondary problems and topics.
const normalizeSearch = (s) => s.toLowerCase().replace(/[\s:_./-]/g, "");
function code() {
  const aliases = new Map();
  for (const e of entries) {
    if (!aliases.has(e.src)) aliases.set(e.src, []);
    aliases.get(e.src).push(e);
  }
  const keyFor = (e) =>
    normalizeSearch(
      [
        e.name,
        e.task,
        label(e.task),
        ratings[e.task]?.title,
        ratings[e.task]?.score,
        e.hint,
      ].join(" "),
    );

  const examples = new Map(
    Object.entries(shared.recipes)
      .filter(([, r]) => r.task)
      .map(([key, r]) => [r.task, key]),
  );
  main.innerHTML =
    hero(
      "C++17 / 20 / 23 • HEADER ONLY",
      "动态规划模板库",
      templates.length +
        " 份独立模板 · " +
        shared.sharedNames.length +
        " 份跨库组件 · " +
        Object.keys(shared.recipes).length +
        " 个可运行示例",
    ) +
    '<div class="flex"><a class="primary" style="padding:9px 16px;border-radius:8px" download href="cp-dp-snippets.zip">下载本地模板 ZIP ↓</a><a download href="cp-dp-examples.zip">下载 18 个独立程序 ↓</a>' +
    link(
      "https://github.com/darrenhp/cp_dp/tree/main/snippets",
      "snippets 目录",
    ) +
    '</div><div id="builder"></div><div class="tools"><input id="api-search" type="search" placeholder="查找本地或跨库算法、文件名、API…" aria-label="查找模板"></div><div class="flex shared-hits" id="library-hits" hidden></div><div id="api-groups" class="chips"></div><p class="muted" id="api-total" aria-live="polite"></p><div class="grid" id="apis">' +
    templates
      .map(
        (e) =>
          '<a class="card" data-id="' +
          e.id +
          '">' +
          badge(e) +
          "<h3>" +
          e.name +
          "</h3><p>" +
          e.src +
          ".hpp</p><code></code></a>",
      )
      .join("") +
    '</div><section id="program-list"><h2>完整程序</h2><p class="muted">按题面读写输入输出，含测试样例。标有「组合」的程序可在组合器中下载。</p><div class="grid">' +
    entries
      .filter((e) => e.program || examples.has(e.task))
      .map(
        (e) =>
          '<a class="program-card" data-id="' +
          e.id +
          '"><strong>' +
          e.name +
          "</strong><br><code>" +
          (e.program ? e.program.file : "组合 · " + examples.get(e.task)) +
          ".cpp</code></a>",
      )
      .join("") +
    '</div></section><div class="panel"><b>搭配使用</b><p>按组合器提示选择编译标准，例如 -std=c++23 -Isnippets。也可将 snippets 目录设为 Compro Snippet from File 的片段目录。已有专题的实现保留在各自仓库。</p><div class="flex">' +
    ["graph", "comb", "ds", "game", "string"]
      .map((r) => link("https://github.com/darrenhp/cp_" + r, "cp_" + r))
      .join("") +
    "</div></div>";
  mountBuilder($("#builder"), templates);
  const cards = [...document.querySelectorAll("#apis .card")];
  cards.forEach(
    (card, i) =>
      (card.querySelector("code").textContent = api[templates[i].src][0]),
  );
  let section = -1;
  const apply = () => {
    const q = normalizeSearch($("#api-search").value);
    $("#api-groups").innerHTML = ["全部专题", ...groups]
      .map(
        (g, i) =>
          '<button class="' +
          (section === i - 1 ? "active" : "") +
          '" data-section="' +
          (i - 1) +
          '">' +
          g +
          "</button>",
      )
      .join("");
    const hits = $("#library-hits");
    const related =
      q || section >= 0
        ? shared.sharedNames.filter((n) => {
            const articles = aliases.get(n) || [];
            if (section >= 0 && !articles.some((e) => e.g === section))
              return false;
            return (
              normalizeSearch("cp_" + n).includes(q) ||
              articles.some((e) => keyFor(e).includes(q))
            );
          })
        : [];
    hits.hidden = !related.length;
    hits.innerHTML = related
      .map(
        (n) =>
          '<a href="#code?module=' +
          encodeURIComponent(n) +
          '">cp_' +
          n +
          " →</a>",
      )
      .join("");
    cards.forEach((card, i) => {
      const src = templates[i].src;
      const articles = aliases
        .get(src)
        .filter((e) => section < 0 || e.g === section);
      const hit = articles.find((e) => keyFor(e).includes(q));
      const relevant = hit || articles[0];
      card.hidden =
        !relevant ||
        (!hit &&
          !normalizeSearch(
            [src + ".hpp", ...api[src], usage[src]].join(" "),
          ).includes(q));
      if (!card.hidden) {
        card.dataset.id = relevant.id;
        card.href = "#code/" + relevant.id;
        card.querySelector("h3").textContent = relevant.name;
        card.querySelector(".badge").outerHTML = badge(relevant);
      }
    });
    let count = 0;
    for (const card of document.querySelectorAll(".program-card")) {
      const e = entries.find((x) => x.id === +card.dataset.id);
      card.href = examples.has(e.task)
        ? "#code?recipe=" + examples.get(e.task)
        : "#code/" + e.id;
      card.hidden =
        (section >= 0 && e.g !== section) ||
        !normalizeSearch(card.textContent + " " + keyFor(e)).includes(q);
      if (!card.hidden) count++;
    }
    $("#program-list").hidden = !count;
    $("#api-total").textContent =
      "完整程序 " +
      count +
      " · " +
      "本地模板 " +
      cards.filter((c) => !c.hidden).length +
      " / " +
      templates.length +
      (q || section >= 0 ? " · 匹配的跨库组件 " + related.length : "");
  };
  $("#api-search").oninput = apply;
  $("#api-groups").onclick = (ev) => {
    if ("section" in ev.target.dataset) {
      section = +ev.target.dataset.section;
      apply();
    }
  };
  apply();
}
function road() {
  main.innerHTML =
    hero(
      "ROADMAP • 2100 → 3000",
      "学习路线",
      "分档是建议训练顺序，题目实际评分和个人表现可能不同。",
    ) +
    '<div class="panel"><b>从 2100 开始</b><p>先做 1900–2200 的分治、斜率和区间加，再练连续段计数和 WQS。每次先写朴素转移，随机生成小数据对拍，再写出优化所需的不等式。进度保存在当前浏览器。</p></div><div class="grid">' +
    [
      "从递归到递推|明确初值、终态和遍历顺序。试着把二维表压成一行。",
      "识别常见状态|用同一组物品分别求最优值、可达性和方案数。",
      "压缩与合并|给出每个队列元素的入队次数和树上点对的计费位置。",
      "优先补齐转移优化|从平方代价推导直线。区分分层单调与区间双侧界。",
      "从题面推导性质|证明罚金与次数的关系，再找一个跳过目标次数的反例。",
      "检查高阶工具前提|从两行两列的不等式推到全单调，再尝试构造只满足普通单调的矩阵。",
      "拆解复合模型|为组内和组间分别列出操作、失效时刻、复杂度与对拍基准。",
    ]
      .map(
        (v, i) =>
          '<button class="card" data-stage="' +
          i +
          '"><b class="badge b' +
          i +
          '">' +
          bands[i] +
          "</b><h3>" +
          v.split("|")[0] +
          "</h3><p>" +
          v.split("|")[1] +
          "</p>进入分段 →</button>",
      )
      .join("") +
    "</div>";
}
function lab() {
  main.innerHTML =
    hero(
      "INTERACTIVE LAB",
      "分段 DP 实验",
      "把正整数序列切成 k 个非空连续段，最小化各段和的平方之和。",
    ) +
    labNav() +
    '<div class="panel"><b>f[t,i] = min { f[t−1,j] + (S[i]−S[j])² }，t−1 ≤ j < i</b><p>S 为前缀和。绿色表示最左最优切点，橙色表示当前查看的候选。每一行固定前缀长度 i，每一列对应切点 j。</p><div class="tools flex"><input aria-label="正整数序列" value="3 1 4 1 5 9 2 6"><label>段数 <select aria-label="段数">' +
    [2, 3, 4, 5, 6].map((i) => "<option>" + i + "</option>").join("") +
    '</select></label></div><div id="matrix"></div><h3>为什么最优切点不回退？</h3><p>对 a < b ≤ i < h，令 w(a,i)=(S[i]−S[a])²。交叉差 w(a,h)+w(b,i)−w(a,i)−w(b,h)=2(S[b]−S[a])(S[h]−S[i]) ≥ 0。上一层的值按列相加，在作差时抵消。较晚切点一旦严格胜出，就不会输回去。</p></div>';
  function calc() {
    const v = $("input")
        .value.trim()
        .split(/[，,\s]+/)
        .map(Number),
      k = +$("select").value,
      n = v.length,
      out = $("#matrix");
    if (
      n < k ||
      n > 12 ||
      v.some((x) => !Number.isInteger(x) || x <= 0 || x > 99)
    ) {
      out.textContent = "请输入 " + k + " 至 12 个 1–99 的整数。";
      return;
    }
    const s = [0];
    v.forEach((x) => s.push(s.at(-1) + x));
    let f = s.map((x) => x * x),
      rows = [],
      prev;
    for (let t = 2; t <= k; t++) {
      prev = f;
      f = Array(n + 1).fill(Infinity);
      for (let i = t; i <= n; i++) {
        const row = Array.from({ length: n }, (_, j) =>
          j < t - 1 || j >= i ? Infinity : prev[j] + (s[i] - s[j]) ** 2,
        );
        f[i] = Math.min(...row);
        if (t === k) rows.push(row);
      }
    }
    out.innerHTML =
      '<div style="overflow:auto"><table><tr><th>i / j</th>' +
      v.map((_, j) => "<th>" + j + "</th>").join("") +
      "</tr>" +
      rows
        .map(
          (r, m) =>
            "<tr><th>" +
            (m + k) +
            "</th>" +
            r
              .map((x, j) =>
                isFinite(x)
                  ? '<td><button style="background:none;border:none;padding:0;color:inherit" data-cell="' +
                    (m + k) +
                    "," +
                    j +
                    '">' +
                    x +
                    "</button></td>"
                  : "<td>·</td>",
              )
              .join("") +
            "</tr>",
        )
        .join("") +
      "</table></div><h3>最小代价 " +
      f[n] +
      '</h3><p id="explain"></p>';
    out.querySelectorAll("[data-cell]").forEach((b) => {
      const [i, j] = b.dataset.cell.split(",").map(Number);
      if (rows[i - k].indexOf(f[i]) === j) b.parentNode.className = "win";
      b.onclick = () => {
        out.querySelector(".cur")?.classList.remove("cur");
        if (!b.parentNode.classList.contains("win"))
          b.parentNode.classList.add("cur");
        $("#explain").textContent =
          "前 " +
          i +
          " 项在第 " +
          j +
          " 项后切开，代价为 " +
          prev[j] +
          " + (" +
          s[i] +
          " − " +
          s[j] +
          ")² = " +
          b.textContent +
          "。该行最优为 " +
          f[i] +
          "。";
      };
    });
    out.querySelector("tr:last-child .win button").click();
  }
  $("input").oninput = $("select").onchange = calc;
  calc();
}
function reset() {
  band = group = -1;
  mode = query = "";
}
function render() {
  const [path, queryString] = location.hash.slice(1).split("?");
  const [route, id] = path.split("/");
  const next = ["practice", "road", "code", "lab", "wqs", "fit"].includes(route)
    ? route
    : "library";
  const e =
    ["library", "code", "practice"].includes(next) && /^\d+$/.test(id)
      ? entries.find((x) => x.id === Number(id))
      : null;
  const returning = !reader.hidden && page === next && !e;
  if (page !== next) {
    listOffset = 0;
    opener = null;
  } else if (e && reader.hidden) {
    listOffset = scrollY;
    opener = document.activeElement.closest("[data-id]");
  }
  reader.hidden = !e;
  main.hidden = !!e;
  document.body.classList.toggle("reading", !!e);
  if (!e) {
    document.title = siteTitle;
    $("article").replaceChildren();
    $(".toc").replaceChildren();
  }
  if (page !== next) {
    reset();
    page = next;
    document
      .querySelectorAll("nav a")
      .forEach((a) =>
        a.classList.toggle(
          "active",
          a.hash === "#" + (["wqs", "fit"].includes(page) ? "lab" : page),
        ),
      );
    ({
      practice: library,
      library,
      code,
      lab,
      road,
      fit: fitLab,
      wqs: penaltyLab,
    })[page]();
    scrollTo(0, 0);
  }
  if (page === "code" && !id && queryString)
    $("#builder").openSelection(new URLSearchParams(queryString));
  if (returning && !queryString) {
    opener?.focus({ preventScroll: true });
    scrollTo(0, listOffset);
  }
  if (e && page === "practice" && blind && e.task) stepHint(e, 1);
  else if (e) detail(e);
}
main.onclick = (ev) => {
  const b = ev.target.closest("button");
  if (!b) return;
  const d = b.dataset;
  if ("type" in d) {
    actual = d.type === "rated";
    reset();
    library();
    return;
  }
  if ("stage" in d) {
    location.hash = "library";
    render();
    band = +d.stage;
    results();
    return;
  }
  if ("reset" in d) {
    reset();
    library();
    return;
  }
  if ("band" in d) {
    band = +d.band;
    results();
  }
  if ("group" in d) {
    group = +d.group;
    results();
  }
};
window.onhashchange = render;
render();
