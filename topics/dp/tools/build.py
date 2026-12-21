"""Build independent snippets for compound modules. No local includes in the ZIP."""
import argparse
from pathlib import Path
import re
from zipfile import ZipFile, ZipInfo, ZIP_DEFLATED

root = Path(__file__).resolve().parents[1]
snippets = root / 'snippets'
modules = root / 'modules'
parser = argparse.ArgumentParser()
parser.add_argument('--check', action='store_true')
check = parser.parse_args().check
local = re.compile(r'^#include "(\w+)\.hpp"$', re.M)


def expand(name, seen, stack=()):
    if name in stack:
        raise ValueError(f'cyclic include: {stack + (name,)}')
    if name in seen:
        return ''
    seen.add(name)
    path = modules / (name + '.hpp')
    if not path.exists():
        return (snippets / path.name).read_text()
    src = path.read_text().removeprefix('#pragma once\n')
    deps = ''.join(expand(dep, seen, stack+(name,)) for dep in local.findall(src))
    body = local.sub('', src).strip()
    guard = f'CP_DP_{name.upper()}_HPP'
    return deps + f'#ifndef {guard}\n#define {guard}\n{body}\n#endif\n'


for path in sorted(modules.glob('*.hpp')):
    target = snippets / path.name
    text = expand(path.stem, set())
    if check:
        if target.read_text() != text:
            raise SystemExit(f'outdated: {target}')
    else:
        target.write_text(text)

if not check:
    for folder, suffix in [('snippets', '*.hpp'), ('examples', '*.cpp')]:
        with ZipFile(root / f'cp-dp-{folder}.zip', 'w') as archive:
            for path in sorted((root / folder).glob(suffix)):
                info = ZipInfo(folder + '/' + path.name)
                info.external_attr = 0o100644 << 16
                archive.writestr(info, path.read_bytes(), compress_type=ZIP_DEFLATED)
