from content import enrich
"""Convert topic source formats to a single reader record per lesson."""
import json
from supplements import supplements
import re
import subprocess
from pathlib import Path
from categories import categorize


def write_json(path, value):
    path.write_text(json.dumps(value, ensure_ascii=False, separators=(',', ':')))


def build_library(out, topics, items, paths, notes, dp_rows):
    data = out/'library'

    records = {}
    def put(key, source='', **fields):
        item = items[key]
        source = {'ds/fenwick_monoid':'ds/fenwick','ds/doubling':'ds/binary_lifting'}.get(source, source)
        if source in paths:
            item['source'] = source
        elif source and not source.startswith('@'):
            print('No local template:',key,source)
        item['keywords'] += ' '+str(fields.get('tasks',''))+' '+source
        records[key] = {k:v for k,v in fields.items() if v}

    def rows(relative):
        return [line.split('|') for line in (topics/relative).read_text().splitlines() if line.strip()]

    for row in json.loads((topics/'ds/web/catalog.json').read_text()):
        key = 'ds/'+row['id']
        items[key]['keywords'] += ' '+' '.join([row['api'].get('entry','')]+row['api']['calls']+row.get('aliases', []))
        put(key,key,lead=row['desc'],idea=row['idea'],tip=row['tip'],note=row['note'],
            cost=row['cost'],example=row['example'],tasks=row['problem'])

    api = {slug:' '.join([entry,calls]) for slug,entry,calls,*_ in rows('graph/web/api.txt')}
    ideas = {key:(idea,tip) for key,idea,tip in rows('graph/web/ideas.txt')}
    for slug,_,_,_,cost,lead,note,example,tasks in rows('graph/web/catalog.txt'):
        key = 'graph/'+slug
        idea,tip = ideas[slug]
        items[key]['keywords'] += ' '+api[slug]
        example = re.sub(r'\\([\\np])',lambda m:{'n':'\n','\\':'\\','p':'|'}[m[1]],example)
        put(key,key,lead=lead,idea=idea,tip=tip,note=note,cost=cost,example=example,tasks=tasks)

    for _,title,cost,lead,idea,note,source,task,sample in dp_rows:
        if source and not source.startswith('@'):
            source = (source.split('/')[0] if '/' in source else 'dp')+'/'+source.split('/')[-1]
        put('dp/'+title,source,cost=cost,lead=lead,idea=idea,note=note,tasks=task,example=sample)

    for slug,_,_,_,file,cost,lead,hint,proof,sample,note,task in rows('greedy/web/lessons.txt'):
        put('greedy/'+slug,'greedy/'+file,cost=cost,lead=lead,idea=hint,proof=proof,tip=sample,note=note,tasks=task)

    strings = (topics/'string/topics.js').read_text().split('`')[1].strip().splitlines()
    for i,line in enumerate(strings):
        _,_,_,cost,file,tasks,lead,idea,note = line.split('|')
        put('string/'+str(i),'string/'+file if file else '',cost=cost,lead=lead,idea=idea,note=note,tasks=tasks)

    comb = json.loads((topics/'comb/dist/data.js').read_text().removeprefix('const data='))
    modules = {}
    for row in comb['topics']:
        file,slug = row['file'],row['id']
        if file not in modules:
            modules[file] = json.loads((topics/'comb/dist/modules'/(file+'.json')).read_text())['articles']
        article = modules[file][slug]
        put('comb/'+slug,'comb/'+file,lead=row['problem'],idea=article['idea'],formula=article['formula'],
            proof=article['proof'],note=article['limit'],example=row['example'],tip=article.get('result'),
            mathCost=comb['times'][row['time']])
        for other in row.get('next',[])[:3]:
            if 'comb/'+other in items:
                items['comb/'+slug]['related'].append('comb/'+other)

    for key in paths:
        if key.startswith('geometry/') and not items[key].get('supplement'):
            slug = key.split('/')[1]
            put(key,key,lead=items[key]['keywords'],details=notes.get(slug,[]),
                note='使用 geo 命名空间，点和下标从 0 开始。二维角度用弧度表示，逆时针为正。')
    for key,item in items.items():
        if 'exampleFile' in item:
            file=Path(item['exampleFile']).name
            contest=file[0].isdigit()
            source=topics/'geometry'/('verify/codeforces' if contest else 'examples')/file
            lead=''.join(re.findall(r'^// (.*)$',source.read_text().split('#include')[0],re.M))
            put(key,lead=lead,tasks=file[:-4] if contest else '',note='示例已展开本地依赖，可以独立编译。关联模板提供便于复用的头文件。')
    chapters = subprocess.check_output(['node','--input-type=module','-'],cwd=topics/'game/js',text=True,input="""
import fs from 'node:fs';
const chapters=[];
for(const file of fs.readdirSync('.').filter(f=>f.startsWith('chapters-'))){
  for(const group of Object.values(await import('./'+file))){
    for(const c of group)chapters.push({id:c.id,summary:c.summary,html:c.html(),num:Number(c.num)});
  }
}
console.log(JSON.stringify(chapters));
""")
    chapters = json.loads(chapters)
    for row in chapters:
        key='game/'+row['id']
        files=re.findall(r'cpp/(\w+)\.hpp',row['html'])
        source=next(('game/'+s for s in files if 'game/'+s in paths),'')
        html=re.sub(r'<h1\b.*?</h1>','',row['html'],flags=re.S)
        if row['id']=='problem-index':
            source=''
        put(key,source,lead=row['summary'],html=html if row['num'] else '',order=row['num'])

    for key, row in supplements(topics):
        source = row['source']
        assert source in paths, source
        deps = row.get('example_deps', [])
        assert len(set(deps)) == len(deps) and source not in deps, key
        put(key,source,exampleDeps=[paths[d] for d in deps],**{k:row[k] for k in ('lead','idea','note','example','cost','wiki','tasks') if k in row})

    put('comb/sequence-index',lead='输入连续几项或题意关键词找数列。除标明指数生成函数的条目外，默认使用普通生成函数。')
    put('comb/binomial-index',lead='按求和形状查公式，点击条目中的课程名查看推导。普通组合数默认 n ≥ 0，k 越界时取 0。')
    sheets=json.loads((topics/'comb/dist/reference.json').read_text())
    for slug,rows_ in sheets.items():
        key='comb/'+slug
        records[key]['reference']=rows_
        for entry in rows_:
            dest=entry['key']
            assert dest in items, dest
            words=' '+entry['title']+' '+entry.get('terms','')
            items[key]['keywords']+=words
            items[dest]['keywords']+=words
            if key!=dest and key not in items[dest]['related']:
                items[dest]['related'].append(key)
    for slug in ('kitamasa','rec-many','bm','bostan'):
        items['comb/'+slug]['keywords']+=' fibonacci fib 斐波那契 线性递推第 N 项 二阶递推 K 阶递推 矩阵快速幂优化'
    enrich(topics,items,records,dp_rows,comb)
    for group in sorted({k.split('/')[0] for k in records}):
        lesson_set = {k:v for k,v in records.items() if k.startswith(group+'/')}
        expected = {k for k in items if k.startswith(group+'/')}
        assert set(lesson_set)==expected,expected-set(lesson_set)
        write_json(data/(group+'.json'),lesson_set)
    print(len(records),'reader records,',len(paths),'public templates')
    return categorize(topics, items, dp_rows, comb, next(c['html'] for c in chapters if c['id']=='overview'))
