# everything in one file, so that a visit needs one answer from the net before the game runs: the page, the scripts, the core (packed), the list of the music, and a still of the start line that stands there until the first real picture is drawn. bake.py [folder]
import re,os,sys,json,zlib,base64,shutil,subprocess
R=os.path.dirname(os.path.dirname(os.path.abspath(__file__)));O=os.path.abspath(sys.argv[1]) if len(sys.argv)>1 else R+'/dist';rd=lambda f,m='r':open(R+'/'+f,m).read()
b64=lambda b:base64.b64encode(b).decode();h=rd('index.html');T=r'<script(?: type="late")? src="(js/[^"]+)"></script>\n?';F=re.findall(T,h);k=F.index('js/goals.js');assert k==4 and F[-1]=='js/main.js',F
j=lambda a:'\n'.join(rd(f) for f in a);z=zlib.compressobj(9,8,-15);w=z.compress(rd('core.wasm','rb'))+z.flush()
os.makedirs(O,exist_ok=True);open(O+'/a.js','w').write('(async()=>{'+j(F[:k])+'\nawait BOOT;\n'+j(F[k:])+'\n})()')
subprocess.run(['npx','--yes','terser@5',O+'/a.js','-c','passes=2','-m','-o',O+'/b.js'],check=True);s=open(O+'/b.js').read();os.remove(O+'/a.js');os.remove(O+'/b.js');assert '</script' not in s
h=re.sub(T,'',h);h,n=re.subn(r'<!-- the rest starts.*?-->\n|<script>BOOT\.then\(.*</script>\n?','',h);assert n==2
P=''.join(f'<style>@media (orientation:{o}){{#ps{{background-image:url(data:image/webp;base64,{b64(rd("store/start-"+o+".webp","rb"))})}}}}</style>' for o in ['landscape','portrait'] if os.path.exists(R+'/store/start-'+o+'.webp'))
# a tap that comes before the game is there counts. The code waits until the still has been painted
E="<script>try{if((JSON.parse(localStorage.getItem('dh-save'))||{}).race>0)ps.style.background='none'}catch{}for(const k of ['pointerdown','keydown'])addEventListener(k,e=>{if(!e.target.closest?.('button'))window.EARLY=1},{once:true,capture:true})</script>"
h=h.replace('<canvas id="c"></canvas>','<canvas id="c"></canvas>'+P+'<div id="ps"></div>'+E,1);i=h.rindex('</body>')
h=h[:i]+f"<script>window.MAN_={json.dumps(json.loads(rd('music/manifest.json')),separators=(',',':'))};window.CORE_='{b64(w)}';requestAnimationFrame(()=>setTimeout(()=>{{{s}}}))</script>"+h[i:]
open(O+'/index.html','w').write(h);shutil.copytree(R+'/music',O+'/music',dirs_exist_ok=True)
print(len(h)//1024,'kB page,',len(zlib.compress(h.encode(),9))//1024,'kB on the way; script',len(s)//1024,'core',len(w)//1024)
