export function escapeHtml(str) {
  return str
    .replace(/&/g, "&amp;")
    .replace(/</g, "&lt;")
    .replace(/>/g, "&gt;")
    .replace(/"/g, "&quot;");
}

export function highlightCpp(code) {
  const escaped = escapeHtml(code.trim());
  const tokens = [];
  const mask = (cls, text) => {
    const id = `\u0000TOK${tokens.length}\u0000`;
    tokens.push(`<span class="${cls}">${text}</span>`);
    return id;
  };
  let out = escaped
    .replace(/(\/\/[^\n]*)/g, (_, m) => mask("tok-cmt", m))
    .replace(/(&quot;[^&]*?&quot;)/g, (_, m) => mask("tok-str", m))
    .replace(/\b(template|typename|class|struct|enum|namespace|using|static|constexpr|inline|explicit|friend|operator|const|noexcept|return|if|else|for|while|auto|true|false|break|continue|switch|case|void|public|private|pragma)\b/g, '<span class="tok-kw">$1</span>')
    .replace(/\b(int|long|unsigned|double|bool|char|ull|uint64_t|__int128|std|vector|array|queue|priority_queue|map|pair|string|limits|numeric_limits|Outcome|Nimber64|DyadicRational|NumberAndStar|GraphGame|CatAndMouseGame|WeightedGraphGame|GraphPathGame|GreenHackenbush)\b/g, '<span class="tok-type">$1</span>')
    .replace(/\b(0x[0-9a-fA-F]+|\d+(?:\.\d+)?(?:ULL|LL|U|L)?)\b/g, '<span class="tok-num">$1</span>');
  out = out.replace(/\u0000TOK(\d+)\u0000/g, (_, idx) => tokens[Number(idx)]);
  return out;
}

export function renderCodeBlock(title, code) {
  return `
    <div class="code-block">
      <div class="code-header">
        <span class="code-title">${escapeHtml(title)}</span>
        <button type="button" class="copy-btn" data-copy>复制代码</button>
      </div>
      <pre><code>${highlightCpp(code)}</code></pre>
    </div>
  `;
}
