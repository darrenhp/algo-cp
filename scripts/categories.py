"""Reuse the original topic taxonomies and suggested difficulty bands."""
import json
from supplements import supplements
import re
from bisect import bisect_left


def js_array(path, name):
    literal = path.read_text().split('const '+name+' = ',1)[1].split(';',1)[0]
    return json.loads(re.sub(r',\s*]',']',literal))


def categorize(topics, items, dp_rows, comb, overview):
    sections = {}
    def assign(key, category, band='', rating=''):
        group = key.split('/')[0]
        buckets = sections.setdefault(group,{})
        assert 'category' not in items[key], key
        items[key].update(category=category, band=band, rating=rating)
        items[key]['keywords'] += ' '+category+' '+str(rating)
        buckets.setdefault(category,[]).append(key)

    for group, limits in [('graph',[1999,2399,2799]),('ds',[1400,1799,2199,2499,2799])]:
        web=topics/group/'web'
        meta=json.loads((web/'categories.json').read_text())
        names,bands=meta['groups'],meta['bands'][1:]
        sections[group]={name:[] for slug,name in names.items() if slug!='all'}
        if group=='graph':
            folders={p.stem:p.parent.name for p in (topics.parent/'include'/group).glob('*/*.hpp')}
            records=[(r[0],folders[r[0]],int(r[3])) for r in
                     (line.split('|') for line in (web/'catalog.txt').read_text().splitlines())]
        else:
            records=[(r['id'],r['category'],r['rating']) for r in json.loads((web/'catalog.json').read_text())]
        for slug,cat,rating in records:
            if group == 'ds' and slug in ('monoid','actions','string_hash_monoid'):
                names.setdefault('algebra','幺半群与区间作用')
                cat = 'algebra'
            assign(group+'/'+slug,names[cat],bands[bisect_left(limits,rating)],rating)

    data=topics/'dp/web/data.js'
    names,bands=js_array(data,'groups'),js_array(data,'bands')
    sections['dp']={name:[] for name in names}
    for code,title,*_ in sorted(dp_rows,key=lambda row:row[0][0]):
        assign('dp/'+title,names[int(code[1])],bands[int(code[0])])
    greedy=topics/'greedy/web'
    bands=json.loads((greedy/'categories.json').read_text())['bands']
    for line in (greedy/'lessons.txt').read_text().splitlines():
        slug,level,name=line.split('|')[:3]
        assign('greedy/'+slug,name,bands[int(level)])
    string=topics/'string'
    meta=json.loads((string/'categories.json').read_text())
    tiers=meta['tiers']
    rows=(string/'topics.js').read_text().split('`')[1].strip().splitlines()
    for name,indices in meta['groups']:
        for i in indices:
            assign('string/'+str(i),name,tiers[int(rows[i].split('|')[0])])

    bands=['≤ 1500','1600 – 1900','2000 – 2200','2300 – 2500','2600 – 2800','2900 +']
    order=comb['groups'].copy()
    order.insert(2,'经典数列与恒等式')
    order.insert(1,order.pop(order.index('组合数与求和变换')))
    sections['comb']={name:[] for name in order}
    for slug in ('sequence-index','binomial-index'):
        assign('comb/'+slug,'经典数列与恒等式')
    for row in comb['topics']:
        rating=int(row['level'])
        assign('comb/'+row['id'],comb['groups'][row['group']],bands[bisect_left([1500,1900,2200,2500,2800],rating)],rating)

    geo=json.loads((topics/'geometry/catalog.json').read_text())
    for name,files in geo['groups'].items():
        for slug in files.split():
            assign('geometry/'+slug,name)
    for file in geo['examples']:
        assign('geometry/example-'+file[:-4],'例题与实战')

    bands=['','基础核心','中高阶进阶','原著与前沿']
    for name,content in re.findall(r'<section class="cat-group".*?<h2>(.*?) <small>.*?</h2>(.*?)</section>',overview,re.S):
        for slug,tier,low,high in re.findall(r'class="cat-row" href="#([^"]+)" data-group="\d+" data-tier="(\d+)" data-cf-min="(\d+)" data-cf-max="(\d+)"',content):
            assign('game/'+slug,name,bands[int(tier)],low+'–'+high)
    for slug in ['overview','problem-index']:
        assign('game/'+slug,'导论与题单')
    for key, row in supplements(topics):
        assign(key,row['category'])
    expected={key for key in items if not key.startswith(('lab/','article/'))}
    actual={key for key,item in items.items() if item.get('category')}
    assert expected==actual,expected-actual
    print(len(actual),'classified lessons in',sum(map(len,sections.values())),'categories')
    return sections
