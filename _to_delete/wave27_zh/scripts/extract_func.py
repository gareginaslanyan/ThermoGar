import json,sys,os
p,prefix=sys.argv[1],sys.argv[2]
raw=open(p,'rb').read()
for enc in ('utf-8-sig','utf-16','latin-1'):
    try:
        d=json.loads(raw.decode(enc)); break
    except Exception: d=None
if d is None: raise SystemExit('cannot decode '+p)
nr=d.get('normalized_result',d)
open(prefix+'.c','w',encoding='utf-8').write(nr.get('pseudocode') or '')
open(prefix+'.asm','w',encoding='utf-8').write('\n'.join(nr.get('assembly') or []))
print('proc', nr.get('procedure',{}).get('address'), nr.get('procedure',{}).get('name'))
print('callees:')
seen=set()
for c in nr.get('callees',[]):
    k=(c.get('address'),c.get('name'))
    if k not in seen: seen.add(k); print(' ',k)
print('strings:')
for s in nr.get('referenced_strings',[]):
    print(' ',s.get('source_address'),s.get('address'),repr(s.get('value'))[:200])
