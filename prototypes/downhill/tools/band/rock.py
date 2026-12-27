"""score.json -> one stereo mp3 a section, drums in front.   python rock.py score.json outdir [--wav] [--kbps 104] [--procs 2]
Players, amps and tools come from render.py; the kit (kit.py) and the mix are its own: close microphones clipped, rooms squashed, bass and band step back
under every kick and snare, and each section's drums are set against everything else in loudness units (KIT[..]['d'])."""
import os,sys,json,argparse,subprocess,tempfile,zlib,time
import numpy as np,soundfile as sf
from scipy.signal import resample_poly,butter,sosfilt,oaconvolve
from concurrent.futures import ProcessPoolExecutor
import instruments as I,render as R
from instruments import SR,bank,warp,SINC,W,PH
from render import eq,pan,comp,db,blocks,loudref,shave,sat,verb,tape,add,cosout,limit,tpeak,spk
TAIL=1.;GOAL=-10.2
P_='kick snare rim hatc hato ride crash tom perc bass gclean gdist glead trem organ piano trumpet tenor trombone gang clap'.split()
# one kit a song. snare: (bank, dB, half steps). d: drums against the rest in LU, chorus and verse. room, smash: how much of each
KIT={
 'skate':dict(kick=[('kkick',0,1)],snare=[('ksn1',0,1),('kst12',-5,0)],ring='ksn1',tom=0,room=.8,smash=.55,d=(.1,1.3),click=12,body=3,lead=1.5),
 'surf':dict(kick=[('kkick',0,0)],snare=[('kmp14',0,1),('ksn2',-5,0)],ring='ksn2',tom=1.5,room=.95,smash=.35,d=(-.4,.7),click=6,body=3,spring=.16,lead=3),
 'dirt':dict(kick=[('kkick',0,-1.)],snare=[('ksn2',0,-1),('kal14x',-4,-1)],ring='ksn2',tom=-2,room=1.1,smash=.75,d=(.3,1.),click=15,body=5,lead=0),
 'ice':dict(kick=[('kkick',0,0)],snare=[('kst12',0,1.5),('ksn1',-6,2)],ring='ksn1',tom=0,room=1.05,smash=.5,d=(.1,1.2),click=10,body=1,lead=1.5),
 'snow':dict(kick=[('kkick',0,.5)],snare=[('ksn1',0,0),('kal14x',-4,1)],ring='ksn1',tom=.5,room=.7,smash=.45,d=(-.2,1.),click=11,body=3,lead=1.5)}
LEV=dict(bass=-17,gclean=-19,gdist=-14.5,glead=-15,trem=-15,organ=-23,piano=-25,trumpet=-20,tenor=-21.5,trombone=-21,gang=-18,clap=-22)
SONG={'dirt':dict(gdist=-13,bass=-16.5,trombone=-19,tenor=-19.5),'ice':dict(organ=-18.5,piano=-22,gang=-16.5,gdist=-17,clap=-19),'surf':dict(gclean=-17.5,organ=-22,gdist=-19),'skate':dict(gclean=-17)}
PAN=dict(gclean=-.4,organ=.35,piano=.25,trumpet=.12,tenor=-.42,trombone=.45,trem=0,glead=0)
VG=lambda v,r:db((min(v,1)-1)*r)

