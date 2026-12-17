import re
p=r'D:\JMatPro7\configs\sh.cfg'
b=open(p,'rb').read()
print('bytes',len(b),'bom',b[:4])
lines=b.decode('utf-8').splitlines()
print('lines',len(lines))
entries=[]; comments=[]; blanks=0
for i,line in enumerate(lines,1):
    s=line.strip()
    if not s: blanks+=1; continue
    if s.startswith('#'): comments.append((i,s)); continue
    m=re.match(r'^\[([^\]]+)\]=(.*)$',s)
    if not m: print('OTHER',i,repr(line)); continue
    entries.append((i,m.group(1),m.group(2)))
print('entries',len(entries),'comments',len(comments),'blanks',blanks)
from collections import Counter
print(Counter(k.split('-')[0] for _,k,_ in entries))
print('alloy names', sorted(set(k.split('-',1)[1] if '-' in k else '' for _,k,_ in entries)))
for i,k,v in entries:
    if k.startswith('FStr') or k.startswith('maxValue'): print(i,k,v)
