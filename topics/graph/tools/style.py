"""Catch dense control flow without rejecting short filtered loops."""

import re

LITERALS = re.compile(
    r"""//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'""", re.DOTALL
)


def issue(line):
    if len(re.findall(r"\b(?:for|while)\s*\(", line)) > 1:
        return "put each loop on its own line"
    if re.search(r";\s*else\b", line):
        return "put else on its own line"
    if not re.match(r"\s*(?:else\b|(?:if|for|while)\s*\()", line):
        return
    # Ignore argument lists, loop headers, structured bindings and initializers.
    # Remove simple type argument lists from the inside out.
    while True:
        line, count = re.subn(r"(?<=[\w:])<[^<>;(){}]*>", "", line)
        if not count:
            break
    depth = 0
    for char in line:
        if char in "([{":
            depth += 1
        elif char in ")]}":
            depth -= 1
        elif char == "," and depth == 0:
            return "use a block for multiple operations"


def check_style(path, code):
    stripped = LITERALS.sub(lambda m: "\n" * m[0].count("\n"), code)
    for number, line in enumerate(stripped.splitlines(), 1):
        reason = issue(line)
        if reason:
            raise ValueError(f"{path}:{number}: {reason}\n{line}")
