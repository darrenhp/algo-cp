"""核对三库对照表、源文件和网站示例之间的链接。先执行 scripts/build.py。"""
import json
import re
from collections import Counter, defaultdict
from pathlib import Path
from urllib.parse import unquote

root = Path(__file__).resolve().parents[1]
report = root / 'docs/cross-review.md'
text = report.read_text()
index = (root / 'dist/site-index.js').read_text().split('=', 1)[1].strip().rstrip(';')
site = json.loads(index)
pages = {row['url']: site['entries'][row['source']]
         for row in site['items'].values() if row.get('source') in site['entries']}


def cells(line):
    return [field.strip() for field in line.strip('|').split('|')]


summary = text.split('| 来源 | 上游头文件 |', 1)[1].split('\n\n', 1)[0].splitlines()
categories = cells(summary[0])
counts = defaultdict(Counter)
# maspypy-review.md 的这组记录仅有总数，没有逐项链接。
counts['maspypy']['未评估'] = 9
seen = set()
examples = 0
category = None
for i, line in enumerate(text.splitlines(), 1):
    if line.startswith('## '):
        category = line[3:]
    for target in re.findall(r'\]\((\.\.?/[^)#]+)', line):
        assert (report.parent / target).is_file(), (i, target)
    for url in re.findall(r'\]\(https://darrenhp.github.io/algo-cp/(#[^)]+)\)', line):
        assert url in pages, (i, url)
        if '/blob/' in line:
            assert f'(../include/{pages[url]})' in line, (i, url, pages[url])
        examples += 1
    if '/blob/' not in line:
        continue
    name, upstream, local, note = cells(line)
    assert category in categories, (i, category)
    path, link = re.fullmatch(r'\[`(.+?)`\]\((.+?)\)', upstream).groups()
    assert unquote(link).endswith('/' + path), (i, link)
    assert (name, path) not in seen, (i, name, path)
    seen.add((name, path))
    counts[name][category] += 1

total = sum(counts.values(), Counter())
for row in summary[2:]:
    label, n, *values = cells(row)
    name = label.split(']')[0].lstrip('[')
    actual = total if name == '合计' else counts[name]
    assert int(n) == actual.total(), (name, n, actual)
    assert list(map(int, values)) == [actual[k] for k in categories], (name, actual)
print(f'三库核对表通过，{len(seen)} 条逐项记录，{examples} 处示例链接')
