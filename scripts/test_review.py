"""核对三库对照表、源文件和网站示例之间的链接。先执行 scripts/build.py。"""
import hashlib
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
# 固定版本的上游目录清单。按相对路径排序、用换行连接，防止同名异路径或等量替换漏检。
manifests = {
    'maspypy': '6e11f7968a0a404ecb2c88dd7ae2f84637b1549e471c0ff3d0b7885b1b5f0f6d',
    'suisen-cp': 'f509df2629d779347cb1743f78f27305412f98794d1723821fcbdb6ef7653719',
    'ei1333': '19063d3497d1433c04d944842c09be8491ebb3e0e392f20379ba684748d92d27',
}
upstream_roots = {}
for row in summary[2:-1]:
    name, url = re.fullmatch(r'\[(.+?)\]\((.+?)\)', cells(row)[0]).groups()
    upstream_roots[name] = url.replace('/tree/', '/blob/')
assert upstream_roots.keys() == manifests.keys()
# 复核基线按上游文件统计，同一个本地接口可以承接多行。
methods = {'扩展': '新增', '直接': '对应', '组合': '复用', '有条件': '复用', '基础操作': '复用'}
reviewed = defaultdict(Counter)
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
    assert unquote(link) == upstream_roots[name] + path, (i, link)
    assert (name, path) not in seen, (i, name, path)
    seen.add((name, path))
    tag = re.match(r'\*\*(.+?)\*\* · ', note)
    if tag:
        method = tag[1]
        assert methods[method] == category, (i, method, category)
        reviewed[name][method] += 1
    counts[name][category] += 1

for name, digest in manifests.items():
    paths = sorted(path for source, path in seen if source == name)
    assert hashlib.sha256('\n'.join(paths).encode()).hexdigest() == digest, name
total = sum(counts.values(), Counter())
for row in summary[2:]:
    label, n, *values = cells(row)
    name = label.split(']')[0].lstrip('[')
    actual = total if name == '合计' else counts[name]
    assert int(n) == actual.total(), (name, n, actual)
    assert list(map(int, values)) == [actual[k] for k in categories], (name, actual)
review_table = text.split('| 来源 | 扩展 |', 1)[1].split('\n\n', 1)[0].splitlines()
reviewed['合计'] = sum(reviewed.values(), Counter())
assert reviewed['合计'].total() == 382
assert {cells(row)[0] for row in review_table[2:]} == set(reviewed)
for row in review_table[2:]:
    name, *values, n = cells(row)
    assert int(n) == reviewed[name].total(), name
    assert list(map(int, values)) == [reviewed[name][k] for k in methods], name
print(f'三库核对表通过，{len(seen)} 条逐项记录，{examples} 处示例链接')
