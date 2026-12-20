import { ICG_CHAPTERS } from "./chapters-icg.js";
import { ADVANCED_CHAPTERS } from "./chapters-advanced.js";
import { EXTENDED_CHAPTERS } from "./chapters-extended.js";
import { COMPLETE_CHAPTERS } from "./chapters-complete.js";
import { ULTIMATE_CHAPTERS } from "./chapters-ultimate.js";
import { OMNIBUS_CHAPTERS } from "./chapters-omnibus.js";
import { EPILOGUE_CHAPTERS } from "./chapters-epilogue.js";
import { initLabs } from "./lab-interactive.js";
import { initProblemMatrix } from "./lab-play-problems.js";
import { highlightCpp, escapeHtml } from "./utils.js";

// Order chapters cleanly: 00-08, 09-12, 13-17, 18-20, 21-23 (omnibus), 24 (epilogue), 25 (interactive-lab), 26 (problem-index), 27 (cpp-library)
const CHAPTERS = [
  ...ICG_CHAPTERS,
  ...ADVANCED_CHAPTERS.filter((c) => c.id !== "interactive-lab" && c.id !== "cpp-library"),
  ...EXTENDED_CHAPTERS,
  ...COMPLETE_CHAPTERS,
  ...ULTIMATE_CHAPTERS.filter((c) => c.id !== "problem-index"),
  ...OMNIBUS_CHAPTERS,
  ...EPILOGUE_CHAPTERS,
  ...ADVANCED_CHAPTERS.filter((c) => c.id === "interactive-lab"),
  ...ULTIMATE_CHAPTERS.filter((c) => c.id === "problem-index"),
  ...ADVANCED_CHAPTERS.filter((c) => c.id === "cpp-library")
];

const tocList = document.getElementById("toc-list");
const pageShell = document.getElementById("page-shell");
const contentRoot = document.getElementById("content-root");
const sidebar = document.getElementById("sidebar");
const readingRail = document.getElementById("reading-rail");
const drawerBackdrop = document.getElementById("drawer-backdrop");
const drawerClose = document.getElementById("drawer-close");
const menuToggle = document.getElementById("menu-toggle");
const searchInput = document.getElementById("topic-search");
const searchResults = document.getElementById("search-results");
const topNavLinks = [...document.querySelectorAll(".top-nav a[data-nav]")];
const readingProgress = document.getElementById("reading-progress");
const backToTopBtn = document.getElementById("back-to-top");
const desktopDockQuery = window.matchMedia("(min-width: 80rem)");
const wideRailQuery = window.matchMedia("(min-width: 98rem)");
let sectionObserver = null;
let currentChapterIdx = 0;
let currentChapterId = "overview";
let activeHasRail = false;
let activeCompactRail = false;
let activeRenderToken = 0;
const cppCache = new Map();

const CHAPTER_CPP_MAP = {
  "sg-algebra": ["cpp/take_break_sg.hpp", "cpp/advanced_search_cfr.hpp"],
  "classic-models": ["cpp/wythoff_fibonacci.hpp"],
  "bipartite-path": ["cpp/graph_path_game.hpp"],
  "nimber-field": ["cpp/nimber.hpp"],
  "green-hackenbush": ["cpp/green_hackenbush.hpp"],
  "surreal-partizan": ["cpp/partizan_solver.hpp", "cpp/dyadic_rational.hpp"],
  "cat-and-mouse": ["cpp/cat_mouse_game.hpp", "cpp/graph_game.hpp", "cpp/weighted_graph_game.hpp"],
  "zero-sum-lp": ["cpp/matrix_game_simplex.hpp", "cpp/lp_simplex.hpp"],
  "moore-welter-misere": ["cpp/moore_nim.hpp"],
  "algebraic-counting": ["cpp/nimber_log.hpp", "cpp/game_counting.hpp"],
  "stochastic-nonzerosum": ["cpp/stochastic_game.hpp", "cpp/lp_simplex.hpp"],
  "constructive-modeling": ["cpp/cp_matrix_solutions.hpp"],
  "thermography-canonical": ["cpp/partizan_thermograph.hpp"],
  "smith-octal-nimstring": ["cpp/misere_loopy_octal.hpp"],
  "ferguson-zero-sum-complete": ["cpp/zero_sum_complete.hpp"],
  "nash-coalitional-solitaire": ["cpp/general_sum_coalitional.hpp", "cpp/puzzles_solitaire.hpp"],
  "cp-contest-advanced": ["cpp/cp_advanced_games.hpp"],
  "sequence-lemke-everett": ["cpp/sequence_lemke_recursive.hpp"],
  "mixed-hackenbush-tartan-loopy": ["cpp/loopy_partizan_tartan_hackenbush.hpp"],
  "cp-ultimate-dp-positional": ["cpp/cp_ultimate_ext.hpp"],
  "du-surreal-trees-cutcake": ["cpp/surreal_tree_duels_bargaining.hpp"],
  "ferguson-duels-bargaining-penney": ["cpp/surreal_tree_duels_bargaining.hpp"],
  "cp-omnibus-complement-ulam": ["cpp/cp_omnibus_algebra_search.hpp", "cpp/cp_matrix_solutions.hpp"],
  "onag-ww-ferguson-epilogue": ["cpp/onag_ww_ferguson_epilogue.hpp"]
};

