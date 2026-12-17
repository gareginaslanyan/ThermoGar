import json,sys
raw=open(sys.argv[1],'rb').read()
for enc in ('utf-8-sig','utf-16'):
    try: d=json.loads(raw.decode(enc)); break
    except Exception: pass
nr=d['normalized_result']
seen=set()
for r in nr.get('referenced_names',[]):
    a=int(r.get('address','0x0'),16); v=r.get('value','')
    if 0x4f7100<=a<0x4f7250 and (a,v) not in seen:
        seen.add((a,v)); print(r)