def drums(P,n,rng,K):
    """-> stereo buses kick snare tom cym crash clap and the rooms rk rs rt rc"""
    O={k:np.zeros((n,2),np.float32) for k in'kick snare tom cym crash rk rs rt rc'.split()}
    def put(bus,name,t,v,g=0.,tune=0,cut=None,cf=.02,r=20,room=None,lay=None,p=None):
        b=bank(name);j=b.pick('hit',None,v if lay is None else lay,rng);q=[(bus,b,1.)]
        if room and os.path.exists(I.CACHE+name+'r.npz'):q.append((room,bank(name+'r'),1.))
        for u,c,h in q:
            x=np.asarray(c.raw(j));pre=int(c.pre[j])
            if tune:
                f=2**(tune/12);m=int(len(x)/f);pos=np.arange(m)*f;x=np.stack([warp(x[:,z].copy(),pos,SINC,W,PH) for z in(0,1)],1);pre=int(pre/f)
            if cut is not None:
                k=pre+int(cut*SR)
                if k<len(x):x=x[:k+int(cf*SR)].copy();w=min(len(x),int(cf*SR));x[-w:]*=np.linspace(1,0,w)[:,None]**1.5
            if p is not None:x=pan(x.mean(1),p)
            add(O[u],x,t*SR-pre,VG(v,r)*db(g)*h)
    for t,d,m,v,a in P['kick']:
        for b,g,tn in K['kick']:put('kick',b,t,v,g,tn,r=12,room='rk')
    def snare(t,v):
        for i,(b,g,tn) in enumerate(K['snare']):put('snare',b,t,v,g,tn,r=26 if v<.5 else 14,room='rs')
        if not any(b==K['ring'] for b,_,_ in K['snare']):put('rs',K['ring']+'r',t,v,0,0,r=20)
    for t,d,m,v,a in P['snare']:
        if a in('line','lineflam'):              # five drummers in a row
            for i,p in enumerate((-.8,-.4,0,.4,.8)):
                dt=rng.normal(0,.0035)
                if a=='lineflam':put('snare','kst12',max(0,t+dt-.024),v*.6,-9,1+.12*i,r=20,p=p)
                put('snare','kst12',max(0,t+dt),v,-7,1+.12*i,r=16,room='rs',p=p)
            put('rs','ksn1r',t,v,0,3,r=16);continue
        if a=='flam' and t>.03:snare(t-.026,v*.6)
        snare(t,v)
    for t,d,m,v,a in P['rim']:put('snare','krim',t,v,1.5,0,r=18,room='rs')
    H=sorted([(x,'c') for x in P['hatc']]+[(x,'o') for x in P['hato']],key=lambda x:x[0][0])
    for i,((t,d,m,v,a),k) in enumerate(H):
        nx=H[i+1][0][0] if i+1<len(H) else t+9;c=max(.05,nx-t)
        if k=='o':put('cym','khhh' if a=='half' else 'khho',t,v,-7.5,cut=min(c,.16) if a=='bark' else c,cf=.012,r=18,room='rc')
        else:put('cym','khht' if a=='tight' else 'khhc',t,v,-9.5,cut=c,r=20)
    for t,d,m,v,a in P['ride']:put('cym','kbell' if a=='acc' else 'kride',t,v,-7.5 if a=='acc' else -9,r=18)
    for t,d,m,v,a in P['crash']:
        rd=a=='ride';put('crash','kcr2' if m==1 else 'kcr1',t,v,-10 if rd else -5,cut=.09 if a=='choke' else None,cf=.07,r=18,room=None if rd else 'rc')
    for t,d,m,v,a in P['tom']:
        if a=='line':                            # the big drums of the line, on foot
            for i,p in enumerate((-.5,.5)):put('tom','ktom5',max(0,t+rng.normal(0,.004)),v,0,-5 if m==36 else -1+i*.5,r=16,room='rt',p=p)
            put('kick','kkick',t,v*.95,-3,-2,r=12);continue
        for s in((-.024,.6),(0,1)) if a=='flam' and t>.03 else ((0,1),):put('tom','ktom%d'%{50:1 if v>.6 else 2,47:3,43:5}.get(m,4),t+s[0],v*s[1],0,K['tom'],r=16,room='rt')
    return O
def clip4(x,c,k=.6):
    u=resample_poly(x,4,1,axis=0)/c;a=np.abs(u);return (resample_poly(np.where(a<k,u,np.sign(u)*(k+(1-k)*np.tanh((a-k)/(1-k)))),1,4,axis=0)[:len(x)]*c).astype(np.float32)