async function loadCppSource(path) {
  let text = cppCache.get(path);
  if (text === undefined) {
    const resp = await fetch(`./${path}`);
    if (!resp.ok) throw new Error(`HTTP ${resp.status}`);
    text = await resp.text();
    cppCache.set(path, text);
  }
  const lines = text.split("\n").length;
  const kb = (new Blob([text]).size / 1024).toFixed(1);
  return { text, lines, kb };
}

async function copyTextWithFeedback(btn, text) {
  if (!btn || !text) return;
  const orig = btn.dataset.origLabel || btn.textContent;
  btn.dataset.origLabel = orig;
  clearTimeout(btn._copyTimer);
  try {
    await navigator.clipboard.writeText(text);
    btn.textContent = "已复制 ✓";
  } catch {
    btn.textContent = "复制失败";
  }
  btn._copyTimer = setTimeout(() => {
    btn.textContent = orig;
  }, 1600);
}

async function renderCppPreview(path, { codeEl, metaEl, metaPrefix = "", isCurrent, onLoaded }) {
  if (!path || !codeEl) return;
  if (metaEl) metaEl.textContent = `${metaPrefix}加载中...`;
  codeEl.textContent = "正在读取源码...";
  try {
    const { text, lines, kb } = await loadCppSource(path);
    if (isCurrent && !isCurrent()) return;
    if (metaEl) metaEl.textContent = `${metaPrefix}${lines} 行 · ${kb} KB`;
    codeEl.innerHTML = highlightCpp(text);
    codeEl.dataset.loadedPath = path;
    onLoaded?.(text);
  } catch (err) {
    if (isCurrent && !isCurrent()) return;
    if (metaEl) metaEl.textContent = `${metaPrefix}读取失败`;
    codeEl.innerHTML = escapeHtml(`无法加载 ${path} (${err.message})`);
    onLoaded?.("");
  }
}

const CHAPTER_GROUPS = {
  overview: "算法库总览",
  "sg-algebra": "I. ICG · SG 代数与图路径",
  "classic-models": "I. ICG · SG 代数与图路径",
  "bipartite-path": "I. ICG · SG 代数与图路径",
  "nimber-field": "I. ICG · SG 代数与图路径",
  "green-hackenbush": "I. ICG · SG 代数与图路径",
  "moore-welter-misere": "I. ICG · SG 代数与图路径",
  "algebraic-counting": "I. ICG · SG 代数与图路径",
  "smith-octal-nimstring": "I. ICG · SG 代数与图路径",
  "cat-and-mouse": "II. 猫鼠追逐与有环追逃",
  "surreal-partizan": "III. 超现实数与不平等",
  "thermography-canonical": "III. 超现实数与不平等",
  "mixed-hackenbush-tartan-loopy": "III. 超现实数与不平等",
  "du-surreal-trees-cutcake": "III. 超现实数与不平等",
  "zero-sum-lp": "IV. 零和 · 一般和 · 合作",
  "stochastic-nonzerosum": "IV. 零和 · 一般和 · 合作",
  "ferguson-zero-sum-complete": "IV. 零和 · 一般和 · 合作",
  "nash-coalitional-solitaire": "IV. 零和 · 一般和 · 合作",
  "sequence-lemke-everett": "IV. 零和 · 一般和 · 合作",
  "ferguson-duels-bargaining-penney": "IV. 零和 · 一般和 · 合作",
  "constructive-modeling": "V. 竞赛实战与原著终章",
  "cp-contest-advanced": "V. 竞赛实战与原著终章",
  "cp-ultimate-dp-positional": "V. 竞赛实战与原著终章",
  "cp-omnibus-complement-ulam": "V. 竞赛实战与原著终章",
  "onag-ww-ferguson-epilogue": "V. 竞赛实战与原著终章",
  "interactive-lab": "交互实验室",
  "problem-index": "真题矩阵索引",
  "cpp-library": "C++20 模板库"
};

let lastReadingId = "sg-algebra";

function setDrawerOpen(open) {
  if (!sidebar) return;
  if (sidebar.classList.contains("is-docked")) {
    sidebar.hidden = false;
    if (drawerBackdrop) drawerBackdrop.hidden = true;
    menuToggle?.setAttribute("aria-expanded", "false");
    return;
  }
  sidebar.hidden = !open;
  if (drawerBackdrop) drawerBackdrop.hidden = !open;
  menuToggle?.setAttribute("aria-expanded", String(open));
  if (open) {
    sidebar.querySelector(".toc-link[aria-current='page']")?.focus({ preventScroll: true });
  }
}

