"""Lessons that reuse a template across subjects or introduce a new API."""
from functools import cache
import json
import subprocess


def supplements(topics):
    for group in ('number', 'comb', 'ds', 'linear', 'misc', 'probability', 'graph', 'geometry', 'string', 'dp', 'greedy', 'game'):
        file = topics/group/'lessons.json'
        if not file.exists():
            continue
        for row in json.loads(file.read_text()):
            yield group+'/'+row['id'], row


@cache
def game_chapters(topics):
    # 讲解、示例和依赖在同一次渲染中产生，不从展示用的标题猜测头文件。
    return json.loads(subprocess.check_output(
        ['node', '--input-type=module', '-'], cwd=topics/'game/js', text=True, input="""
import fs from 'node:fs';
import {renderChapter} from './utils.js';
const chapters=[];
for(const file of fs.readdirSync('.').filter(f=>f.startsWith('chapters-')).sort()){
  for(const group of Object.values(await import('./'+file))){
    chapters.push(...group);
  }
}
const titles = Object.fromEntries(chapters.map(c=>[c.id,c.title]));
console.log(JSON.stringify(chapters.map(c=>renderChapter(c,titles))));
"""))


def game_examples(topics):
    for chapter in game_chapters(topics):
        for i, row in enumerate(chapter['examples'], 1):
            yield f"game/{chapter['id']}/{i}", row
