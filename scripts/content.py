"""把各专题的例题、推演与练习装配到对应的课程。"""
import json
import re
import subprocess
from pathlib import Path


def source(folder, names):
    return '\n'.join((folder/(name+'.js')).read_text() for name in names.split())


def extract(folder, names, keys):
    js = source(folder, names) + '\nconsole.log(JSON.stringify({' + keys + '}));'
    return json.loads(subprocess.check_output(['node', '-'], input=js, text=True))


def build_experiments(topics, out):
    dest = out/'experiments'
    dest.mkdir()
    (dest/'ds.js').write_text(source(topics/'ds/web', 'experiments'))
    (dest/'game.js').write_text(source(topics/'game/js', 'experiments'))
    (dest/'greedy.js').write_text(source(topics/'greedy/web', 'lab')+'\nexport {mount};\n')
    for group, names, init in [
        ('dp', 'partition fit penalty', """
const hero = (_, title, text) => '<h2>'+title+'</h2><p>'+text+'</p>';
({isotonic_l1:fitLab,aliens:penaltyLab,monge_partition:lab})[id]?.();
"""),
        ('comb','experiments',"""
const links = ids => ids.map(i=>link('comb/'+i)).join(' · ');
const demos = {'sos':setLab,'inversion':fixedPointLab,'twelvefold':twelveLab,
               'binomial':selectorLab,'bounded':experiment,'bounded-multi':experiment};
demos[id]?.(main);
"""),
        ('string', 'border chain classics sais', """
id = Number(id);
if (id === 54) main.innerHTML = saisGuide();
else if (id === 48) main.innerHTML = borderTrace(0);
else if (id === 63) {main.innerHTML = chainTrace(); setupChain($('.chainTrace'));}
else if (classicCases[id]) {main.innerHTML = classicTrace(id);setupClassic(id,$('.classicTrace'));}
main.onclick = e => {
  const button = e.target.closest('button');
  if(!button)return;
  const d=button.dataset;
  if(d.sais || d.wordChoice){
    const box=button.closest('.saisTrace');
    box.outerHTML=saisTrace(d.wordChoice||box.dataset.word, Number(d.sais||0));
  }
  if(d.step)button.closest('.trace').outerHTML=borderTrace(+d.step);
};
""")]:
        folder = topics/group if group == 'string' else topics/group/'web'
        js = 'export function mount(main,id,esc,link){\nconst $ = s => main.querySelector(s);\n'
        (dest/(group+'.js')).write_text(js+source(folder, names)+'\n'+init+'}\n')


def enrich(topics, items, records, dp_rows, comb):
    def add(key, title, text='', code='', cases=None, url=''):
        code = code.replace('../../../include/', '')
        if key.startswith('string/'):
            code = re.sub(r'^#include "(\w+\.hpp)"', r'#include "string/\1"', code, flags=re.M)
        panel = {k:v for k,v in dict(title=title,text=text,code=code,cases=cases,url=url).items() if v}
        panels = records[key].setdefault('panels', [])
        if panel not in panels:
            panels.append(panel)

    def read(path):
        return json.loads((topics/path).read_text())

    for stem, row in read('ds/examples/cases.json').items():
        code = (topics/'ds/examples'/(stem+'.cpp')).read_text()
        key = re.search(r'#include "(ds/\w+)\.hpp"',code)[1]
        add(key,row['title'],row['idea'],code,row['cases'])
    for recipe in read('ds/web/recipes.json'):
        code = ''.join(f'#include "ds/{h}.hpp"\n' for h in recipe['headers'])+recipe['body']
        for h in recipe['headers']:
            add('ds/'+h,recipe['title'],code=code)
    for stem,(title,url,tip) in read('graph/tests/solutions/problems.json').items():
        code = (topics/'graph/tests/solutions'/(stem+'.cpp')).read_text()
        add('graph/'+stem,title,tip,code,url=url)

    greedy = extract(topics/'greedy/web','notes theory','notes,deeper,examples,argumentsList')
    for title,q,proof,trap,ids in greedy['argumentsList']:
        for slug in ids:
            add('greedy/'+slug,title,'\n'.join([q,proof,trap]))
    for key, row in records.items():
        if not key.startswith('greedy/'):
            continue
        slug=key.split('/')[1]
        for name,title in [('notes','题解提示'), ('deeper','深入推导')]:
            if slug in greedy[name]:
                add(key,title,greedy[name][slug])
        task=row.get('tasks')
        if task in greedy['examples']:
            add(key,'例题 · '+task,code=(topics/'greedy/examples'/(greedy['examples'][task]+'.cpp')).read_text())

    dp = extract(topics/'dp/web','data training programs shared','walkthrough,programs,recipes:shared.recipes')
    for i,(_,name,_,_,_,_,src,task,_) in enumerate(dp_rows):
        key = 'dp/'+name
        for title,body in dp['walkthrough'].get(task,[]):
            add(key,title,body)
        if str(i) in dp['programs']:
            r=dp['programs'][str(i)]
            code=(topics/'dp/examples'/(r['file']+'.cpp')).read_text()
            add(key,'完整程序',r['title'],code,[[r['input'],r['output']]])
    for recipe in dp['recipes'].values():
        keys = ['dp/'+r[1] for r in dp_rows if (r[7]==recipe['task'] if recipe.get('task') else r[6] in recipe['names'])]
        for name in recipe['names']:
            if name in records:
                keys.append(name)
        code = ''.join(f'#include "{name}.hpp"\n' for name in recipe['names'])+recipe['main']
        for key in set(keys):
            add(key,recipe['title'],recipe['note'],code,[['',recipe.get('out','')]])

    strings=extract(topics/'string','applications examples guide topics problems dp bundler programs',
                    'topics,applications,examples,apiCosts,topicGuide,lessons,dpExamples,solutionTopics,problems,dpTypes,dpCosts')
    for i,t in enumerate(strings['topics']):
        key='string/'+str(i)
        title,file=t['title'],t['file']
        for question in strings['applications'][str(i)]:
            add(key,*question[:2])
            if len(question)>2 and question[2] is not None:
                items[key]['related'].append('string/'+str(question[2]))
        for name in ['topicGuide','apiCosts']:
            for pair in strings[name].get(file,[]):
                add(key,*pair[:2])
        row=strings['lessons'][title]
        records[key]['example']=strings['examples'][file]
        text='\n'.join([row[k] for k in ('question','state','transition','order','example')]+[strings['dpCosts'][i]])
        add(key,'动态规划 · '+strings['dpTypes'][i],text,strings['dpExamples'][title])
    for task,i in strings['solutionTopics'].items():
        stem=task.lower() if task.startswith('NC') else 'cf'+task.lower()
        add('string/'+str(i),task+' · '+strings['problems'][task][0],code=(topics/'string/verify'/(stem+'.cpp')).read_text())

    for group,fields in [('models','question method first next trap challenge answer'),('decisions','baseline method trap')]:
        for row in comb[group]:
            for slug in row['links']:
                add('comb/'+slug,row.get('title') or row['signal'],'\n'.join(row[k] for k in fields.split() if row.get(k)))
    for row in comb['identities']:
        add('comb/'+row['id'],row['signal'],row['note'])
    for q,a,slug in extract(topics/'comb/web','traps','traps')['traps']:
        add('comb/'+slug,q,a)
    for r in comb['problems']:
        for slug in r['links']:
            add('comb/'+slug, r['site']+' '+r['id']+' · '+r['name'],r['hint'])
