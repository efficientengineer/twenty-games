"""The band's writer: (style, seed) -> score.json.   python compose.py ska 7 out.json [--why]

score = {style,seed,bpm,key,sections:[{name,bars,chords}],parts:{part:[[beat,dur,note,vel,art]..]},hooks}
Beats count from the song start. Nothing starts before its section or is held past its end.
A chord entry with a space ("D E") is two chords of half a bar each.

Articulations (render.py may ignore any it has no sample for):
 drums   ''  acc  ghost  flam  choke(crash, stop it after dur)
 tom     note 50 high, 47 mid, 43 floor.   perc note is General MIDI: 54 tambourine, 56 cowbell, 65/66 timbale high/low, 70 shaker
 bass    ''  stac  slide(into the note)  mute(dead note)  leg
 gclean  up  down  mute(scratch, no pitch)  ring
 gdist   open  pm(palm mute)  stac
 organ   bub(short bubble)  stac  hold     piano  stac
 horns   ''  stac  ten  acc  scoop(from below)  fall  doit  swell  grace(very short, slides to the next)
 melodica '' stac ten scoop

Where the rules come from (rules only, no melody is taken from anywhere):
 en.wikipedia.org Ska, Ska_punk, Reggae, Rocksteady, One_drop_rhythm, Ska_stroke, Dub_music: offbeat upstroke,
   one drop / rockers / steppers, bass on root and fifth in dotted rhythm, trumpet+sax+trombone
 berklee.edu/news/bubblin, splice.com/blog/reggae-chord-progressions: organ bubble, left hand on "e" and "a", right hand chop with the guitar
 muzines.co.uk/articles/reggae-roots/2993: high timbale, used sparingly
 evanrogersmusic.com writing-horns-for-pop-songs, soundonsound.com top-brass-part-3/4 (search excerpts): close voicing for stabs,
   trombone an octave under the trumpet for lines, pushes just before the beat, falls and doits
 Everything else (rhythm cells, fills, bass riffs, weights) is own judgment.

One grid for all styles: a slot is an eighth at 172 = a sixteenth at 86. Every section is 64 slots, 8 'cells' of 8 slots.
"""
import json, math, random, sys