def under(P,n,at,rel,parts):
    "1 while a hit of these parts is sounding: used to push the others down"
    g=np.zeros(n);L=int((at+rel)*SR);e=np.ones(L);e[int(at*SR):]=.5+.5*np.cos(np.linspace(0,np.pi,L-int(at*SR)))
    for p,lo in parts:
        for x in P[p]:
            if x[3]>lo:
                a=int(x[0]*SR)-60
                if a>=0 and a+L<n:g[a:a+L]=np.maximum(g[a:a+L],e*min(1,x[3]))
    return R.uniform_filter1d(g,101)[:,None]
def kitmix(O,K,P,sec):
    n=len(O['kick']);sn=under(P,n,.03,.05,[('snare',.6)])
    k=clip4(eq(O['kick'],('hp',36,0,.8),('pk',64,K['body'],1.),('pk',280,-9,.7),('pk',3600,K['click'],.9),('hs',7000,K['click']*.35,.7)),.42)*1.25
    s=clip4(eq(O['snare'],('hp',130,0,.7),('pk',215,2,1.1),('pk',520,-4,1.),('pk',3600,5,.7),('hs',7500,4,.7)),.62)*1.55
    t=clip4(eq(O['tom'],('hp',50,0,.7),('pk',95,3,1.),('pk',420,-7,.8),('pk',3800,9,.7)),.5)*1.15
    c=eq(O['cym'],('hp',450,0,.7),('pk',3000,-2,.8),('hs',9000,2,.7))*(1-.45*sn)
    cr=comp(eq(O['crash'],('hp',320,0,.7),('pk',1100,-3,.8),('hs',8000,2,.7)),sec,-26,3,.003,.15,up=3)*(1-.5*sn)
    rm=eq(O['rs']*1.1+O['rk']*.55+O['rt']*1.0+O['rc']*.16,('hp',70,0,.7),('pk',420,-4,.8),('hs',7000,-2,.7));rm=comp(rm,sec,-32,6,.004,.09,up=13)*.42*K['room']
    dr=k+s+t+c*.8+cr*.75+rm
    if K.get('spring'):dr=dr+eq(verb(s,'spring'),('hp',350,0,.7))*K['spring']
    dr=comp(dr,sec,-14,2.5,.018,.1,up=2)+K['smash']*.7*comp(eq(dr,('hp',55,0,.7),('pk',500,-3,.7)),sec,-36,10,.0015,.13,up=17)
    return clip4(dr,.95,.55)

def trem(notes,n,rng,step):
    """surf lead: every note picked in sixteenths, down and up, into a clean amp that just gives, and a deep spring tank"""
    o=np.zeros(n,np.float32);b=bank('green');pm=None
    for t,d,m,v,a in notes:
        N=max(1,int(round(d/step+.2))) if a!='one' else 1;L0=d/N if a!='one' else d
        for i in range(N):
            ti=t+i*L0+rng.normal(0,.0022);k=int((L0+.05)*SR);tt=np.arange(k)/SR;bd=np.full(k,rng.normal(0,.02))
            if a=='gliss':x0=i/N;bd-=14*(x0+tt/d)**1.2
            elif a=='slide' and i<2:bd-=2*np.clip(1-(i*L0+tt)/.14,0,1)
            elif a=='dip':bd-=1.1*np.sin(np.clip((i*L0+tt)/d,0,1)*np.pi)**2          # the arm goes down and back
            elif N>7 or a=='one' and d>.4:bd+=.18*np.sin(2*np.pi*5.2*(i*L0+tt))
            vv=v*(1. if i==0 else .84 if i%2==0 else .7)*(1+rng.normal(0,.04))
            x,pre=I.tone(b,'sus',m,min(.97,vv),k,rng,bd)
            if i%2:x=eq(x,('hp',420,0,.6))
            add(o,cosout(x,pre+int((L0-.004)*SR),int(.02 if a=='one' else .008*SR) or 1),max(0,ti)*SR-pre,vv)
    x=eq(o,('hp',160,0,.7),('pk',500,-2,.8),('hs',2300,5,.7));u=resample_poly(x/max(loudref(x),1e-9),4,1);u=np.tanh(u*2.6+.1)-np.tanh(.1)
    return eq(spk(resample_poly(u,1,4)[:n].astype(np.float32),'twin'),('pk',2400,4,.8))
