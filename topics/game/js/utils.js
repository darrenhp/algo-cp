// 转义讲解中的源代码和标题，避免被浏览器解析为标签。
export function escapeHtml(str) {
  return str
    .replace(/&/g, "&amp;")
    .replace(/</g, "&lt;")
    .replace(/>/g, "&gt;")
    .replace(/"/g, "&quot;");
}

// 一次扫描标记 C++ 词法单元，避免再匹配生成的 HTML 属性。
const CPP_TOKEN_RE = new RegExp(
  [
    "(\\/\\/[^\\n]*)",                                       // 1 行注释
    "(&quot;[^&]*?&quot;)",                                   // 2 字符串字面量
    "(^#(?:pragma|include)\\b|#(?:pragma|include)\\b)",       // 3 预处理指令
    "\\b(template|typename|class|struct|enum|namespace|using|static|constexpr|inline|explicit|friend|operator|const|noexcept|return|if|else|for|while|auto|true|false|break|continue|switch|case|void|public|private)\\b", // 4 关键字
    "\\b(int|long|unsigned|double|bool|char|ull|uint64_t|uint32_t|uint16_t|uint8_t|__int128|std|vector|array|queue|priority_queue|map|set|unordered_map|pair|string|optional|limits|numeric_limits|Outcome|Nimber64|NimberLog|DyadicRational|NumberAndStar|Rational|PLBoundary|Thermograph|PartizanArena|OctalGameSolver|SmithLoopySG|MisereQuotientSolver|NimstringSolver|MatrixGameSolution|NashEquilibrium|ShapleyStochasticGame|ExtensiveZeroSumTree|CoalitionalGame|ShannonSwitchingGame|PegSolitaireSolver|ExactCoverDLX|GameOfLifeGrid|ChompRectSolver|EverySG|WinLoseDAGGame|XorTrieSG|MultiPlayerDAGGame|GraphGame|CatAndMouseGame|WeightedGraphGame|GraphPathGame|GreenHackenbush|SequenceFormGame|SequenceFormSolution|EverettRecursiveGame|EverettSolution|ContinuousPokerDiscretized|UniformPokerSolution|MixedHackenbush|HackenbushColor|TartanMove|LoopyPartizanSolver|SylverCoinageSolver|EpsteinOutcome|HareAndHoundsSolver|DPofGamesCounter|ABDotCounts|MakerBreakerSolver|SegTreeNim|PassNimSolver|AlphaBetaSearcher|SearchResult|SeatingCouplesSolver|DyadicSparseVal|BlueRedTreeHackenbush|OrdinalBracketHackenbush|DuelSolution|BlottoSolution|CorrelatedEquilibrium|VotingPowerIndices|RichmanBiddingGame|NimberLinAlg|ComplementDAGSG|DAGLayerMove|UlamLiarSearcher|GeneralCopsAndRobbers|CompoundGameEngine|FoxAndGeeseSolver|TUCoopSolution|AllInEndgameSolution|TwoPhaseSimplex|LinearProgram|ProofNumberSearch|CFRPlusSolver|MCTSSearcher|RectSplitSG|QuotientMonoid)\\b", // 5 类型
    "\\b(0x[0-9a-fA-F]+|\\d+(?:\\.\\d+)?(?:ULL|LL|U|L)?)\\b" // 6 数值
  ].join("|"),
  "gm"
);

// 为调用示例按词法类别添加配色。
export function highlightCpp(code) {
  const escaped = escapeHtml(code.trim());
  // 把每个匹配结果放入对应类别的行内元素。
  return escaped.replace(CPP_TOKEN_RE, (m, cmt, str, pp, kw, ty, num) => {
    if (cmt) return `<span class="tok-cmt">${cmt}</span>`;
    if (str) return `<span class="tok-str">${str}</span>`;
    if (pp) return `<span class="tok-kw">${pp}</span>`;
    if (kw) return `<span class="tok-kw">${kw}</span>`;
    if (ty) return `<span class="tok-type">${ty}</span>`;
    if (num) return `<span class="tok-num">${num}</span>`;
    return m;
  });
}

// 将每段调用示例与所需模板一并登记，用于正文、源码页签和 C++23 回归测试。
export function renderChapter({id, title, summary, html, num, keywords = [], templates = {}}, titles) {
  const examples = [], files = {};
  for (const [name, label] of Object.entries(templates)) files['game/' + name] = label;
  // 依赖按传入顺序显示，第一项是示例的主模板。
  function example(title, refs, code) {
    // 对齐测试使用的模板键和网站源码路径。
    const sources = Object.keys(refs).map(name => 'game/' + name);
    // 为每个已登记的模板生成可切换到源码的按钮。
    const buttons = Object.entries(refs).map(([name, label]) => {
      files['game/' + name] = label;
      return `<button type="button" data-cpp="game/${name}.hpp" title="game/${name}.hpp">${escapeHtml(label)}</button>`;
    });
    examples.push({source: sources[0], example_deps: sources.slice(1), example: code.trim()});
    return `<div class="code-block">
      <div class="code-header">
        <strong>${escapeHtml(title)}</strong>
        <button type="button" data-copy>复制示例</button>
      </div>
      <pre><code>${highlightCpp(code)}</code></pre>
      <div class="example-files">所需模板 ${buttons.join(' ')}</div>
    </div>`;
  }
  const body = html(example, titles);
  return {id, title, summary, html: body, keywords, num: Number(num), examples, files};
}
