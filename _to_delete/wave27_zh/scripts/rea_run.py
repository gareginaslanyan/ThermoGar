import sys, os, subprocess
rj = os.path.join(os.environ['APPDATA'], 'npm', 'node_modules', 'rea-agents', 'scripts', 'rea.mjs')
args = ['node', rj] + sys.argv[1:]
raise SystemExit(subprocess.call(args))