function syncLayoutMode(closeDrawer = false) {
  const isReading = currentChapterId !== "overview";
  const docked = isReading && desktopDockQuery.matches;
  const showRail = isReading && activeHasRail && wideRailQuery.matches;

  document.body.classList.toggle("view-reading", isReading);
  document.body.classList.toggle("view-wide", isReading && contentRoot.classList.contains("is-wide-sheet"));
  pageShell?.classList.toggle("is-catalog", !isReading);
  pageShell?.classList.toggle("is-reading", isReading);
  pageShell?.classList.toggle("has-wide-sheet", isReading && contentRoot.classList.contains("is-wide-sheet"));
  pageShell?.classList.toggle("has-rail", isReading && activeHasRail);
  pageShell?.classList.toggle("has-compact-rail", isReading && activeHasRail && activeCompactRail);

  if (sidebar) {
    sidebar.classList.toggle("is-docked", docked);
    if (docked) {
      sidebar.hidden = false;
      if (drawerBackdrop) drawerBackdrop.hidden = true;
      menuToggle?.setAttribute("aria-expanded", "false");
    } else if (closeDrawer) {
      setDrawerOpen(false);
    }
  }
  if (readingRail) {
    readingRail.hidden = !showRail;
  }
}

function buildToc() {
  tocList.innerHTML = CHAPTERS.map(
    (ch) => `
      <li>
        <a class="toc-link" href="#${ch.id}" data-id="${ch.id}">
          <span class="toc-num">${ch.num}</span>
          <span>${ch.title}</span>
        </a>
      </li>
    `
  ).join("");
}

