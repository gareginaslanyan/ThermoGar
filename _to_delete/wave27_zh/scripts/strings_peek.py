import re
b=open(r'D:\JMatPro7\temper.exe','rb').read()
ss=re.findall(rb'[ -~]{4,}',b)
for s in ss:
    t=s.decode('ascii')
    if any(x in t.lower() for x in ['temper','tp','matrix','hardness','yield','tensile','sh.cfg','equilibrium','cementite','.in']):
        if len(t)<240: print(hex(0x400000+0),repr(t))
