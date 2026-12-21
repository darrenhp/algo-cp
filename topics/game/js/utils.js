export function escapeHtml(str) {
  return str
    .replace(/&/g, "&amp;")
    .replace(/</g, "&lt;")
    .replace(/>/g, "&gt;")
    .replace(/"/g, "&quot;");
}

// Single-pass C++ syntax highlighter: never double-matches emitted HTML attributes
const CPP_TOKEN_RE = new RegExp(
  [
    "(\\/\\/[^\\n]*)",                                       // 1: line comment
    "(&quot;[^&]*?&quot;)",                                   // 2: string literal
    "(^#(?:pragma|include)\\b|#(?:pragma|include)\\b)",       // 3: preprocessor
    "\\b(template|typename|class|struct|enum|namespace|using|static|constexpr|inline|explicit|friend|operator|const|noexcept|return|if|else|for|while|auto|true|false|break|continue|switch|case|void|public|private)\\b", // 4: keyword
    "\\b(int|long|unsigned|double|bool|char|ull|uint64_t|uint32_t|uint16_t|uint8_t|__int128|std|vector|array|queue|priority_queue|map|set|unordered_map|pair|string|optional|limits|numeric_limits|Outcome|Nimber64|NimberLog|DyadicRational|NumberAndStar|Rational|PLBoundary|Thermograph|PartizanArena|OctalGameSolver|SmithLoopySG|MisereQuotientSolver|NimstringSolver|MatrixGameSolution|NashEquilibrium|ShapleyStochasticGame|ExtensiveZeroSumTree|CoalitionalGame|ShannonSwitchingGame|PegSolitaireSolver|ExactCoverDLX|GameOfLifeGrid|ChompRectSolver|EverySG|WinLoseDAGGame|XorTrieSG|MultiPlayerDAGGame|GraphGame|CatAndMouseGame|WeightedGraphGame|GraphPathGame|GreenHackenbush|SequenceFormGame|SequenceFormSolution|EverettRecursiveGame|EverettSolution|ContinuousPokerDiscretized|UniformPokerSolution|MixedHackenbush|HackenbushColor|TartanMove|LoopyPartizanSolver|SylverCoinageSolver|EpsteinOutcome|HareAndHoundsSolver|DPofGamesCounter|ABDotCounts|MakerBreakerSolver|SegTreeNim|PassNimSolver|AlphaBetaSearcher|SearchResult|SeatingCouplesSolver|DyadicSparseVal|BlueRedTreeHackenbush|OrdinalBracketHackenbush|DuelSolution|BlottoSolution|CorrelatedEquilibrium|VotingPowerIndices|RichmanBiddingGame|NimberLinAlg|ComplementDAGSG|DAGLayerMove|UlamLiarSearcher|GeneralCopsAndRobbers|CompoundGameEngine|FoxAndGeeseSolver|TUCoopSolution|AllInEndgameSolution|TwoPhaseSimplex|LinearProgram|ProofNumberSearch|CFRPlusSolver|MCTSSearcher|RectSplitSG|QuotientMonoid)\\b", // 5: type
    "\\b(0x[0-9a-fA-F]+|\\d+(?:\\.\\d+)?(?:ULL|LL|U|L)?)\\b" // 6: number
  ].join("|"),
  "gm"
);

export function highlightCpp(code) {
  const escaped = escapeHtml(code.trim());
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
