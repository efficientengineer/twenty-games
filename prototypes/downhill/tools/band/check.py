"""Measure a score or a mix.
  python check.py score.json [--png roll.png] [--sec chorusA] [--midi out.mid] [--wav preview.wav]
  python check.py mix.wav|mix.mp3 --bpm 172 [--png mix.png]
--midi writes a General MIDI file, --wav plays it with fluidsynth and FluidR3_GM, only for a quick listen or measurement.
"""
import json, os, struct, subprocess, sys
from music import tones, chord, name, NN, RANGE, Harm
PITCHED='bass gclean gdist glead organ piano trumpet tenor trombone melodica'.split()
LIM={**RANGE,'glead':(50,88),'bass':(28,60),'gclean':(52,80),'gdist':(38,68),'organ':(40,80),'piano':(36,84),'melodica':(53,89)}
POLY={'glead':2,'bass':1,'trumpet':1,'tenor':1,'trombone':1,'melodica':2,'gclean':4,'gdist':3,'organ':6,'piano':6}
def arg(k,d=None): return sys.argv[sys.argv.index(k)+1] if k in sys.argv else d
def score(fn):
    s=json.load(open(fn)); slot=.5 if s['style']=='ska' else .25; sec=s['sections']; bad=0
    st=[0]
    for q in sec: st.append(st[-1]+q['bars']*4)
    at=lambda b:max(i for i in range(len(sec)) if st[i]<=b+1e-6)
    print(f"{s['style']} seed {s['seed']} {s['bpm']} bpm key {s['key']}  {len(sec)} sections, order {sum({q['name']:q['bars'] for q in sec}[n]*240/s['bpm'] for n in s.get('order',[])):.1f} s")
    for q in sec:
        assert len(q['chords'])==q['bars'],q
    H=[Harm([c.replace(' ','/') for c in q['chords']],round(4/slot)) for q in sec]
    print(f"{'part':9}{'notes':>6}{'per bar':>8}{'range':>10}{'vel':>12}{'in chord':>9}  problems")
    for k,ns in s['parts'].items():
        pr=[]; vs=[n[3] for n in ns]; fit=w=0
        for b,d,p,v,a in ns:
            if b<0 or b+d>st[-1]+.001 or at(b)!=at(b+d-.001): pr.append(f'crosses a section {b}')
            if k in PITCHED:
                i=(b-st[at(b)])/slot; c=H[at(b)].of(round(i),max(1,round(d/slot))); w+=d; fit+=d*(p%12 in tones(c))
                if not LIM[k][0]<=p<=LIM[k][1]: pr.append(f'{name(p)} out of range at {b}')
        if k in PITCHED:
            for n in ns:
                on=[m for m in ns if m[0]<=n[0]+.03 and m[0]+m[1]>n[0]+.03]
                if len(on)>POLY[k]: pr.append(f'{len(on)} notes at once at {n[0]}')
        if k in RANGE:
            t0=None
            for m,n in zip(ns,ns[1:]):
                g=n[0]-m[0]-m[1]; 
                if abs(n[2]-m[2])>12 and g<slot: pr.append(f'jump {name(m[2])}-{name(n[2])} at {n[0]}')
                if t0 is None: t0=m[0]
                if g>=slot*.8: t0=None
                elif (n[0]+n[1]-t0)*60/s['bpm']>7: pr.append(f'no breath by {n[0]}'); t0=None
        if k=='gclean':
            for t in {n[0] for n in ns}:
                pass
        r=[n[2] for n in ns if n[2] is not None]; bad+=len(pr)
        print(f"{k:9}{len(ns):6}{len(ns)/st[-1]*4:8.1f}{(name(min(r))+'-'+name(max(r)) if r else ''):>10}{min(vs):6.2f}-{max(vs):.2f}{(f'{100*fit/w:7.0f} %' if w else ''):>9}  {len(pr)} {pr[:3] if pr else ''}")
    # half steps and minor ninths between parts, sounding together for more than a third of a slot and not a grace note
    al=sorted((n[0],n[0]+n[1],n[2],k) for k in PITCHED for n in s['parts'].get(k,[]) if n[4] not in('grace','mute')); cl={}
    par=0
    for i,a in enumerate(al):
        for b in al[i+1:]:
            if b[0]>=a[1]: 
                if b[0]>a[0]+16*slot: break
                continue
            o=min(a[1],b[1])-b[0]
            if o>slot*.75 and a[3]!=b[3] and abs(a[2]-b[2])%12 in(1,11) and abs(a[2]-b[2]) in(1,13,25):
                q=sec[at(b[0])]['name']; cl.setdefault((q,)+tuple(sorted((a[3],b[3]))),[]).append((round(b[0]-st[at(b[0])],2),name(a[2]),name(b[2]),round(o,2)))
    n=sum(map(len,cl.values())); print(f'half step or minor ninth clashes between parts: {n}')
    for k,v in sorted(cl.items(),key=lambda x:-len(x[1]))[:12]: print('  ',*k,len(v),v[:3])
    T,B=[{round(x[0]*2)/2:x[2] for x in s['parts'].get(k,[])} for k in('trumpet','bass')]
    c=sorted(set(T)&set(B)); par=sum((T[a]-B[a])%12==(T[b]-B[b])%12 and (T[a]-B[a])%12 in(0,7) and T[a]!=T[b] for a,b in zip(c,c[1:]) if b-a<=2)
    print(f'parallel fifths or octaves of lead and bass: {par} of {len(c)}')
    for i,q in enumerate(sec): print(f"  {q['name']:10}",' '.join(f"{k}:{sum(st[i]<=n[0]<st[i+1] for n in v)}" for k,v in s['parts'].items() if any(st[i]<=n[0]<st[i+1] for n in v)))
    for k,v in s.get('hooks',{}).items(): print(f'{k:18}{v}')
    if arg('--png'): roll(s,arg('--png'),arg('--sec'),slot,st)
    if arg('--midi') or arg('--wav'):
        m=arg('--midi') or arg('--wav')+'.mid'; midi(s,m,arg('--sec'),st)
        if arg('--wav'):
            subprocess.run(['fluidsynth','-ni','-q','-g','.6','-F',arg('--wav'),'-r','44100',arg('--sf','/usr/share/sounds/sf2/FluidR3_GM.sf2'),m],check=True,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
    return bad
COL={'glead':'#111111','bass':'#7a4fbf','gclean':'#b9c4cc','gdist':'#d9a3a3','organ':'#d8d2a8','piano':'#c7dcc0','trumpet':'#e03c1f','tenor':'#1f77c9','trombone':'#1a9a56','melodica':'#d1279b'}
DR=['gang','kick','tom','snare','rim','hatc','hato','ride','crash','perc']
def roll(s,fn,only,slot,st):
    import matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
    ids=[i for i,q in enumerate(s['sections']) if not only or q['name'] in only.split(',')]
    f,ax=plt.subplots(2*len(ids),1,figsize=(17,7.2*len(ids)),gridspec_kw={'height_ratios':[4,1]*len(ids)},squeeze=False); ax=ax[:,0]
    for j,i in enumerate(ids):
        a,d=ax[2*j],ax[2*j+1]; q=s['sections'][i]; L=q['bars']*4; o=st[i]
        for k in ['organ','piano','gclean','gdist','bass','trombone','tenor','melodica','trumpet','glead']:
            z=[n for n in s['parts'].get(k,[]) if o<=n[0]<o+L]
            a.barh([n[2] for n in z],[n[1] for n in z],left=[n[0]-o for n in z],height=.8,color=COL[k],alpha=1 if k in RANGE or k in('bass','melodica') else .7,label=k)
        a.set_xlim(0,L); a.set_ylim(27,90); a.set_yticks([33,40,45,52,57,64,69,76,81]); a.set_yticklabels([name(p) for p in (33,40,45,52,57,64,69,76,81)]); a.grid(axis='y',color='#eee')
        w=L/len(q['chords'])
        for b,c in enumerate(q['chords']): a.axvline(b*w,color='#777',lw=.8); a.text(b*w+.1,88,c,fontsize=10,va='top')
        a.set_title(f"{s['style']} {s['seed']} {q['name']}",loc='left'); a.legend(ncol=9,fontsize=8,loc='lower right')
        for y,k in enumerate(DR):
            z=[n for n in s['parts'].get(k,[]) if o<=n[0]<o+L]; d.scatter([n[0]-o for n in z],[y]*len(z),s=[n[3]**2*60 for n in z],c='#333',marker='|' if k!='perc' else 'x')
        d.set_yticks(range(len(DR))); d.set_yticklabels(DR,fontsize=8); d.set_xlim(0,L)
        for b in range(len(q['chords'])): d.axvline(b*w,color='#ccc',lw=.8)
    plt.tight_layout(); plt.savefig(fn,dpi=70); print(fn)
PROG={'glead':29,'bass':33,'gclean':27,'gdist':30,'organ':16,'piano':0,'trumpet':56,'tenor':66,'trombone':57,'melodica':22}
DRUM={'kick':36,'snare':38,'rim':37,'hatc':42,'hato':46,'ride':51,'crash':49}
VOL={'glead':112,'bass':112,'gclean':74,'gdist':58,'organ':60,'piano':62,'trumpet':100,'tenor':92,'trombone':96,'melodica':100}
def midi(s,fn,only,st):
    def vl(n):
        o=[n&127]
        while n>127: n>>=7; o.append(n&127|128)
        return bytes(o[::-1])
    ids=[i for i,q in enumerate(s['sections']) if not only or q['name'] in only.split(',')]; names=[q['name'] for q in s['sections']]; seq=[names.index(n) for n in s.get('order',names) if not only or n in only.split(',')]; at={}; u=0
    for i in seq: at.setdefault(i,[]).append(u); u+=s['sections'][i]['bars']*4
    tr=[b'\0\xff\x51\x03'+struct.pack('>I',round(6e7/s['bpm']))[1:]]
    for c,(k,ns) in enumerate((k,n) for k,n in s['parts'].items()):
        ch=9 if k not in PROG else [x for x in range(16) if x!=9][list(PROG).index(k)]; ev=[]
        if k in PROG: ev+=[(-1,bytes([0xC0|ch,PROG[k]])),(-1,bytes([0xB0|ch,7,VOL[k]]))]
        for b,d,p,v,a in ns:
            i=max(j for j in range(len(names)) if st[j]<=b+1e-6)
            if i not in at or k=='gang': continue
            n=DRUM.get(k,p)
            if a=='mute': v*=.5
            for u in at[i]: t=b-st[i]+u; ev+=[(t,bytes([0x90|ch,n,max(1,int(v*127))])),(t+d*.98,bytes([0x80|ch,n,0]))]
        ev.sort(key=lambda e:e[0]); o=b''; last=0
        for t,e in ev: t=max(0,round(t*480)); o+=vl(t-last)+e; last=t
        tr.append(o)
    with open(fn,'wb') as f:
        f.write(b'MThd'+struct.pack('>IHHH',6,1,len(tr),480))
        for t in tr: t+=b'\0\xff\x2f\0'; f.write(b'MTrk'+struct.pack('>I',len(t))+t)

def load(fn):
    import numpy as np
    try:
        import soundfile; x,r=soundfile.read(fn,always_2d=True); return x.astype('f8'),r
    except ImportError:
        from scipy.io import wavfile; r,x=wavfile.read(fn); x=x.astype('f8')/(1 if x.dtype.kind=='f' else 2**(8*x.dtype.itemsize-1)); return (x if x.ndim==2 else x[:,None]),r
def lufs(x,r):
    "integrated loudness, ITU-R BS.1770 with both gates"
    import numpy as np; from scipy.signal import lfilter
    def bq(f,g,q,shelf):
        w=2*np.pi*f/r; c,s=np.cos(w),np.sin(w); A=10**(g/40); al=s/2/q
        if shelf: b=[A*((A+1)+(A-1)*c+2*A**.5*al),-2*A*((A-1)+(A+1)*c),A*((A+1)+(A-1)*c-2*A**.5*al)]; a=[(A+1)-(A-1)*c+2*A**.5*al,2*((A-1)-(A+1)*c),(A+1)-(A-1)*c-2*A**.5*al]
        else: b=[(1+c)/2,-(1+c),(1+c)/2]; a=[1+al,-2*c,1-al]
        return np.array(b)/a[0],np.array(a)/a[0]
    y=lfilter(*bq(1681.97,4.0,.7072,1),x,axis=0); y=lfilter(*bq(38.135,0,.5003,0),y,axis=0)
    h=int(.1*r); e=np.add.reduceat((y**2).sum(1),range(0,len(y)-h+1,h))/h; e=np.convolve(e,np.ones(4)/4,'valid'); l=lambda e:-.691+10*np.log10(e.mean()+1e-20)
    g=e[-.691+10*np.log10(e+1e-20)>-70]; g=g if len(g) else e; g=g[10*np.log10(g+1e-20)-.691>l(g)-10]; return l(g)
def mix(fn):
    import numpy as np; from scipy.signal import stft
    x,r=load(fn); m=x.mean(1); bpm=float(arg('--bpm','172')); step=60/bpm/(2 if bpm>120 else 4)
    pk=np.abs(x).max(); rms=np.sqrt((x**2).mean()); print(f'{fn}: {len(x)/r:.3f} s, {x.shape[1]} ch, {r} Hz')
    print(f'loudness {lufs(x,r):.1f} LUFS, peak {20*np.log10(pk+1e-9):.1f} dBFS, crest {20*np.log10(pk/(rms+1e-9)):.1f} dB, clipped samples {(np.abs(x)>=.999).sum()}, stereo width {np.sqrt((np.diff(x,axis=1)**2).mean())/2/(rms+1e-9) if x.shape[1]>1 else 0:.2f}')
    f,t,Z=stft(m,r,nperseg=1024,noverlap=1024-128); M=np.abs(Z); D=np.maximum(0,np.diff(np.log1p(1000*M),axis=1)).sum(0)
    w=int(.05*r/128); th=np.convolve(D,np.ones(8*w)/(8*w),'same')*1.6
    on=[i for i in range(w,len(D)-w) if D[i]==D[i-w:i+w+1].max() and D[i]>th[i]]; T=(np.array(on)+1)*128/r
    if len(T):
        ph=np.angle(np.exp(2j*np.pi*T/step).mean())/2/np.pi*step; e=(T-ph+step/2)%step-step/2
        print(f'onsets {len(T)}, on the {step*1000:.1f} ms grid: offset {ph*1000:+.1f} ms, spread {e.std()*1000:.1f} ms, within 20 ms {100*(abs(e)<.02).mean():.0f} %')
        s2=np.median([ (np.abs(np.exp(2j*np.pi*T/(60/b/(2 if b>120 else 4))).mean())) for b in [bpm]]); print(f'grid strength {s2:.2f} (1 is exact, 0 is no pulse at this tempo)')
    f,t,Z=stft(m,r,nperseg=16384,noverlap=8192); P=(np.abs(Z)**2).mean(1); ch=np.zeros(12)
    for i in np.where((f>110)&(f<2000))[0]: ch[int(round(12*np.log2(f[i]/440)+69))%12]+=P[i]**.5
    MA=[6.35,2.23,3.48,2.33,4.38,4.09,2.52,5.19,2.39,3.66,2.29,2.88]; MI=[6.33,2.68,3.52,5.38,2.6,3.53,2.54,4.75,3.98,2.69,3.34,3.17]
    k=sorted(((np.corrcoef(np.roll(p,i),ch)[0,1],NN[i]+n) for p,n in((MA,''),(MI,'m')) for i in range(12)),reverse=True)[:4]; print('key',', '.join(f'{n} {c:.2f}' for c,n in k))
    tot=P.sum(); print('balance dB',' '.join(f'{a}-{b}:{10*np.log10(P[(f>=a)&(f<b)].sum()/tot+1e-12):.1f}' for a,b in((20,60),(60,120),(120,250),(250,500),(500,1000),(1000,2000),(2000,4000),(4000,8000),(8000,16000))))
    if arg('--png'):
        import matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
        fg,a=plt.subplots(3,1,figsize=(16,10)); a[0].plot(np.arange(len(m))[::50]/r,m[::50],lw=.3); a[0].set_title(fn,loc='left'); a[1].specgram(m,2048,r,noverlap=1024,vmin=-140); a[1].set_yscale('symlog',linthresh=200); a[1].set_ylim(30,16000)
        a[2].semilogx(f[1:],10*np.log10(P[1:]+1e-15)); a[2].set_xlim(30,16000); a[2].grid(alpha=.3); plt.tight_layout(); plt.savefig(arg('--png'),dpi=70); print(arg('--png'))
if __name__=='__main__': (score if sys.argv[1].endswith('.json') else mix)(sys.argv[1])