function buildInlineOutline(ch) {
  const renderToken = ++activeRenderToken;
  activeHasRail = false;
  activeCompactRail = false;
  if (readingRail) readingRail.innerHTML = "";
  if (ch.id === "overview") return;

  const headings = [...contentRoot.querySelectorAll("h2")];
  const headingItems = headings.map((h, i) => {
    const secId = `sec-${i}`;
    h.id = secId;
    return { secId, html: h.innerHTML };
  });

  let inlineLinks = [];
  if (headingItems.length >= 2) {
    const details = document.createElement("details");
    details.className = "inline-outline";
    details.innerHTML = `
      <summary>本页小节目录 · ${headingItems.length} 节</summary>
      <div class="inline-outline-list">${headingItems.map((it) => `<a class="inline-outline-link" href="#${it.secId}" data-sec="${it.secId}">${it.html}</a>`).join("")}</div>
    `;
    const h1 = contentRoot.querySelector("#main-heading");
    if (h1 && h1.nextSibling) {
      h1.parentNode.insertBefore(details, h1.nextSibling);
    }
    inlineLinks = [...details.querySelectorAll(".inline-outline-link")];
  }

  let railLinks = [];
  if (readingRail && ch.id !== "problem-index") {
    const uniqueCpps = [];
    const isSpecialCompact = ch.id === "cpp-library" || ch.id === "interactive-lab";
    if (!isSpecialCompact) {
      const seenCpp = new Set();
      const pushCpp = (path) => {
        if (path && !seenCpp.has(path)) {
          seenCpp.add(path);
          uniqueCpps.push(path);
        }
      };
      (CHAPTER_CPP_MAP[ch.id] || []).forEach(pushCpp);
      contentRoot.querySelectorAll(".code-modal-trigger[data-cpp]").forEach((btn) => pushCpp(btn.dataset.cpp));
    }

    const isCompact = isSpecialCompact || uniqueCpps.length === 0;
    if (headingItems.length > 0 || uniqueCpps.length > 0) {
      activeHasRail = true;
      activeCompactRail = isCompact;

      if (!isCompact) {
        const pillsHtml = headingItems.length > 0 ? `
          <div class="rail-section">
            <p class="rail-heading">本页小节 · ${headingItems.length} 节</p>
            <div class="rail-outline-pills">
              ${headingItems.map((it) => `<a class="rail-outline-pill" href="#${it.secId}" data-sec="${it.secId}">${it.html}</a>`).join("")}
            </div>
          </div>
        ` : "";
        const initialPath = uniqueCpps[0];
        const initialFile = initialPath.split("/").pop();
        const codeHtml = `
          <div class="rail-section">
            <p class="rail-heading">C++20 源码对照 · ${uniqueCpps.length} 个模板</p>
            <div class="rail-tabs" role="tablist" aria-label="本章 C++20 模板">
              ${uniqueCpps.map((p, idx) => `<button type="button" class="rail-tab" role="tab" aria-selected="${idx === 0}" data-cpp="${escapeHtml(p)}">${escapeHtml(p.split("/").pop())}</button>`).join("")}
            </div>
            <div class="rail-code-actions">
              <button type="button" class="copy-btn" data-rail-copy>复制源码</button>
              <button type="button" class="code-modal-trigger" data-rail-modal data-cpp="${escapeHtml(initialPath)}">完整弹窗 ↗</button>
              <a class="copy-btn" data-rail-dl href="./${escapeHtml(initialPath)}" download="${escapeHtml(initialFile)}">下载</a>
              <span class="rail-code-meta" data-rail-meta>加载中...</span>
            </div>
            <pre class="rail-code-box"><code class="language-cpp" data-rail-code>正在读取源码...</code></pre>
          </div>
        `;
        readingRail.innerHTML = pillsHtml + codeHtml;

        const tabs = [...readingRail.querySelectorAll(".rail-tab")];
        const copyBtn = readingRail.querySelector("[data-rail-copy]");
        const modalBtn = readingRail.querySelector("[data-rail-modal]");
        const dlLink = readingRail.querySelector("[data-rail-dl]");
        const metaEl = readingRail.querySelector("[data-rail-meta]");
        const codeEl = readingRail.querySelector("[data-rail-code]");
        let activeCpp = initialPath;
        let currentRaw = "";
        let tabSeq = 0;

        const loadTab = (path) => {
          activeCpp = path;
          const myTabSeq = ++tabSeq;
          const fname = path.split("/").pop();
          if (modalBtn) modalBtn.dataset.cpp = path;
          if (dlLink) {
            dlLink.href = `./${path}`;
            dlLink.setAttribute("download", fname);
          }
          currentRaw = "";
          renderCppPreview(path, {
            codeEl,
            metaEl,
            isCurrent: () => renderToken === activeRenderToken && myTabSeq === tabSeq,
            onLoaded: (raw) => { currentRaw = raw; }
          });
        };

        tabs.forEach((tab) => {
          tab.addEventListener("click", () => {
            tabs.forEach((t) => t.setAttribute("aria-selected", String(t === tab)));
            loadTab(tab.dataset.cpp);
          });
        });
        copyBtn?.addEventListener("click", () => copyTextWithFeedback(copyBtn, currentRaw));
        readingRail.onRailSync = () => {
          if (codeEl && codeEl.dataset.loadedPath !== activeCpp) loadTab(activeCpp);
        };
        if (wideRailQuery.matches) loadTab(initialPath);
      } else {
        const sectionsHtml = headingItems.length > 0 ? `
          <div class="rail-section">
            <p class="rail-heading">本页小节 · ${headingItems.length} 节</p>
            <div class="rail-outline-list">
              ${headingItems.map((it) => `<a class="rail-outline-link" href="#${it.secId}" data-sec="${it.secId}">${it.html}</a>`).join("")}
            </div>
          </div>
        ` : "";
        const kbdHtml = `
          <div class="rail-section">
            <p class="rail-heading">快捷导航</p>
            <div class="rail-kbd">
              <span><kbd>/</kbd> 全局搜索专题</span>
              <span><kbd>[</kbd> / <kbd>]</kbd> 切换上下章</span>
            </div>
          </div>
        `;
        readingRail.innerHTML = sectionsHtml + kbdHtml;
        readingRail.onRailSync = null;
      }

      railLinks = [...readingRail.querySelectorAll(".rail-outline-link, .rail-outline-pill")];
    } else {
      readingRail.onRailSync = null;
    }
  }

  const allLinks = [...inlineLinks, ...railLinks];
  allLinks.forEach((link) => {
    link.addEventListener("click", (ev) => {
      ev.preventDefault();
      document.getElementById(link.dataset.sec)?.scrollIntoView({ behavior: "smooth", block: "start" });
    });
  });

  if (sectionObserver) sectionObserver.disconnect();
  if ("IntersectionObserver" in window && headings.length > 0 && allLinks.length > 0) {
    sectionObserver = new IntersectionObserver((entries) => {
      const visible = entries.filter((e) => e.isIntersecting).sort((a, b) => a.boundingClientRect.top - b.boundingClientRect.top);
      if (!visible.length) return;
      const activeId = visible[0].target.id;
      allLinks.forEach((a) => {
        const match = a.dataset.sec === activeId;
        a.classList.toggle("is-active", match);
        if (match) a.setAttribute("aria-current", "location");
        else a.removeAttribute("aria-current");
      });
    }, { rootMargin: "-15% 0px -70% 0px", threshold: 0 });
    headings.forEach((h) => sectionObserver.observe(h));
  }
}

function renderMath() {
  if (typeof window.renderMathInElement === "function") {
    const opts = {
      delimiters: [
        { left: "$$", right: "$$", display: true },
        { left: "$", right: "$", display: false }
      ],
      throwOnError: false
    };
    window.renderMathInElement(contentRoot, opts);
    if (readingRail && !readingRail.hidden) {
      window.renderMathInElement(readingRail, opts);
    }
  }
}

function bindCopyButtons() {
  contentRoot.querySelectorAll("[data-copy]").forEach((btn) => {
    btn.addEventListener("click", () => {
      const code = btn.closest(".code-block")?.querySelector("pre")?.textContent ?? "";
      copyTextWithFeedback(btn, code);
    });
  });
}

