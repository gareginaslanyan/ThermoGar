import subprocess,sys,os,time
out=sys.argv[1]
rj=os.path.join(os.environ['APPDATA'],'npm','node_modules','rea-agents','scripts','rea.mjs')
env=dict(os.environ); env['GHIDRA_INSTALL_DIR']=r'D:\Soft\ghidra_12.2_PUBLIC'; env['JAVA_HOME']=r'D:\Soft\jdk-25'
t=time.time()
with open(out,'wb') as f:
    p=subprocess.run(['node',rj]+sys.argv[2:],stdout=f,stderr=subprocess.PIPE,env=env)
print('exit',p.returncode,'time',round(time.time()-t,1),'bytes',os.path.getsize(out))
if p.stderr: print(p.stderr.decode('utf-8','replace')[-2000:])
