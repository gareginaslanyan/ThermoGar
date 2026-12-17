import json,sys
d=json.load(open(sys.argv[1],encoding='utf-16'))['normalized_result']
for r in d['referenced_names']:
    v=r.get('value') or r.get('name') or ''
    if v.startswith('__') or 'Temper' in v or 'M3C' in v or 'Cemen' in v or 'Coarsen' in v:
        print(r)