def clap(notes,n,rng):
    "a stand full of people"
    o=np.zeros((n,2),np.float32);b=bank('kclap')
    for t,d,m,v,a in notes:
        for i in range(14):x=np.asarray(b.raw(int(rng.integers(len(b.l)))))[:,0];add(o,pan(x*rng.uniform(.5,1),rng.uniform(-1,1)),max(0,t+rng.normal(0,.009))*SR,v)
    return o+eq(verb(o,'room'),('hp',300,0,.7))*.6
def bassy(st,ev,n,r):
    "a round bass and the same line played with a pick through a dirty amp"
    x=R.bass('jazz',ev,n,r('bass'));x=x/loudref(x);p=R.bass('pick',ev,n,r('bass'));p=p/loudref(p);g={'dirt':16,'skate':11}.get(st,6)
    y=eq(x*.6+p,('hp',380,0,.7),('pk',1200,3,.8));hi=eq(spk(resample_poly(np.tanh(resample_poly(y,4,1)*g),1,4)[:n].astype(np.float32),'bass'),('hp',480,0,.7),('pk',1500,3,.7),('hs',3000,2,.7))
    if st=='surf':return shave(eq(x*.6+p*.8,('hp',40,0,.7),('ls',110,5,.7),('pk',350,-3,.9),('pk',1500,3,.8)),9)
    return shave(eq(x,('hp',38,0,.7),('ls',110,8,.7),('pk',320,-4,.9),('hs',1300,-3,.7))+hi*{'dirt':.24,'skate':.2}.get(st,.14),9)
