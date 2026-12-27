"""The drummer: grooves by feel, a hand, an intensity, and fills at phrase ends. Used by songs.py and ska.py.

Looked up: snare on every second eighth, kick before and between (D-beat tabs, en.wikipedia.org/wiki/D-beat; bass-snare-bass-bass-snare,
drumeo.com punk guide, search excerpt); surf's two snare strokes answered by one; offbeat open hats under the upstroke guitar; one snare choice a song and
room microphones up (en.wikipedia.org/wiki/Jerry_Finn). Real fills, lateness and velocity: fills.json, made by groove.py.

A bar is a string of 16 sixteenths. A hand is what keeps time (hats, ride, crash, floor tom). While a fill runs the hands leave the cymbals, as they must;
`limbs` takes away whatever a third hand would have to play."""
import json,os,random
D=json.load(open(os.path.join(os.path.dirname(os.path.abspath(__file__)),'fills.json')))
# snare, kicks: usual, answer, busy
G={
 'skate':('..x...x...x...x.',['x..xx...x..xx...','x..xx...x...xx..','x..x.x..x..xx.x.']),            # boom bap boom-boom bap
 'polka':('..x...x...x...x.',['x...x...x...x...','x...x...x...xx..','x...x..xx...xx..']),
 'dbeat':('..x...x...x...x.',['x..x.x..x..x.x..','x....x..x..x.x..','x..x.x..x.xx.xx.']),
 'ska':('....x.......x...',['x.......x.......','x.......x.x.....','x.....x.x..x..x.']),
 'skapunk':('....x.......x...',['x.....x.x.......','x..x....x.x.....','x.....x.x.x...x.']),
 'rock':('....x.......x...',['x......xx.x.....','x.x....xx.......','x..x...xx.x..x..']),
 'twotone':('....r.......r...',['x...x...x...x...','x...x...x...x.x.','x...x..xx...x.x.']),
 'motown':('x...x...x...x...',['x.....x.x.....x.','x.....x.x.x...x.','x..x..x.x..x..x.']),
 'onedrop':('........r.......',['........x.......','........x.....x.','......x.x.......']),
 'surf':('....x.x.....x...',['x.......x.......','x.......x.x.....','x..x....x.x...x.']),              # boom, bap-bap, boom, bap
 'half':('........x.......',['x.....x.........','x..x......x.....','x..x..x...x...x.']),
 'stomp':('........x.......',['x.....x.......x.','x.....x...x.....','x..x..x.....x.x.']),
 'jungle':('....x.......x...',['x...x...x...x...','x...x.x.x...x...','x..xx...x.x.x...']),
 'tribe':('................',['x...x...x...x...','x...x...x...x.x.','x...x...x.x.x.x.'])}
# written fills, one bar; the last n sixteenths of one can stand alone. s S snare, h m f toms, k kick, c crash with kick, L flam, d drag, . nothing
W={'round':'SsssHhhhMmmmFfff','press':'ssssssssssssSSSS','four':'S.ssS.ssS.ssS.S.','flams':'L...L...L.L.L.L.','threes':'S.sSs.S.sSs.SsS.','gallop':'S.ssH.hhM.mmF.ff',
 'answer':'S..Sk.H..Hk.F.F.','drop':'S.S.kkH.H.kkF.F.','push':'S.ssH.hhF.f.F.c.','sextet':'SskkHhkkMmkkFfkk','cross':'SHsFSHsFSMsFSHMF','stairs':'HhMmFfSsHhMmFfSS','drags':'d.S.d.S.d.S.d.SS',
 'tomcall':'F.F.ffF.H.H.hhM.','late':'k...S.sSS.sSHhFf','unison':'S...S...S.S.SSSS','machine':'SsSsSsSsHhHhFfFf','clave':'S..s.sS..s.sS.S.','floor':'FfFfFfFfFfFfSSSS','break':'S.......S.S.S.S.'}
