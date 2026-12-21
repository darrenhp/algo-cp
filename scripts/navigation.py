"""Generate one searchable lesson index and mount the shared site navigation."""
import json
import re
from urllib.parse import unquote
from html import unescape

def build_navigation(out, topics, lessons, catalog):
    items = {}
    def add(key, title, url, keywords=''):
        items[key] = dict(title=title, url=url, keywords=keywords, related=[])

    for row in json.loads((topics/'ds/web/catalog.json').read_text()):
        key = row['id']
        add('ds/'+key, row['title'], 'ds/#'+key, row['name']+' '+key)
    for i, line in enumerate((topics/'graph/web/catalog.txt').read_text().splitlines(),1):
        key,title,alias = line.split('|')[:3]
        add('graph/'+key, title, f'graph/#map/{i}', alias+' '+key)
    for row in json.loads((out/'comb/data.js').read_text().removeprefix('const data='))['topics']:
        add('comb/'+row['id'], row['title'], 'comb/#'+row['id'], row['file']+' '+row['id'])
    for line in (topics/'greedy/web/lessons.txt').read_text().splitlines():
        key,_,group,title,file = line.split('|')[:5]
        add('greedy/'+key,title,'greedy/#read/'+key,group+' '+file)
    strings = (topics/'string/topics.js').read_text().split('`')[1].strip().splitlines()
    for i,line in enumerate(strings):
        _,title,alias,_,file,problems = line.split('|')[:6]
        add(f'string/{i}', title, f'string/#map/{i}', alias+' '+file+' '+problems)
    for file in sorted((topics/'game/js').glob('chapters-*.js')):
        for key,title in re.findall(r'id:\s*"([^"]+)",\s*num:\s*"[^"]+",\s*title:\s*"([^"]+)"',file.read_text()):
            add('game/'+key,title,'game/#'+key,key)
    for group,file,desc,_,_ in catalog:
        if group=='geometry':
            add('geometry/'+file[:-4],file,'geometry/#'+file,desc)
    for i,(title,source,task) in enumerate(lessons):
        add('dp/'+title,title,f'dp/#library/{i}',(source or '')+' '+(task or ''))
    pages = [out/'index.html',out/'lab/index.html',out/'lab/article/index.html']
    for name in ['graph','ds','dp','comb','greedy','game','string','geometry']:
        pages.append(out/name/'index.html')
    for href,title in re.findall(r'<a href="([^"]+\.html)"[^>]*>(.*?)</a>',pages[2].read_text(),re.S):
        url='lab/article/'+unquote(href)
        if '..' in url or not (out/url).is_file():
            continue
        pages.append(out/url)
        add('article/'+url.split('/')[-1],unescape(re.sub('<[^>]+>','',title)).strip(),url)
    for name,title in zip(['rooted-tree','array','geometry2d','geometry3d','number-theory','string','calculator'],
                          ['图与树','一维数组','二维几何','三维几何','数论','字符串','计算器']):
        add('lab/'+name,title+'实验室','lab/#'+name)

    def connect(a,b):
        for src,dest in [(a,b),(b,a)]:
            if dest not in items[src]['related']:
                items[src]['related'].append(dest)

    routes = [
        ['树上路径','怎样快速求一条树上路径的区间和？',
         ['ds/segtree','graph/hld','graph/lazy_hld'],['维护区间和','把路径拆成区间','支持整段修改']],
        ['字符串匹配','怎样统计不含禁用子串的方案数？',
         ['string/6','string/24','dp/自动机上 DP'],['匹配一个模式','合并多个模式','按状态计数']],
        ['斜率优化','转移代价是一次函数时，怎样加速？',
         ['geometry/convex_hull','dp/斜率优化 · CHT','ds/li_chao'],['理解凸包','把决策变成直线','维护乱序直线']],
        ['凸函数 DP','怎样把序列调整成严格递增？',
         ['dp/Slope Trick','ds/slope_trick','article/slopeTrick讲解_中文.html'],['分析 CF 713C','用双堆维护折点','阅读专题推导']]
    ]
    for _,_,keys,_ in routes:
        for a,b in zip(keys,keys[1:]):
            connect(a,b)
    for i,(title,source,_) in enumerate(lessons):
        if source and '/' in source:
            group,file = source.split('/')[0],source.split('/')[-1]
            key=group+'/'+file
            if group=='string':
                key=next((k for k,v in items.items() if k.startswith('string/') and file in v['keywords'].split()),key)
            if key in items:
                connect('dp/'+title,key)
    for a,b in [('game/sg-algebra','dp/博弈 DP 与 SG 函数'),
                ('game/bipartite-path','graph/bipartite_matching'),
                ('greedy/fractional','dp/0/1 背包与完全背包'),('greedy/matroidBasis','graph/matroid_intersection')]:
        connect(a,b)
    for key in items:
        if key.startswith('geometry/'):
            connect(key,'lab/geometry3d' if key.split('/')[1] in ['space','point3d','polyhedron'] else 'lab/geometry2d')
        if key.startswith('string/'):
            connect(key,'lab/string')
    bundle=json.dumps(dict(items=items,routes=routes),ensure_ascii=False,separators=(',',':'))
    (out/'site-index.js').write_text('window.algoCP='+bundle+';')
    for path in pages:
        prefix='../'*(len(path.relative_to(out).parts)-1)
        scripts=f'<script src="{prefix}site-index.js"></script><script src="{prefix}navigation.js"></script>'
        html=path.read_text()
        if path==pages[0]:
            html=html.replace('<script src="catalog.js">',scripts+'<script src="catalog.js">')
        else:
            if 'lab/article/' in path.as_posix():
                scripts += '''<style>
                @media(max-width:860px){
                  .layout>.content,.layout>.sidebar{min-width:0;overflow-x:auto}
                  .layout{grid-template-columns:minmax(0,1fr)}
                  a,code{overflow-wrap:anywhere}
                  .header-right{flex-wrap:wrap}
                }
                @media(min-width:901px){body:has(#sidebar) algo-navigation{margin-left:300px}}
                </style>'''
            html=re.sub(r'(?:</(?:body|html)>\s*)+$', '',html.strip(),flags=re.I)+scripts+'</body></html>'
        path.write_text(html)
    print(len(items),'navigation entries,',len(pages),'pages')
