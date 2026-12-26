#!/usr/bin/env python3
import re,sys,glob,os
ROOT=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
names=set()
for p in glob.glob(os.path.join(ROOT,'compat/gtk_legacy_*.c')):
    if p.endswith('_stubs.c'): continue
    s=open(p).read(); s=re.sub(r'/\*.*?\*/','',s,flags=re.S)
    for m in re.finditer(r'(?:^|\n)[A-Za-z_][A-Za-z0-9_ \t\*]*?\b(gtk_[a-z0-9_]+)\s*\([^;{]*\)\s*\{',s): names.add(m.group(1))
open(os.path.join(ROOT,'tools/legacy_implemented.txt'),'w').write('\n'.join(sorted(names))+'\n')
print('implemented',len(names))
