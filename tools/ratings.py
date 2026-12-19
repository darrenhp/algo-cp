"""Regenerate static ratings from Codeforces, optionally from a local API response."""
import datetime
import html
import json
import re
import sys
import urllib.request
from pathlib import Path

web = Path(__file__).resolve().parents[1] / 'web'
url = 'https://codeforces.com/api/problemset.problems'
if len(sys.argv) > 1:
    source = Path(sys.argv[1])
    data = json.loads(source.read_bytes())
    day = datetime.date.fromtimestamp(source.stat().st_mtime)
else:
    with urllib.request.urlopen(url, timeout=45) as response:
        data = json.load(response)
    day = datetime.date.today()

ids = set(re.findall(r'CF:(\d+[A-Z]\d*)', ''.join(
    (web / file).read_text() for file in ('data.js', 'training.js'))))
problems = {str(p.get('contestId')) + p['index']: p for p in data['result']['problems']}
ratings = {}
for key in sorted(ids):
    p = problems[key]
    ratings['CF:' + key] = dict(score=p['rating'], title=html.escape(p['name']))
print(len(ratings), 'rated problems')
(web / 'ratings.js').write_text(f'const ratingDate = "{day}";\nconst ratings = ' +
                               json.dumps(ratings, ensure_ascii=False, indent=2) + ';\n')
