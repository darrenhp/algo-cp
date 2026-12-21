"""Lessons that reuse a template across subjects or introduce a new API."""
import json


def supplements(topics):
    for group in ('number', 'comb', 'ds'):
        for row in json.loads((topics/group/'lessons.json').read_text()):
            yield group+'/'+row['id'], row
