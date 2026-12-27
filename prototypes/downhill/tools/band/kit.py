"""Drum banks for the punk kit: every hit as two aligned recordings, the close microphones and the room, so the room can be squashed on its own.
python kit.py builds them (after instruments.py fetch). Bank `kX` = close, `kXr` = room, same order of hits."""
import os,re,glob,sys
import numpy as np
from concurrent.futures import ProcessPoolExecutor
import instruments as I
from instruments import SR,ROOT,CACHE,load,onset,rms,fin
from scipy.signal import butter,sosfilt,resample_poly
N=ROOT+'naked/Wilkinson Audio/Naked Drums/';NUM='one two three four five six seven eight nine ten'.split()
# name: close [(group file, gain, pan)], room [..], key, seconds close, seconds room
T=lambda i,p:([('tom%d_di'%i,1,p),('tom%d_oh'%i,.55,None)],[('tom%d_cr'%i,1,None),('tom%d_fr'%i,1,None)],'TOM%d'%i,1.2,1.1)
H=lambda k,s:([('hats_di',.8,.35),('hats_oh',1,None)],[('hats_cr',1,None)],'HH_'+k,s,.6)
NK={'kick':([('kick_in',1,0),('kick_sub',.8,0),('kick_oh',.2,None)],[('kick_cr',1,None),('kick_fr',1,None)],'KICK',.55,.8),
 'sn1':([('snare_top1',1,0),('snare_bot',.7,0),('snare_oh',.45,None)],[('snare_cr',1,None),('snare_fr',1,None)],'SNR1',.6,1.1),
 'sn2':([('snare_top1',1,0),('snare_bot',.7,0),('snare_oh',.45,None)],[('snare_cr',1,None),('snare_fr',1,None)],'SNR2',.6,1.1),
 'rim':([('snare_top1',1,0),('snare_oh',.8,None)],[('snare_cr',1,None),('snare_fr',.7,None)],'SIDE',.4,.7),
 'tom1':T(1,-.5),'tom2':T(2,-.25),'tom3':T(3,0),'tom4':T(4,.3),'tom5':T(5,.55),
 'hht':H('TGH',.4),'hhc':H('CLS',.5),'hhh':H('HLF',1.4),'hho':H('OPN',2.2),'hhp':H('PDL',.4),
 'ride':([('ride_di',.6,-.35),('ride_oh',1,None)],[('ride_cr',1,None)],'RD_BOW',2.,.8),'bell':([('ride_di',.6,-.35),('ride_oh',1,None)],[('ride_cr',1,None)],'RD_BEL',2.,.8),
 'cr1':([('crash1_oh',1,None)],[('crash1_cr',1,None),('crash1_fr',.7,None)],'CRS1_EDG',2.8,1.2),'cr2':([('crash2_oh',1,None)],[('crash2_cr',1,None),('crash2_fr',.7,None)],'CRS2_EDG',2.8,1.2)}
FR=dict(st12='12_basic/{m}/sn',al14='14a_basic/{m}/sn',mp14='14d_basic/{m}/sn',al14x='14a_rimshot/{m}/sr')
KW=butter(2,120,'hp',fs=SR,output='sos')
def place(x,g,p):
    if p is None:return (x if x.shape[1]==2 else np.repeat(x,2,1))*g
    return x.mean(1)[:,None]*g*np.array([np.cos((p+1)*np.pi/4),np.sin((p+1)*np.pi/4)],np.float32)*1.41
