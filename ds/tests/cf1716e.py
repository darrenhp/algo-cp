"""Physically swap halves and enumerate all subarray sums, including the empty one."""
from random import Random


def brute_case():
    rng = Random(1716)
    a = [rng.randint(-10, 10) for _ in range(64)]
    ops = [rng.randrange(6) for _ in range(300)]
    data = ["6", " ".join(map(str, a)), str(len(ops)), *map(str, ops)]
    answers = []
    for k in ops:
        b = 1 << k
        for l in range(0, len(a), 2*b):
            a[l:l+2*b] = a[l+b:l+2*b] + a[l:l+b]
        best = 0
        for l in range(len(a)):
            total = 0
            for x in a[l:]:
                total += x
                best = max(best, total)
        answers.append(str(best))
    return "\n".join(data) + "\n", "\n".join(answers) + "\n"