PC = {'C':0,'C#':1,'D':2,'D#':3,'E':4,'F':5,'F#':6,'G':7,'G#':8,'A':9,'A#':10,'B':11}
NN = 'C C# D D# E F F# G G# A A# B'.split()
QU = {'':(0,4,7),'m':(0,3,7),'7':(0,4,7,10),'m7':(0,3,7,10)}
name = lambda m: NN[m%12]+str(m//12-1)
def chord(c):
    r = c[:2] if c[1:2]=='#' else c[:1]
    return PC[r], QU[c[len(r):]]
def tones(c): r,q = chord(c); return [(r+i)%12 for i in q]
def scale(key,c):
    "seven notes that sound right over chord c in this song"
    s = {9,11,1,2,4,6,8}
    for t in tones(c):
        if t not in s: s -= {(t-1)%12,(t+1)%12} - set(tones(c)); s.add(t)
    return s
PENT = {9,11,1,4,6}          # A major pentatonic is F# minor pentatonic
BLUE = {'ska':0,'reggae':0,'dub':0}

# ---------------------------------------------------------------- melody

def onsets(rh):
    "'x-.': note, hold, rest -> [(slot,dur)]"
    o = []
    for i,c in enumerate(rh):
        if c=='x': o.append([i,1])
        elif c=='-' and o and rh[i-1]!='.': o[-1][1] += 1
    return o
# call bars and answer bars. A leading '-' ties over the bar line (needs a note or hold before it).
CELLS = {
 'hook': (['x.xx.xx.','x-x-xx-.','.xx.xx-.','x-.xx.x-','x.xxx.x.','x--x--x-','x-xx-xx-','.x.xx-x-','x-x-.xx-','x.x.xx-x','x-xx-x-x','x.xx-x-.','xx.xx.x-','x--xx-x-'],
          ['x-----..','x-x-....','-x-x....','x.x-....','---.....','.xx-....','x..x-...','-.xx-...','x-xx-...','.x.x-...','x-.x----','--xx----'.replace('----','--..')]),
 'verse':(['x-x-x-..','..x-xx-.','x-xx-...','.xx-x-..','x--x-x-.','..xxx-x-','x-x-.x-.','.x-xx-..','x--x-.x-'],
          ['x---....','x-x-....','---.....','.x--....','-x-.....','xx-.....','x.x.....']),
 'solo': (['x-xxxxx-','xxx-xxx-','.xxxxxx-','x-x-xxxx','x--xxxx-','xxxx-xx-','.xx-xxxx','x-xx-xxx'],
          ['x---....','x-x---..','xxx-....','-xxx-...','x-xx--..','--xx-...','xx-x--..']),
 'reg':  (['x--x-x-.','x-x-x-..','..x-x-x-','x---x-x-','.x-x-x-.','x--x--x-','x-.x-.x-','..xxx-x-','x-xx-x-.'],
          ['x---....','-----...','x-x---..','---.....','.x-x--..','x--x----'.replace('----','--..'),'-.x-x-..']),
 'dub':  (['x---x-x-','..x-xx--','x--x--x-','x-x-x---','..x-x-x-','x-xx----','.x-x-x--'],
          ['x-----..','-----...','x-x-----'.replace('-----','---..'),'--......','.x----..','x--x--..']),
}
def ends_open(rh): return rh[-1]!='.'
def rhythm(R,kind):
    a,b = CELLS[kind]
    while 1:
        x,y = R.choice(a),R.choice(b)
        if y[0]=='-' and not ends_open(x): continue
        if y[0]=='-' and x[-1]=='-' and len(y.split('.')[0])>5: continue
        n = (x+y).count('x')
        if {'hook':6,'verse':4,'solo':7,'reg':4,'dub':4}[kind] <= n <= {'hook':10,'verse':7,'solo':12,'reg':8,'dub':8}[kind]: return x+y

class Harm:
    "chord at a slot; a note pushed over a chord change belongs to the next chord"
    def __init__(s,bars):
        s.c = list(bars) if not any(' ' in b for b in bars) else [h for b in bars for h in (b.split()*2 if ' ' not in b else b.split())]
        s.w = 64//len(s.c)
    def at(s,i): return s.c[min(int(i),63)//s.w]
    def of(s,i,d): return s.at(i+1) if i%2==1 and d>1 and i<63 else s.at(i)
def strong(i,d):
    if i%2==1 and d>1: i += 1
    return 3 if i%8==0 else 2 if i%4==0 else 1 if i%2==0 else 0

CURVES = {'arch':lambda x:math.sin(math.pi*x)*4-1,'down':lambda x:4-7*x,'up':lambda x:7*x-3,
          'dip':lambda x:2-math.sin(math.pi*x)*4,'late':lambda x:-1 if x<.5 else 4-6*(x-.5)}
STEP = {0:1.0,1:2.6,2:3.4,3:1.7,4:1.1,5:.9,7:.6,8:.2,9:.25,12:.15}
def draw(R,on,H,off,lo,hi,mid,curve,first=None,last=None,arp=1):
    "pitches for the onsets of one phrase, off = slot of its start"
    out=[]; n=len(on); f=CURVES[curve]
    for k,(i,d) in enumerate(on):
        c=H.of(off+i,d); T=tones(c); S=scale(0,c); st=strong(i,d); prev=out[-1] if out else first
        want = mid+f(k/max(1,n-1))
        ws=[];ps=[]
        for p in range(lo,hi+1):
            q=p%12
            if q not in S: continue
            w = 1.0 if q in T else (.55 if q in PENT else .2)*(.12 if st>=2 or d>=3 else .5 if st else 1)
            if q in T and q not in PENT: w*=.8
            if out or first is not None: w *= STEP.get(abs(p-prev),0)*(arp if abs(p-prev)>2 else 1)
            if len(out)>1 and abs(out[-1]-out[-2])>=5: w *= 1.6 if (p-out[-1])*(out[-1]-out[-2])<0 and abs(p-out[-1])<=4 else .3
            if len(out)>1 and out[-1]==out[-2]==p: w*=.15
            w *= math.exp(-((p-want)/3.2)**2)
            if k==n-1 and last: w = w if q in last else w*1e-4
            ws.append(w);ps.append(p)
        if sum(ws)<=0: return None
        out.append(R.choices(ps,ws)[0])
    return out
def shift(p,k,S):
    "k scale steps"
    while k: 
        p += 1 if k>0 else -1
        if p%12 in S: k -= 1 if k>0 else -1
    return p
def fit(p,on,H,off):
    "move only the heavy notes that do not fit the new chord, by the least"
    o=[]
    for q,(i,d) in zip(p,on):
        c=H.of(off+i,d); T=tones(c); S=scale(0,c)
        ok = T if strong(i,d)>=2 or d>=3 else S
        if q%12 not in ok: q=min((x for x in range(q-4,q+5) if x%12 in ok),key=lambda x:(abs(x-q),x<q))
        o.append(q)
    return o

def tune(R,kind,H,lo,hi,mid,close=(9,),half=False):
    "eight bars: A A' A B, each phrase 16 slots"
    rh=rhythm(R,kind); on=onsets(rh); cur=R.choice(list(CURVES)); mm=mid+R.randint(-2,2)
    T=lambda s:tones(H.at(s))
    A=draw(R,on,H,0,lo,hi,mm,cur,last=T(8))
    if not A: return None
    # second phrase
    way=R.choice(['tail','tail','seq','same'])
    if way=='seq':
        k=R.choice([-2,-1,1,2]); A2=fit([shift(p,k,scale(0,H.at(16+i))) for p,(i,d) in zip(A,on)],on,H,16)
    else: A2=fit(A,on,H,16)
    if way=='tail':
        h=max(2,len(on)-R.choice([2,3])); t=draw(R,on[h:],H,16,lo,hi,A2[h-1]+R.choice([-3,0,3]),R.choice(['down','up']),first=A2[h-1],last=T(24))
        if t: A2=A2[:h]+t
    # A A' A B, or A B A C, or a sentence: A A', then the head of A alone twice, climbing to the ending
    form=R.choices(['aaba','abac','sent'],[4,2,3])[0]; o2=o3=on
    if form=='abac':
        r2=rhythm(R,kind); o2=onsets(r2); A2=draw(R,o2,H,16,lo,hi,mm+R.choice([-2,2,3]),R.choice(list(CURVES)),first=A[-1],last=T(24))
        if not A2: return None
    A3=fit(A,on,H,32)
    if form=='sent':
        na=rh[:8].count('x'); h=rh[:8]
        if h[-1]=='-' : h=h[:-1]+'.'
        o3=onsets(h+h); k=R.choice([1,2,-1]); k0=R.choice([0,1,2])
        if len(o3)!=2*na or na<3: return None
        A3=fit([shift(p,k0 if j<na else k0+k,scale(0,H.at(32+i))) for j,(p,(i,d)) in enumerate(zip(A[:na]*2,o3))],o3,H,32)
    # last phrase: the head of the motif twice as short sequence, or a new line, then an ending
    bw=R.choice(['frag','new','head'])
    e=R.choice(['x---....','-.......','x-x-....','x.x.x-..','.x--....','xx.x-...','x-------' if kind=='dub' else 'x-----..'])
    if kind=='solo': e=R.choice(['x---....','x-xx-...','xxx---..'])
    a=rh[:8]
    if bw=='new':
        a=R.choice(CELLS[kind][0])
    if e[0]=='-' and a[-1]=='.': e='x---....'
    br=a+e; bo=onsets(br); L=set(close)&set(T(56)) or set(T(56))
    if bw=='new': B=draw(R,bo,H,48,lo,hi,mm+R.choice([1,2,3]),R.choice(['arch','up','down']),last=L)
    else:
        na=a.count('x'); k=0 if bw=='head' else R.choice([-1,1,2,3])
        B=fit([shift(p,k,scale(0,H.at(48+i))) for p,(i,d) in zip(A[:na],bo)],bo[:na],H,48)
        if na<len(bo):
            t=draw(R,bo[na:],H,48,lo,hi,B[-1]+R.choice([-3,0,2]),R.choice(['down','up']),first=B[-1],last=L); B = B+t if t else None
    if not B: return None
    ph=[(on,A),(o2,A2),(o3,A3),(bo,B)]
    for q,(o,p) in enumerate(ph):
        if any(not lo<=x<=hi for x in p): return None
    m=[(q*16+i,d,p) for q,(o,ps) in enumerate(ph) for (i,d),p in zip(o,ps)]
    # pickups: one or two scale notes into a phrase, where the breath before it is long enough
    if R.random()<.55:
        two=R.random()<.5; up=R.choice([-1,-1,1])
        for q in (1,2,3):
            f=next((x for x in m if x[0]>=q*16),None); b=[x for x in m if x[0]<q*16]
            if not f or f[0]!=q*16 or b[-1][0]+b[-1][1]>q*16-(4 if two else 3): continue
            S=scale(0,H.at(q*16)); pk=[(q*16-1,1,shift(f[2],up,S))]
            if two: pk=[(q*16-2,1,shift(f[2],2*up,S))]+pk
            if all(lo<=x[2]<=hi for x in pk): m+=pk; m.sort()
    return m
def phrases(m):
    "four lists; a note alone after a rest at the very end of a phrase is a pickup to the next"
    ph=[[],[],[],[]]
    for k,(i,d,p) in enumerate(m):
        q=i//16
        if i%16>=14 and q<3 and ph[q]:
            e=[x for x in ph[q] if x[0]%16<14 or x[0]//16<q]
            if e and e[-1][0]+e[-1][1]<=q*16+14: q+=1
        ph[q].append((i,d,p))
    return ph
def solo(R,H,lo,hi,mid,close,quote):
    "four free phrases: a quote of the hook, an answer, a climb, a way home"
    m=[]; pr=None; rs=[rhythm(R,'solo') for _ in range(4)]
    if R.random()<.5: rs[2]=rs[0]
    rs[3]=rs[3][:8]+R.choice(['x-x-x---','xxx-x---','x-xx----','-xx-x---' if rs[3][7]!='.' else 'xx-xx---'])
    for q in range(4):
        on=onsets(rs[q]); L=tones(H.at(q*16+8)); 
        if q==3: L=set(close)&set(L) or set(L)
        top=mid+(-1,1,5,2)[q]
        ps=draw(R,on,H,q*16,lo,hi,top,R.choice(['arch','up','late'] if q==2 else list(CURVES)),first=pr,last=L,arp=1.7)
        if not ps: return None
        # blue note or half step below a chord tone, on a weak short note
        for k in range(1,len(ps)-1):
            i,d=on[k]; a,b=ps[k-1],ps[k+1]
            if d==1 and i%2 and on[k+1][0]==i+1 and b%12 in tones(H.at(q*16+i+1)) and 1<=abs(a-(b-1))<=3 and R.random()<.45: ps[k]=b-1
        m+=[(q*16+i,d,p) for (i,d),p in zip(on,ps)]; pr=ps[-1]
    if quote and R.random()<.5:
        t=min((0,-12,12,-24),key=lambda t:abs(sum(x[2] for x in quote)/len(quote)+t-mid)); u=[(i,d,p+t) for i,d,p in quote if i<8]
        if all(lo<=x[2]<=hi for x in u): m=u+[x for x in m if x[0]>=8]
        if m[len(u)][0]<u[-1][0]+u[-1][1]: return None
    return m

bell = lambda x,m,s: math.exp(-((x-m)/s)**2)
WANT = {'hook':dict(steps=.5,rep=.2,leap=.12,sync=.42,motif=8,total=11,dist=5,rest=.3),
        'verse':dict(steps=.55,rep=.2,leap=.1,sync=.35,motif=6,total=9,dist=4,rest=.45),
        'solo':dict(steps=.5,rep=.08,leap=.15,sync=.3,motif=10,total=16,dist=6,rest=.25),
        'reg':dict(steps=.55,rep=.18,leap=.1,sync=.35,motif=7,total=10,dist=4.5,rest=.35),
        'dub':dict(steps=.6,rep=.12,leap=.12,sync=.3,motif=7,total=11,dist=4.5,rest=.35)}
def rate(m,H,kind,close=(9,)):
    "how good a tune is: named terms, each about 0..1 times its weight; penalties are negative"
    W=WANT[kind]; r={}; ph=phrases(m)
    if any(len(p)<2 for p in ph): return -99,r
    iv=[(b[2]-a[2]) for p in ph for a,b in zip(p,p[1:])]; n=len(iv)
    A=ph[0]; ap=[x[2] for x in A]; ai=[b-a for a,b in zip(ap,ap[1:])]
    r['steps']=1.2*bell(sum(0<abs(i)<=2 for i in iv)/n,W['steps'],.2)
    r['repeats']=.8*bell(sum(i==0 for i in iv)/n,W['rep'],.15)
    r['leaps']=1.*bell(sum(abs(i)>=5 for i in iv)/n,W['leap'],.09)
    bad=0
    for p in ph:
        q=[x[2] for x in p]
        for k,(a,b) in enumerate(zip(q,q[1:])):
            i=b-a
            if abs(i) in (6,10,11) or abs(i)>12: bad+=1
            if abs(i)>=5 and k+2<len(q):
                j=q[k+2]-b
                if j*i>0 and abs(j)>2: bad+=.7
                elif abs(j)>5: bad+=.4
    r['bad leaps']=-1.2*bad
    # chord fit, held clashes, and leaving a foreign note by step
    g=t=0; hang=0
    for p in ph:
        for k,(i,d,x) in enumerate(p):
            c=H.of(i,d); w=d*(1+strong(i,d)); t+=w; ok=x%12 in tones(c); g+=w*ok
            if not ok and kind=='solo' and d==1 and k+1<len(p) and p[k+1][2]-x==1: continue
            if not ok:
                if k+1<len(p):
                    if abs(p[k+1][2]-x)>2: hang+=1
                else: hang+=1
                if d>=3: hang+=1
                elif d==2 and (x+1)%12 in tones(c) or d==2 and (x-1)%12 in tones(c): hang+=.45     # rubs a half step against the chords
            # a held note must still fit when the chord changes under it
            if d>=3 and x%12 not in tones(H.at(min(63,i+d-1))): hang+=.8
    r['chord fit']=1.5*min(1,g/t/.88)
    r['hanging']=-.7*hang
    ar=max(ap)-min(ap); al=[x[2] for x in m]; tr=max(al)-min(al)
    r['motif range']=bell(ar,W['motif'],3.5); r['range']=.8*bell(tr,W['total'],4)
    top=max(al); tops=[q for q in range(4) if top in [x[2] for x in ph[q]]]
    nt=sum(x==top for x in al)
    r['peak']=1.0*(1 if tops==[3] else .8 if 3 in tops and nt<=4 else .5 if nt<=3 else .1)
    # syncopation: off slots with nothing on the next beat, or tied into it
    sy=ns=0; st={x[0] for x in m}
    for i,d,x in m: ns+=1; sy+= i%2==1 and (i+1) not in st
    r['syncopation']=1.3*bell(sy/ns,W['sync'],.17)
    tn=sum(1 for a,b in zip(ai,ai[1:]) if a*b<0)/max(1,len(ai)-1)
    r['shape']=1.*bell(tn,.25,.28)
    r['few pitches']=.8*bell(len(set(ap)),W['dist'],1.3)
    # inner echo: an interval pair or rhythm that comes back inside the motif
    g2=list(zip(ai,ai[1:])); du=[x[1] for x in A]
    r['echo']=.5*(len(g2)-len(set(g2))>0)+.4*(len({tuple(du[k:k+3]) for k in range(len(du)-2)})<len(du)-2)
    r['pentatonic']=1.*min(1,sum(x%12 in PENT for x in al)/len(al)/.85)
    ends=[p[-1][2]%12 for p in ph]
    r['question']=.6*(ends[0]!=ends[1])+.3*(ends[0] not in close)
    r['ending']=1.2*(ends[3] in close)+.3*(abs(ph[3][-1][2]-ph[3][-2][2])<=2 if len(ph[3])>1 else 0)
    same=sum(a[2]==b[2] for a,b in zip(ph[0],ph[1]))/len(ph[0])
    if len(ph[1])!=len(ph[0]) or [x[0]%16 for x in ph[1]]!=[x[0]%16 for x in ph[0]]: same=.35 if [x[0]-32 for x in ph[2] if x[0]>=32]==[x[0] for x in ph[0]] else .1
    r['answer']=.9*bell(same,.6,.3) if kind!='solo' else 0
    # a hook says something: one clear jump or one long held push, and the last phrase goes somewhere else
    if kind!='solo':
        r['character']=.7*(any(4<=abs(i)<=9 for i in ai) and len(set(ap))>=4)+.4*any(x[1]>=3 and x[0]%2 for x in A)
        l=[x[2] for x in ph[3]]; r['lift']=.6*(max(l)>max(ap))
    # leading note and fourth want to go home
    rs=0
    for p in ph:
        for a,b in zip(p,p[1:]):
            if a[2]%12==8 and b[2]-a[2] not in (0,1,-2,-4,5) and H.of(a[0],a[1]) not in('E','E7','C#m','C#7'): rs+=1
    r['pull']=-.6*rs
    rest=1-sum(x[1] for x in m)/64
    r['rest']=.8*bell(rest,W['rest'],.13)
    run=mx=0
    for a,b in zip(iv,iv[1:]):
        run = run+1 if a==b==0 else 0; mx=max(mx,run)
    r['stuck']=-.8*mx
    return sum(r.values()),r

def best(R,kind,H,lo,hi,mid,close=(9,),n=6000,avoid=(),quote=None):
    b=None
    for _ in range(n):
        m=tune(R,kind,H,lo,hi,mid,close) if kind!='solo' else solo(R,H,lo,hi,mid,close,quote)
        if not m: continue
        s,r=rate(m,H,kind,close)
        rh=tuple(x[0] for x in m if x[0]<16)
        if any(rh==a for a in avoid): s-=1.5
        if not b or s>b[0]: b=(s,m,r)
    return b
def say(m,B=2):
    "tune in note names, | at bar lines, ~ hold, _ rest"
    o=['_']*64
    for i,d,p in m:
        o[i]=name(p)
        for k in range(i+1,min(64,i+d)): o[k]='~'
    return ' | '.join(' '.join(o[b:b+8]) for b in range(0,64,8))

# ---------------------------------------------------------------- voicings
RANGE={'trumpet':(54,82),'tenor':(46,75),'trombone':(41,70)}
def under(lead,c,nxt=None):
    "two voices close below the lead"
    T=tones(c); T=T[:3] if lead%12 in T[:3] else ([T[0],T[1],T[3]] if len(T)>3 else T)
    if lead%12 in tones(c):
        v=[p for p in range(lead-3,lead-17,-1) if p%12 in T and p%12!=lead%12][:2]
    else:   # passing note: third and sixth below in the scale, so the block moves in parallel
        S=scale(0,c); v=[shift(lead,-2,S),shift(lead,-5,S) if shift(lead,-5,S)%12 in T else shift(lead,-4,S)]
    return v
def inv(c,lo,hi,near=None,n=3):
    "close position of a chord inside lo..hi, top note nearest to `near`"
    T=tones(c); T = T if len(T)==n else (T[:3] if n==3 else T)
    if len(tones(c))>3 and n==3: T=[tones(c)[k] for k in (0,1,3)]
    o=[]
    for b in range(lo,hi+1):
        if b%12 in T:
            v=[b]
            while len(v)<n: v.append(next(p for p in range(v[-1]+1,v[-1]+12) if p%12 in T))
            if v[-1]<=hi: o.append(v)
    m=near if near is not None else (lo+hi)/2+3
    return min(o,key=lambda v:abs(v[-1]-m))

# ---------------------------------------------------------------- the song
PARTS='kick snare rim hatc hato ride crash tom perc bass gclean gdist organ piano trumpet tenor trombone melodica'.split()
class Song:
    def __init__(s,style,seed):
        s.style=style; s.seed=seed; s.R=random.Random(f'{style}{seed}'); s.B=.5 if style=='ska' else .25
        s.p={k:[] for k in PARTS}; s.secs=[]; s.off=0; s.hooks={}; s.why={}
        s.swing={'ska':.03,'reggae':.13,'dub':.15}[style]
    def sec(s,nm,bars):
        if s.secs: s.off+=64
        n=8 if s.style=='ska' else 4
        s.secs.append(dict(name=nm,bars=n,chords=bars)); s.H=Harm(bars); s.nm=nm; return s.H
    def add(s,part,i,d,note,v,art='',lay=0):
        if i>=64 or i<0: return
        sw=s.swing if i%2==1 else s.swing*.6 if i%1 and i%2>1 else 0     # late second half of each pair
        t=i+sw+lay; v=min(1,max(.05,v+s.R.uniform(-.035,.035)))
        d=max(.12,min(d-(sw if d>1 else 0),64-t-.02)); t=max(0,t)
        s.p[part].append([round((s.off+t)*s.B,4),round(d*s.B,4),note,round(v,3),art])
    def pat(s,part,bar,str_,note=None,d=.9,scale=1,art=None):
        for k,ch in enumerate(str_):
            if ch in '. ': continue
            v=int(ch)/9*scale
            s.add(part,bar*8+k*8/len(str_.replace(' ','')) if 0 else bar*8+k*8/len(str_),d,note,v,art if art is not None else 'ghost' if v<.4 else 'acc' if v>.95 else '')

    # ---- drums
    def fill(s,bar,size=1,kind=None):
        "ska fills, sixteenths; size in bars (.5 or 1)"
        R=s.R; b=bar*8
        F=[ # (snare, high, mid, floor, kick) over 16 sixteenths
         ('9.77........... ','....9.77........','........9.77....','............9.77','9...9...9...9...'),
         ('9.3.9.3.99..9...','................','..........9.....','.............99.','9...9...9...9.8.'),
         ('9..9..9.........','................','........9.9.....','............9.9.','9..9..9.9.9.9.9.'),
         ('4455667788999999','................','................','................','9...9...9...9...'),
         ('9.9.............','....9.9.........','........99..99..','..............99','9...9...9...9...'),
         ('..99..99..99....','................','................','9...9...9...99..','9...9...9...9...')]
        f=kind if kind is not None else R.randrange(len(F)); a=0 if size==1 else 8
        for part,st,nt in zip(('snare','tom','tom','tom','kick'),F[f],(None,50,47,43,None)):
            for k,ch in enumerate(st):
                if k>=a and ch in '3456789': s.add(part,b+k*.5,.9,nt,int(ch)/9*(.9 if k%2 else 1),'ghost' if ch=='3' else 'acc' if ch=='9' and k%4==0 else '')
    def drums(s,feel,a=0,b=8,crash=True,fill=True,mid=True):
        R=s.R
        if crash: s.add('crash',a*8,6,None,.95,'acc')
        end=b-(1 if fill else 0)
        for n in range(a,end):
            two=n%2; four=n%4==3
            if feel=='ska':
                s.pat('kick',n,R.choice(['9...8...','9...8..6','9...8.6.']) if two else '9...8...')
                s.pat('snare',n,R.choice(['..9..39.','..93..9.','..9...92']) if two else R.choice(['..9...9.','..9..29.']))
                s.pat('hatc',n,'5.5.5.5.' if n>=0 else ''); s.pat('hato',n,'.7.7.7.8',d=.8)
            elif feel=='tight':     # closed hat on the offbeat, one open at the end of the pair
                s.pat('kick',n,'9...8...' if not two else R.choice(['9..68...','9...8..7']))
                s.pat('snare',n,R.choice(['..9..39.','..93..9.','..9...9.']))
                s.pat('hatc',n,'48484848' if not two else '4848484.'); 
                if two: s.pat('hato',n,'.......8',d=.8)
            elif feel=='trad':      # old school: kick and side stick together on two and four, hat in swung eighths
                s.pat('kick',n,'..8...9.'); s.pat('rim',n,'..8...9.'); s.pat('hatc',n,'74847484')
                s.pat('snare',n,R.choice(['........','.......3','...2....']))
            elif feel=='skate':     # the punk beat
                s.pat('kick',n,'9..8.8..' if not two else R.choice(['9..89...','9..8.8.8','98.8.8..']))
                s.pat('snare',n,'..9...9.' if not four else '..9...98'); s.pat('ride',n,'8.7.8.7.' if s.nm[-1]!='B' else '8.8.8.8.')
            elif feel=='double':    # kick and snare in turn on eighths
                s.pat('kick',n,'9.8.9.8.'); s.pat('snare',n,'.8.9.8.9'); s.pat('ride',n,'8.7.8.7.')
            elif feel=='half':
                s.pat('kick',n,'9..7....' if not two else R.choice(['9....7..','9..7...6'])); s.pat('snare',n,'....9...' if not two else R.choice(['....9..3','....9.2.'])); s.pat('hatc',n,'7.5.7.5.'); 
                if four: s.pat('hato',n,'......7.')
            if n==a+3 and mid and feel in('ska','tight','skate') and b-a>4:
                s.p['snare']=[x for x in s.p['snare'] if x[0]<(s.off+n*8+6)*s.B]
                for k,(p,nt) in enumerate((('snare',None),('snare',None),('tom',47),('tom',43))): s.add(p,n*8+6+k*.5,.9,nt,.7+.08*k)
            if feel in('skate',) and n==a+4: s.add('crash',n*8,5,None,.85)
        if fill: s.fill(b-1); s.add('hatc',(b-1)*8,.9,None,.5)
    def riddim(s,feel,a=0,b=8,crash=True,fill=True,hat=1):
        "reggae: a cell is half a bar at 86; the drop is its third quarter"
        R=s.R
        if crash: s.add('crash',a*8,6,None,.7)
        for n in range(a,b):
            last=fill and n==b-1; two=n%2
            if not last:
                s.pat('kick',n,{'one':'....9...','rock':'7...9...','step':'8.7.9.7.'}[feel]); s.pat('rim',n,'....9...' if R.random()<.7 or not two else '....9..4')
                if hat:
                    s.pat('hatc',n,R.choice(['7.65746.','746.746.','7.657.65']) if not two else R.choice(['7.65745.','7465746.']),scale=.85)
                    if two and R.random()<.45: s.pat('hato',n,'......6.',scale=.9)
                s.pat('perc',n,'4.6.4.6.' if hat else '..5...5.',note=70,scale=.7)
                if two and R.random()<.5: s.pat('snare',n,R.choice(['......32','.......3','.2......']))
            else:
                f=R.randrange(4)
                S,T,H,L,K=[('9.7799..','........','........','......9.','......9.'),('..99....','....99..','........','......9.','9...9.9.'),
                     ('9..9..9.','........','.7......','.......8','9..9..9.'),('....7799','9.9.....','........','........','9...9...')][f]
                s.pat('snare',n,S,scale=.85); s.pat('perc',n,T,note=65,scale=.8); s.pat('perc',n,H,note=66,scale=.8); s.pat('tom',n,L,note=43,scale=.85); s.pat('kick',n,K,scale=.8); s.pat('hatc',n,'6.......')
        if b-a==8 and feel!='one' : s.add('perc',a*8+30,.9,65,.6); s.add('perc',a*8+31,.9,65,.75)

    # ---- bass
    def walk(s,a=0,b=8,vel=.8,cyc=4):
        "four to the bar: chord tones, then a neighbour of the next root"
        R=s.R; H=s.H; plan={}; prev=None; out=[]
        for n in range(a,b):
            c=H.at(n*8); r,q=chord(c); nx=H.at((n+1)*8) if n<7 else 'A'
            rs=[p for p in range(31,48) if p%12==r]
            lo=min(rs,key=lambda p:abs(p-(prev if prev else 36))+(1 if p<33 else 0)) if n%cyc or n==a else plan['r0'] if n>a else rs[0]
            if n==a: plan['r0']=lo
            third,fifth=lo+q[1],lo+q[2]; six=lo+9 if (r+9)%12 in scale(0,c) else lo+q[2]+3
            if R.random()<.8 and (n%cyc) in plan and n<b-2: k=plan[n%cyc]
            else: k=R.choice([0,0,1,2,3,4,5,6]) ; plan.setdefault(n%cyc,k)
            nr=min((p for p in range(31,48) if p%12==chord(nx)[0]),key=lambda p:abs(p-lo))
            m={0:[lo,third,fifth],1:[lo,lo+12,fifth],2:[lo,fifth,six],3:[lo,shift(lo,1,scale(0,c)),third],4:[lo,lo,fifth],5:[lo,fifth,third],6:[lo+12,fifth,third]}[k]
            l=m[-1]
            ap=[p for p in (nr-1,nr+1,shift(nr,-1,scale(0,nx)),shift(nr,1,scale(0,nx))) if p!=l]
            if nx==c: ap=[fifth if l!=fifth else six, third if l!=third else fifth, lo+12 if l<lo+8 else fifth]
            x=min(ap,key=lambda p:abs(p-l)+(0 if abs(p-nr)==1 else 1.2)+R.random()*2.5)
            m=[p if p<=52 else p-12 for p in m+[x]]
            m=[p if p>=28 else p+12 for p in m]
            for j,p in enumerate(m): s.add('bass',n*8+j*2,1.8 if j!=1 else 1.6,p,vel+(.08 if j==0 else 0),'')
            if n%2 and R.random()<.35: s.add('bass',n*8+7,.8,m[3],vel-.2,'mute')
            prev=m[-1]
    def drive(s,a=0,b=8,vel=.88):
        "eighths under the punk beat: root, a jump to the octave, a walk into the next chord"
        R=s.R; H=s.H; prev=36
        for n in range(a,b):
            if H.at(n*8)!=H.at(n*8+7):
                for i in range(8):
                    r=chord(H.at(n*8+i))[0]; s.add('bass',n*8+i,.9,min((p for p in range(31,47) if p%12==r),key=lambda p:abs(p-prev)),vel-.1*(i%2))
                prev=s.p['bass'][-1][2]; continue
            c=H.at(n*8); r,q=chord(c); lo=min((p for p in range(30,46) if p%12==r),key=lambda p:abs(p-prev)); S=scale(0,c)
            nx=H.at((n+1)*8) if n<7 else 'A'; nr=min((p for p in range(30,46) if p%12==chord(nx)[0]),key=lambda p:abs(p-lo))
            if nr==lo: w=[lo+7,lo+7]
            elif abs(nr-lo)<=2: w=[lo,(nr+lo)//2 if abs(nr-lo)==2 else lo]
            elif nr>lo: w=[shift(nr,-2,scale(0,nx)),nr-1 if (nr-lo)>2 else shift(nr,-1,scale(0,nx))]
            else: w=[shift(nr,2,scale(0,nx)),nr+1 if lo-nr>2 else shift(nr,1,scale(0,nx))]
            if w[0]==w[1]: w[0]=lo
            m=[lo,lo,lo,lo+12 if n%2 else lo,lo+12 if n%2 else lo,lo]+w
            for i,p in enumerate(m): s.add('bass',n*8+i,.92,p,vel+(.08 if i in(0,3) else -.08 if i%2 else 0))
            prev=w[1]
    # tokens are steps of the chord at that slot; a comma is the octave below
    RIFF={'maj':['R - - . 5, - R - . . 3 - R - . .','. . R - R - 3 - 5 - . 5 3 - . .','R - . 5 - . 6 - 5 - - . . . 5, 6,','. . 8 - 5 - 6 - 5 - 3 - R - . .',
                 'R - - 3 - - 5 - . . 6 - 5 - . .','R - . R - . 5, - R - - - . . 5, 6,','R - 3 - 5 - . . 6 - 5 - . . 3 2'],
          'min':['R - - . . R 3 - 4 - 3 - R - . .','. . R R - 5, R - 3 - . R - - . .','R - - - . . 5 - 4 - 3 - R - 7, -','8 - . 8 - . 7 - 5 - - . 4 5 . .',
                 'R - . R - . 3 - R - . . . 7, R -','. . 5, 7, R - - . . . 3 - R - 7, .','R - - 5, - - R - . . 3 4 5 - 3 -']}
    def token(s,t,c,base=33):
        r,q=chord(c); dn=t.endswith(','); t=t.rstrip(',')
        lo=next(p for p in range(base-4,base+8) if p%12==r); S=scale(0,c)
        k={'R':0,'2':1,'3':2,'4':3,'5':4,'6':5,'7':6,'8':7}[t]; p=lo+q[1] if k==2 else lo+q[2] if k==4 else shift(lo,k,S)
        if k==3 and (p-lo)==6: p=lo+q[1]
        if k==6 and q[1]==3: p=lo+10
        if dn: p-=12
        return p if p>=28 else p+12
    def riff(s,r,a=0,b=8,vel=.88,turn=True):
        "a two cell riff over the chords, the same each time but for its last turn"
        R=s.R; r=r.split()
        for n in range(a,b,2):
            t=list(r)
            if n==a+2*((b-a)//4) and R.random()<.6:      # small change: one repeated note becomes the octave
                k=[i for i,x in enumerate(t) if x=='R' and i>4]
                if k: t[k[-1]]='8'
            if turn and n==b-2: t[8:]=R.choice(['R - . . 5, - 6, -','. . R - 3 - 5 -','R - 3 - 5 - . .','8 - 5 - 3 - 2 -']).split()
            i=0
            while i<16:
                if t[i] in '.-': i+=1; continue
                d=1
                while i+d<16 and t[i+d]=='-': d+=1
                p=s.token(t[i],s.H.at(n*8+i)); dl=.92*d
                s.add('bass',n*8+i,dl,p,vel+(.07 if (n*8+i)%8==4 else -.08 if (n*8+i)%2 else 0),'stac' if d==1 else 'slide' if d>=3 and R.random()<.12 else '',lay=.05)
                i+=d

    # ---- chords
    def skank(s,a=0,b=8,vel=.68,style=None,piano=0,stop=()):
        "upstrokes between the beats; scratches and double chops now and then"
        R=s.R; near=70; ska=s.style=='ska'; step=2 if ska else 4
        for n in range(a,b):
            if n in stop: continue
            for i in range(1 if ska else 2,8,step):
                k=n*8+i; v=inv(s.H.at(k),55,76,near); near=v[-1]*.7+70*.3; ac=.08 if i%4>=2 else 0
                for j,p in enumerate(v): s.add('gclean',k,.5 if ska else .75,p,vel+ac-.03*(2-j),'up',lay=.01*(2-j))
                if ska and n%4==3 and i==5 or not ska and n%4==3 and i==6 and R.random()<.6:     # double chop
                    for p in v: s.add('gclean',k+(.5 if ska else 1),.45,p,vel-.16,'down')
                elif R.random()<(.16 if ska else .22): s.add('gclean',k+(.5 if ska else 1),.3,v[-1],.32,'mute')
                if piano:
                    pv=inv(s.H.at(k),57,72,66)
                    for p in pv: s.add('piano',k,.5 if ska else .8,p,piano,'stac')
                    s.add('piano',k,.5 if ska else .8,next(p for p in range(43,55) if p%12==chord(s.H.at(k))[0]),piano-.05,'stac')
    def bubble(s,a=0,b=8,vel=.55):
        "organ: left hand each side of the chop, right hand on it"
        near=64
        for n in range(a,b):
            for i in range(8):
                k=n*8+i; c=s.H.at(k); 
                if s.style=='ska':
                    if i%2: 
                        for p in inv(c,59,74,69): s.add('organ',k,.7,p,vel+.05,'stac')
                    continue
                if i%4==0: continue
                L=inv(c,48,64,58); 
                if i%4==2:
                    for p in inv(c,60,76,70): s.add('organ',k,.8,p,vel+.12,'stac')
                else:
                    for p in L[-2:]: s.add('organ',k,.7,p,vel-(.12 if i%4==1 else .02),'bub')
    def pad(s,a=0,b=8,vel=.45,lo=52,hi=69):
        near=64; k=a*8
        while k<b*8:
            c=s.H.at(k); d=0
            while k+d<b*8 and s.H.at(k+d)==c and d<16: d+=s.H.w if s.H.w<8 else 8
            v=inv(c,lo,hi,near); near=v[-1]
            for p in v: s.add('organ',k,d-.3,p,vel,'hold')
            k+=d
    def power(s,a=0,b=8,how='chug',vel=.8):
        R=s.R
        G={'chug':['x-oo-oo-','x-ooxooo'],'open':['x-----x-','x--x--x-'],'hits':['x..x....','x..x..x.']}[how]
        for n in range(a,b):
            g=G[n%2]; i=0
            while i<8:
                if g[i] in 'xo' or i and s.H.at(n*8+i)!=s.H.at(n*8+i-1):     # strike again when the chord changes
                    d=1
                    while i+d<8 and g[i+d]=='-' and s.H.at(n*8+i+d)==s.H.at(n*8+i): d+=1
                    c=s.H.at(n*8+i); r=next(p for p in range(40,52) if p%12==chord(c)[0])
                    pm=g[i]=='o'; short=how=='hits'
                    for p in ([r,r+7] if pm else [r,r+7,r+12]): s.add('gdist',n*8+i,.8*d if not short else .7,p,vel-(.2 if pm else 0),'pm' if pm else 'stac' if short else 'open')
                i+=1

    # ---- horns
    def art(s,m,k,H,end):
        "articulation and loudness of note k of a tune"
        i,d,p=m[k]; nx=m[k+1] if k+1<len(m) else (99,0,0); gap=nx[0]-i-d; pv=m[k-1] if k else (-9,1,0); rb=i-pv[0]-pv[1]
        v=.74+(.1 if strong(i,d)>=2 else 0)+(.08 if i%2 and d>1 else 0)-(.1 if d==1 and i%2 else 0)+.01*(p-70)
        a='stac' if d==1 and gap>0 else 'acc' if d<=2 and i%2 and d>1 else 'ten' if d>=3 else ''
        if d>=3 and rb>0: a='scoop' if s.R.random()<.45 else a
        if gap>=2 and d>=3 and end: a='fall'
        dl={'stac':.6}.get(a,d*.92 if gap==0 else d*.88)
        return dl,v,a
    def line(s,m,who,mode='solo',vel=0,lead=None,falls=True,last=None):
        "play a tune: solo, octave, unison, block (three part), two"
        R=s.R; H=s.H; s.last=m
        for k,(i,d,p) in enumerate(m):
            nx=m[k+1] if k+1<len(m) else (99,0,0); end=falls and (nx[0]//32!=i//32) 
            dl,v,a=s.art(m,k,H,end); v+=vel; a=last if last and k==len(m)-1 else a; c=H.of(i,d)
            if mode=='solo': s.add(who,i,dl,p,v,a); continue
            mo=mode
            if mode=='octave+' : mo='block' if d>=3 or nx[0]-i-d>=3 else 'octave'
            t=p
            if mo in('octave','unison'):
                s.add('trumpet',i,dl,t,v,a,lay=.0)
                te=t if t<=72 else t-12; s.add('tenor',i,dl,te,v-.05,a,lay=.02)
                tb=t-12; tb=tb if tb>=46 else tb+12; s.add('trombone',i,dl,tb,v-.03,a,lay=.03)
            elif mo=='block':
                x,y=under(t,c)
                if x>73 or y>69: x,y=y,x-12      # open it when the lead is high
                s.add('trumpet',i,dl,t,v,a); s.add('tenor',i,dl,x,v-.08,a,lay=.02); s.add('trombone',i,dl,y,v-.08,a,lay=.03)
            elif mo=='two':
                x=under(t,c)[0]; s.add(who,i,dl,t,v,a); s.add(lead or 'trombone',i,dl,x,v-.08,a,lay=.02)
    STABS=[[(11,1),(13,2)],[(12,1),(13,1),(15,1)],[(11,1),(14,1)],[(13,1),(15,1)],[(12,2),(15,1)],[(11,1),(12,1),(14,1)],[(13,2)],[(10,1),(11,1),(13,2)]]
    def stabs(s,m,who=('trumpet','tenor','trombone'),vel=.78,skip=(),top=74):
        "three part answers in the holes of the tune; the same figure each time, a longer one with a fall at half way"
        R=s.R; busy=[(i-.5,i+d) for i,d,p in m]
        free=lambda k,d:not any(a<k+d and k<b for a,b in busy)
        fits=lambda f:sum(all(free(q*16+i,d) for i,d in f) for q in range(4) if q not in skip)
        f=max(s.STABS,key=lambda f:fits(f)*(1+.35*len(f))+R.random()*.8); near=top
        for q in range(4):
            if q in skip: continue
            g=f if all(free(q*16+i,d) for i,d in f) else max(s.STABS,key=lambda g:len(g)*all(free(q*16+i,d) for i,d in g)+(g[-1]==f[-1])*.5)
            for j,(i,d) in enumerate(g):
                k=q*16+i
                if not free(k,d): continue
                c=s.H.of(k,2) if k%2 else s.H.at(k); near=min((p for p in range(top-6,top+5) if p%12 in tones(c)[:3]),key=lambda p:abs(p-near)+.3*abs(p-top)); v=[near]+under(near,c)
                fall = j==len(g)-1 and q==1 and d>1
                for w,p in zip(who,v[-len(who):] if len(who)<3 else v): s.add(w,k,.55 if d==1 else 1.6,p,vel+(.08 if j==len(g)-1 else 0),'fall' if fall else 'stac' if d==1 else 'acc',lay=.01*who.index(w))
    def tag(s,m):
        "two hits at the very end, when the tune is over early"
        if m[-1][0]+m[-1][1]>59: return
        c=s.H.at(62); t=min((p for p in range(68,77) if p%12 in tones(c)),key=lambda p:abs(p-72)); x,y=under(t,c)
        for i in(61,62):
            for w,p in zip(('trumpet','tenor','trombone'),(t,x,y)): s.add(w,i,.6 if i==61 else 1.5,p,.9,'stac' if i==61 else 'acc')
            s.add('kick',i,.9,None,.95)
    def grace(s,part,m):
        "blue third slid into the major third, only from a rest and only on A or D and A7"
        for k,(i,d,p) in enumerate(m):
            if p%12==1 and d>=3 and s.H.of(i,d) in('A','A7','F#m') and (k==0 or m[k-1][0]+m[k-1][1]<i) and i%64: s.add(part,i-.4,.38,p-1,.6,'grace')

    def out(s):
        # one player cannot start two notes at once on a horn, and stops the old note when a new one starts
        for w in('trumpet','tenor','trombone','melodica','bass'):
            q=sorted(s.p[w],key=lambda x:(x[0],-x[3])); o=[]
            for x in q:
                if o and x[0]-o[-1][0]<.02: continue
                if o and o[-1][0]+o[-1][1]>x[0]: o[-1][1]=round(max(.05,x[0]-o[-1][0]-.01),4)
                o.append(x)
            s.p[w]=o
        for k in s.p: s.p[k].sort(key=lambda x:(x[0],x[2] or 0))
        return dict(style=s.style,seed=s.seed,bpm=172 if s.style=='ska' else 86,key='F#m' if s.style=='dub' else 'A',sections=s.secs,
                    parts={k:v for k,v in s.p.items() if v},hooks=s.hooks,why=s.why)
    def keep(s,nm,b): s.hooks[nm]=say(b[1]); s.why[nm]={'total':round(b[0],2),**{k:round(v,2) for k,v in b[2].items()}}; return b[1]

def ska(seed):
    s=Song('ska',seed); R=s.R
    ch=R.choice([['A','E','F#m','D']*2,['D','E','A','F#m','D','E','A','A'],['F#m','D','A','E']*2,['A','C#7','F#m','D']*2,['D','A','E','F#m','D','A','E','E'],['A','F#m','D','E']*2])
    ve=R.choice([x for x in [['A','F#m','D','E']*2,['A','A','D','E']*2,['F#m','F#m','D','E']*2,['A','C#7','F#m','E']*2,['F#m','E','D','E']*2,['A','D','A','E']*2] if x!=ch])
    ch=ch[:7]+[R.choice(['E','D E'])] if ch[7]!='A' else ch[:6]+['A','E']
    HC=Harm(ch); HV=Harm(ve)
    hook=s.keep('chorus',best(R,'hook',HC,64,79,71,close=(9,4,1,11),n=9000))
    rh=tuple(x[0] for x in hook if x[0]<16)
    ver=s.keep('verse',best(R,'verse',HV,54,69,61,close=(4,11,8,9),avoid=[rh]))
    # intro: hook in octaves over a building band
    s.sec('intro',ch); s.line(hook,'trumpet','octave+')
    s.add('crash',0,6,None,1,'acc'); s.power(0,4,'hits',.85); s.power(4,8,'open',.8)
    for n in range(4): s.pat('kick',n,'9..9....' if n<3 else '9..9..9.'); s.pat('snare',n,'9..9....' if n<3 else '9..9....'); s.pat('hatc',n,'..6.6.6.' if n<3 else '........')
    for n in range(4):
        c=s.H.at(n*8); r=next(p for p in range(31,45) if p%12==chord(c)[0])
        for i,d in((0,1),(3,1),(6,1.8)): s.add('bass',n*8+i,d*.8,r if i<6 else r+7 if r<40 else r-5,.9,'stac' if d==1 else '')
    for k,(p,nt) in enumerate((('snare',None),('snare',None),('tom',50),('tom',47),('tom',43))): s.add(p,3*8+5.5+k*.5,.9,nt,.75+.05*k)
    s.drums('ska',4,8); s.skank(4,8); s.drive(4,8)
    s.pad(0,8,.4)
    # verses
    w=R.choice(['tenor','trombone'])
    s.sec('verseA',ve); s.drums('tight'); s.walk(); s.skank(); s.bubble(vel=.42); s.line(ver,w,'solo',vel=.04,falls=False); s.grace(w,ver)
    s.stabs(ver,('trumpet','trombone' if w=='tenor' else 'tenor'),skip=(0,))
    s.sec('verseB',ve); s.drums('ska'); s.walk(vel=.84); s.skank(piano=.5); s.bubble(vel=.45)
    s.line(ver,'tenor','two',lead='trombone',falls=True); s.line([(i,d,p+12) for i,d,p in ver if i>=32],'trumpet','solo',vel=-.04,falls=False); s.stabs(ver,('trumpet',),skip=(2,3))
    # choruses
    s.sec('chorusA',ch); s.drums('skate'); s.drive(); s.power(0,8,'chug'); s.skank(vel=.6); s.pad(vel=.42); s.line(hook,'trumpet','octave+',vel=.05); s.tag(hook)
    s.sec('chorusB',ch); s.drums('skate',0,4,fill=False); s.drums('double',4,8); s.drive(vel=.92); s.power(0,8,'open',.85); s.skank(vel=.62,piano=.5); s.pad(vel=.45)
    l=hook[-1]; u=next((p for p in range(l[2]+3,81) if p%12 in tones(HC.of(l[0],l[1]))),l[2]); hb=hook[:-1]+[(l[0],max(l[1],4) if l[0]<=60 else l[1],u)]
    s.hooks['chorus B ending']=say(hb).split(' | ',6)[-1]; s.line(hb,'trumpet','block',vel=.08,last='doit')
    # solo
    s.sec('solo',ve); so,lo,hi,mi=R.choice([('trumpet',64,81,72),('trombone',50,67,59)])
    sm=s.keep('solo ('+so+')',best(R,'solo',s.H,lo,hi,mi,close=(4,11,9,8),n=9000,quote=hook)); s.drums('ska'); s.walk(vel=.86); s.skank(vel=.66); s.pad(vel=.36); s.line(sm,so,'solo',vel=.08); s.grace(so,sm)
    s.stabs(sm,('tenor','trombone') if so=='trumpet' else ('trumpet','tenor'),vel=.62,skip=(0,2),top=72)
    # breakdown: bass and drums at half time, then horns swell and the snare rolls out
    br=['F#m','F#m','D','D','F#m','F#m','D','E']; s.sec('breakdown',br)
    rf=R.choice(s.RIFF['min'][:6]); s.drums('half',0,7,fill=False); s.riff(rf,0,8,.92,turn=True)
    for n in range(0,8,1):
        k=n*8+(2 if n%2==0 else 6); v=inv(s.H.at(k),55,76,71)
        for p in v: s.add('gclean',k,1.6,p,.5,'ring')
    near=71
    for n in (4,5,6,7):
        c=s.H.at(n*8); near=min((p for p in range(66,77) if p%12 in tones(c)),key=lambda p:abs(p-near-1)); v=[near]+under(near,c); v[2]-=12
        for q,p in zip(('trumpet','tenor','trombone'),v): s.add(q,n*8,7 if n<7 else 5,p,.42+.1*(n-4),'swell')
    s.power(7,8,'hits',.8)
    for k in range(16): s.add('snare',56+k*.5,.9,None,.3+.045*k,'acc' if k>12 else '')
    s.pat('kick',7,'9.9.9.9.')
    # bridge: stop time. The band hits, one horn at a time answers, then all climb to the dominant
    bg=R.choice([['F#m','F#m','Bm','Bm','D','D','E','E'],['Bm','Bm','F#m','F#m','D','D','E','C#7'],['D','D','A','A','Bm','C#7','D','E']]); s.sec('bridge',bg)
    bm=s.keep('bridge',best(R,'hook',s.H,62,78,70,close=(4,11,8),n=4000,avoid=[rh]))
    for n in (0,2):
        for i in (0,3):
            c=s.H.at(n*8); s.add('kick',n*8+i,.9,None,1,'acc'); s.add('snare',n*8+i,.9,None,.95,'acc'); s.add('crash',n*8+i,1,None,.9,'choke')
            r=next(p for p in range(31,45) if p%12==chord(c)[0]); s.add('bass',n*8+i,.8,r,.95,'stac'); g=next(p for p in range(40,52) if p%12==chord(c)[0])
            for p in(g,g+7,g+12): s.add('gdist',n*8+i,.8,p,.9,'stac')
            v=inv(c,55,76,72)
            for p in v: s.add('gclean',n*8+i,.6,p,.75,'down'); s.add('organ',n*8+i,.7,p,.6,'stac')
        for m in(n,n+1): s.pat('hatc',m,'..5.5.5.' if m==n else '5.5.5...')
        s.pat('snare',n+1,'......78')
    hits=[(n*16+i,p) for n in(0,1) for i in(0,3) for p in[0]]
    one=[x for x in bm if x[0]<32]; al=[x for x in bm if x[0]>=32]
    s.line([x for x in one if x[0]<16],'trumpet','solo',vel=.08,falls=False); s.line([(i,d,p-12 if p-12>=48 else p) for i,d,p in one if i>=16],'trombone','solo',vel=.08,falls=False)
    s.line(al,'trumpet','block',vel=.06); s.drums('ska',4,8); s.walk(4,8); s.skank(4,8); s.power(4,8,'hits',.75); s.pad(4,8)
    return s.out()

def rocks(style,seed):
    s=Song(style,seed); R=s.R; dub=style=='dub'
    if dub:
        ve=R.choice([['F#m','Bm']*2,['F#m','F#m','Bm','C#m'],['F#m','E','F#m','E'],['F#m','D','Bm','C#m']]); ch=R.choice([['D','E','F#m','F#m'],['Bm','F#m','Bm','C#7'],['F#m','D','E','C#m'],['F#m','E','D','C#7']])
        br=['F#m','F#m','F#m','Bm C#m']; close=(6,1); cl2=(6,1,8)
    else:
        ve=R.choice([['A','D','A','D E'],['A','Bm','A','Bm E'],['A','F#m','Bm','E'],['A','A','D','E'],['A','G','D','E']]); ch=R.choice([['D','A','D','E'],['A','E','F#m','D E'],['D','E','C#m','F#m E'],['A','D','F#m','E'],['F#m','D','A','E']])
        br=R.choice([['F#m','F#m','D','E'],['F#m','Bm','F#m','E'],['Bm','Bm','D','E']]); close=(9,4,1,11); cl2=(4,11,8,9)
    k='dub' if dub else 'reg'
    # tunes are written on 8 cells of half a bar: a chord per bar lasts two cells
    HV,HC=Harm(ve),Harm(ch)
    hook=s.keep('chorus',best(R,k,HC,62 if not dub else 61,78,70,close=close,n=9000)); rh=tuple(x[0] for x in hook if x[0]<16)
    ver=s.keep('verse',best(R,k,HV,64 if dub else 57,83 if dub else 73,74 if dub else 65,close=cl2,n=9000,avoid=[rh]))
    q='min' if chord(ve[0])[1][1]==3 else 'maj'; r1=R.choice(s.RIFF[q]); r2=R.choice([x for x in s.RIFF['min' if chord(ch[0])[1][1]==3 else 'maj'] if x!=r1])
    lead='melodica' if dub else R.choice(['trombone','tenor'])
    low=[(i,d,p-12) for i,d,p in ver] if lead=='trombone' and not dub else ver
    s.sec('verseA',ve); s.riddim('one'); s.riff(r1); s.skank(vel=.6,piano=.42); s.bubble(vel=.44)
    s.line(ver if dub else low,lead,'solo',falls=False)
    s.stabs(ver,('tenor','trombone') if dub else (('trumpet','tenor') if lead=='trombone' else ('trumpet','trombone')),vel=.6,skip=(0,2),top=71)
    s.sec('verseB',ve); s.riddim('rock'); s.riff(r1,vel=.9); s.skank(vel=.6,piano=.4); s.bubble(vel=.5)
    if dub: s.line(ver,'melodica','solo',falls=False); s.line([(i,d,p-12) for i,d,p in ver if i%32>=16],'tenor','two',vel=-.12,lead='trombone',falls=False)
    else: s.line([(i,d,p) for i,d,p in ver],'tenor','two',lead='trombone',falls=False); s.stabs(ver,('trumpet',),vel=.62,skip=(0,2),top=72)
    s.sec('chorus',ch); s.riddim('step' if dub else R.choice(['rock','step'])); s.riff(r2,vel=.92); s.skank(vel=.62,piano=.45); s.bubble(vel=.52); s.line(hook,'trumpet','block' if not dub else 'octave+')
    if dub: s.line([(i,d,p) for i,d,p in hook if i%32>=16],'melodica','solo',vel=-.1,falls=False)
    s.sec('version' if dub else 'bridge',br); s.riddim('one' if not dub else 'step',hat=1 if not dub else 0); s.riff(R.choice([x for x in s.RIFF['min'] if x not in(r1,r2)]),vel=.95)
    # chops only here and there, for the echo; a trombone line far back
    for n in(0,3,4,7) if dub else range(8):
        kk=n*8+2; v=inv(s.H.at(kk),55,76,71)
        for p in v: s.add('gclean',kk,.75,p,.66,'up')
        if not dub:
            v=inv(s.H.at(kk+4),55,76,71)
            for p in v: s.add('gclean',kk+4,.75,p,.62,'up')
    if dub:
        for kk in(18,50):
            for p in inv(s.H.at(kk),60,76,71): s.add('organ',kk,.8,p,.6,'stac')
        f=[x for x in ver if x[0]<16]; g=[(i+16,d,p) for i,d,p in f]
        s.line([(i,d,p) for i,d,p in g][:4],'melodica','solo',vel=-.05,falls=False)
        t=min((p for p in range(68,76) if p%12 in tones(s.H.at(48))),key=lambda p:abs(p-72))
        for w,p in zip(('trumpet','tenor','trombone'),[t]+under(t,s.H.at(48))): s.add(w,48,1.6,p,.7,'acc')
    else:
        s.bubble(vel=.5); bm=s.keep('bridge',best(R,k,s.H,57,72,65,close=(4,11,8),n=4000,avoid=[rh])); s.line(bm,'tenor','two',lead='trombone',falls=False); s.stabs(bm,('trumpet',),vel=.62,skip=(0,2),top=72)
    return s.out()

def compose(style,seed): return ska(seed) if style=='ska' else rocks(style,seed)
if __name__=='__main__':
    st,sd,fn=sys.argv[1],int(sys.argv[2]),sys.argv[3]
    x=compose(st,sd)
    if '--why' in sys.argv:
        for k,v in x['hooks'].items(): print(f'{k:16}{v}\n{"":16}{x["why"].get(k,"")}')
    x.pop('why'); json.dump(x,open(fn,'w'),separators=(',',':')); print(fn,sum(map(len,x['parts'].values())),'notes')
