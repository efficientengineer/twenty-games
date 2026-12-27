"""Shared by the songs: chords, voicings, the written tune, the note collector."""
import random
PC={'C':0,'C#':1,'D':2,'D#':3,'E':4,'F':5,'F#':6,'G':7,'G#':8,'A':9,'A#':10,'B':11}
NN='C C# D D# E F F# G G# A A# B'.split()
QU={'':(0,4,7),'m':(0,3,7),'7':(0,4,7,10),'m7':(0,3,7,10)}
RANGE={'trumpet':(54,84),'tenor':(44,75),'trombone':(40,70)}
PARTS='kick snare rim hatc hato ride crash tom perc bass gclean gdist glead organ piano trumpet tenor trombone melodica gang trem clap'.split()
PITCHED=PARTS[9:19]+['trem']
name=lambda m:NN[m%12]+str(m//12-1)
def note(n): k=n.rstrip('0123456789'); return PC[k]+12*(int(n[len(k):])+1)
def root_(c): return c[:2] if c[1:2]=='#' else c[:1]
def chord(c): r=root_(c); return PC[r],QU[c[len(r):]]
def tones(c): r,q=chord(c); return [(r+i)%12 for i in q]
def moved(c,k): r=root_(c); return NN[(PC[r]+k)%12]+c[len(r):]
def scale(key,c):
    "the A major notes, bent to hold every note of chord c"
    s={9,11,1,2,4,6,8}
    for t in tones(c):
        if t not in s: s-={(t-1)%12,(t+1)%12}-set(tones(c)); s.add(t)
    return s
def shift(p,k,S):
    while k:
        p+=1 if k>0 else -1
        if p%12 in S: k-=1 if k>0 else -1
    return p
def under(lead,c):
    "two voices close below the lead"
    T=tones(c)
    if len(T)>3: T=T if lead%12==T[2] else [T[0],T[1],T[3]]
    if lead%12 in tones(c): return [p for p in range(lead-3,lead-17,-1) if p%12 in T and p%12!=lead%12][:2]
    S=scale(0,c); return [shift(lead,-2,S),shift(lead,-5,S) if shift(lead,-5,S)%12 in T else shift(lead,-4,S)]
def inv(c,lo,hi,near=None,n=3):
    "close position inside lo..hi, top note nearest to `near`"
    T=tones(c); T=T if len(T)==n else [T[k] for k in(0,1,3)]; o=[]
    for b in range(lo,hi+1):
        if b%12 in T:
            v=[b]
            while len(v)<n: v.append(next(p for p in range(v[-1]+1,v[-1]+12) if p%12 in T))
            if v[-1]<=hi: o.append(v)
    m=near if near is not None else (lo+hi)/2+3
    return min(o,key=lambda v:abs(v[-1]-m))
class Harm:
    "chord at a slot. `at` as written, `pl` as played: in a push bar the next chord comes one slot early. 'D/E' is two halves"
    def __init__(s,bars,cell=8,push=()): s.w=cell; s.push=set(push); s.c=[h for b in bars for h in(b.split('/') if '/' in b else [b,b])]; s.h=cell//2
    def at(s,i): return s.c[min(int(i)//s.h,len(s.c)-1)]
    def pl(s,i): return s.at(i+1) if int(i)%s.w==s.w-1 and int(i)//s.w in s.push else s.at(i)
    def of(s,i,d): return s.at(i+1) if i%2==1 and d>1 else s.at(i)
def read(t,off=0,cell=8):
    "written tune -> [(slot,length,note,mark)]"
    o=[]; k=off
    for b in t.strip().strip('|').split('|'):
        w=b.split(); assert len(w)==cell,(len(w),b)
        for x in w:
            if x=='-':
                if o and o[-1][0]+o[-1][1]==k: o[-1][1]+=1
            elif x!='.': a=x[-1] if x[-1] in'!>/*~v' else ''; o.append([k,1,note(x[:-1] if a else x),a])
            k+=1
    return [tuple(x) for x in o]
class Band:
    B=.5; swing=0; tr=0; low=28
    def __init__(s,style,seed,bpm=195,key='A',home='A'): s.style=style; s.seed=seed; s.bpm=bpm; s.key=key; s.home=home; s.R=random.Random(f'{style}{seed}'); s.p={k:[] for k in PARTS}; s.secs=[]; s.off=0; s.N=0; s.hooks={}
    def sec(s,nm,X):
        s.off+=s.N; b=X[0].split(); s.push={n-1 for n in X[1]}; s.H=Harm(b,push=s.push); s.N=8*len(b); g=round(4/s.B/8)      # cells to a bar
        c=[' '.join(moved(z,s.tr) for z in x.split('/')) for x in b]
        s.secs.append(dict(name=nm,bars=len(b)//g,chords=[' '.join(dict.fromkeys(c[k:k+g])) for k in range(0,len(b),g)],key=s.tr)); s.hooks[nm]=X[2]
    def tune(s,t,off=0): return read(t,off)
    @staticmethod
    def beat_(i,d): 
        if i%2==1 and d>1: i+=1
        return 3 if i%8==0 else 2 if i%4==0 else 1 if i%2==0 else 0
    def add(s,part,i,d,note,v,art='',lay=0):
        if i>=s.N or i<0: return
        t=i+(s.swing if i%2==1 else 0)+lay; v=min(1,max(.05,v+s.R.uniform(-.03,.03)))
        if part in PITCHED: note+=s.tr
        if part=='bass' and note<s.low: note+=12
        s.p[part].append([round((s.off+t)*s.B,4),round(max(.12,min(d,s.N-t-.02))*s.B,4),note,round(v,3),art])
    def line(s,part,n,t,vel=.9):
        for i,d,p,a in read(t): s.add(part,n*8+i,d*.93 if a!='>' else .7,p,vel+(.05 if a=='>' or i==0 else -.04 if i%2 else 0),'stac' if a=='>' else 'slide' if a=='/' else '')
    def out(s):
        for w,ns in s.p.items():
            ns.sort(key=lambda x:(x[0],x[2] or 0,-x[3])); o=[]; one=w not in('gang','clap') and w not in('gclean','gdist','glead','organ','piano','tom','perc')
            for x in ns:                   # one stroke or breath at a time; a repeated string stops the old note
                q=[y for y in o[-12:] if one or y[2]==x[2]]
                if q and x[0]-q[-1][0]<.02:
                    if x[3]>q[-1][3]: q[-1][1:]=x[1:]
                    continue
                if w in PITCHED:
                    for y in q[-1:]:
                        if y[0]+y[1]>x[0]: y[1]=round(x[0]-y[0]-.01,4)
                o.append(x)
            s.p[w]=o
        return dict(style=s.style,seed=s.seed,bpm=s.bpm,key=s.key,sections=s.secs,parts={k:v for k,v in s.p.items() if v},hooks=s.hooks)