def naked(name):
    cl,rm,key,sc,sr=NK[name];G=[]
    for g,gain,pan in cl+rm:
        t=open(N+'Data/group/'+g+'.txt').read();best=None
        for k,c,r in re.findall(r'key=\$KEY_(\S+)[^<]*?#include "\.\./Data/file/(\w+)\.txt"\s*#include "\.\./Data/region/(\w+)\.txt"',t):
            n=int(re.sub(r'\D','',r) or 1)
            if k==key and (best is None or n>best[1]):best=(c,n)
        G.append((dict(re.findall(r'#define \$(\w+) (\S+)',open(N+'Data/file/'+best[0]+'.txt').read())),best[1],gain,pan))
    A=[];B=[];sg=None
    for v in range(1,G[0][1]+1):
        for r in range(10):
            L=[]
            for d,n,gain,pan in G:
                c=d.get('CODE_%02d'%(r*n+v));f=N+'Samples/%s_%s_%s_%s-%s.flac'%(d['MIC'],d['ART'],d['VEL%d'%v],NUM[r],c)
                if not c or not os.path.exists(f):break
                L.append(place(load(f)[:int((max(sc,sr)+.3)*SR)],gain,pan))
            if len(L)<len(G):continue
            if sg is None:            # microphones that pull against the first one get turned round
                b=butter(2,[60,500],'bp',fs=SR,output='sos');sg=[1];m=L[0][:9000].mean(1)
                for x in L[1:len(cl)]:
                    x=x[:9000].mean(1);w=min(len(x),len(m));p,q=[rms(sosfilt(b,m[:w]+g*x[:w])) for g in(1,-1)];sg.append(1 if p>=q else -1);m=m[:w]+sg[-1]*x[:w]
                sg+=[1]*len(rm)
            o=onset(L[0].mean(1),'hit');n=max(map(len,L));c=np.zeros((n,2),np.float32);h=c.copy()
            for i,(x,g) in enumerate(zip(L,sg)):(c if i<len(cl) else h)[:len(x)]+=g*x
            c,pre=fin(c,o,sc);h,p2=fin(h,o,sr);q=rms(c[pre:pre+int(.09*SR)].mean(1) if name=='kick' else sosfilt(KW,c[pre:pre+int(.06*SR)].mean(1)));e=rms(h[p2:p2+int(.15*SR)])
            if name[:2]=='hh' or name in('ride','bell'):z=.5*np.abs(c).max();c=z*np.tanh(c/z)
            base=dict(n=0,p=None,k='hit',l=v,f='%s vl%d rr%d'%(name,v,r+1));A.append(dict(base,pre=pre,x=c/q*.1));B.append(dict(base,pre=p2,x=h/e*.1))
    return A,B
def frank(name):
    pat=FR[name];A=[];F=ROOT+'frank/Samples/'+pat
    for f in sorted(glob.glob(F.format(m='top')+'_vl*_rr*.flac')):
        t=f[len(F.format(m='top')):];v=int(re.search(r'_vl(\d+)',t)[1]);X=[load(F.format(m=m)+t) for m in('top','btm','oh')];n=min(map(len,X));L=[place(x[:n],g,p) for x,g,p in zip(X,(1,-.55,.6),(0,0,None))]
        o=onset(L[0].mean(1),'hit');c,pre=fin(sum(L),o,.6);A.append(dict(n=0,p=None,k='hit',l=v,pre=pre,x=c/rms(sosfilt(KW,c[pre:pre+int(.06*SR)].mean(1)))*.1,f=name+t))
    return A,None
def claps(_):
    A=[]
    for f in sorted(glob.glob(ROOT+'frank/Samples/xtra_claps/clap_p*.flac')):
        x=load(f);x=np.repeat(x.mean(1)[:,None],2,1);o=onset(x.mean(1),'hit');c,pre=fin(x,o,.3);A.append(dict(n=0,p=None,k='hit',l=1,pre=pre,x=c/rms(c[pre:pre+int(.05*SR)])*.1,f=os.path.basename(f)))
    return A,None
def save(n,rs):
    off=np.cumsum([0]+[len(r['x']) for r in rs]);np.save(CACHE+n+'.wav.npy',np.concatenate([r['x'] for r in rs]).astype(np.float32))
    np.savez(CACHE+n+'.npz',off=off,**{k:np.array([r[k] if r[k] is not None else 0. for r in rs]) for k in 'n p k l pre f'.split()});print(n,len(rs),'hits',flush=True)
def one(j):
    f,n=j;A,B=dict(naked=naked,frank=frank,claps=claps)[f](n);save('k'+n,A)
    if B:save('k'+n+'r',B)
if __name__=='__main__':
    J=[('naked',n) for n in NK]+[('frank',n) for n in FR]+[('claps','clap')];J=[j for j in J if '-f' in sys.argv or not os.path.exists(CACHE+'k'+j[1]+'.npz')]
    with ProcessPoolExecutor(2) as ex:list(ex.map(one,J))
