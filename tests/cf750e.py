"""Enumerate retained subsequences independently of the matrix implementation."""
from functools import lru_cache
from itertools import product


@lru_cache(None)
def answer(s):
    def contains(t, pattern):
        it = iter(t)
        return all(c in it for c in pattern)

    best = len(s) + 1
    for mask in range(1 << len(s)):
        t = "".join(c for i, c in enumerate(s) if (mask >> i) & 1)
        if contains(t, "2017") and not contains(t, "2016"):
            best = min(best, len(s) - len(t))
    return best if best <= len(s) else -1


def brute_case():
    strings = ["201676", "20162017", "20172016", "226001617", "21017"]
    strings += ["".join(t) for t in product("20167", repeat=5)]
    parts = []
    answers = []
    offset = 0
    for s in strings:
        parts.append(f"{offset + 1} {offset + len(s)}")
        answers.append(str(answer(s)))
        offset += len(s)
    data = [f"{offset} {len(parts)}", "".join(strings), *parts]
    return "\n".join(data) + "\n", "\n".join(answers) + "\n"
