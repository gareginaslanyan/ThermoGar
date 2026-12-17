import subprocess,os,time
rj=os.path.join(os.environ['APPDATA'],'npm','node_modules','rea-agents','scripts','rea.mjs')
env=dict(os.environ); env['GHIDRA_INSTALL_DIR']=r'D:\Soft\ghidra_12.2_PUBLIC'; env['JAVA_HOME']=r'D:\Soft\jdk-25'
base=r'D:\Pets\ThermoGar-w27zh\results\wave27_zh\logs'; snap=base+r'\temper.snapshot.json'
for name,addr in [('ys_to_ts','0x401fc4'),('ys_to_h','0x4020d0')]:
    out=os.path.join(base,name+'_addr.json'); t=time.time()
    with open(out,'wb') as f:
        p=subprocess.run(['node',rj,'function',r'D:\JMatPro7\temper.exe','--procedure',addr,'--format','json','--snapshot',snap],stdout=f,stderr=subprocess.PIPE,env=env)
    with open(os.path.join(base,'batch_progress.txt'),'a',encoding='utf-8') as l:
        l.write(f'{name}@{addr} exit={p.returncode} time={time.time()-t:.1f}s bytes={os.path.getsize(out)}\n')
        if p.stderr: l.write(p.stderr.decode('utf-8','replace')[-500:]+'\n')
print('DONE convaddr')
