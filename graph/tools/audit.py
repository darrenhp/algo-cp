"""Reproducible source inventory. Compile and run contracts via build.py --standalone."""

import argparse
from collections import Counter
import csv
import re
import sys

from build import catalog
from shared import SOURCE, bundle, public_headers, LOCAL, SYSTEM


def inventory(items):
    for x in items:
        text = x["code"]
        api = x["api"]
        if LOCAL.search(text) or len(set(SYSTEM.findall(text))) != len(
            SYSTEM.findall(text)
        ):
            raise ValueError(f"{x['id']}: unexpected or repeated include")
        yield {
            "template": x["id"],
            "category": x["category"],
            "entry": api["entry"],
            "calls": " ".join(api["calls"]),
            "reuse": api["reset"] or "-",
            "module_lines": len(
                (SOURCE / x["category"] / (x["id"] + ".hpp")).read_text().splitlines()
            ),
            "snippet_lines": x["lines"],
            "bytes": len(text.encode()),
            "dependencies": " ".join(x["dependencies"]),
            "solution": bool(x.get("solution")),
        }


def report(tsv):
    rows = sorted(inventory(catalog()), key=lambda r: -r["snippet_lines"])
    combined, files = bundle(public_headers())
    guards = Counter(re.findall(r"^#ifndef (CPG_\w+)", combined, re.M))
    repeated = [g for g, n in guards.items() if n > 1]
    if repeated:
        raise ValueError(f"Repeated guards in combined source: {repeated}")
    if tsv:
        writer = csv.DictWriter(sys.stdout, delimiter="\t", fieldnames=list(rows[0]))
        writer.writeheader()
        writer.writerows(rows)
        return
    print(
        len(rows),
        "templates,",
        sum(x["reuse"] != "-" for x in rows),
        "replay examples,",
        sum(x["solution"] for x in rows),
        "verified programs",
    )
    print(
        "Separate:",
        sum(x["snippet_lines"] for x in rows),
        "lines,",
        sum(x["bytes"] for x in rows),
        "bytes",
    )
    print(
        "Combined:",
        len(combined.splitlines()),
        "lines,",
        len(combined.encode()),
        "bytes across",
        len(files),
        "modules",
    )
    print("Largest standalone templates (lines, module lines, dependency count)")
    for r in rows[:10]:
        print(
            f"{r['snippet_lines']:5} {r['module_lines']:5} {len(r['dependencies'].split()):3}  {r['template']}"
        )


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--tsv", action="store_true")
    report(parser.parse_args().tsv)
