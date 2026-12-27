"""Sampled instruments: fetch the recordings, build cached banks, play single notes.
python instruments.py fetch | build | tune
Samples live in $BAND_SAMPLES (default /root/band-samples), never in the repo. See SOURCES.md."""
import os,re,sys,glob,struct,subprocess,tempfile
import numpy as np,soundfile as sf
from numba import njit
from scipy.signal import resample_poly,butter,sosfiltfilt,sosfilt
from concurrent.futures import ProcessPoolExecutor

SR=44100
ROOT=os.environ.get('BAND_SAMPLES','/root/band-samples')+'/'
CACHE=ROOT+'cache/'
SF2='/usr/share/sounds/sf2/FluidR3_GM.sf2'
Z='/Chordophones/Zithers/';I='/Idiophones/Struck Idiophones/';M='/Membranophones/Struck Membranophones/'
REPOS={
 'VSCO-2-CE':('sgossner/VSCO-2-CE',['/LICENSE','/Brass/Trumpet/','/Brass/Tenor Trombone/','/Brass/OldTrombone/']),
 'VCSL':('sgossner/VCSL',['/LICENSE','/Aerophones/Reed Aerophones/Tenor Saxophone/','/Aerophones/Free Aerophones/Harmonica-Hohner-Super64/Sustains/',Z+'Upright Piano, Knight/',
   I+'Tambourine 1/',I+'Tambourine 2/',I+'Cowbells/',I+'Shaker, Small/',I+'Woodblock/',I+'Claves/',I+'Cabasa/',I+'Claps/',M+'Bongos/',M+'Conga/']),
 'bgg':('sfzinstruments/karoryfer.black-and-green-guitars',['/LICENSE','/Samples']),
 'growly':('sfzinstruments/karoryfer.growlybass',['/*']),
 'pasta':('sfzinstruments/karoryfer.pastabass',['/*']),
 'weresax':('sfzinstruments/karoryfer.weresax',['/LICENSE','/Samples']),
 'mtg':('sfzinstruments/MTG.SoloSax',['/LICENSE','/README.md','/MTG Solo Saxophones/Samples/ten_f*']),
 'naked':('sfzinstruments/WilkinsonAudio.NakedDrums',['/LICENSE','/README.md','/Wilkinson Audio/Naked Drums/Data/','/Wilkinson Audio/Naked Drums/Samples/*','!*FarRooms*','!*MidSide*','!*MS_*','!*China*','!*TopTwo*']),
 'bear':('sfzinstruments/karoryfer.bear-sax',['/LICENSE','/readme.txt','/Samples/']),
 'orks':('sfzinstruments/karoryfer.272-merry-orks',['/LICENSE','/readme.txt','/samples/misc/']),
 'unruly':('sfzinstruments/karoryfer.unruly-drums',['/LICENSE','/Samples']),
 'rusty':('sfzinstruments/karoryfer.big-rusty-drums',['/LICENSE','/Samples/tom_14/center','/Samples/tom_15/center','/Samples/tom_18/center']),
}

def fetch():
    os.makedirs(ROOT,exist_ok=True)
    def git(d,*a):subprocess.run(['git','-C',ROOT+d,*a],check=True)
    for d,(r,paths) in REPOS.items():
        if os.path.isdir(ROOT+d):continue
        subprocess.run(['git','clone','-q','--depth','1','--filter=blob:none','--no-checkout','https://github.com/'+r,ROOT+d],check=True)
        # some of these repos declare every file as text: without this git "fixes" line ends inside the wav files
        open(ROOT+d+'/.git/info/attributes','w').write('* -text -eol\n')
        git(d,'sparse-checkout','set','--no-cone',*paths);git(d,'checkout','-q','HEAD');print('got',d)

# ---------- analysis
def yin(x,r,lo,hi):
    n=int(r/lo)+2;W=len(x)-n
    if W<n:return 0,1
    F=1<<int(np.ceil(np.log2(len(x)+n)))
    c=np.fft.irfft(np.fft.rfft(x,F)*np.conj(np.fft.rfft(x[:W],F)),F)[:n]
    e=np.concatenate([[0],np.cumsum(x*x)]);d=e[W]+e[W:W+n]-e[:n]-2*c
    cm=np.ones(n);cm[1:]=d[1:]*np.arange(1,n)/np.maximum(np.cumsum(d[1:]),1e-12)
    a=int(r/hi);i=a+int(np.argmin(cm[a:n-1]))
    if i<1 or i>=n-1:return 0,1
    p=cm[i-1:i+2]
    return r/(i+(p[0]-p[2])/(2*(p[0]-2*p[1]+p[2])+1e-12)),cm[i]
