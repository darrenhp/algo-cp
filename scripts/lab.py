"""Bundle the existing parsers and controls for the native lab route."""
import json
import re


def build_lab(out):
    lab = out/'lab'
    page = (lab/'index.html').read_text()
    markup = page.split('<main class="tab-container">')[1].split('</main>')[0]
    scripts = re.findall(r'<script src="([^"]+)"', page)
    libraries = [src for src in scripts if src.startswith('https:')]
    sources = [(lab/src.split('?')[0]).read_text() for src in scripts
               if src.startswith('js/') and not src.startswith('js/app.js')]
    css = (lab/'css/main.css').read_text()+'\n'+(out/'lab.css').read_text()
    module = ';\n'.join(sources)+'\n'
    for name,value in [('markup',markup),('libraries',libraries),('css',css)]:
        module += f'export const {name} = {json.dumps(value,ensure_ascii=False)};\n'
    (lab/'controls.js').write_text(module)
