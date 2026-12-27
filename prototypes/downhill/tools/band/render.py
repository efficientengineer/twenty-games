"""score.json -> stems.   python render.py score.json outdir [--wav] [--kbps N] [--procs N]
Writes <style>-<section>-<stem>.mp3 and adds the style to outdir/manifest.json.
Run `python instruments.py fetch` and `build` once before. Three styles can be rendered into one outdir, one after the other."""
import os,sys,json,argparse,subprocess,tempfile,zlib,time
import numpy as np,soundfile as sf
from numba import njit
from functools import lru_cache
from scipy.signal import sosfilt,oaconvolve,butter,resample_poly
from scipy.ndimage import minimum_filter1d,uniform_filter1d
from concurrent.futures import ProcessPoolExecutor
import instruments as I
from instruments import SR,bank,tone,hit

TAIL=1.5
KBPS=dict(rhythm=72,horns=52,drive=44,skank=40,dub=36)
HORN=('trumpet','tenor','trombone')
PARTS='kick snare rim hatc hato ride crash tom perc bass gclean gdist organ piano trumpet tenor trombone melodica'.split()
db=lambda x:10**(x/20)
# loudness of each part while it plays, relative to each other (LUFS); pan -1..1
LEV={'ska':dict(drums=-17.5,over=-24,bass=-18.5,gclean=-19.5,gdist=-19,organ=-28,piano=-28,trumpet=-21,tenor=-22.5,trombone=-22,melodica=-22),
 'reggae':dict(drums=-19,over=-27,bass=-16.5,gclean=-22.5,gdist=-20,organ=-24.5,piano=-28,trumpet=-23.5,tenor=-24,trombone=-23.5,melodica=-22),
 'dub':dict(drums=-18,over=-27,bass=-15.5,gclean=-23.5,gdist=-20,organ=-26,piano=-30,trumpet=-25,tenor=-25,trombone=-24.5,melodica=-21)}
PAN=dict(gclean=-.38,organ=.35,piano=.2,trumpet=.12,tenor=-.42,trombone=.45,melodica=.0)

# ---------------------------------------------------------------- tools
def eq(x,*bands):
    """bands: (kind,Hz,dB,Q) with kind hp lp pk ls hs"""
    s=[]
    for k,f,g,q in bands:
        w=2*np.pi*f/SR;c=np.cos(w);a=np.sin(w)/2/q;A=10**(g/40);r=2*np.sqrt(A)*a
        s.append({'hp':lambda:[(1+c)/2,-1-c,(1+c)/2,1+a,-2*c,1-a],'lp':lambda:[(1-c)/2,1-c,(1-c)/2,1+a,-2*c,1-a],
         'pk':lambda:[1+a*A,-2*c,1-a*A,1+a/A,-2*c,1-a/A],
         'ls':lambda:[A*(A+1-(A-1)*c+r),2*A*(A-1-(A+1)*c),A*(A+1-(A-1)*c-r),A+1+(A-1)*c+r,-2*(A-1+(A+1)*c),A+1+(A-1)*c-r],
         'hs':lambda:[A*(A+1+(A-1)*c+r),-2*A*(A-1+(A+1)*c),A*(A+1+(A-1)*c-r),A+1-(A-1)*c+r,2*(A-1-(A+1)*c),A+1-(A-1)*c-r]}[k]())
    s=np.array(s);s/=s[:,3:4]
    return sosfilt(s,x,axis=0).astype(np.float32)
def pan(x,p,w=0.):
    a=(p+1)*np.pi/4;return np.stack([x*np.cos(a),x*np.sin(a)],1).astype(np.float32)*1.414
@njit(cache=True,fastmath=True)
def _gain(k,thr,ratio,at,rl,knee):
    """gain in dB for the level curve k (dB)"""
    g=np.zeros(len(k),np.float32);s=0.
    for i in range(len(k)):
        o=k[i]-thr
        r=0. if o<-knee/2 else (o+knee/2)**2/2/knee*(1/ratio-1) if o<knee/2 else o*(1/ratio-1)
        s=(at if r<s else rl)*(s-r)+r;g[i]=s
    return g
def comp(x,sec,thr,ratio,at=.01,rl=.12,knee=6,up=0,mix=1):
    """compressor, stereo linked. sec = section samples (without the ring-out):
    its last second runs first, so the state on beat one is the one a repeat would have"""
    m=np.abs(x).max(1) if x.ndim>1 else np.abs(x)
    p=np.sqrt(uniform_filter1d((m*m).astype(np.float64),int(.003*SR))+1e-12);k=20*np.log10(p)
    pre=int(1.2*SR);kk=np.concatenate([k[sec-pre:sec],k])
    g=_gain(kk,thr,ratio,np.exp(-1/at/SR),np.exp(-1/rl/SR),knee)[pre:]
    y=x*(10**((g+up)/20))[:,None] if x.ndim>1 else x*10**((g+up)/20)
    return ((1-mix)*x+mix*y).astype(np.float32)
def limit(x,c,m,look=.0015,rel=.05):
    """peak limiter. m: the true (4x) peak at each sample"""
    n=int(look*SR)*2+1
    g=np.minimum(1,c/np.maximum(m,1e-9));g=minimum_filter1d(g,n)
    r=np.exp(-1/rel/SR);g=_rel(g,r);g=uniform_filter1d(g,int(look*SR)|1)
    return (x*g[:,None]).astype(np.float32),float(20*np.log10(g.min())),g[:,None].astype(np.float32)
@njit(cache=True)
def _rel(g,r):
    s=1.;o=g.copy()
    for i in range(len(g)):
        s=g[i] if g[i]<s else g[i]+(s-g[i])*r
        o[i]=s
    return o
def tpeak(x):
    u=np.abs(resample_poly(x,4,1,axis=0)).max(1);return u[:len(x)*4].reshape(-1,4).max(1)
