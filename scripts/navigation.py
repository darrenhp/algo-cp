"""Generate one searchable lesson index and mount the shared site navigation."""
import json
from supplements import supplements
from subjects import regroup
import re
from urllib.parse import unquote, quote
from html import unescape
from library import build_library

def build_navigation(out, topics, dp_rows, catalog, notes, manifest):
    lessons = [(row[1],row[6],row[7]) for row in dp_rows]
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
    geometry_names=dict(line.split('|') for line in (topics/'geometry/titles.txt').read_text().splitlines())
    for group,file,desc,_,_ in catalog:
        if group=='geometry':
            add('geometry/'+file[:-4],geometry_names[file[:-4]],'geometry/#'+file,desc)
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

    extra = dict(supplements(topics))
    for key, row in extra.items():
        assert key not in items, key
        group, slug = key.split('/')
        add(key,row['title'],group+'/#'+slug,slug+' '+row['example']+' '+row.get('alias',''))
        items[key]['supplement'] = True
    for key, row in extra.items():
        for other in row['related']:
            connect(key,other)
    for key, alias in [('ds/mo_updates','mos_with_update'), ('graph/tree_mo','mos_on_tree'),
                       ('graph/tree_mo_updates','mos_on_tree_with_update')]:
        items[key]['keywords'] += ' '+alias+'.hpp'
    connect('ds/mo_updates','graph/tree_mo_updates')
    connect('graph/tree_mo','graph/tree_mo_updates')
    connect('ds/mo','graph/tree_mo')
    connect('ds/affine_sum','ds/actions')
    connect('ds/max_subarray','ds/monoid')
    items['ds/affine_sum']['keywords'] += ' 加乘求和.hpp'
    items['ds/max_subarray']['keywords'] += ' 最大字段和.hpp'
    connect('graph/hld','lab/rooted-tree')
    connect('ds/monotone_queue','lab/array')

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
    sections = build_library(out, topics, items, catalog, notes, dp_rows)
    aliases = regroup(items, sections)
    redirects = {}
    for key,item in items.items():
        group,slug = key.split('/',1)
        item['legacy'] = item['url']
        old = '#/'+group+'/'+quote(slug, safe='')
        item['url'] = '#/'+item.get('subject',group)+'/'+quote(slug, safe='')
        if old != item['url']:
            aliases[old] = item['url']
        redirects[item['legacy']] = item['url']
    assert len(redirects)==len(items), 'Duplicate legacy route'
    assert len({item['url'] for item in items.values()})==len(items), 'Duplicate application route'
    for key,item in items.items():
        assert all(peer in items for peer in item['related']), key
        if 'source' in item:
            assert (out/'library'/manifest['entries'][item['source']]).is_file(), key
    redirects['ds/#window_min'] = items['ds/monotone_queue']['url']
    bundle=json.dumps(dict(items=items,routes=routes,sections=sections,aliases=aliases,**manifest),ensure_ascii=False,separators=(',',':'))
    (out/'site-index.js').write_text('window.algoCP='+bundle+';')
    for path in pages[1:]:
        relative=path.relative_to(out)
        prefix='../'*(len(relative.parts)-1)
        route=relative.as_posix().removesuffix('index.html')
        paths = {k[len(route):]:v for k,v in redirects.items() if k.startswith(route+'#')}
        default = redirects.get(route,'#/'+('article' if route=='lab/article/' else route.rstrip('/')))
        # Redirect old bookmarks before loading any original scripts. Special
        # interactive views can still run independently inside the app.
        redirect=f"""<script>
        if (window.top === window && !new URLSearchParams(location.search).has('extended')) {{
          const aliases={json.dumps(paths)};
          const dest=aliases[location.hash] || (!location.hash ? {json.dumps(default)} : '');
          if(dest) location.replace('{prefix}'+dest);
        }}
        </script>"""
        html=path.read_text()
        html=re.sub(r'<meta[^>]*charset[^>]*>',lambda m:m[0]+redirect,html,count=1,flags=re.I)
        if 'lab/article/' in path.as_posix():
            html+='<style>@media(max-width:860px){.layout>.content,.layout>.sidebar{min-width:0;overflow-x:auto}.layout{grid-template-columns:minmax(0,1fr)}a,code{overflow-wrap:anywhere}.header-right{flex-wrap:wrap}}</style>'
        html+=f"""<script>if(window.top===window){{
          const back=document.createElement('a');
          back.href='{prefix}{default}';back.textContent='← Algo CP';
          back.style.cssText='position:fixed;left:12px;bottom:12px;z-index:1999;color:white;background:#124c40;padding:7px 12px;border-radius:20px;font:14px system-ui';
          document.body.append(back);
        }}</script>"""
        path.write_text(html)
    print(len(items),'navigation entries,',len(pages),'pages')