def sect(J):
    S,i,tmp=J;st=S['style'];sp=60/S['bpm'];b0=sum(s['bars']*4 for s in S['sections'][:i]);B=S['sections'][i]['bars']*4;sec=round(B*sp*SR);n=sec+int(TAIL*SR)+2000
    dk=('kick','snare','rim','hatc','hato','ride','crash','tom')
    P={k:sorted([(max(0,(e[0]-b0)*sp),e[1]*sp,e[2],e[3],e[4] or '') for e in S['parts'].get(k,[]) if b0-.09<=e[0]<b0+B-.09],key=lambda x:(x[0],x[2] or 0)) for k in P_}
    r=lambda s:np.random.default_rng([S['seed'],i,zlib.crc32(s.encode())]);grid=np.arange(0,B*sp+4,.45);rw=r('drift')
    for k in P_:
        if k in dk or not P[k]:continue             # the drummer brought his own time; the others wander a little round it
        w=np.convolve(rw.normal(0,1,len(grid)+4),np.ones(5)/5**.5,'valid')*(.002 if k=='bass' else .003);P[k]=[(max(0,e[0]+float(np.interp(e[0],grid,w))) if e[0]>.001 else e[0],*e[1:]) for e in P[k]]
    D={};K=KIT[st]
    if any(P[k] for k in dk):D['drums']=kitmix(drums(P,n,r('kit'),K),K,P,sec)
    if P['bass']:D['bass']=bassy(st,P['bass'],n,r)
    if P['gclean']:D['gclean']=shave(eq(R.clean_amp(R.gtr('green',P['gclean'],n,r('gclean'),n_long=st=='surf')),('hp',190,0,.7),('pk',2600,2,.8)),8)
    if P['gdist']:
        w=np.zeros((n,2),np.float32)
        for k,(b,hot,p,l,g) in enumerate((('green',1,-1,0.,1.),('black',1,1,.003,1.),('black',0,-.7,.005,.5),('green',0,.7,.002,.5))):
            x=R.dirt_amp(R.gtr(b,P['gdist'],n,r('g%d'%k),True,l),hot and st!='surf');w+=pan(x*g/max(loudref(x),1e-9),p)
        D['gdist']=shave(eq(w,('hp',80 if st=='dirt' else 105,0,.7),('ls',150,4 if st=='dirt' else 0,.7),('lp',9500,0,.6)),7)
    if P['organ']:
        x=I and R.keys('organ',P['organ'],n,r('organ'));D['organ']=eq(R.leslie(eq(x*(1.6 if st=='ice' else 1),('hp',200,0,.7),('hs',900,4,.7)),(6.4,5.6),r('les')),('pk',1500,3,.7),('lp',7000,0,.7))
    if P['piano']:D['piano']=eq(R.keys('piano',P['piano'],n,r('piano')),('hp',200,0,.7),('pk',2500,3,.8))
    for h in R.HORN:
        if P[h]:D[h]=shave(R.horn(h,P[h],n,r),8)
    if P['glead']:
        x=[R.lead_amp(R.leadg(b,P['glead'],n,r('ld'+b),l)) for b,l in(('green',0.),('black',.009))];x[1]*=I.rms(x[0])/max(I.rms(x[1]),1e-9);D['glead']=np.stack([x[0]+.25*x[1],x[0]*.45+.8*x[1]],1).astype(np.float32)
    if P['trem']:D['trem']=trem(P['trem'],n,r('trem'),sp/4)
    if P['gang']:D['gang']=R.gang(P['gang'],n,r('gang'))
    if P['clap']:D['clap']=clap(P['clap'],n,r('clap'))
    np.savez(f'{tmp}/{i}.npz',**D,duck=under(P,n,.045,.06,[('snare',.6),('tom',.8)]),kd=under(P,n,.05,.07,[('kick',.5)]));return i,dict(sec=sec,L={k:blocks(v) for k,v in D.items()})

def lu(b,f=.1):
    b=b[b>1e-9];return -99. if not len(b) else float(-.691+10*np.log10(b[b>=b.max()*f].mean()))