def shave(x,head):
    """soft clip head dB above the usual level of the part: brass pulses and stick peaks lose height, not body"""
    c=db(head-18)*loudref(x if x.ndim==1 else np.abs(x).max(1));u=resample_poly(x,4,1,axis=0)/c
    return (resample_poly(np.where(np.abs(u)<.5,u,np.sign(u)*(.5+.5*np.tanh((np.abs(u)-.5)*2))),1,4,axis=0)[:len(x)]*c).astype(np.float32)
def sat(x,g):return (np.tanh(x*g)/g).astype(np.float32)
KS=np.array([[1.5308412300503478,-2.6509799951547297,1.1690790799215869,1,-1.6636551132560204,.7125954280732254],[1,-2,1,1,-1.9891696736297957,.9891990357870394]])
def blocks(x):
    x=x if x.ndim>1 else np.stack([x,x],1)
    y=sosfilt(KS,x,axis=0);p=(y*y).sum(1);h=int(.1*SR);c=np.add.reduceat(p,np.arange(0,len(p)//h*h,h))[:len(p)//h]
    return np.convolve(c,np.ones(4),'valid')/(4*h)
def loudref(x):
    """what to divide by so a held note sits near -18 dB"""
    p=np.sqrt(np.maximum(uniform_filter1d((x*x).astype(np.float64),int(.1*SR)),0));p=p[p>p.max()*.1];return float(np.median(p))/db(-18)
def lufs(xs):
    """integrated loudness over a list of pieces"""
    b=np.concatenate([blocks(x) for x in xs]);b=b[b>10**((-70+.691)/10)]
    if not len(b):return -99.
    b=b[b>b.mean()*.1];return float(-.691+10*np.log10(b.mean()))

# ---------------------------------------------------------------- rooms, spring, tape
def _bands(n,rt,rng,edges=(200,500,1200,3000,7000)):
    """noise that dies at another speed in each band. rt: seconds for 60 dB, one more than edges"""
    e=[20,*edges,18000];t=np.arange(n)/SR;o=np.zeros((n,2))
    for i,r in enumerate(rt):
        s=butter(2,[e[i],e[i+1]],'bp',fs=SR,output='sos');o+=sosfilt(s,rng.standard_normal((n,2)),axis=0)*np.exp(-6.9*t/r)[:,None]
    return o
@lru_cache(None)
def ir(kind):
    r=np.random.default_rng(5)
    if kind=='room':
        n=int(.5*SR);o=_bands(n,(.42,.4,.36,.32,.25,.16),r)*np.minimum(1,np.arange(n)/(.012*SR))[:,None]*.5
        for _ in range(14):o[int(r.uniform(.004,.035)*SR),r.integers(2)]+=r.choice([-1,1])*r.uniform(1,3)
    if kind=='plate':
        n=int(1.45*SR);o=_bands(n,(1.1,1.25,1.4,1.35,1.1,.7),r)*np.minimum(1,np.arange(n)/(.004*SR))[:,None];o=np.concatenate([np.zeros((int(.018*SR),2)),o])
    if kind=='spring':
        # each trip through a spring smears an impulse into a falling chirp; three springs of different length
        n=int(1.45*SR);N=1<<17;f=np.fft.rfftfreq(N,1/SR);o=np.zeros((n,2));fc=4300
        for j,(T,a) in enumerate(((.033,1),(.041,.9),(.0373,.8))):
            sp=np.zeros(len(f),complex)
            for k in range(1,34):
                u=np.minimum(f/fc,.999);d=T*(2*k-1)/np.sqrt(1-u**2)       # low notes arrive first
                ph=2*np.pi*np.cumsum(d)*(f[1]-f[0]);sp+=a*(-.86)**k*np.exp(-1j*ph)*np.exp(-(f/3400)**6)*np.minimum(1,f/180)*np.exp(-k*f/42000)
            y=np.fft.irfft(sp,N)[:n];o[:,0]+=y*(1,.45,.8)[j];o[:,1]+=y*(.45,1,.8)[j]
    e=int(.25*n);o[-e:]*=np.linspace(1,0,e)[:,None]**2
    return (o/np.sqrt((o**2).sum()/2)).astype(np.float32)
def verb(x,kind):
    x=x if x.ndim>1 else np.stack([x,x],1)
    return oaconvolve(x,ir(kind),axes=0)[:len(x)].astype(np.float32)
@njit(cache=True,fastmath=True)
def _tape(x,d,fb,hp,lp,n):
    """echo with a dark, slightly unsteady loop that crosses sides"""
    N=int(d*1.05)+8;B=np.zeros((N,2));o=np.zeros((n,2),np.float32);l=np.zeros(2);h=np.zeros(2);w=0
    for i in range(n):
        q=d*(1+.0011*np.sin(i*6.2832*.6/44100)+.0003*np.sin(i*6.2832*5.3/44100))
        p=w-q
        while p<0:p+=N
        a=int(p);f=p-a;b=a+1 if a+1<N else 0;a=a%N
        y0=B[a,0]*(1-f)+B[b,0]*f;y1=B[a,1]*(1-f)+B[b,1]*f
        for c,y in((0,y0),(1,y1)):
            l[c]+=lp*(y-l[c]);h[c]+=hp*(l[c]-h[c]);o[i,c]=l[c]-h[c]
        B[w,0]=np.tanh((x[i,0]+fb*o[i,1])*1.5)/1.5;B[w,1]=np.tanh((x[i,1]*.55+fb*o[i,0])*1.5)/1.5
        w=w+1 if w+1<N else 0
    return o
def tape(x,sec,fb=.55,hp=260,lp=2600):
    k=lambda f:1-np.exp(-2*np.pi*f/SR);return _tape(x.astype(np.float32),sec*SR,fb,k(hp),k(lp),len(x))
@lru_cache(None)
def cab(kind):
    """speaker and close microphone as a short minimum-phase filter from its known response"""
    P={'twin':[(40,-22),(80,-6),(120,0),(200,1),(400,-2.5),(800,-2),(1500,0),(2500,3.5),(3500,5),(4500,3),(5500,-3),(7000,-11),(10000,-24),(16000,-45)],
       'four':[(40,-26),(75,-7),(110,2.5),(160,2),(300,-1.5),(480,-4),(800,-2.5),(1300,0),(2000,2.5),(2900,4.5),(3800,3),(4700,-2),(5800,-10),(8000,-24),(12000,-44)],
       'bass':[(25,-12),(45,-1),(80,2),(150,1),(350,-2),(700,-1),(1200,1),(2200,2),(3200,-3),(4500,-12),(8000,-30),(14000,-50)]}[kind]
    N=4096;f=np.fft.rfftfreq(N,1/SR);m=np.interp(np.log(np.maximum(f,20)),np.log([a for a,_ in P]),[b for _,b in P])
    m=m+1.1*np.sin(np.log(np.maximum(f,20))*17)+.8*np.sin(np.log(np.maximum(f,20))*31+1)    # small cone ripples
    c=np.fft.irfft(m/20*np.log(10),N);c[1:N//2]*=2;c[N//2+1:]=0
    return np.fft.irfft(np.exp(np.fft.rfft(c)),N)[:1500].astype(np.float32)
def spk(x,k):return oaconvolve(x,cab(k))[:len(x)].astype(np.float32)
def clean_amp(x):
    x=eq(x,('hp',110,0,.7),('pk',450,-3,.8),('hs',2200,3,.7))
    u=resample_poly(x,4,1);u=np.tanh(u*1.5+.12)-np.tanh(.12)
    return spk(resample_poly(u,1,4)[:len(x)].astype(np.float32),'twin')
def dirt_amp(x):
    x=eq(x,('hp',115,0,.7),('pk',800,4,.6),('hs',3000,3,.7))
    u=resample_poly(x,8,1).astype(np.float32);s=butter(1,9000,fs=SR*8,output='sos');h=butter(1,60,'hp',fs=SR*8,output='sos')
    u=np.tanh(u*16+.25);u=sosfilt(h,sosfilt(s,u));u=np.tanh(u*3.2-.15);u=sosfilt(h,u)
    y=resample_poly(u,1,8)[:len(x)].astype(np.float32)
    return spk(eq(y,('ls',120,2,.7),('pk',550,-2.5,.8),('pk',1700,1.5,.8)),'four')
def leslie(x,sl,rng):
    """rotary speaker: horn above 800 Hz, drum below, two microphones"""
    x=sat(x,2.2);n=len(x);t=np.arange(n)/SR;s=butter(2,800,fs=SR,output='sos');lo=sosfilt(s,x).astype(np.float32);hi=(x-lo).astype(np.float32);o=[]
    f1,f2=sl;p=rng.uniform(0,6.28)
    for c in(0,1):
        a=2*np.pi*f1*t+p+c*1.9;b=-2*np.pi*f2*t+p+c*1.4
        h=I.warp(hi,np.arange(n)-(.00026*SR)*(1+np.sin(a)),I.SINC,I.W,I.PH)*(1+.32*np.cos(a));l=lo*(1+.13*np.cos(b));o.append(h*.9+l)
    return np.stack(o,1).astype(np.float32)

# ---------------------------------------------------------------- players: notes [(t,d,note,vel,art)] in seconds -> audio
def add(o,x,at,g=1.):
    a=int(at)
    if a<0:
        x=x[-a:].copy();a=0;k=min(len(x),90)            # the lead-in of a note on the first beat has nowhere to go
        x[:k]*=(np.linspace(0,1,k) if x.ndim==1 else np.linspace(0,1,k)[:,None])
    n=min(len(x),len(o)-a)
    if n>0:o[a:a+n]+=x[:n]*g
def cosout(x,a,n):
    """fade x to nothing from sample a over n samples"""
    a=max(0,min(a,len(x)));n=max(1,min(n,len(x)-a)) if len(x)>a else 1
    x[a:a+n]*=(.5+.5*np.cos(np.linspace(0,np.pi,n)))[:len(x)-a];x[a+n:]=0;return x
def wind(name,notes,n,rng,det=0.,late=0.):
    o=np.zeros(n,np.float32);b=bank(name);pe=-9;pm=None;slow=name=='trombone';lo,hi=b.n.min()-2,b.n.max()+3
    for q,(t,d,m,v,a) in enumerate(notes):
        while m<lo:m+=12
        while m>hi:m-=12
        nx=notes[q+1][0] if q+1<len(notes) else 99
        t=max(0,t+rng.normal(0,.0035)+late);leg=pm is not None and t-pe<.045 and a not in('stac','acc','fall') and abs(m-pm)<13
        L=max(d,.07);short=a in('stac','grace') or L<.2;ex=.0
        if a=='fall':L=max(L,.3);ex=.16
        if a=='doit':ex=.12
        N=int((L+ex+.16)*SR);tt=np.arange(N)/SR
        bd=np.full(N,det/100+rng.normal(0,.02));bd+=.02*np.interp(tt,np.arange(0,tt[-1]+.2,.13),rng.standard_normal(int((tt[-1]+.2)/.13)+1))
        if leg:bd+=np.clip(pm-m,-7,7)*np.exp(-tt/(.022 if slow else .009))*(.9 if slow else .6)
        elif a=='scoop':bd-=1.6*np.exp(-tt/.045)
        elif a=='slide':bd+=np.clip((pm if pm else m-3)-m,-5,5)*(1-1/(1+np.exp(-(tt-.07)/.016)))
        elif not short:bd-=.22*np.exp(-tt/.02)
        if a!='fall' and L>.42:                                   # vibrato grows in on held notes
            bd+=(.13 if name=='tenor' else .09 if name!='melodica' else .035)*np.clip((tt-.25)/.35,0,1)*np.sin(2*np.pi*(5.1+rng.normal(0,.25))*tt+rng.uniform(0,6))
        if a=='shake':bd+=np.clip((tt-.08)/.06,0,1)*(.9+.9*np.sin(2*np.pi*6.6*tt-1.5))
        if a=='fall':
            h=max(.1,L*.42);y=np.clip((tt-h)/(L+ex-h),0,1);drop=8.5*y**1.7
            bd-=drop if slow else .55*drop+.45*np.round(drop)
        if a=='doit':h=max(.1,L*.6);bd+=6*np.clip((tt-h)/(L+ex-h),0,1)**1.6
        kind='mute' if a=='mute' and 'mute' in b.lays else 'stac' if short and 'stac' in b.lays else 'vib' if L>.8 and 'vib' in b.lays and rng.random()<.6 else 'sus'
        vv=v*.75 if a=='swell' else v
        x,pre=tone(b,kind,m,vv,N,rng,bd,skip=int(.07*SR) if leg and kind!='stac' else 0,hold=kind!='stac')
        if not leg and kind in('sus','vib') and v>.45 and a not in('swell','scoop') and 'stac' in b.lays:
            y,p2=tone(b,'stac',m,v,int(.14*SR),rng,bd);w=np.clip((np.arange(len(y))-.05*SR)/(.05*SR),0,1)   # tongued attack, then the held tone
            x=x*np.interp(np.arange(N),[0,pre+.03*SR,pre+.09*SR],[0,.1,1]);y=y*np.cos(w*np.pi/2)**1.0;s=pre-p2;add(x,y,s)
        if leg:k=int(.014*SR);x[:k]*=np.linspace(0,1,k)
        end=pre+int((L+ex)*SR);f=.045 if short else .07
        if a=='fall':x*=np.interp(np.arange(N),[0,pre+L*.5*SR,end],[1,1,.12])
        if nx-(t+L)<.03 and not short:f=.03;end=pre+int((nx-t+.004)*SR) if a!='fall' else end
        if a=='swell':x*=np.interp(np.arange(N)-pre,[0,L*.92*SR],[.28,1.25])
        elif a=='acc':x*=1+.35*np.exp(-np.maximum(np.arange(N)-pre,0)/(.09*SR))
        elif L>.5:x*=np.interp(np.arange(N)-pre,[0,.12*SR,.4*SR,L*SR],[1.1,1,.88,.92])
        add(o,cosout(x,end-int(f*.5*SR),int(f*SR)),t*SR-pre,max(v,.15)**1.25*(.55 if a in('ghost','grace') else 1))
        pe=t+L;pm=m
    return o
def bass(name,notes,n,rng):
    o=np.zeros(n,np.float32);b=bank(name);pm=None;pe=-9
    for q,(t,d,m,v,a) in enumerate(notes):
        while m<24:m+=12
        t=max(0,t+rng.normal(0,.0018));nx=notes[q+1][0] if q+1<len(notes) else 99
        mute=a in('mute','ghost');L=min(max(d,.06),nx-t);L=max(L,.05)
        if mute:L=min(L,.09)
        N=int((L+.12)*SR);tt=np.arange(N)/SR;bd=None
        if a=='slide':s=(pm if pm is not None and 0<abs(pm-m)<8 else m-2)-m;bd=s*(1-1/(1+np.exp(-(tt-.055)/.011)))
        leg=a=='leg' and pm is not None and t-pe<.05
        if leg:bd=(pm-m)*np.exp(-tt/.006)
        x,pre=tone(b,'stac' if mute else 'sus',m,min(v,.98),N,rng,bd,skip=int(.03*SR) if leg else 0)
        if leg:x[:200]*=np.linspace(0,1,200)
        if mute:x=eq(x,('lp',900,0,.7));x*=np.exp(-tt/.03)*1.3
        add(o,cosout(x,pre+int(L*SR)-int(.012*SR),int(.034*SR)),t*SR-pre,(.35+.65*v)*(.6 if mute else 1))
        if 'rel' in b.lays and not mute and nx-t-L>.03:
            y,_=tone(b,'rel',m,.5,int(.12*SR),rng);add(o,cosout(y,int(.06*SR),int(.06*SR)),(t+L-.004)*SR,.05)
        pm=m;pe=t+L
    return o
def chords(notes):
    g=[]
    for x in notes:
        if g and x[0]-g[-1][0][0]<.03:g[-1].append(x)
        else:g.append([x])
    return g
def gtr(name,notes,n,rng,dist=False,late=0.):
    o=np.zeros(n,np.float32);b=bank(name);G=chords(notes)
    for q,c in enumerate(G):
        t=max(0,min(x[0] for x in c)+rng.normal(0,.0022)+late);a=c[0][4];d=max(x[1] for x in c);nx=G[q+1][0][0] if q+1<len(G) else 99
        up=a=='up' or (a in('','stac','mute') and not dist);c=sorted(c,key=lambda x:-x[2] if up else x[2]);v=max(x[3] for x in c)
        gap=(.0055 if a=='up' else .008 if a!='ring' else .013)*(1.25-.5*v)*(1 if not dist else .35);L=min(max(d,.045),nx-t-.004);pm=a in('pm','mute') and dist;scr=a=='mute' and not dist
        for i,(_,_,m,vel,_) in enumerate(c):
            ti=t+i*gap*(1+rng.normal(0,.15));N=int((L+.3)*SR);bd=np.full(N,rng.normal(0,.012))
            if dist or v>.6:bd+=.10*np.exp(-np.arange(N)/(.03*SR))*v          # a hard hit starts a little sharp
            x,pre=tone(b,'stac' if scr else 'sus',m,min(.97,vel*(.8 if pm else 1.12)),N,rng,bd)
            k=np.arange(N)-pre-L*SR+i*gap*SR;e=np.where(k>0,np.exp(-k/((.009 if dist else .02)*SR)),1)
            if pm:e=e*np.exp(-np.maximum(np.arange(N)-pre,0)/(.085*SR));x=eq(x,('lp',1900,0,.7))*1.5
            if scr:e=np.exp(-np.maximum(np.arange(N)-pre,0)/(.011*SR));x=eq(x,('hp',500,0,.7))
            x=(x*e).astype(np.float32);x[-400:]*=np.linspace(1,0,400)
            add(o,x,ti*SR-pre,.25+.75*vel)
            if not scr and 'rel' in b.lays and i<2:
                y,_=tone(b,'rel',m,.5,int(.2*SR),rng);add(o,cosout(y,int(.1*SR),int(.1*SR)),(t+L)*SR,.05 if dist else .1)
    return o
def keys(name,notes,n,rng):
    o=np.zeros(n,np.float32);b=bank(name);org=name=='organ'
    for t,d,m,v,a in notes:
        t=max(0,t+rng.normal(0,.003));L=max(d,.06);N=int((L+(.05 if org else .3))*SR)
        x,pre=tone(b,'sus',m,v,N,rng,hold=org);k=np.maximum(np.arange(N)-pre-L*SR,0)
        x=x*np.exp(-k/((.007 if org else .035)*SR));x[-300:]*=np.linspace(1,0,300)
        if org and a in('bub','stac'):x*=1+.35*np.exp(-np.maximum(np.arange(N)-pre,0)/(.012*SR))
        add(o,x.astype(np.float32),t*SR-pre,(.5+.5*v) if org else .2+.8*v*v)
    return o
VG=lambda v,r=24:db((min(v,1)-1)*r)
def drums(P,n,rng,style):
    """-> dict of stereo buffers kick snare cym over tom perc"""
    O={k:np.zeros((n,2),np.float32) for k in('kick','snare','cym','crash','tom','perc')};ska=style=='ska'
    def put(bus,name,t,v,g=0.,tune=0,cut=None,cf=.02,r=24):
        x,pre=hit(name,v,rng,tune)
        if cut is not None:
            k=pre+int(cut*SR)
            if k<len(x):x=x[:k+int(cf*SR)].copy();w=min(len(x),int(cf*SR));x[-w:]*=np.linspace(1,0,w)[:,None]**1.5
        add(O[bus],x,t*SR-pre,VG(v,r)*db(g))
    wk=np.cumsum(rng.normal(0,.0009,40));wk-=wk.mean();lay={'snare':-.0015 if ska else .004,'cym':-.001 if ska else .0015}       # one drummer: the whole kit drifts together, ska snare leans forward, reggae sits back
    J=lambda t,s=.0016,b='kick':max(0,t+rng.normal(0,s)+lay.get(b,0)+np.clip(np.interp(t,np.arange(40)*.7,wk),-.003,.003));V=lambda v:float(np.clip(v+rng.normal(0,.025),.05,1))
    def flam(f,t,v,a):
        if a=='flam' and t>.03:f(t-.026,v*.5)
        f(t,v)
    for t,d,m,v,a in P['kick']:
        put('kick','kick' if ska else 'kickb',J(t),V(v),0,0 if ska else -1.5,r=16)
    for t,d,m,v,a in P['snare']:
        nm=('snarer' if v>.86 or a=='acc' else 'snare') if ska else 'snareb' if style=='dub' else 'snare'
        flam(lambda t,v:put('snare',nm,J(t,b='snare'),V(v),0,1.2 if style=='reggae' else 0,r=26),t,v,a)
    for t,d,m,v,a in P['rim']:put('snare','rim',J(t,b='snare'),V(v),-1.5,-1 if style=='dub' else 0,r=18)
    hats=sorted([(x,'c') for x in P['hatc']]+[(x,'o') for x in P['hato']],key=lambda x:x[0][0])
    for i,((t,d,m,v,a),k) in enumerate(hats):
        nx=hats[i+1][0][0] if i+1<len(hats) else t+(9 if k=='o' else 9)
        if k=='o':put('cym','hato' if (not ska or v<.8) else 'hatl' if rng.random()<.35 else 'hato',J(t,b='cym'),V(v),-9,cut=max(.05,nx-t),r=18)
        else:put('cym','hatt' if (v<.62 or not ska) else 'hatc',J(t,b='cym'),V(v),-11,cut=max(.05,nx-t) if nx-t<.6 else None,r=20)
    for t,d,m,v,a in P['ride']:put('cym','rideb' if a=='acc' or v>.93 else 'ride',J(t,b='cym'),V(v),-10,r=18)
    for t,d,m,v,a in P['crash']:put('crash','crash',J(t),V(v),-4,cut=max(d,.12) if a=='choke' else None,cf=.09,r=18)
    for t,d,m,v,a in P['tom']:
        nm,tn=('tomm',0) if m is None else ('tomh',min(3,(m-50)*.7)) if m>=48 else ('tomm',(m-46)*.7) if m>=45 else ('toml',(m-43)*.7+1)
        flam(lambda t,v:put('tom',nm,J(t),V(v),-1,tn,r=18),t,v,a)
    MP={54:('tamb',-9,0),56:('cowbell',-9,0),53:('cowm',-9,0),65:('timb',-2,4),66:('timb',-2,0),70:('shak',-13,0),69:('cabasa',-13,0),75:('claves',-9,0),76:('wood',-9,1),77:('wood',-9,-3),39:('clap',-7,0),
        60:('bonh',-6,0),61:('bonl',-6,0),62:('conm',-6,0),63:('conh',-6,0),64:('conl',-6,0)}
    for i,(t,d,m,v,a) in enumerate(P['perc']):
        nm,g,tn=MP.get(m or 54,MP[54])
        if nm=='shak':nm='shakd' if v>.45 else 'shaku'
        if nm=='tamb' and v<.5:nm='tambs'
        put('perc',nm,J(t,.0025),V(v),g,tn,r=18)
    return O

# ---------------------------------------------------------------- one section
def sect(J):
    """first pass: every part through its own amp or tone, no levels yet"""
    S,i,tmp=J;sp=60/S['bpm'];st=S['style'];ska=st=='ska'
    b0=sum(s['bars']*4 for s in S['sections'][:i]);B=S['sections'][i]['bars']*4;sec=round(B*sp*SR);n=sec+int(TAIL*SR)+2000
    P={k:sorted([((e[0]-b0)*sp,e[1]*sp,e[2],e[3],e[4] or '') for e in S['parts'].get(k,[]) if b0-1e-6<=e[0]<b0+B-1e-6],key=lambda x:(x[0],x[2] or 0)) for k in PARTS}
    R=lambda s:np.random.default_rng([S['seed'],i,zlib.crc32(s.encode())]);D={}
    if any(P[k] for k in PARTS[:9]):
        for k,x in drums(P,n,R('drums'),st).items():
            if np.abs(x).max()>0:D['d_'+k]=x
    if P['bass']:
        x=bass('jazz' if ska else 'flat',P['bass'],n,R('bass'))
        x=comp(x/loudref(x),sec,-20,4.5,.012,.14)
        if ska:
            hi=spk(resample_poly(np.tanh(resample_poly(eq(x,('hp',500,0,.7)),4,1)*7),1,4)[:n].astype(np.float32),'bass')
            x=eq(x,('hp',36,0,.7),('ls',125,9,.7),('pk',320,-3,.9),('hs',1300,-4,.7),('lp',5500,0,.7))+hi*.05
        else:x=sat(eq(x,('hp',30,0,.7),('ls',85,3 if st=='reggae' else 4,.8),('pk',240,-1.5,.8),('pk',700,3,.8),('lp',2600,0,.7)),1.6)
        D['bass']=shave(x,9)
    if P['gclean']:
        x=clean_amp(gtr('green',P['gclean'],n,R('gclean')))
        D['gclean']=shave(eq(x,('hp',170 if ska else 230,0,.7),('pk',900,2,.8)),10)
    if P['gdist']:
        l=dirt_amp(gtr('green',P['gdist'],n,R('gl'),True));r=dirt_amp(gtr('black',P['gdist'],n,R('gr'),True,.004))
        l,r=[eq(z,('hp',95,0,.7),('pk',300,-2,1),('lp',9000,0,.6)) for z in(l,r)];r=r*I.rms(l)/max(I.rms(r),1e-9)
        D['gdist']=np.stack([l+.12*r,r+.12*l],1)
    if P['organ']:
        x=keys('organ',P['organ'],n,R('organ'))
        D['organ']=eq(leslie(eq(x,('hp',230,0,.7),('ls',300,-3,.7),('hs',900,4,.7)),(6.4,5.6) if ska else (.85,.7),R('les')),('pk',1500,3,.7),('lp',6500,0,.7))
    if P['piano']:D['piano']=eq(keys('piano',P['piano'],n,R('piano')),('hp',200,0,.7),('pk',2500,3,.8))
    for h in HORN:
        if P[h]:
            x=wind(h,P[h],n,R(h),R(h+'d').normal(0,3),.003 if h=='trombone' else .001)
            if h=='trumpet':x=x+.4*wind(h,P[h],n,R(h+'2'),7,.01)        # a second player, close behind
            x=eq(x,('hp',{'trumpet':190,'tenor':120,'trombone':85}[h],0,.7),('pk',{'trumpet':900,'tenor':800,'trombone':650}[h],-2,.7),('pk',2600,2.5,.8),('hs',3500,{'trumpet':4,'tenor':6,'trombone':7}[h],.7))
            D[h]=shave(x,10)
    if P['melodica']:
        x=wind('melodica',P['melodica'],n,R('mel'),0,.005)
        D['melodica']=eq(x,('hp',280,0,.7),('pk',1300,4,.9),('pk',3500,-3,.8),('lp',5200,0,.7))
    # what gets thrown into the echo: last chop of every second bar, backbeats before a new phrase, ends of horn phrases
    if not ska:
        T=np.zeros((n,2),np.float32);w=np.zeros(n);bt=np.arange(n)/SR/sp;own=lambda ev,d:[(e[0]/sp-.03,e[0]/sp+d) for e in ev]
        def gate(ws):
            g=np.zeros(n)
            for a,z in ws:g[(bt>=a)&(bt<z)]=1
            return uniform_filter1d(g,int(.006*SR))
        G=chords(P['gclean']);D['s_gclean']=(D['gclean']*gate(own([c[0] for k,c in enumerate(G) if (k+1==len(G) or int(G[k+1][0][0]/sp/8)>int(c[0][0]/sp/8)) or (st=='dub' and int(c[0][0]/sp)%4==3)],.4))).astype(np.float32) if G else np.zeros(n,np.float32)
        hb=[e for e in P['rim']+P['snare'] if e[3]>.5];hb.sort()
        sel=[e for k,e in enumerate(hb) if (k+1==len(hb)) or int(hb[k+1][0]/sp/(8 if st=='dub' else 16))>int(e[0]/sp/(8 if st=='dub' else 16)) or (st=='dub' and k==0)]
        if hb:D['s_snare']=(D['d_snare'].mean(1)*gate(own(sel,.3))).astype(np.float32)
        for h in(*HORN,'melodica'):
            if P[h]:
                N=P[h];ends=[e for k,e in enumerate(N) if k+1==len(N) or N[k+1][0]-e[0]-e[1]>(.45 if st=='dub' else .9)*sp]
                D['s_'+h]=(D[h]*np.maximum(gate([(e[0]/sp-.03,(e[0]+e[1])/sp+.1) for e in ends]),.35 if h=='melodica' else 0)).astype(np.float32)
    M=dict(sec=sec,L={k:blocks(v) for k,v in D.items()},pk={k:float(np.sort(np.abs(v).ravel())[-max(1,v.size//2000)]) for k,v in D.items()})
    np.savez(f'{tmp}/{i}.npz',**D);return i,M

def over(k):return k in('d_crash','d_perc')
def mixs(J):
    """second pass: levels, buses, space -> the stems before the final limiter"""
    st,i,tmp,g,sec,bpm=J;D=dict(np.load(f'{tmp}/{i}.npz'));L=LEV[st];ska=st=='ska';n=len(next(iter(D.values())));sp=60/bpm
    D={k:v*g[k] for k,v in D.items()};Z=lambda:np.zeros((n,2),np.float32);S={}
    # rhythm
    r=Z();dr=Z();gd=Z();ov=Z()
    k=D.get('d_kick');s=D.get('d_snare')
    if k is not None:
        k=eq(k,('hp',32,0,.7),('ls',75,4.5 if ska else 5,.8),('pk',330,-6,.8),('pk',3300,5 if ska else -1,.9),*([] if ska else [('lp',5000,0,.7)]));dr+=k*1.0
    if s is not None:
        s=eq(s,('hp',110,0,.7),('pk',210,2,1),('pk',600,-3,1),('hs',5000,3 if ska else 1.5,.7));dr+=s*.95
    if 'd_tom' in D:dr+=eq(D['d_tom'],('hp',55,0,.7),('pk',400,-5,.8),('pk',3500,3,.8))
    if 'd_cym' in D:dr+=eq(D['d_cym'],('hp',350,0,.7),('hs',8000,2 if ska else -1,.7))*(1 if ska else .9)
    if 'd_crash' in D:ov+=eq(D['d_crash'],('hp',250,0,.7))
    if 'd_perc' in D:ov+=eq(D['d_perc'],('hp',180,0,.7))
    if not ska:dr+=ov
    if dr.any():
        nk=dr-(k*.75 if k is not None else 0)
        rm=eq(verb(nk,'room'),('hp',180,0,.7),('lp',9000,0,.7))*(.20 if ska else .13)
        if s is not None:rm+=eq(verb(s,'plate' if ska else 'spring'),('hp',300,0,.7))*(.07 if ska else .10 if st=='reggae' else .14)
        dr=dr+rm
        dr=comp(dr,sec,-17,3,.012,.11,up=2);dr=dr+.35*comp(eq(dr,('hp',50,0,.7)),sec,-34,8,.002,.16,up=12)       # punch, then the squashed copy under it
        u=resample_poly(dr,4,1,axis=0)/.5;r+=(resample_poly(np.where(np.abs(u)<.4,u,np.sign(u)*(.4+.6*np.tanh((np.abs(u)-.4)/.6))),1,4,axis=0)[:n]*.5).astype(np.float32)
    if 'bass' in D:
        x=D['bass'];r+=np.stack([x,x],1)
    S['rhythm']=r
    # skank
    q=Z();dry=0
    if 'gclean' in D:
        x=comp(D['gclean'],sec,-20,2.5,.006,.08,up=1.5);q+=pan(x,PAN['gclean'])
        q+=eq(verb(x,'room'),('hp',300,0,.7))[:,::-1]*(.16 if ska else .1)
        if not ska:q+=eq(verb(x,'spring'),('hp',250,0,.7))*(.17 if st=='reggae' else .26)
        else:q+=eq(verb(x,'spring'),('hp',350,0,.7))*.07
    if 'organ' in D:
        x=D['organ'];w=.6;m=x.mean(1);x=pan(m,PAN['organ'])+(x-m[:,None])*w;q+=x+eq(verb(x,'room'),('hp',300,0,.7))*.12
    if 'piano' in D:x=comp(D['piano'],sec,-26,3,.004,.1,up=3);q+=pan(x,PAN['piano'])+verb(x,'room')*.16
    S['skank']=q
    # horns
    h=Z();w=Z()
    for p in HORN:
        if p in D:x=sat(comp(D[p],sec,-20,2.5,.012,.12,up=1.5),1.6);y=pan(x,PAN[p]*(1 if ska else .8));h+=y;w+=y
    if h.any():
        h=comp(h,sec,-16,2,.015,.15,up=1)
        h+=eq(verb(w,'plate'),('hp',350,0,.7),('lp',8500,0,.7))*(.15 if ska else .2 if st=='reggae' else .28)+eq(verb(w,'room'),('hp',250,0,.7))*.14
    if 'melodica' in D:
        x=comp(D['melodica'],sec,-20,2.5,.01,.12,up=1.5);h+=pan(x,0)+eq(verb(x,'spring'),('hp',300,0,.7))*.2+eq(verb(x,'plate'),('hp',300,0,.7))*.12
    S['horns']=h
    if ska:
        x=Z()
        if 'gdist' in D:x+=comp(D['gdist'],sec,-16,2,.02,.12,up=1)+eq(verb(D['gdist'],'room'),('hp',250,0,.7))*.1
        x+=ov+eq(verb(ov,'room'),('hp',250,0,.7))*.15;S['drive']=x
    else:
        e=Z();o=Z();dub=st=='dub'
        for k,a in dict(s_gclean=1.5,s_snare=.95,s_trumpet=.9,s_tenor=.9,s_trombone=.9,s_melodica=.8).items():
            if k in D:x=D[k]*a;e+=pan(x,-.5 if k=='s_gclean' else .3 if k=='s_snare' else 0)
        y=tape(eq(e,('hp',250,0,.7)),.75*sp,.60 if dub else .5,300,2400 if dub else 2900)
        if dub:y+=tape(eq(e,('hp',500,0,.7)),.5*sp,.35,500,1800)[:,::-1]*.4
        o+=y+eq(verb(y,'spring'),('hp',280,0,.7))*(.3 if dub else .2)
        if dub and s is not None and 's_snare' in D:o+=eq(verb(D['s_snare'],'spring'),('hp',350,0,.7),('pk',1800,4,1))*.55     # the kicked spring
        if 'gdist' in D:o+=D['gdist']
        S['dub']=o*(1 if dub else 1.25)
    S={k:v for k,v in S.items() if np.abs(v).max()>1e-4}
    np.savez(f'{tmp}/m{i}.npz',**S);np.savez(f'{tmp}/p{i}.npz',**{k:tpeak(v) for k,v in S.items()});return blocks(sum(S.values()))
CEIL=dict(rhythm=.62,skank=.3,horns=.42,drive=.32,dub=.32)
def lim(J):
    tmp,i,G,C=J;d=np.load(f'{tmp}/m{i}.npz');pk=np.load(f'{tmp}/p{i}.npz');o={};gr={}
    for k in d.files:o[k],gr[k],_=limit(d[k]*G,CEIL[k]*C,pk[k]*G)
    # the few places where all stems peak together: a dip of a few ms, written into each file, so it is the same whether or not the others play
    s=sum(o.values());m=tpeak(s);w=m[-int(TAIL*SR)-2000:].copy();m[:len(w)]+=w          # the ring-out of a repeat lands on the start
    s,gr['sum'],g=limit(s,db(-1.7 if 'drive' in d.files or len(d.files)<3 else -2.7),m,rel=.03);o={k:v*g for k,v in o.items()};np.savez(f'{tmp}/f{i}.npz',**o);return i,blocks(s),float(tpeak(s).max()),gr

def main():
    a=argparse.ArgumentParser();a.add_argument('score');a.add_argument('out');a.add_argument('--wav',action='store_true');a.add_argument('--kbps',type=float,default=1,help='size factor, 1 = about 50 kbit/s per stem on average')
    a.add_argument('--procs',type=int,default=3);a=a.parse_args();t0=time.time()
    S=json.load(open(a.score));st=S['style'];os.makedirs(a.out,exist_ok=True);L=LEV[st];N=len(S['sections']);sp=60/S['bpm']
    with tempfile.TemporaryDirectory() as tmp,ProcessPoolExecutor(a.procs) as ex:
        M=dict(ex.map(sect,[(S,i,tmp) for i in range(N)]))
        def loud(k):
            b=np.concatenate([m['L'][k] for m in M.values() if k in m['L']] or [np.zeros(1)]);b=b[b>1e-7]
            if not len(b):return -99.
            b=b[b>b.mean()*.1];return -.691+10*np.log10(b.mean())
        g={k:1. for m in M.values() for k in m['L']}
        for k in L:
            if k in g:
                g[k]=db(L[k]-loud(k))
                if 's_'+k in g:g['s_'+k]=g[k]
        # drums keep their own balance from the bank; the whole kit gets one gain
        ks=[k for k in g if k.startswith('d_') and not (st=='ska' and over(k))];bl=[sum(m['L'].get(k,0) for k in ks if k in m['L']) for m in M.values() if any(k in m['L'] for k in ks)]
        b=np.concatenate(bl);b=b[b>1e-7];d=db(L['drums']+.691-10*np.log10(b[b>b.mean()*.1].mean()))
        for k in g:
            if k.startswith('d_') or k=='s_snare':g[k]=d
        if st=='ska':
            for k in('d_crash','d_perc'):
                if k in g:g[k]=d*db(1)
        U=list(ex.map(mixs,[(st,i,tmp,g,M[i]['sec'],S['bpm']) for i in range(N)]))
        LU=lambda b:(lambda b:-.691+10*np.log10(b[b>b.mean()*.1].mean()))((lambda b:b[b>1e-7])(np.concatenate(b)))
        G=db(-14-LU(U))
        for it in range(6):
            R=list(ex.map(lim,[(tmp,i,G,1) for i in range(N)]));l=LU([r[1] for r in R]);p=20*np.log10(max(r[2] for r in R))
            if abs(l+14)<.1:break
            G*=db(-14-l)
        man=json.load(open(a.out+'/manifest.json')) if os.path.exists(a.out+'/manifest.json') else {'styles':{}}
        man.update(rate=SR,len=M[0]['sec']);man['styles'][st]=mm={};jobs=[];size=0;gr={}
        for i in range(N):
            d=np.load(f'{tmp}/f{i}.npz');nm=S['sections'][i]['name'];mm[nm]={};sec=M[i]['sec'];mix=0
            for k in d.files:
                x=d[k][:sec+int(TAIL*SR)].copy();e=int(.6*SR);x[-e:]*=(.5+.5*np.cos(np.linspace(0,np.pi,e)))[:,None]
                x[:32]*=np.linspace(0,1,32)[:,None]
                q=np.nonzero(np.abs(x).max(1)>2e-4)[0];z=min(len(x),max(sec//8,q[-1]+2000 if len(q) else 0));x=x[:z];x[-300:]*=np.linspace(1,0,300)[:,None]
                f=f'{st}-{nm}-{k}';w=f'{tmp}/{f}.wav';sf.write(w,x,SR,subtype='FLOAT');mm[nm][k]={'f':f+'.mp3','n':len(x)}
                if a.wav:sf.write(f'{a.out}/{f}.wav',x,SR,subtype='PCM_24')
                jobs.append(subprocess.Popen(['ffmpeg','-v','error','-y','-i',w,'-c:a','libmp3lame','-abr','1','-b:a',f'{KBPS[k]*a.kbps:.0f}k','-joint_stereo','1','-compression_level','0',f'{a.out}/{f}.mp3']))
                if len(jobs)>=a.procs:jobs.pop(0).wait()
        for j in jobs:j.wait()
        for r in R:
            for k,v in r[3].items():gr[k]=min(gr.get(k,0),v)
        size=sum(os.path.getsize(f"{a.out}/{x['f']}") for s in mm.values() for x in s.values())
        json.dump(man,open(a.out+'/manifest.json','w'),separators=(',',':'))
    print(f'{st}: {N} sections, {l:.1f} LUFS, true peak {p:.1f} dB, limiter at most',{k:round(v,1) for k,v in gr.items()},f'{size/1e6:.2f} MB, {time.time()-t0:.0f} s')
if __name__=='__main__':main()
