import json,sys
p=sys.argv[1]
d=json.load(open(p,encoding='utf-16'))
nr=d.get('normalized_result',d)
print(type(nr), list(nr)[:40] if isinstance(nr,dict) else len(nr))
if isinstance(nr,dict):
    for k,v in nr.items():
        s=str(v)
        print(k, type(v).__name__, len(s), s[:200].replace('\n','\\n'))

