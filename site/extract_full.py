# -*- coding: utf-8 -*-
import json
import re
from docx import Document

d = Document('Задания_MPI_практикум.docx')
full = {}
for p in d.paragraphs:
    m = re.match(r'MPIBegin\s*(\d+)\s*\.\s*(.*)', p.text.strip())
    if not m:
        continue
    n = int(m.group(1))
    txt = re.sub(r'\s*\(с\.\s*\d+\)\s*$', '', m.group(2)).strip()
    if n not in full or len(txt) > len(full[n]):
        full[n] = txt

print('found:', len(full))
for n in (3, 78, 100):
    print(n, '->', full.get(n, '')[:160])

json.dump({str(k): v for k, v in sorted(full.items())},
          open('site/full_tasks.json', 'w', encoding='utf-8'),
          ensure_ascii=False, indent=1)
print('saved', len(full))
