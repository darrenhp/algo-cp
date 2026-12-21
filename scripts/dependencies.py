"""Package the same include tree for Compro, the reader and the contest ZIP."""
from functools import lru_cache
from pathlib import Path
from posixpath import normpath, join, dirname
import re

LOCAL = re.compile(r'^[ \t]*#include\s*"([^"]+)"',re.M)


def competition_code(text):
    # Supplied by the contest starter. Preserve project includes and PBDS.
    text = re.sub(r'^[ \t]*#\s*include\s*<(?!ext/pb_ds/)[^>]+>[^\n]*\n?', '', text, flags=re.M)
    text = re.sub(r'^[ \t]*// CUT begin[ \t]*$', '', text, flags=re.M)
    return re.sub(r'\n{3,}', '\n\n', text).strip()+'\n'


def package(out, source, catalog, archive):
    entries = {group+'/'+Path(name).stem: group+'/'+name for group,name,*_ in catalog}
    assert len(entries) == len(catalog), "Duplicate template key"
    files = {path.relative_to(source).as_posix(): competition_code(path.read_text())
             for path in sorted(source.rglob('*.hpp'))}

    def children(name):
        return [normpath(join(dirname(name),f)) for f in LOCAL.findall(files[name])]

    @lru_cache(None)
    def inspect(name, stack=()):
        if name in stack:
            raise ValueError(f'Circular dependency: {stack} -> {name}')
        if name not in files:
            raise ValueError(f'Missing dependency: {stack} -> {name}')
        deps = set()
        longest = []
        for child in children(name):
            indirect, path = inspect(child,stack+(name,))
            deps.update(indirect)
            deps.add(child)
            if len(path) > len(longest):
                longest = path
        return deps,[name]+longest

    headers = {}
    for name,text in files.items():
        deps, path = inspect(name)
        headers[name] = dict(direct=children(name),depth=len(path)-1,count=len(deps))
        target = out/'library'/name
        target.parent.mkdir(parents=True,exist_ok=True)
        target.write_text(text)
        archive.writestr(name,text)
    print(len(entries),'entries,',len(files),'including dependencies, longest chain:',
          ' -> '.join(max((inspect(name)[1] for name in entries.values()),key=len)))
    return dict(entries=entries,headers=headers)
