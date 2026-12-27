"""The song as the game plays it, from the finished files: python join.py musicdir song out.mp3 [section,section,.. or seconds]   also checks the joins"""
import sys,json,subprocess
import tempfile
T=tempfile.mktemp('.wav')
import numpy as np,soundfile as sf
D,song,out=sys.argv[1:4];m=json.load(open(D+'/manifest.json'));S=m['styles'][song];SR=m['rate'];o=S['order'];a=sys.argv[4] if len(sys.argv)>4 else '';mx=0
if a and not a.replace('.','').isdigit():o=a.split(',')
dec=lambda f:np.frombuffer(subprocess.run(['ffmpeg','-v','error','-i',f,'-f','f32le','-ac','2','-ar',str(SR),'-'],capture_output=True,check=True).stdout,np.float32).reshape(-1,2)
X={n:dec(f"{D}/{S[n]['all']['f']}") for n in set(o)};L=sum(S[n]['len'] for n in o);y=np.zeros((L+2*SR,2),np.float32);p=0;J=[]
for n in o:
    x=X[n];y[p:p+len(x)]+=x[:len(y)-p];J.append(p);mx=max(mx,abs(len(x)-S[n]['all']['n']));p+=S[n]['len']
if a.replace('.','').isdigit():y=y[:int(float(a)*SR)].copy();y[-SR:]*=np.linspace(1,0,SR)[:,None]
c=lambda j,w:float(np.abs(np.diff(y[max(0,j-w):j+w].mean(1))).max())
print('%s: %.1f s, peak %.2f, samples over 1.0: %d, decoded length off by at most %d samples, biggest step at a join %.2f against %.2f elsewhere'%(song,p/SR,np.abs(y).max(),(np.abs(y)>1).sum(),mx,max([c(j,30) for j in J[1:] if j<len(y)] or [0]),np.abs(np.diff(y.mean(1))).max()))
sf.write(T,np.clip(y*.85,-1,1),SR);subprocess.run(['ffmpeg','-v','error','-y','-i',T,'-c:a','libmp3lame','-b:a','160k',out],check=True)
