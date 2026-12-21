"""校验动态规划模板的直接依赖，单独构建时保留相对路径。"""
import argparse
from pathlib import Path
import re
from zipfile import ZipFile, ZipInfo, ZIP_DEFLATED

root = Path(__file__).resolve().parents[1]
parser = argparse.ArgumentParser()
parser.add_argument('--check', action='store_true')
check = parser.parse_args().check
for folder, pattern in [('snippets', '*.hpp'), ('examples', '*.cpp')]:
    source = root.parents[1]/'include/dp' if folder == 'snippets' else root/folder
    files = sorted(source.glob(pattern))
    if folder == 'snippets':
        for path in files:
            for dep in re.findall(r'^#include "([^"]+)"',path.read_text(),re.M):
                assert (source/dep).is_file(), (path,dep)
    if not check:
        with ZipFile(root/f'cp-dp-{folder}.zip','w') as archive:
            for path in files:
                info = ZipInfo(folder+'/'+path.name)
                info.external_attr = 0o100644 << 16
                archive.writestr(info,path.read_bytes(),compress_type=ZIP_DEFLATED)