def mixs(J):
    S,i,tmp,g,sec=J;st=S['style'];K=KIT[st];Z=dict(np.load(f'{tmp}/{i}.npz'));duck=Z.pop('duck');kd=Z.pop('kd');D={k:v*g.get(k,1) for k,v in Z.items()};n=len(duck);q=S['sections'][i];nm=q['name'];z=lambda:np.zeros((n,2),np.float32);sp=60/S['bpm']
    dr=D.pop('drums',z());back=z();tune=z();who=q.get('tune','glead')          # who has the tune in this section: 'glead', 'horns', 'trem', 'organ'
    st2=lambda x:x if x.ndim>1 else np.stack([x,x],1)
    if 'bass' in D:back+=st2(D['bass'])*(1-.32*kd)
    if 'gdist' in D:back+=comp(D['gdist'],sec,-16,2,.02,.12,up=1)
    if 'gclean' in D:
        x=comp(D['gclean'],sec,-20,2.5,.006,.08,up=1.5);back+=pan(x,PAN['gclean'])+eq(verb(x,'room'),('hp',300,0,.7))[:,::-1]*.14+eq(verb(x,'spring'),('hp',350,0,.7))*(.32 if st=='surf' else .06)
    if 'piano' in D:x=comp(D['piano'],sec,-26,3,.004,.1,up=3);back+=pan(x,PAN['piano'])+verb(x,'room')*.16
    if 'organ' in D:x=D['organ'];m=x.mean(1);p=0 if who=='organ' else .35;y=pan(m,p)+(x-m[:,None])*.7;y=y+eq(verb(y,'plate' if st=='ice' else 'room'),('hp',300,0,.7))*(.2 if st=='ice' else .12);(tune if who=='organ' else back).__iadd__(y)
    h=z()
    for p in R.HORN:
        if p in D:h+=pan(sat(comp(D[p],sec,-20,2.5,.012,.12,up=1.5),1.6),PAN[p])
    if h.any():
        w=h;h=comp(h,sec,-20,3,.012,.13,up=2.5);h=eq(h,('pk',2700,2,.7),('hs',4500,3,.7))+eq(verb(w,'plate'),('hp',350,0,.7),('lp',8500,0,.7))*.1+eq(verb(w,'room'),('hp',250,0,.7))*.14;(tune if 'horns' in who else back).__iadd__(h)
    if 'glead' in D:
        x=comp(D['glead'],sec,-22,3.5,.006,.12,up=3);y=x+eq(verb(x,'plate'),('hp',400,0,.7),('lp',6000,0,.7))*.1+eq(tape(x,.115,.12,400,3200),('hp',400,0,.7))*.12;(tune if 'glead' in who else back).__iadd__(y)
    if 'trem' in D:
        x=comp(D['trem'],sec,-20,3,.006,.1,up=2);tune+=st2(x)*.95+eq(verb(x,'spring'),('hp',250,0,.7),('pk',1800,3,.8))*.5+eq(tape(st2(x),.14,.1,300,3000),('hp',400,0,.7))*.15
    ex=z()
    if 'gang' in D:ex+=D['gang']
    if 'clap' in D:ex+=D['clap']
    # the tune sits over the band, a little dip in the middle makes its place; then all of it against the drums
    bb=blocks(back);tb=blocks(tune);ld=K['lead']+q.get('lead',0)
    if tb.max()>1e-7 and bb.max()>1e-7:
        on=tb>tb.max()*.08;tune=tune*db(float(np.clip(ld-10*np.log10(tb[on].mean()/max(bb[on].mean(),1e-9)),-12,12)))
        e=R.uniform_filter1d((R.uniform_filter1d(np.abs(tune).max(1),int(.05*SR))>db(-34)).astype(float),int(.12*SR))[:,None];back=back-e*(back-eq(back,('pk',2100,-4,.55)))
    rest=back+tune+ex*.9;hard='chorus' in nm or nm in('intro','last','solo') or q.get('hard',0);a,b=lu(blocks(dr[:sec]),.02),lu(blocks(rest[:sec]),.05);want=K['d'][0 if hard else 1]+q.get('d',0)
    f=1.
    if a>-60 and b>-60:f=db(float(np.clip(a-want-b,-14,14)))
    rest=rest*f;x=dr+rest*(1-.24*duck)-eq(rest,('hp',1500,0,.6))*.5*duck          # and steps back for 45 ms under every backbeat, most where the crack is
    x=eq(x,('hp',30,0,.7),('pk',230,-1.5,.7),('hs',4200,2.5,.6))*db(q.get('lv',0 if hard else -1))
    np.save(f'{tmp}/m{i}.npy',x.astype(np.float32));np.savez(f'{tmp}/s{i}.npz',drums=dr.astype(np.float16),rest=rest.astype(np.float16))
    return blocks(x),(a-b-20*np.log10(f)) if f!=1. else None
def lim(J):
    tmp,i,G,bef=J;x=np.load(f'{tmp}/m{i}.npy')*G;x=clip4(x,db(-1.),.72);m=tpeak(x);T=int(TAIL*SR)+2000
    if bef:m[:T]+=np.max([tpeak(np.load(f'{tmp}/m{q}.npy')[-T:]*G)*.8 for q in bef],0)           # what still rings from the section before
    y,r,_=limit(x,db(-1.6),m,rel=.04);np.save(f'{tmp}/f{i}.npy',y);return blocks(y),r,float(tpeak(y).max())
