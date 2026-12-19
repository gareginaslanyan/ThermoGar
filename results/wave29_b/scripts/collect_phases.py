import json, sys, time
from pathlib import Path
from pycalphad import Database
out = {}
for passport in sorted(Path('configs/databases').glob('jm_*.json')):
    p = json.loads(passport.read_text(encoding='utf-8'))
    t0 = time.time()
    d = Database(p['relative_path'])
    out[p['id']] = {'relative_path': p['relative_path'], 'elements': p['elements'], 'passport_elements': sorted(d.elements - {'VA', 'ELECTRON_GAS'}), 'phases': sorted(d.phases.keys()), 'seconds': round(time.time()-t0,1)}
    print(p['id'], len(out[p['id']]['phases']), out[p['id']]['seconds'], flush=True)
Path('results/wave29_b/evidence/phases_jm.json').write_text(json.dumps(out, ensure_ascii=False, indent=2)+'\n', encoding='utf-8')
print('saved', len(out), flush=True)
