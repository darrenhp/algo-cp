"""Catch nested single-statement control flow and chained edits left by clang-format."""
import json
from pathlib import Path
import tree_sitter_cpp
from tree_sitter import Language, Parser

ROOT = Path(__file__).resolve().parents[1]
PARSER = Parser(Language(tree_sitter_cpp.language()))
CONTROL = {"if_statement", "for_statement", "for_range_loop", "while_statement", "do_statement"}


def sources():
    for path in sorted(ROOT.parents[1].glob("include/ds/*.hpp")):
        yield path, path.read_bytes()
    for pattern in ("examples/*.cpp", "tests/*.cpp", "tests/*.hpp"):
        for path in sorted(ROOT.glob(pattern)):
            yield path.relative_to(ROOT), path.read_bytes()
    for filename, key in (("catalog.json", "example"), ("recipes.json", "body")):
        for row in json.loads((ROOT / "web" / filename).read_text()):
            yield f"web/{filename} [{row['title']}]", row[key].encode()


def issues(source):
    pending = [PARSER.parse(source).root_node]
    while pending:
        node = pending.pop()
        pending.extend(reversed(node.named_children))
        if node.type in CONTROL:
            field = "consequence" if node.type == "if_statement" else "body"
            body = node.child_by_field_name(field)
            if body and body.type in CONTROL:
                yield node.start_point.row + 1, "brace nested control flow"
        elif node.type == "comma_expression" and node.parent.type == "expression_statement":
            yield node.start_point.row + 1, "split comma-separated statements"


def main():
    failed = False
    for name, source in sources():
        for line, message in issues(source):
            print(f"{name}:{line}: {message}")
            failed = True
    return int(failed)


if __name__ == "__main__":
    raise SystemExit(main())