function initOverviewCatalog() {
  const aside = contentRoot.querySelector(".catalog-aside");
  const catBtns = [...contentRoot.querySelectorAll(".catalog-aside button[data-cat]")];
  const groups = [...contentRoot.querySelectorAll(".cat-group")];
  const rows = [...contentRoot.querySelectorAll(".cat-row")];
  const searchEl = contentRoot.querySelector("#cat-search");
  const tierEl = contentRoot.querySelector("#cat-tier");
  const countEl = contentRoot.querySelector("#cat-count");
  const resetEl = contentRoot.querySelector("#cat-reset");
  const emptyEl = contentRoot.querySelector("#cat-empty");
  const previewEl = contentRoot.querySelector("#catalog-preview");
  if (!aside || !groups.length) return;

  const totalCount = rows.length;
  const chMap = Object.fromEntries(CHAPTERS.map((c) => [c.id, c]));
  rows.forEach((r) => {
    const cid = r.getAttribute("href")?.slice(1);
    const ch = chMap[cid];
    r.dataset.search = `${r.textContent} ${ch?.summary || ""} ${(ch?.keywords || []).join(" ")}`.toLowerCase();
  });

  let activeCat = -1;
  let previewRow = null;
  let previewSeq = 0;

  function setPreviewRow(row, forceLoad = false) {
    if (!previewEl) return;
    if (row === previewRow && !forceLoad) return;
    previewRow = row;
    rows.forEach((r) => r.classList.toggle("is-previewing", r === row));

    if (!row) {
      previewEl.innerHTML = `<p class="rail-heading">专题速览</p><p>未找到匹配的博弈专题，请调整左侧筛选条件或清空搜索词。</p>`;
      return;
    }

    const cid = row.getAttribute("href")?.slice(1) || "";
    const ch = chMap[cid];
    const title = row.querySelector("b")?.textContent?.trim() || ch?.title || cid;
    const file = row.querySelector("code")?.textContent?.trim() || "";
    const cppPath = file ? `cpp/${file}` : (CHAPTER_CPP_MAP[cid]?.[0] || "");
    const timeText = row.querySelector(".cat-time")?.textContent?.trim() || "";
    const tierHtml = row.querySelector(".tier-pill")?.outerHTML || "";
    const catGroupTitle = CHAPTER_GROUPS[cid] || "竞赛博弈专题";

    previewEl.innerHTML = `
      <div class="catalog-preview-head">
        <span class="rail-heading">${escapeHtml(catGroupTitle)}${ch ? ` · 第 ${escapeHtml(ch.num)} 章` : ""}</span>
        <span>${tierHtml}</span>
      </div>
      <h3>${escapeHtml(title)}</h3>
      <p>${escapeHtml(ch?.summary || "进入专题查看完整数学推导、例题证明与 C++20 模板。")}</p>
      <div class="rail-code-actions">
        <a class="btn primary" href="#${escapeHtml(cid)}">进入专题 →</a>
        ${cppPath ? `
          <button type="button" class="copy-btn" data-preview-copy>复制模板</button>
          <button type="button" class="code-modal-trigger" data-cpp="${escapeHtml(cppPath)}">弹窗查看 ↗</button>
          <a class="copy-btn" href="./${escapeHtml(cppPath)}" download="${escapeHtml(cppPath.split("/").pop())}">下载</a>
          <span class="rail-code-meta" data-preview-meta>${timeText ? `${escapeHtml(timeText)} · ` : ""}加载中...</span>
        ` : ""}
      </div>
      ${cppPath ? `<pre class="rail-code-box"><code class="language-cpp" data-preview-code>正在读取 ${escapeHtml(cppPath)}...</code></pre>` : ""}
    `;

    bindCodeModalTriggers(previewEl);

    if (!cppPath) return;
    const copyBtn = previewEl.querySelector("[data-preview-copy]");
    const metaEl = previewEl.querySelector("[data-preview-meta]");
    const codeEl = previewEl.querySelector("[data-preview-code]");
    let previewRaw = "";
    copyBtn?.addEventListener("click", () => copyTextWithFeedback(copyBtn, previewRaw));

    if (!wideRailQuery.matches) return;
    const mySeq = ++previewSeq;
    const overviewToken = activeRenderToken;
    renderCppPreview(cppPath, {
      codeEl,
      metaEl,
      metaPrefix: timeText ? `${timeText} · ` : "",
      isCurrent: () => currentChapterId === "overview" && overviewToken === activeRenderToken && mySeq === previewSeq,
      onLoaded: (raw) => { previewRaw = raw; }
    });
  }

  if (previewEl) {
    previewEl.onPreviewSync = () => {
      if (previewRow && !previewEl.querySelector("[data-preview-code]")?.dataset.loadedPath) {
        setPreviewRow(previewRow, true);
      }
    };
  }

  function applyCatalogFilter() {
    const q = (searchEl?.value || "").trim().toLowerCase();
    const tier = Number(tierEl?.value || 0);
    const tokens = q ? q.split(/\s+/).filter(Boolean) : [];
    let totalVisible = 0;

    groups.forEach((grp) => {
      const gi = Number(grp.dataset.group);
      const grpMatch = activeCat === -1 || activeCat === gi;
      let grpVis = 0;
      grp.querySelectorAll(".cat-row").forEach((row) => {
        const tierOk = !tier || Number(row.dataset.tier) === tier;
        const kwOk = tokens.every((tk) => (row.dataset.search || "").includes(tk));
        const show = grpMatch && tierOk && kwOk;
        row.hidden = !show;
        if (show) { grpVis++; totalVisible++; }
      });
      grp.hidden = grpVis === 0;
      const small = grp.querySelector("h2 small");
      if (small) small.textContent = String(grpVis);
    });
    if (emptyEl) emptyEl.hidden = totalVisible > 0;
    if (countEl) countEl.textContent = `显示 ${totalVisible} / ${totalCount} 篇`;
    if (resetEl) resetEl.hidden = activeCat === -1 && !q && !tier;

    if (!previewRow || previewRow.hidden) {
      setPreviewRow(rows.find((r) => !r.hidden) || null, true);
    }
  }

  rows.forEach((row) => {
    row.addEventListener("mouseenter", () => setPreviewRow(row));
    row.addEventListener("focusin", () => setPreviewRow(row));
  });

  catBtns.forEach((btn) => {
    btn.addEventListener("click", () => {
      activeCat = Number(btn.dataset.cat);
      catBtns.forEach((b) => b.classList.toggle("active", b === btn));
      applyCatalogFilter();
    });
  });
  searchEl?.addEventListener("input", applyCatalogFilter);
  searchEl?.addEventListener("keydown", (ev) => {
    if (ev.key === "Escape" && searchEl.value) {
      ev.preventDefault();
      searchEl.value = "";
      applyCatalogFilter();
    }
  });
  tierEl?.addEventListener("change", applyCatalogFilter);
  resetEl?.addEventListener("click", () => {
    activeCat = -1;
    catBtns.forEach((b) => b.classList.toggle("active", Number(b.dataset.cat) === -1));
    if (searchEl) searchEl.value = "";
    if (tierEl) tierEl.value = "0";
    applyCatalogFilter();
  });
  applyCatalogFilter();
}

