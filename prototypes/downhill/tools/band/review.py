"""Numbers on a song of rock.py.   python review.py score.json wavdir partsdir      (rock.py ... --wav --parts partsdir)
drums/rest: loudness units. jump: how far a stroke lifts its band (snare 1.5-9 kHz, kick 40-120 Hz, tom 70-250 Hz) over the 25 ms before it, in the finished mix | in the drums alone."""
import sys,json,os,collections
import numpy as np,soundfile as sf
from scipy.signal import butter,sosfilt
from render import blocks
from music import chord,scale,tones
SR=44100
def bp(x,a,b):return sosfilt(butter(4,[a,b],'bp',fs=SR,output='sos'),x)
def jump(x,T,lo,hi):
    c=np.concatenate([[0],np.cumsum(bp(x.mean(1),lo,hi)**2)]);r=[]
    for t in T:
        a=int(t*SR)
        if 2000<a<len(c)-1600:r.append(10*np.log10(((c[a+1100]-c[a-80])/1180+1e-12)/((c[a-350]-c[a-1500])/1150+1e-12)))
    return np.median(r) if len(r)>2 else float('nan')
def bands(x):
    X=0;m=x.mean(1);w=np.hanning(4096)
    for i in range(0,len(m)-4096,8192):X=X+np.abs(np.fft.rfft(m[i:i+4096]*w))**2
    f=np.fft.rfftfreq(4096,1/SR);e=[20,120,350,1200,2500,6000,16000];return ' '.join('%3.0f'%(10*np.log10(X[(f>=a)&(f<b)].sum()/X.sum())) for a,b in zip(e,e[1:])),(X*f).sum()/X.sum()
lu=lambda x:-.691+10*np.log10(blocks(x).mean()+1e-12)
S=json.load(open(sys.argv[1]));song=os.path.splitext(os.path.basename(sys.argv[1]))[0];sp=60/S['bpm'];b0=0;P=S['parts'];pc=0
print('section     bars  LUFS  crest drums/rest  snare jump    kick jump     tom jump   | <120 -350 -1.2k -2.5k -6k -16k  centroid || drums alone')
for q in S['sections']:
    x=sf.read(f"{sys.argv[2]}/{song}-{q['name']}.wav")[0];z=np.load(f"{sys.argv[3]}/{song}-{q['name']}.npz");d=z['drums'].astype(np.float32);r_=z['rest'].astype(np.float32);B=q['bars']*4;n=round(B*sp*SR)
    T=lambda p,v:[(e[0]-b0)*sp for e in P.get(p,[]) if b0<=e[0]<b0+B and e[3]>v];j=lambda p,v,a,b:'%5.1f |%5.1f'%(jump(x,T(p,v),a,b),jump(d,T(p,v),a,b));bx,cx=bands(x[:n]);bd,cd=bands(d[:n])
    print('%-10s %4d %6.1f %5.1f %6.1f     %s %s %s | %s %5.0f || %s %5.0f'%(q['name'],q['bars'],lu(x[:n]),20*np.log10(np.abs(x).max()/np.sqrt((x[:n]**2).mean())),lu(d[:n])-lu(r_[:n]),j('snare',.8,1500,9000),j('kick',.7,40,120),j('tom',.7,70,250),bx,cx,bd,cd));b0+=B
# the drum part on paper
bars=collections.defaultdict(set);busy=set()
for p in('kick','snare','rim','tom','hatc','hato','ride','crash'):
    for e in P.get(p,[]):
        if e[3]>.35:bars[int((e[0]+.03)//4)].add((p[:3],round(((e[0]+.03)%4)*4)))
N=sum(q['bars'] for q in S['sections'])
for b,s in bars.items():
    if sum(1 for p,q in s if p=='tom')>=2 or sum(1 for p,q in s if p=='sna' and q>=8)>=4:busy.add(b)
print('bars %d, different drum bars %d, bars with a fill %d (%.1f in 8), ghosts %d, flams %d, tom strokes %d'%(N,len({frozenset(s) for s in bars.values()}),len(busy),8*len(busy)/N,sum('ghost' in e[4] for e in P['snare']),sum('flam' in e[4] for e in P['snare']),len(P.get('tom',[]))))
l=collections.defaultdict(list)
for p in('kick','snare','hatc','hato','ride','tom'):
    for e in P.get(p,[]):g=e[0]*4;l[p].append((g-round(g))*sp/4*1000)
print('lateness ms:',{k:'%.1f+-%.1f'%(np.mean(v),np.std(v)) for k,v in l.items() if len(v)>9})
# tune notes held against the chord: anything a half step from a chord note for longer than an eighth
b0=0
for q in S['sections']:
    ch=[c for b in q['chords'] for c in((b.split()*2)[:2] if len(b.split())<2 else b.split()[:2])]
    for p in('glead','trem','trumpet','tenor','trombone','organ','bass'):
        for e in P.get(p,[]):
            if b0<=e[0]<b0+q['bars']*4 and e[1]>.7:
                k=int((e[0]-b0+(.5 if e[0]%1 and e[1]>.7 else 0))//2);c=ch[min(k,len(ch)-1)]
                if e[2]%12 not in tones(c) and any((e[2]+s)%12 in tones(c) for s in(1,-1)) and (p=='bass' or (e[2]-1)%12 in tones(c)):print('  rub: %s bar %.2f %s note %d on %s for %.1f beats'%(q['name'],(e[0]-b0)/4+1,p,e[2],c,e[1]))
    b0+=q['bars']*4