def main():
    a=argparse.ArgumentParser();a.add_argument('score');a.add_argument('out');a.add_argument('--wav',action='store_true');a.add_argument('--kbps',type=float,default=104);a.add_argument('--procs',type=int,default=2);a.add_argument('--parts',help='folder for the drums and the rest before the limiter, for check.py');a.add_argument('--only',default='');a=a.parse_args();t0=time.time()
    S=json.load(open(a.score));st=S['style'];song=os.path.splitext(os.path.basename(a.score))[0];os.makedirs(a.out,exist_ok=True);N=len(S['sections']);nms=[s['name'] for s in S['sections']];idx=[i for i in range(N) if not a.only or nms[i] in a.only.split(',')]
    with tempfile.TemporaryDirectory() as tmp,ProcessPoolExecutor(a.procs) as ex:
        M=dict(ex.map(sect,[(S,i,tmp) for i in idx]));g={}
        for k in {k for m in M.values() for k in m['L']}:
            if k!='drums':g[k]=db({**LEV,**SONG.get(st,{})}[k]-lu(np.concatenate([m['L'][k] for m in M.values() if k in m['L']])))
        U=list(ex.map(mixs,[(S,i,tmp,g,M[i]['sec']) for i in idx]));od=[nms.index(x) for x in S['order']];bef={i:sorted({p for p,q in zip(od,od[1:]) if q==i and p in idx}) for i in idx}
        full=lambda b:(lambda b:float(-.691+10*np.log10(b[b>b.mean()*.1].mean())))(np.concatenate(b));G=db(GOAL-full([u[0] for u in U]))
        for _ in range(6):
            r=list(ex.map(lim,[(tmp,i,G,bef[i]) for i in idx]));l=full([x[0] for x in r])
            if abs(l-GOAL)<.1:break
            G*=db((GOAL-l)*1.3)
        man=json.load(open(a.out+'/manifest.json')) if os.path.exists(a.out+'/manifest.json') else {'styles':{}};man['rate']=SR;mm=man['styles'][song]={k:S[k] for k in('bpm','order','sport') if k in S};size=0
        for q,i in enumerate(idx):
            x=np.load(f'{tmp}/f{i}.npy');nm=nms[i];sec=M[i]['sec'];x=x[:sec+int(TAIL*SR)].copy();e=int(.6*SR);x[-e:]*=(.5+.5*np.cos(np.linspace(0,np.pi,e)))[:,None];x[:24]*=np.linspace(0,1,24)[:,None]
            f=f'{song}-{nm}';w=f'{tmp}/{f}.wav';sf.write(w,x,SR,subtype='FLOAT');mm[nm]={'len':sec,'key':S['sections'][i].get('key',0),'all':{'f':f+'.mp3','n':len(x)}}
            subprocess.run(['ffmpeg','-v','error','-y','-i',w,'-c:a','libmp3lame','-abr','1','-b:a',f'{a.kbps:.0f}k','-joint_stereo','1','-compression_level','0',f'{a.out}/{f}.mp3'],check=True);size+=os.path.getsize(f'{a.out}/{f}.mp3')
            if a.wav:sf.write(f'{a.out}/{f}.wav',x,SR,subtype='PCM_24')
            if a.parts:os.makedirs(a.parts,exist_ok=True);os.replace(f'{tmp}/s{i}.npz',f'{a.parts}/{song}-{nm}.npz')
            print('%-10s limiter %5.1f dB  drums-rest %s'%(nm,20*np.log10(max(1e-9,db(r[q][1]))),U[q][1]))
        json.dump(man,open(a.out+'/manifest.json','w'),separators=(',',':'))
    print(f'{song}: {l:.1f} LUFS, true peak {20*np.log10(max(x[2] for x in r)):.1f} dB, {size/1e6:.2f} MB, {time.time()-t0:.0f} s')
if __name__=='__main__':main()