function updateTopNav(chId) {
  const isSpecial = ["overview", "interactive-lab", "problem-index", "cpp-library"].includes(chId);
  if (!isSpecial) lastReadingId = chId;
  const readingNav = topNavLinks.find((a) => a.dataset.nav === "reading");
  if (readingNav) readingNav.href = `#${lastReadingId}`;

  topNavLinks.forEach((a) => {
    const navKey = a.dataset.nav;
    const isCurrent = navKey === chId || (navKey === "reading" && !isSpecial);
    a.classList.toggle("current", isCurrent);
  });
}

function renderChapter(id) {
  if (sectionObserver) {
    sectionObserver.disconnect();
    sectionObserver = null;
  }
  const idx = CHAPTERS.findIndex((c) => c.id === id);
  const currentIdx = idx >= 0 ? idx : 0;
  currentChapterIdx = currentIdx;
  const ch = CHAPTERS[currentIdx];
  currentChapterId = ch.id;
  const isOverview = ch.id === "overview";
  const isWideSheet = ["interactive-lab", "problem-index", "cpp-library"].includes(ch.id);

  contentRoot.classList.toggle("is-catalog", isOverview);
  contentRoot.classList.toggle("reading-sheet", !isOverview);
  contentRoot.classList.toggle("is-wide-sheet", isWideSheet);

  const prev = currentIdx > 0 ? CHAPTERS[currentIdx - 1] : null;
  const next = currentIdx < CHAPTERS.length - 1 ? CHAPTERS[currentIdx + 1] : null;

  const crumbHtml = isOverview ? "" : `
    <div class="crumb">
      <a href="#overview">算法库</a>
      <span aria-hidden="true">›</span>
      <span>${CHAPTER_GROUPS[ch.id] || "专题正文"}</span>
      <span aria-hidden="true">›</span>
      <span class="crumb-cur">第 ${ch.num} 章</span>
      <button type="button" class="crumb-toc-btn" id="crumb-toc-btn">切换章节 ▾</button>
    </div>
  `;

  const pagerHtml = isOverview ? "" : `
    <nav class="chapter-pager" aria-label="章节翻页">
      ${prev ? `<a class="pager-link" href="#${prev.id}">← ${prev.num}. ${prev.title}</a>` : `<span></span>`}
      ${next ? `<a class="pager-link" href="#${next.id}">${next.num}. ${next.title} →</a>` : `<span></span>`}
    </nav>
  `;

  contentRoot.innerHTML = crumbHtml + ch.html() + pagerHtml;

  tocList.querySelectorAll(".toc-link").forEach((a) => {
    if (a.dataset.id === ch.id) a.setAttribute("aria-current", "page");
    else a.removeAttribute("aria-current");
  });
  updateTopNav(ch.id);

  contentRoot.querySelector("#crumb-toc-btn")?.addEventListener("click", () => setDrawerOpen(sidebar.hidden));

  buildInlineOutline(ch);
  syncLayoutMode(true);
  bindCopyButtons();
  bindCodeModalTriggers();
  renderMath();

  if (ch.id === "overview") {
    initOverviewCatalog();
    renderMath();
  } else if (ch.id === "interactive-lab") {
    initLabs();
    renderMath();
  } else if (ch.id === "problem-index") {
    initProblemMatrix();
    renderMath();
  }

  if (sidebar?.classList.contains("is-docked")) {
    sidebar.querySelector(".toc-link[aria-current='page']")?.scrollIntoView({ block: "nearest" });
  }
  window.scrollTo({ top: 0, behavior: "instant" });
  updateReadingChrome();
}

