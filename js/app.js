import { ICG_CHAPTERS } from "./chapters-icg.js";
import { ADVANCED_CHAPTERS } from "./chapters-advanced.js";
import { initLabs } from "./lab-interactive.js";

const CHAPTERS = [...ICG_CHAPTERS, ...ADVANCED_CHAPTERS];

const tocList = document.getElementById("toc-list");
const contentRoot = document.getElementById("content-root");
const sidebar = document.getElementById("sidebar");
const menuToggle = document.getElementById("menu-toggle");
const searchInput = document.getElementById("topic-search");
const searchResults = document.getElementById("search-results");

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

function renderMath() {
  if (typeof window.renderMathInElement === "function") {
    window.renderMathInElement(contentRoot, {
      delimiters: [
        { left: "$$", right: "$$", display: true },
        { left: "$", right: "$", display: false }
      ],
      throwOnError: false
    });
  }
}

function bindCopyButtons() {
  contentRoot.querySelectorAll("[data-copy]").forEach((btn) => {
    btn.addEventListener("click", async () => {
      const code = btn.closest(".code-block")?.querySelector("pre")?.textContent ?? "";
      try {
        await navigator.clipboard.writeText(code);
        const orig = btn.textContent;
        btn.textContent = "已复制 ✓";
        setTimeout(() => { btn.textContent = orig; }, 1600);
      } catch {
        btn.textContent = "复制失败";
      }
    });
  });
}

function renderChapter(id) {
  const idx = CHAPTERS.findIndex((c) => c.id === id);
  const currentIdx = idx >= 0 ? idx : 0;
  const ch = CHAPTERS[currentIdx];

  const prev = currentIdx > 0 ? CHAPTERS[currentIdx - 1] : null;
  const next = currentIdx < CHAPTERS.length - 1 ? CHAPTERS[currentIdx + 1] : null;

  const pagerHtml = `
    <nav class="chapter-pager" aria-label="章节翻页">
      ${prev ? `<a class="pager-link" href="#${prev.id}">← ${prev.num}. ${prev.title}</a>` : `<span></span>`}
      ${next ? `<a class="pager-link" href="#${next.id}">${next.num}. ${next.title} →</a>` : `<span></span>`}
    </nav>
  `;

  contentRoot.innerHTML = ch.html() + pagerHtml;

  tocList.querySelectorAll(".toc-link").forEach((a) => {
    if (a.dataset.id === ch.id) a.setAttribute("aria-current", "page");
    else a.removeAttribute("aria-current");
  });

  bindCopyButtons();
  renderMath();
  if (ch.id === "interactive-lab") {
    initLabs();
    renderMath();
  }

  // Close mobile drawer on navigate
  sidebar.classList.remove("is-open");
  menuToggle.setAttribute("aria-expanded", "false");
  window.scrollTo({ top: 0, behavior: "instant" });
}

function currentRouteId() {
  const hash = window.location.hash.replace(/^#/, "");
  return hash || "overview";
}

window.addEventListener("hashchange", () => renderChapter(currentRouteId()));

// Mobile drawer toggle
menuToggle.addEventListener("click", () => {
  const open = sidebar.classList.toggle("is-open");
  menuToggle.setAttribute("aria-expanded", String(open));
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
applyTheme(localStorage.getItem("cp-game-theme") || "auto");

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
document.addEventListener("click", (ev) => {
  if (!ev.target.closest(".search-box")) searchResults.hidden = true;
});
document.addEventListener("keydown", (ev) => {
  if ((ev.key === "/" || (ev.key.toLowerCase() === "k" && (ev.metaKey || ev.ctrlKey))) &&
      document.activeElement !== searchInput &&
      !["INPUT", "TEXTAREA"].includes(document.activeElement?.tagName)) {
    ev.preventDefault();
    searchInput.focus();
  }
});

// Boot
buildToc();
renderChapter(currentRouteId());
window.addEventListener("load", renderMath);