HV={'k':.92,'s':.6,'S':.97,'h':.72,'H':.98,'m':.72,'M':.98,'f':.76,'F':1.,'c':1.,'L':1.,'d':.97}
TOM={'h':50,'m':47,'f':43}
class Drummer:
    def __init__(s,band,words,seed):
        "words: the written fills this song likes"
        s.b=band;s.R=random.Random('drums%s'%seed);s.words=list(words);s.i=0;s.used=set();s.w={};s.at={};s.side=0
    def late(s,limb,sd):
        "each limb wanders slowly round the beat, in ms"
        s.w[limb]=.7*s.w.get(limb,0)+s.R.gauss(0,sd*.71);return s.w[limb]
    def hit(s,part,k,v,note=None,art='',d=.4,ms=0.):
        limb=dict(kick='k',tom='h',snare='s',rim='s').get(part,'c');b=s.b
        if not 0<=k<b.N:return
        ms+=s.late(limb,dict(k=3.6,s=3.2,h=4,c=4.4)[limb])+s.late('all',2)
        q=(part,note if part=='tom' else 0,round((b.off+k)*8));v=min(1,max(.05,v+s.R.gauss(0,.022)));y=s.at.get(q)
        if y:                        # the same stroke asked for twice
            if v>y[3]:y[3]=round(v,3);y[4]=art or y[4]
            return
        t=max(0,b.off+k+ms*b.bpm/30000);s.at[q]=y=[round(t*b.B,4),d*b.B,note,round(v,3),art];b.p[part].append(y)
    def crash(s,k,v=.95,art='acc',kick=True):
        s.side^=1;s.hit('crash',k,v,s.side,art,3)
        if kick:s.hit('kick',k,1)
    def hand(s,h,q,bar,v,last):
        "what the time hand plays on sixteenth q -> (part, velocity, articulation)"
        e=q%2==0;beat=q%4==0;off=q%4==2;f=lambda p,x,a='':(p,x*v,a)
        if h=='open':return f('hato',.95) if off else f('hatc',.5) if beat else None                      # tss on every offbeat
        if h=='tight':
            if q==14 and bar%2:return f('hato',1.,'bark')
            return f('hatc',.88 if off else .52,'tight') if e else None
        if h=='bark':return f('hato',1.,'bark') if q in(6,14) else f('hatc',.85 if off else .6,'tight') if e else None
        if h=='sixteen':return f('hatc',.9 if off else .62 if beat else .36,'tight')
        if h=='wash':return f('hato',.92 if q%8==0 else .8,'half') if beat else None
        if h=='wash8':return f('hato',.92 if beat else .62,'half') if e else None
        if h=='ride':return f('ride',.9 if beat else .6) if e else None
        if h=='bell':return f('ride',.95,'acc') if beat else None
        if h=='belloff':return f('ride',.95,'acc') if off else f('ride',.55) if beat else None
        if h=='crash':return f('crash',.70 if q%8==0 else .6,'ride') if beat else None
        if h=='floor':return ('tom',(.95 if q in(0,6,12) else .66)*v,'') if e else None
        if h=='floor4':return ('tom',.85*v,'') if beat else None
        return None
    def play(s,a,b,groove,hand,v=.95,fills=(),crash=(),start=True,ghost=.5,shape='abac',line=None):
        """bars a..b. fills {bar: (n sixteenths, word or None for the next one, 'real' for a recorded one)}; crash: bars that open with one;
        line: kicks written out ('riff' breakdowns), one string a bar"""
        B=s.b;R=s.R;fills=dict(fills);sn,K=G[groove];dbl=sn[2]=='x' and sn[4]!='x' and groove!='surf'
        for n in range(a,b):
            k0=n*8;x=fills.get(n);x=(x,None) if isinstance(x,int) else x;end=16-(x[0] if x else 0);push=n in B.push and not x
            ks=line[(n-a)%len(line)] if line else K[{'a':0,'b':1,'c':2}[shape[(n-a)%4]]]
            pre=n-1 in B.push
            for q in range(end):
                k=k0+q/2;open_=(n in crash or n==a and start) and q==0 and not pre
                if open_:s.crash(k,.97)
                elif ks[q]=='x' and not(q==0 and pre):s.hit('kick',k,.95 if q%8==0 else .84 if q%2==0 else .78)
                c=sn[q]
                if groove=='surf' and n%4==3 and q==14:c='x'
                if c=='x':s.hit('snare',k,(.99 if q%8>=4 else .95)*(.6+.4*v),None,'acc',ms=-1.5)
                elif c=='r':s.hit('rim',k,.93)
                elif not dbl and groove not in('tribe','stomp','half') and q%2 and (sn[q-1] in'xr' or q<15 and sn[q+1] in'xr') and R.random()<ghost*.55:s.hit('snare',k,R.uniform(.16,.3),None,'ghost',ms=3)
                h=s.hand(hand,q,n,v,q>=end-2)
                if h and not open_:s.hit(h[0],k,h[1],43 if h[0]=='tom' else s.side if h[0]=='crash' else None,h[2],1.8,ms=-2 if q%4==2 else 0)
            if push:s.crash(k0+7,.97)
            if x:s.fill(k0+end/2,x[0],x[1])
    def fill(s,k,n,word=None,kicks=True):
        "n sixteenths from slot k. A recorded fill keeps its own accents and most of its lateness"
        if word=='real':
            c=[(i,f) for i,f in enumerate(D['fills']) if i not in s.used and sum(x[0]>=16-n and x[1]!='k' and x[2]>.35 for x in f[2])>=n*.55 and any(16-n<=x[0]<17-n+1 for x in f[2] if x[1]!='k') and (n<12 or any(x[1] in'hmf' for x in f[2]))]
            if c:
                i,f=s.R.choice(c);s.used.add(i);o=0
                for q,p,v,ms in f[2]:
                    if q<16-n:continue
                    t=k+(q-16+n)/2;ms=max(-12,min(12,ms*.6));v=.35+.65*v
                    if p=='k':s.hit('kick',t,max(.8,v),ms=ms)
                    elif p=='s':s.hit('snare',t,v,None,'ghost' if v<.45 else 'acc' if v>.9 else '',ms=ms)
                    elif p=='c':s.crash(t,.95)
                    else:s.hit('tom',t,v,TOM[p],ms=ms)
                return
            word=None
        if word is None:word=s.words[s.i%len(s.words)];s.i+=1
        w=W[word][16-n:]
        for q,c in enumerate(w):
            if c=='.':continue
            t=k+q/2;v=HV[c]*(.9+.1*(q+1)/n);ms=-5*q/n                           # hands run ahead a little towards the one
            if c in'sS':s.hit('snare',t,v,None,'acc' if c=='S' else '',ms=ms)
            elif c=='L':s.hit('snare',t,v,None,'flam',ms=ms)
            elif c=='d':s.hit('snare',t-.25 if t>=.25 else t,.35,None,'ghost');s.hit('snare',t-.12 if t>=.12 else t,.42,None,'ghost');s.hit('snare',t,.8)
            elif c=='k':s.hit('kick',t,v,ms=ms)
            elif c=='c':s.crash(t,1.)
            else:s.hit('tom',t,v,TOM[c.lower()],ms=ms)
            if kicks and q%4==0 and c in'SLHMF':s.hit('kick',t,.85,ms=ms)
    def roll(s,k,n,lo=.35,hi=1.):
        "a snare roll that grows, n sixteenths"
        for q in range(n):s.hit('snare',k+q/2,lo+(hi-lo)*q/max(1,n-1),None,'acc' if q==n-1 else '')
    def solo(s,k,w,bass=True):
        "toms and snare written out, one token string a bar: capitals are the accents"
        for q,c in enumerate(w.replace(' ','')):
            if c=='.':continue
            t=k+q/2;v=HV[c] if c.isupper() else HV[c]*.72
            if c in'sS':s.hit('snare',t,v,None,'acc' if c=='S' else '')
            elif c=='L':s.hit('snare',t,1,None,'flam')
            elif c=='k':s.hit('kick',t,.95)
            elif c=='c':s.crash(t,1.)
            else:s.hit('tom',t,v,TOM[c.lower()])
            if bass and q%4==0:s.hit('kick',t,.8)
    def line(s,k,w,bd=None):
        "drum line: several snare drummers at once; bd: the big drums under them"
        for q,c in enumerate(w.replace(' ','')):
            if c!='.':s.hit('snare',k+q/2,.98 if c in'XL' else .5,None,'lineflam' if c=='L' else 'line')
        for q,c in enumerate((bd or '').replace(' ','')):
            if c!='.':s.hit('tom',k+q/2,1. if c in'BX' else .75,{'B':36,'b':36,'X':36}.get(c,40),'line')
def limbs(P):
    "two hands: where three things fall together the time hand gives way"
    A=[(x[0],p,x) for p in('snare','rim','tom','crash','hatc','hato','ride') for x in P.get(p,[]) if 'line' not in x[4]];A.sort(key=lambda y:y[0]);out=set();i=0
    while i<len(A):
        g=[y for y in A[i:i+8] if y[0]-A[i][0]<.055];n=sum(2 if y[2][4]=='flam' else 1 for y in g)
        for want in('hatc','hato','ride','rim','snare'):
            for y in g:
                if n>2 and y[1]==want and not(want=='snare' and y[2][3]>.5):out.add(id(y[2]));n-=1
        i+=len(g)
    for p in P:P[p]=[x for x in P[p] if id(x) not in out]
    return len(out)
