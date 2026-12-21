"""Bundle the existing parsers and controls for the native lab route."""
import json


def build_lab(out):
    lab = out.parent/'playground'
    markup = (lab/'controls.html').read_text()
    scripts = json.loads((lab/'scripts.json').read_text())
    libraries = [src for src in scripts if src.startswith('https:')]
    sources = [(lab/src).read_text() for src in scripts if src.startswith('js/')]
    css = (lab/'css/main.css').read_text()+'\n'+(out/'lab.css').read_text()
    module = ';\n'.join(sources)+'\n'
    for name,value in [('markup',markup),('libraries',libraries),('css',css)]:
        module += f'export const {name} = {json.dumps(value,ensure_ascii=False)};\n'
    (out/'lab/controls.js').write_text(module)
