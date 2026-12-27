# the build for Poki: one small script, the core, their SDK, nothing of ours that only helps while making the game
import re,os,shutil,subprocess,sys
R=os.path.dirname(os.path.dirname(os.path.abspath(__file__)));O=os.path.abspath(sys.argv[1]) if len(sys.argv)>1 else R+'/dist';rd=lambda f:open(R+'/'+f).read()
# every cut has to find its text exactly once: when the game's code changes, this stops instead of letting something through
def cut(s,p,to='',n=1,re_=0):
    s,k=(re.subn(p,lambda m:to,s,flags=re.M) if re_ else (s.replace(p,to),s.count(p)));assert k==n,f'poki.py: found {k} times, not {n}: {p}';return s
h=rd('index.html');T=r'<script src="(js/[^"]+)"></script>\n?';L=r'<script type="late" src="(js/[^"]+)"></script>\n?';A,B=re.findall(T,h),re.findall(L,h);assert 'js/core.js' in A and 'js/main.js' in B,(A,B)
j='\n'.join(map(rd,A));m='\n'.join(map(rd,B))
j=cut(j,'CHECK=/check/.test(location.search)','CHECK=0');j=cut(j,';window.SHEET=CHECK&&c')
m=cut(m,r'^Object\.assign\(window,\{STEP.*\}\);?$','',1,1);m=cut(m,r'^let early=0;const ride=why=>.*\}\)\(\)\};?$','',1,1);m=cut(m,r"^for\(const k of \[[^\]]*\]\)on\(k,\(\)=>ev_=k\);?$",'',1,1)
m=cut(m,r'^ *if\(run&&!count&&last\)\{if\(nf<.*lag\.push\(.*\)\}$','',1,1);m=cut(m,"ride('end')");m=cut(m,'lag=[],FPS=new Float32Array(30000)','_0=0');m=cut(m,'last=lag.length=skips=early=nf=0','last=skips=0')
for q in ['window.claude','window.RIDE','rides/','early=','FPS','lag.','CORE:']:assert q not in j+m,'poki.py: still there: '+q
# all in one function, not the late part alone: the first files call things of the late ones (endRun, pause, SND)
shutil.rmtree(O,ignore_errors=True);os.makedirs(O);open(O+'/a.js','w').write('(async()=>{'+j+'\nawait BOOT;\n'+m+'\n})()');subprocess.run(['npx','--yes','terser@5',O+'/a.js','-c','passes=2','-m','-o',O+'/game.js'],check=True);os.remove(O+'/a.js')
h=re.sub(L,'',re.sub(T,'',h));h=cut(h,r'<script>BOOT\.then\(.*</script>\n?','',1,1);h=re.sub(r'<!--.*?-->\n?|<meta name="claude:[^>]*>\n?','',h,flags=re.S)
h=cut(h,'<head>','<head><script src="https://game-cdn.poki.com/scripts/v2/poki-sdk.js"></script>');h=cut(h,'</body>','<script src="game.js"></script></body>');assert h.count('<script')==2 and 'claude' not in h
open(O+'/index.html','w').write(h);shutil.copy(R+'/core.wasm',O);shutil.copytree(R+'/music',O+'/music');shutil.make_archive(O,'zip',O)
print(len(h.encode())//1024,'kB page',*(f'{os.path.getsize(O+f)//1024} kB {n}' for f,n in [('/game.js','script'),('/core.wasm','core'),('.zip','zip')]))
