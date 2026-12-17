import json,sys
d=json.load(open(sys.argv[1],encoding='utf-16'))['normalized_result']
seen=set()
for key in ['referenced_names','referenced_strings']:
  for r in d.get(key,[]):
    v=r.get('value','') or ''
    a=r.get('address','')
    if a.startswith('0x4e80') or any(x in v.lower() for x in ['taylor','burgers','nucleation','carbondiff','gasconstant','molarvolume','coherency','delta','interfac']):
        t=(a,v)
        if t not in seen: seen.add(t); print(key,r)
