import subprocess,sys,os
base=r'D:\Pets\ThermoGar-w27zh'
env=dict(os.environ); env['PYTHONHASHSEED']='0'; env['PYTHONIOENCODING']='utf-8'
for args,log in [(['tools/test_jmatpro_temper.py','-q'],r'results\wave27_zh\test_jmatpro_temper.txt'),(['tools/test_version_consistency.py','-q'],r'results\wave27_zh\test_version_consistency.txt')]:
    p=subprocess.run([sys.executable,'-B','-X','utf8','-m','pytest']+args,cwd=base,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
    open(os.path.join(base,log),'wb').write(p.stdout)
    print('==',log,'exit',p.returncode)
    print(p.stdout.decode('utf-8','replace').splitlines()[-1] if p.stdout else '')
