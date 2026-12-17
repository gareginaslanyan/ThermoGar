import sys,re
p=sys.argv[1]; lo=int(sys.argv[2],16); hi=int(sys.argv[3],16)
out=sys.argv[4] if len(sys.argv)>4 else None
lines=[]
for ln in open(p,encoding='utf-8'):
    m=re.match(r'(0x[0-9a-fA-F]+):',ln)
    if m and lo<=int(m.group(1),16)<hi: lines.append(ln.rstrip())
if out: open(out,'w',encoding='utf-8').write('\n'.join(lines))
else: print('\n'.join(lines))
