"""Compare time-tree lifetimes with a direct scan of the live lines."""
from random import Random


def brute_case():
    rng = Random(678)
    ops, answers, active = [], [], {}
    for i in range(1, 2501):
        op = rng.randrange(3)
        if op == 0:
            a, b = rng.randint(-15, 15), rng.randint(-30, 30)
            ops.append(f"1 {a} {b}")
            active[i] = (a, b)
        elif op == 1 and active:
            j = rng.choice(list(active))
            ops.append(f"2 {j}")
            del active[j]
        else:
            x = rng.randint(-20, 20)
            ops.append(f"3 {x}")
            answers.append(str(max((a*x+b for a, b in active.values()), default="EMPTY SET")))
    return "\n".join([str(len(ops)), *ops]) + "\n", "\n".join(answers) + "\n"