function updateReadingChrome() {
  const docEl = document.documentElement;
  const maxScroll = Math.max(0, docEl.scrollHeight - window.innerHeight);
  const y = window.scrollY || docEl.scrollTop || 0;
  if (readingProgress) {
    const ratio = maxScroll > 0 ? Math.min(1, Math.max(0, y / maxScroll)) : 0;
    readingProgress.style.transform = `scaleX(${ratio.toFixed(4)})`;
  }
  if (backToTopBtn) {
    backToTopBtn.hidden = y < 360;
  }
}

let scrollRafPending = false;
window.addEventListener("scroll", () => {
  if (scrollRafPending) return;
  scrollRafPending = true;
  requestAnimationFrame(() => {
    scrollRafPending = false;
    updateReadingChrome();
  });
}, { passive: true });
window.addEventListener("resize", updateReadingChrome, { passive: true });

backToTopBtn?.addEventListener("click", () => {
  const reduced = window.matchMedia("(prefers-reduced-motion: reduce)").matches;
  window.scrollTo({ top: 0, behavior: reduced ? "instant" : "smooth" });
});

function currentRouteId() {
  const hash = window.location.hash.replace(/^#/, "");
  return hash || "overview";
}

window.addEventListener("hashchange", () => {
  const id = currentRouteId();
  if (CHAPTERS.some((c) => c.id === id) || id === "overview") {
    renderChapter(id);
  }
});

menuToggle?.addEventListener("click", () => setDrawerOpen(sidebar.hidden));
drawerClose?.addEventListener("click", () => setDrawerOpen(false));
drawerBackdrop?.addEventListener("click", () => setDrawerOpen(false));
desktopDockQuery.addEventListener("change", () => syncLayoutMode(true));
wideRailQuery.addEventListener("change", () => {
  syncLayoutMode(false);
  if (wideRailQuery.matches) {
    if (currentChapterId === "overview") {
      contentRoot.querySelector("#catalog-preview")?.onPreviewSync?.();
    } else {
      readingRail?.onRailSync?.();
    }
  }
  renderMath();
});
document.addEventListener("keydown", (ev) => {
  if (ev.key === "Escape" && sidebar && !sidebar.hidden && !sidebar.classList.contains("is-docked")) {
    setDrawerOpen(false);
  }
});

// Theme switcher
const themeBtns = document.querySelectorAll(".theme-btn");
function applyTheme(mode) {
  if (mode === "auto") document.documentElement.removeAttribute("data-theme");
  else document.documentElement.setAttribute("data-theme", mode);
  localStorage.setItem("cp-game-theme", mode);
  themeBtns.forEach((b) => b.setAttribute("aria-pressed", String(b.dataset.theme === mode)));
}
themeBtns.forEach((b) => b.addEventListener("click", () => applyTheme(b.dataset.theme)));
applyTheme(localStorage.getItem("cp-game-theme") || "light");

// Search / Command Jump
function updateSearch() {
  const q = searchInput.value.trim().toLowerCase();
  if (!q) {
    searchResults.hidden = true;
    searchResults.innerHTML = "";
    return;
  }
  const matches = CHAPTERS.filter((ch) =>
    ch.title.toLowerCase().includes(q) ||
    ch.summary.toLowerCase().includes(q) ||
    ch.keywords.some((k) => k.toLowerCase().includes(q))
  );
  if (matches.length === 0) {
    searchResults.innerHTML = `<div class="search-item">未找到匹配专题</div>`;
  } else {
    searchResults.innerHTML = matches.map((ch) => `
      <button type="button" class="search-item" data-goto="${ch.id}">
        <strong>${ch.num}. ${ch.title}</strong>
        <small>${ch.summary}</small>
      </button>
    `).join("");
  }
  searchResults.hidden = false;
  searchResults.querySelectorAll("[data-goto]").forEach((btn) => {
    btn.addEventListener("click", () => {
      window.location.hash = "#" + btn.dataset.goto;
      searchResults.hidden = true;
      searchInput.value = "";
    });
  });
}

searchInput.addEventListener("input", updateSearch);
searchInput.addEventListener("focus", updateSearch);
searchInput.addEventListener("keydown", (ev) => {
  const items = [...searchResults.querySelectorAll("button.search-item[data-goto]")];
  if (ev.key === "Escape") {
    searchResults.hidden = true;
    searchInput.blur();
  } else if (ev.key === "ArrowDown" && !searchResults.hidden && items.length) {
    ev.preventDefault();
    items[0].focus();
  }
});
searchResults.addEventListener("keydown", (ev) => {
  const items = [...searchResults.querySelectorAll("button.search-item[data-goto]")];
  const curIdx = items.indexOf(document.activeElement);
  if (ev.key === "Escape") {
    searchResults.hidden = true;
    searchInput.focus();
  } else if (ev.key === "ArrowDown" && curIdx >= 0) {
    ev.preventDefault();
    items[(curIdx + 1) % items.length].focus();
  } else if (ev.key === "ArrowUp" && curIdx >= 0) {
    ev.preventDefault();
    if (curIdx === 0) searchInput.focus();
    else items[curIdx - 1].focus();
  }
});
document.addEventListener("click", (ev) => {
  if (!ev.target.closest(".search-box")) searchResults.hidden = true;
});
document.addEventListener("keydown", (ev) => {
  const tag = document.activeElement?.tagName;
  const inForm = ["INPUT", "TEXTAREA", "SELECT"].includes(tag) || document.activeElement?.isContentEditable;
  if ((ev.key === "/" || (ev.key.toLowerCase() === "k" && (ev.metaKey || ev.ctrlKey))) &&
      document.activeElement !== searchInput && !inForm && !codeModal?.open) {
    ev.preventDefault();
    searchInput.focus();
    return;
  }
  if (inForm || codeModal?.open || (sidebar && !sidebar.hidden && !sidebar.classList.contains("is-docked")) || ev.metaKey || ev.ctrlKey) return;
  if (ev.key === "[" || (ev.altKey && ev.key === "ArrowLeft")) {
    if (currentChapterIdx > 0) {
      ev.preventDefault();
      window.location.hash = "#" + CHAPTERS[currentChapterIdx - 1].id;
    }
  } else if (ev.key === "]" || (ev.altKey && ev.key === "ArrowRight")) {
    if (currentChapterIdx < CHAPTERS.length - 1) {
      ev.preventDefault();
      window.location.hash = "#" + CHAPTERS[currentChapterIdx + 1].id;
    }
  }
});

// Native <dialog> code modal viewer
const codeModal = document.getElementById("code-modal");
const codeModalTitle = document.getElementById("code-modal-title");
const codeModalMeta = document.getElementById("code-modal-meta");
const codeModalContent = document.getElementById("code-modal-content");
const codeModalCopy = document.getElementById("code-modal-copy");
const codeModalDl = document.getElementById("code-modal-dl");
const codeModalWrap = document.getElementById("code-modal-wrap");
const codeModalTop = document.getElementById("code-modal-top");
const codeModalBody = codeModal?.querySelector(".code-modal-body");
let activeRawCode = "";

if (codeModal) {
  // Light-dismiss fallback for browsers without closedby="any"
  if (!("closedBy" in HTMLDialogElement.prototype)) {
    codeModal.addEventListener("click", (ev) => {
      if (ev.target === codeModal) codeModal.close();
    });
  }
  codeModalWrap?.addEventListener("click", () => {
    const next = !(codeModalBody?.classList.contains("is-wrapped"));
    codeModalBody?.classList.toggle("is-wrapped", next);
    codeModalWrap.setAttribute("aria-pressed", String(next));
  });
  codeModalTop?.addEventListener("click", () => {
    codeModalBody?.scrollTo({ top: 0, behavior: "smooth" });
  });
  codeModalCopy?.addEventListener("click", () => copyTextWithFeedback(codeModalCopy, activeRawCode));
}

async function openCodeModal(path) {
  if (!codeModal) return;
  const filename = path.split("/").pop();
  codeModalTitle.textContent = path;
  codeModalMeta.textContent = "加载中...";
  codeModalContent.textContent = "正在读取源码...";
  codeModalDl.href = `./${path}`;
  codeModalDl.setAttribute("download", filename);
  activeRawCode = "";
  codeModalBody?.scrollTo({ top: 0, behavior: "instant" });
  codeModal.showModal();

  try {
    const { text, lines, kb } = await loadCppSource(path);
    activeRawCode = text;
    codeModalMeta.textContent = `${lines} 行 · ${kb} KB`;
    codeModalContent.innerHTML = highlightCpp(text);
  } catch (err) {
    codeModalMeta.textContent = "读取失败";
    codeModalContent.innerHTML = escapeHtml(`无法加载 ${path} (${err.message})，请尝试直接点击右上角「下载文件」或下载完整 zip 压缩包。`);
  }
}

function bindCodeModalTriggers(scope = document) {
  scope.querySelectorAll(".code-modal-trigger").forEach((btn) => {
    if (btn.dataset.modalBound) return;
    btn.dataset.modalBound = "1";
    btn.addEventListener("click", () => openCodeModal(btn.dataset.cpp));
  });
}

buildToc();
renderChapter(currentRouteId());