def pitch(x,r,m,t0=.06,t1=1.,wide=2.5):
    """median pitch (midi, float) near the expected note m between t0 and t1 seconds, or None"""
    f=440*2**((m-69)/12);L=max(.06,2.6/f+.02);v=[]
    for t in np.arange(t0,min(len(x)/r-L-.01,t1),.03):
        s=x[int(t*r):int((t+L)*r)]
        if np.abs(s).max()<1e-4:continue
        p,q=yin(s,r,f*2**(-wide/12),f*2**(wide/12))
        if q<.35 and p>0:v.append(69+12*np.log2(p/440))
    return float(np.median(v)) if len(v)>1 else None
def rms(x):return float(np.sqrt(np.mean(np.square(x))+1e-20))
def env(x,w=.004):
    n=int(w*SR);return np.sqrt(np.maximum(np.convolve(x*x,np.ones(n)/n,'same'),0))
def onset(x,kind):
    """sample index where the ear hears the note begin"""
    if kind=='hit':
        a=np.abs(x);return int(np.argmax(a>a[:int(.12*SR)+int(np.argmax(a>a.max()*.05))].max()*.12))
    e=env(x);k=int(np.argmax(e>e.max()*.04));k+=int(np.argmax(e[k:k+int(.5*SR)]));return k-int(np.argmax(e[k::-1]<e[k]*.3))

NM={'c':0,'d':2,'e':4,'f':5,'g':7,'a':9,'b':11}
def named(f):
    m=re.search(r'ten_f_(\d+)',f)
    if m:return 43+int(m[1])                    # MTG numbers its chromatic scale
    m=re.search(r'(?<![A-Za-z])([A-Ga-g])([#b]?)(-?\d)(?!\d)',re.sub('_',' ',os.path.basename(f)))
    return NM[m[1].lower()]+{'#':1,'b':-1,'':0}[m[2]]+12*(int(m[3])+1)
LAY={'pp':1,'p':1,'mp':2,'mf':2,'f':3,'ff':4}
def layer(f):
    b=os.path.basename(f);m=re.search(r'_v[l]?(\d+)',b)
    if m:return int(m[1])
    m=re.search(r'_(pp|mp|mf|ff|p|f)(?=[_.])',b);return LAY[m[1]] if m else 1
def load(f):
    x,r=sf.read(f,always_2d=True,dtype='float32')
    if r!=SR:x=resample_poly(x,147,160,axis=0) if r==48000 else resample_poly(x,SR,r,axis=0)
    return x.astype(np.float32)

