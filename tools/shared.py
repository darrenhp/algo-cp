"""Keep guarded copies in standalone snippets identical to the public headers."""
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[1] / "snippets"


def blocks(text):
    stack = []
    for token in re.finditer(r'^#(if\w*|endif)\b[^\n]*', text, re.M):
        if token[1] != 'endif':
            stack.append(token)
            continue
        start = stack.pop()
        if start[0].startswith('#ifndef CPG_'):
            yield start[0].split()[1], start.start(), token.end()


def sync(write=False):
    sources = {p: p.read_text() for p in ROOT.glob('*/*.hpp')}
    # Each duplicate has one explicit owner, independent of file sizes.
    owners = {
        "CPG_HLD": "hld",
        "CPG_GRAPH_BIPARTITE_MATCHING_HPP": "bipartite_matching",
        "CPG_GRAPH_STRONGLY_CONNECTED_COMPONENTS_HPP": "strongly_connected_components",
        "CPG_GRAPH_SHORTEST_PATH_HPP": "shortest_path",
        "CPG_FLOW_MAXFLOW_HPP": "maxflow",
        "CPG_EI_GRAPH_FLOW_BIPARTITE_FLOW_HPP": "bipartite_cover",
        "CPG_EI_STRUCTURE_UNION_FIND_UNION_FIND_HPP": "boruvka",
        "CPG_EI_GRAPH_GRAPH_TEMPLATE_HPP": "tree_diameter",
    }
    known = {}
    for p in sources:
        for key, lo, hi in blocks(sources[p]):
            if key not in owners:
                continue
            if p.stem == owners[key]:
                known[key] = p, sources[p][lo:hi]
    for p, original in sources.items():
        text = original
        for key, lo, hi in sorted(blocks(original), key=lambda x: -x[1]):
            if key not in owners:
                continue
            owner, canonical = known[key]
            if canonical == original[lo:hi]:
                continue
            if not write:
                raise ValueError(f"{key}: {p} differs from {owner}. Run python3 tools/shared.py --sync")
            text = text[:lo] + canonical + text[hi:]
        if text != original:
            p.write_text(text)


if __name__ == '__main__':
    if '--sync' in sys.argv:
        sync(True)
    sync()
