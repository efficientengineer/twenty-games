# the build for Poki: one small script, their SDK, nothing of ours that only helps while making the game
import re,os,shutil,subprocess,sys
R=os.path.dirname(os.path.dirname(os.path.abspath(__file__)));O=sys.argv[1] if len(sys.argv)>1 else R+'/dist';shutil.rmtree(O,ignore_errors=True);os.makedirs(O)
h=open(R+'/index.html').read();T=r'<script src="(js/[^"]+)"></script>\n?';F=re.findall(T,h);j='\n'.join(open(R+'/'+f).read() for f in F)
j=re.sub(r"\nObject\.assign\(window,\{STEP.*?\}\);",'\n',j,flags=re.S);
n=len(j);j=re.sub(r"\nlet early=0;const ride=why=>.*","",j).replace("if(!early&&t>10){early=1;ride('early')}","").replace("ride('end')","").replace("skips=early=0","skips=0");assert len(j)<n and 'early=' not in j and 'window.claude)(' not in j;j=re.sub(r"if\(gap>90&&lag\.length<40\)lag\.push\(\{.*?\}\)","",j)
open(O+'/a.js','w').write(j);subprocess.run(['npx','--yes','terser@5',O+'/a.js','-c','-m','-o',O+'/game.js'],check=True);os.remove(O+'/a.js')
h=re.sub(T,'',h);h=re.sub(r'<meta name="claude:[^>]*>\n?','',h);h=h.replace('<head>','<head><script src="https://game-cdn.poki.com/scripts/v2/poki-sdk.js"></script>',1);i=h.rfind('</body>');h=(h[:i]+'<script src="game.js"></script>'+h[i:]) if i>0 else h+'<script src="game.js"></script>'
open(O+'/index.html','w').write(h);shutil.copytree(R+'/music',O+'/music');shutil.make_archive(O,'zip',O)
print(len(h)//1024,'kB page',os.path.getsize(O+'/game.js')//1024,'kB script',os.path.getsize(O+'.zip')//1024,'kB zip')