# ---------- pitched banks.  kind: glob, octave shift against C4=60 names, longest seconds kept
V='VSCO-2-CE/Brass/';T='VCSL/Aerophones/Reed Aerophones/Tenor Saxophone/';H='VCSL/Aerophones/Free Aerophones/Harmonica-Hohner-Super64/Sustains/'
PITCHED={
 'trumpet':{'sus':(V+'Trumpet/sus/*',12,6),'vib':(V+'Trumpet/susvib/*',12,6),'stac':(V+'Trumpet/stac/*',12,1.6),'mute':(V+'Trumpet/harmonM-sus/*',12,5)},
 'trombone':{'sus':(V+'Tenor Trombone/sus/*',12,6),'stac':(V+'Tenor Trombone/stac/*',12,1.6)},
 'tenor':{'sus':(T+'Non-Vibrato/*',12,6),'stac':(T+'Staccato/*',12,1)},
 'bone':{'sus':(V+'OldTrombone/Sustain/*_v[45]_*',12,5),'stac':(V+'OldTrombone/Short/*_v[23]_*',12,1.2),'fall':(V+'OldTrombone/Fall/*',12,1.1)},
 'ten2':{'sus':('mtg/MTG Solo Saxophones/Samples/ten_f*',0,4.5)},
 'alto':{'sus':('weresax/Samples/alto/*_f_*dnm*',12,5)},
 'bari':{'sus':('bear/Samples/[a-g]*_looped_f.wav',12,4),'stac':('bear/Samples/[a-g]*_vl[34]_*',12,.7)},
 'melodica':{'sus':(H+'Normal/*',12,5.5),'vib':(H+'Vib/*',12,6)},
 'jazz':{'sus':('growly/sustain/*',-12,4),'stac':('growly/staccato/*',-12,.5),'rel':('growly/release/*',-12,.4)},
 'pick':{'sus':('pasta/samples/linguine/*',-12,2)},
 'flat':{'sus':('pasta/samples/fetuccine/*',-12,5),'stac':('pasta/samples/tagliatelle/*',-12,1.5)},
 'green':{'sus':('bgg/Samples/green/ord/*',-12,5),'stac':('bgg/Samples/green/stac/*',-12,1),'rel':('bgg/Samples/green/rel/*',-12,.5)},
 'black':{'sus':('bgg/Samples/black/ord/*',-12,5),'stac':('bgg/Samples/black/stac/*',-12,1),'rel':('bgg/Samples/black/rel/*',-12,.5)},
 'piano':{'sus':('VCSL/Chordophones/Zithers/Upright Piano, Knight/Sustains/*.wav',12,3)},
}
WIND={'bone','bari','ten2','alto','trumpet','trombone','tenor','melodica','organ'}
def one(a):
    f,kind,oc,mx,ins=a
    try:x=load(f)
    except Exception as e:return None
    n=named(f)+oc
    if ins=='piano' and not 26<=n<=100:return None
    x=x.mean(1);x=x-x.mean()
    wind=ins in WIND;o=onset(x,'wind' if wind else 'hit')
    pre=min(o,int((.018 if wind else .0012)*SR));x=x[o-pre:o-pre+int(mx*SR)].copy()
    p=None
    if kind!='rel':p=pitch(x,SR,n,.03,.16) if kind=='fall' else pitch(x,SR,n,.03 if wind and kind=='stac' else .09 if wind else .05,.14 if wind and kind=='stac' else .5 if kind=='stac' else 1.6 if wind or ins=='piano' else .6)
    if ins=='bone' and kind=='stac' and (p is None or abs(p-n)>.15):return None         # a cracked note
    l=np.sort(env(x[:int(.7*SR)],.03))[-int((.04 if kind=='stac' else .15)*SR)] if wind else rms(x[pre:pre+int(.25*SR)])
    if l<1e-6:return None
    k=min(pre,int(.006*SR)) if wind else min(pre,30)
    if k:x[:k]*=np.linspace(0,1,k)
    e=min(len(x)//4,int(.05*SR));x[-e:]*=np.linspace(1,0,e)
    return dict(n=n,p=p,k=kind,l=layer(f),pre=pre,x=(x/l*.1).astype(np.float32),f=os.path.basename(f))

def vlq(n):
    o=[n&127];n>>=7
    while n:o.insert(0,(n&127)|128);n>>=7
    return bytes(o)
def organ():
    """every key of the FluidR3 drawbar organ recording, dry"""
    out=[];ks=list(range(36,97))
    with tempfile.TemporaryDirectory() as d:
        ev=b'\0\xc0\x10\0'
        for n in ks:ev+=bytes([0x90,n,100])+vlq(480*10)+bytes([0x80,n,0])+vlq(480*2)
        ev+=b'\xff\x2f\0'
        with open(d+'/a.mid','wb') as f:f.write(b'MThd'+struct.pack('>IHHH',6,0,1,480)+b'MTrk'+struct.pack('>I',len(ev))+ev)
        subprocess.run(['fluidsynth','-ni','-q','-R','0','-C','0','-g','0.4','-r',str(SR),'-F',d+'/a.wav',SF2,d+'/a.mid'],check=True,capture_output=True)
        w=load(d+'/a.wav').mean(1)
    for i,n in enumerate(ks):
        x=w[int(i*6*SR):int((i*6+4.95)*SR)].copy();o=onset(x,'hit');x=x[max(0,o-40):]
        x[:20]*=np.linspace(0,1,20);x[-2000:]*=np.linspace(1,0,2000)
        out.append(dict(n=n,p=pitch(x,SR,n,.1,1.5),k='sus',l=1,pre=min(o,40),x=(x/rms(x[2000:20000])*.1).astype(np.float32),f='FluidR3 drawbar %d'%n))
    return out

# ---------- drums: every microphone of one hit is mixed here, trimmed by the close one
U='unruly/Samples/'
DRUMS={ # name: file pattern with {m}=mic {v}=layer {r}=round robin, [(mic,gain,pan)], seconds, how many layers from the top to use
 'kick':(U+'k20/{m}/rr{r}/kick_clean_vl{v}_rr{r}.flac',[('in',1,0),('out',.8,0),('oh',.35,None)],.7),
 'kickb':(U+'k20/{m}/rr{r}/kick_dirty_vl{v}_rr{r}.flac',[('in',.5,0),('out',1.1,0),('oh',.4,None)],.8),
 'snare':(U+'s13/{m}/rr{r}/s13_center_vl{v}_rr{r}.flac',[('top',1,0),('btm',-.45,0),('ohl',.8,-1),('ohr',.8,1)],.8),
 'snarer':(U+'s13/{m}/rr{r}/s13_rimshot_vl{v}_rr{r}.flac',[('top',1,0),('btm',-.45,0),('ohl',.8,-1),('ohr',.8,1)],.8),
 'snareb':(U+'s14/{m}/rr{r}/s14_center_vl{v}_rr{r}.flac',[('top',1,0),('btm',-.4,0),('ohl',.8,-1),('ohr',.8,1)],.9),
 'timb':(U+'s13/{m}/rr{r}/s13_tom_clean_vl{v}_rr{r}.flac',[('top',1,0),('ohl',.8,-1),('ohr',.8,1)],.9),
 'rim':(U+'s13/{m}/rr{r}/s13_sstick_vl{v}_rr{r}.flac',[('top',1,0),('ohl',.9,-1),('ohr',.9,1)],.6),
 'hatt':(U+'h14/{m}/rr{r}/hh_tight_tip_vl{v}_rr{r}.flac',[('cl',.9,.3),('ohl',.7,-.7),('ohr',.7,.9)],.5),
 'hatc':(U+'h14/{m}/rr{r}/hh_closed_shank_vl{v}_rr{r}.flac',[('cl',.9,.3),('ohl',.7,-.7),('ohr',.7,.9)],.6),
 'hatl':(U+'h14/{m}/rr{r}/hh_loose_shank_vl{v}_rr{r}.flac',[('cl',.9,.3),('ohl',.7,-.7),('ohr',.7,.9)],1.6),
 'hato':(U+'h14/{m}/rr{r}/hh_half_shank_vl{v}_rr{r}.flac',[('cl',.9,.3),('ohl',.7,-.7),('ohr',.7,.9)],2.2),
 'hatf':(U+'h14/{m}/rr{r}/hh_footchik_vl{v}_rr{r}.flac',[('cl',.9,.3),('ohl',.7,-.7),('ohr',.7,.9)],.5),
 'ride':(U+'r20/{m}/rr{r}/ride_bow_vl{v}_rr{r}.flac',[('cl',.6,-.3),('oh',1,None)],2.5),
 'rideb':(U+'r20/{m}/rr{r}/ride_bell_vl{v}_rr{r}.flac',[('cl',.6,-.3),('oh',1,None)],2.5),
 'crash':(U+'c16/{m}/rr{r}/cr_edge_vl{v}_rr{r}.flac',[('cl',.4,.3),('oh',1,None)],3.6),
 'tomh':('rusty/Samples/tom_14/center/{m}/t14_vl{v}_rr{r}.flac',[('cl',1,-.35),('oh',.7,None)],1.2),
 'tomm':('rusty/Samples/tom_15/center/{m}/t15_vl{v}_rr{r}.flac',[('cl',1,.05),('oh',.7,None)],1.3),
 'toml':('rusty/Samples/tom_18/center/{m}/t18_vl{v}_rr{r}.flac',[('cl',1,.45),('oh',.7,None)],1.5),
}
C='VCSL/Idiophones/Struck Idiophones/';D='VCSL/Membranophones/Struck Membranophones/'
PERC={'tamb':(C+'Tambourine [12]/*_Hit_*.wav',.5),'tambs':(C+'Tambourine [12]/*_Shake_*.wav',.4),'cowbell':(C+'Cowbells/Cowbell1_Normal*.wav',.7),'cowm':(C+'Cowbells/Cowbell1_Muted*.wav',.5),
 'shakd':(C+'Shaker, Small/*HighFaster_Down*.wav',.3),'shaku':(C+'Shaker, Small/*HighFaster_Up*.wav',.3),'wood':(C+'Woodblock/wood_click_[fm]*.wav',.4),'claves':(C+'Claves/Claves1_Hit*.wav',.5),
 'cabasa':(C+'Cabasa/Cabasa1_Hit*.wav',.4),'clap':(C+'Claps/Clap_rr*.wav',.5),
 'bonh':(D+'Bongos/BongoH_Hit1*.wav',.6),'bonl':(D+'Bongos/BongoL_Hit1*.wav',.7),'conm':(D+'Conga/Conga_HitFM*.wav',.5),'conh':(D+'Conga/Quinto_HitN*.wav',.9),'conl':(D+'Conga/Tumba_HitN*.wav',1.1)}
KW=butter(2,120,'hp',fs=SR,output='sos')
def fin(m,o,s,pre=44):
    s0=max(0,o-pre);m=m[s0:s0+int(s*SR)].copy();pre=o-s0
    k=min(pre,24)
    if k:m[:k]*=np.linspace(0,1,k)[:,None]
    e=int(len(m)*.45);m[-e:]*=(np.cos(np.linspace(0,np.pi,e))*.5+.5)[:,None]
    return m.astype(np.float32),pre
def drum(name):
    pat,mc,s=DRUMS[name];out=[]
    vs=sorted({int(v) for f in glob.glob(ROOT+pat.format(m=mc[0][0],v='*',r='1')) for v in re.findall(r'_vl(\d+)_',os.path.basename(f))})
    for v in vs:
        for r in range(1,5):
            m=None;o=0
            for i,(c,g,pan) in enumerate(mc):
                f=ROOT+pat.format(m=c,v=v,r=r)
                if not os.path.exists(f):break
                x=load(f)[:int((s+.2)*SR)]
                if i==0:o=onset(x.mean(1),'hit');m=np.zeros((int((s+.2)*SR),2),np.float32)
                if pan is None:y=x*g if x.shape[1]==2 else np.repeat(x,2,1)*g
                else:a=(pan+1)*np.pi/4;y=x.mean(1)[:,None]*g*np.array([np.cos(a),np.sin(a)],np.float32)*1.2
                m[:len(y)]+=y
            else:
                if m is None:continue
                m,pre=fin(m,o,s)
                if name[:3] in('hat','rid'):c=.5*np.abs(m).max();m=c*np.tanh(m/c)      # stick click no louder than ears expect
                q=rms(sosfilt(KW,m[pre:pre+int(.06*SR)].mean(1)) if 'kick' not in name else m[pre:pre+int(.09*SR)].mean(1))
                out.append(dict(n=0,p=None,k='hit',l=v,pre=pre,x=m/q*.1,f='%s vl%d rr%d'%(name,v,r)))
    return out
def shouts():
    """voices for the gang: the loudest point of the vowel is what lands on the beat"""
    out=[]
    for i,w in enumerate(('hey','oi','go','oh','one','two','three','four')):
        for f in sorted(glob.glob(ROOT+'orks/samples/misc/'+('numbers_%s.wav'%w if i>3 else w+'_rr*.wav'))):
            x=load(f).mean(1);e=env(x,.02);a=int(np.argmax(e>e.max()*.02));k=int(np.argmax(e>e.max()*.71));a=max(0,min(a,k-20));x=x[a:a+int(.9*SR)];x[:200]*=np.linspace(0,1,200)
            out.append(dict(n=i,p=None,k=w,l=1,pre=k-a,x=(x/rms(x[k-a:k-a+int(.15*SR)])*.1)[:,None],f=f))
    return out
# Naked Drums: a rock kit. name: [(group file, gain, pan or None for stereo)], key or keys, seconds
NK={'nkick':([('kick_in',1,0),('kick_sub',.7,0),('kick_oh',.35,None),('kick_cr',.35,None)],'KICK',.7),
 'nsn1':([('snare_top1',1,0),('snare_bot',.6,0),('snare_oh',.7,None),('snare_cr',.5,None)],'SNR1',.8),
 'nsn2':([('snare_top1',1,0),('snare_bot',.6,0),('snare_oh',.7,None),('snare_cr',.5,None)],'SNR2',.8),
 'nrim':([('snare_top1',1,0),('snare_oh',.8,None),('snare_cr',.4,None)],'SIDE',.6),
 **{'nh'+a:([('hats_di',.8,.35),('hats_oh',1,None)],'HH_'+k,t) for a,k,t in(('t','TGH',.5),('c','CLS',.6),('h','HLF',1.6),('o','OPN',2.4),('p','PDL',.5))},
 'nride':([('ride_di',.6,-.35),('ride_oh',1,None)],'RD_BOW',2.2),'nbell':([('ride_di',.6,-.35),('ride_oh',1,None)],'RD_BEL',2.2),
 'ncr1':([('crash1_oh',1,None),('crash1_cr',.4,None)],'CRS1_EDG',3.2),'ncr2':([('crash2_oh',1,None),('crash2_cr',.4,None)],'CRS2_EDG',3.2),
 **{'ntom%d'%i:([('tom%d_di'%i,1,p),('tom%d_oh'%i,.7,None),('tom%d_cr'%i,.4,None)],'TOM%d'%i,1.3) for i,p in((1,-.45),(2,-.2),(3,.05),(4,.3),(5,.5))}}
def naked(name):
    mc,key,sec=NK[name];D=ROOT+'naked/Wilkinson Audio/Naked Drums/';num='one two three four five six seven eight nine ten'.split();out=[];T=[]
    for g,gain,pan in mc:
        t=open(D+'Data/group/'+g+'.txt').read();best=None
        for k,c,r in re.findall(r'key=\$KEY_(\S+)[^<]*?#include "\.\./Data/file/(\w+)\.txt"\s*#include "\.\./Data/region/(\w+)\.txt"',t):
            n=int(re.sub(r'\D','',r) or 1)
            if k==key and (best is None or n>best[1]):best=(c,n)
        d=dict(re.findall(r'#define \$(\w+) (\S+)',open(D+'Data/file/'+best[0]+'.txt').read()));T.append((d,best[1],gain,pan))
    sg=None
    for v in range(1,T[0][1]+1):
        for r in range(10):
            L=[]
            for d,n,gain,pan in T:
                c=d.get('CODE_%02d'%(r*n+v));f=D+'Samples/%s_%s_%s_%s-%s.flac'%(d['MIC'],d['ART'],d['VEL%d'%v],num[r],c)
                if not c or not os.path.exists(f):break
                x=load(f)[:int((sec+.3)*SR)]
                L.append((x if x.shape[1]==2 else np.repeat(x,2,1))*gain if pan is None else x.mean(1)[:,None]*gain*np.array([np.cos((pan+1)*np.pi/4),np.sin((pan+1)*np.pi/4)],np.float32)*1.41)
            if len(L)<len(T):continue
            if sg is None:                       # microphones that pull against the first one get turned round
                b=butter(2,[60,500],'bp',fs=SR,output='sos');sg=[1];m=L[0][:9000].mean(1)
                for x in L[1:]:
                    x=x[:9000].mean(1);w=min(len(x),len(m));p,q=[rms(sosfilt(b,m[:w]+g_*x[:w])) for g_ in(1,-1)];sg.append(1 if p>=q else -1);m=m[:w]+sg[-1]*x[:w]
            o=onset(L[0].mean(1),'hit');m=np.zeros((max(len(x) for x in L),2),np.float32)
            for x,g_ in zip(L,sg):m[:len(x)]+=g_*x
            m,pre=fin(m,o,sec);q=rms(m[pre:pre+int(.09*SR)].mean(1) if name=='nkick' else sosfilt(KW,m[pre:pre+int(.06*SR)].mean(1)))
            if name[:2]=='nh' or name in('nride','nbell'):c=.5*np.abs(m).max();m=c*np.tanh(m/c)
            out.append(dict(n=0,p=None,k='hit',l=v,pre=pre,x=m/q*.1,f='%s vl%d rr%d'%(name,v,r+1)))
    return out
def perc(name):
    pat,s=PERC[name];out=[]
    for f in sorted(glob.glob(ROOT+pat)):
        x=load(f);x=np.repeat(x,2,1) if x.shape[1]==1 else x
        soft=name in('shakd','shaku','tambs','cabasa')
        o=onset(x.mean(1),'wind' if soft else 'hit');m,pre=fin(x,o,s,int(.012*SR) if soft else 44)
        out.append(dict(n=0,p=None,k='hit',l=layer(f),pre=pre,x=m/rms(sosfilt(KW,m[pre:pre+int(.08*SR)].mean(1)))*.1,f=os.path.basename(f)))
    return out

def build(force=False):
    os.makedirs(CACHE,exist_ok=True)
    def save(name,rs):
        rs=[r for r in rs if r]
        for k in {r['k'] for r in rs}:
            g=[r['p']-r['n'] for r in rs if r['k']==k and r['p'] is not None and abs(r['p']-r['n'])<.9]
            d=float(np.median(g)) if g else 0.
            for r in rs:
                if r['k']==k and (r['p'] is None or abs(r['p']-r['n']-d)>(.12 if k=='stac' and name in('jazz','black') else .4 if k=='stac' else .9)):r['p']=r['n']+d
        off=np.cumsum([0]+[len(r['x']) for r in rs])
        np.save(CACHE+name+'.wav.npy',np.concatenate([r['x'] for r in rs]).astype(np.float32))
        np.savez(CACHE+name+'.npz',off=off,**{k:np.array([r[k] for r in rs]) for k in 'n p k l pre f'.split()})
        print('%-9s %4d samples %5.0f MB'%(name,len(rs),off[-1]*4*(2 if rs[0]['x'].ndim>1 else 1)/1e6),flush=True)
    todo=lambda n:force or not os.path.exists(CACHE+n+'.npz')
    with ProcessPoolExecutor(3) as ex:
        for name,ks in PITCHED.items():
            if todo(name):save(name,ex.map(one,[(f,k,oc,mx,name) for k,(g,oc,mx) in ks.items() for f in sorted(glob.glob(ROOT+g))],chunksize=8))
        ds=[n for n in DRUMS if todo(n)]
        for n,r in zip(ds,ex.map(drum,ds)):save(n,r)
        ds=[n for n in NK if todo(n)]
        for n,r in zip(ds,ex.map(naked,ds)):save(n,r)
    for n in PERC:
        if todo(n):save(n,perc(n))
    if todo('shouts'):save('shouts',shouts())
    if todo('organ'):save('organ',organ())

# ---------- playing
W=16;PH=512
_t=(np.arange(W*2)-W+1)[None,:]-(np.arange(PH+1)/PH)[:,None]
SINC=(np.sinc(_t*.97)*np.where(np.abs(_t)<W,np.cos(np.pi*_t/2/W)**2,0)).astype(np.float32)
@njit(cache=True,fastmath=True)
def warp(x,pos,S,W,PH):
    """read x at the fractional positions pos with a windowed sinc"""
    o=np.zeros(len(pos),np.float32);n=len(x)
    for i in range(len(pos)):
        p=pos[i];a=int(np.floor(p));q=(p-a)*PH;j=int(q);f=q-j
        if a<-W or a>n+W:continue
        s=0.
        for k in range(2*W):
            b=a-W+1+k
            if 0<=b<n:s+=x[b]*(S[j,k]*(1-f)+S[j+1 if j<PH else j,k]*f)
        o[i]=s
    return o

class Bank:
    def __init__(s,name):
        z=np.load(CACHE+name+'.npz');s.x=np.load(CACHE+name+'.wav.npy',mmap_mode='r');s.name=name
        for k in 'n p k l pre off f'.split():setattr(s,k,z[k])
        s.last={}
        s.lays={k:np.unique(s.l[s.k==k]) for k in np.unique(s.k)}
    def pick(s,kind,n,vel,rng):
        """a sampled note near n, layer by velocity, not one of the last takes. Winds also borrow the neighbouring note's recording, so that repeats differ"""
        i=np.where(s.k==kind)[0]
        if n is not None:
            d=np.abs(s.n[i]-n);w=s.name in WIND and s.name!='organ';c=i[d<=d.min()+(1.6 if w and d.min()<2 else 0)]
            if w:c=[j for z in np.unique(s.n[c]) for q in [c[s.n[c]==z]] for L in [np.unique(s.l[q])] for j in q[s.l[q]==L[min(len(L)-1,int(np.clip(vel,0,.999)*len(L)))]]]
            i=np.array(c)
        if n is None or not w:
            L=np.unique(s.l[i]);a=min(len(L)-1,int(np.clip(vel,0,.999)*len(L)))
            if n is None and len(L)>2 and rng.random()<.35:a=max(0,a-1)
            i=i[s.l[i]==L[a]]
        h=s.last.setdefault(kind,[]);c=[j for j in i if j not in h[-min(len(i)-1,5):]] if len(i)>1 else list(i)
        j=int(c[rng.integers(len(c))]);h.append(j);return j
    def raw(s,j):return s.x[s.off[j]:s.off[j+1]]
_b={}
def bank(n):
    if n not in _b:_b[n]=Bank(n)
    return _b[n]

def loop(x,need):
    """make a held tone at least need samples long by crossfading its steady middle"""
    n=len(x)
    if need<=n:return x
    a,b=int(n*.3),int(n*.82);f=int(.12*SR);seg=x[a:b];out=[x[:b]];have=b
    w=np.sqrt(np.linspace(0,1,f,dtype=np.float32))
    while have<need:
        head=out[-1].copy();s=seg.copy();head[-f:]=head[-f:]*w[::-1]+s[:f]*w;out[-1]=head;out.append(s[f:]);have+=len(s)-f
    return np.concatenate(out)
def tone(b,kind,midi,vel,n,rng,bend=None,skip=0,hold=False):
    """n samples of one note. bend: semitone curve. Returns audio and how many samples come before the beat."""
    j=b.pick(kind,midi,vel,rng);x=b.raw(j);r=2**((midi-b.p[j])/12)
    if hold:x=loop(np.asarray(x),int(n*r*1.1)+skip+100)
    st=np.full(n,r) if bend is None else r*np.exp2(bend[:n]/12)
    pos=np.cumsum(st)-st[0]+skip
    return warp(np.asarray(x),pos,SINC,W,PH),(0 if skip else int(b.pre[j]/r))
def hit(name,vel,rng,tune=0):
    b=bank(name);j=b.pick('hit',None,vel,rng);x=np.asarray(b.raw(j));pre=int(b.pre[j])
    if tune:
        r=2**(tune/12);n=int(len(x)/r);pos=np.arange(n)*r
        x=np.stack([warp(x[:,c].copy(),pos,SINC,W,PH) for c in(0,1)],1);pre=int(pre/r)
    return x,pre

def tune():
    """pitch of rendered notes against equal temperament, and onset against the beat"""
    rng=np.random.default_rng(1)
    R={'trumpet':(58,84),'trombone':(41,67),'tenor':(46,80),'bone':(45,69),'ten2':(46,74),'alto':(50,78),'bari':(38,62),'pick':(28,55),'melodica':(55,88),'jazz':(28,55),'flat':(28,55),'green':(45,80),'black':(40,64),'piano':(40,84),'organ':(45,84)}
    for n,(a,z) in R.items():
        for kind in bank(n).lays:
            if kind in('rel','fall'):continue
            c=[]
            for m in range(a,z+1,2):
                x,_=tone(bank(n),kind,m,.75,int(1.2*SR),rng)
                if n=='organ':              # several drawbars at once confuse the period finder: read the 8' line in the spectrum
                    w=np.abs(np.fft.rfft(x[4000:]*np.hanning(len(x)-4000),1<<20));f=440*2**((m-69)/12)*2**20/SR;a_=int(f*.96);p=m+12*np.log2((a_+w[a_:int(f*1.04)].argmax())/f)
                else:p=pitch(x,SR,m,.1 if n in WIND else .06,.45 if kind=='stac' else 1.1)
                c.append(999 if p is None else 100*(p-m))
            c=np.array(c);g=c[np.abs(c)<900]
            print('%-9s %-5s notes %2d  mean %+5.1f  worst %+5.1f cents  unmeasured %d'%(n,kind,len(c),g.mean(),g[np.argmax(abs(g))],len(c)-len(g)))
if __name__=='__main__':
    {'fetch':fetch,'build':lambda:build('-f' in sys.argv),'tune':tune}[sys.argv[1]]()
