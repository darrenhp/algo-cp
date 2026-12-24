"""Lessons that reuse a template across subjects or introduce a new API."""
import json


def supplements(topics):
    for group in ('number', 'comb', 'ds', 'linear', 'misc', 'probability', 'graph', 'geometry', 'string', 'dp', 'greedy', 'game'):
        file = topics/group/'lessons.json'
        if not file.exists():
            continue
        for row in json.loads(file.read_text()):
            yield group+'/'+row['id'], row
