// Arc gun: a beam that takes hold of what you point at. Held on one target it steps up twice, the closer your aim the sooner. Runs hot
MOD('arc',{
  // lock, keep: how far off the aim (radians) it takes hold and lets go. hold: how much further than range it stretches. step: seconds to the next stage. heat: seconds until too hot, vent: until it works again
  wp:{arc:{dmg:4.8,rate:10,range:36,bot:32,lock:.07,keep:.17,hold:1.3,step:1.25,mul:[1,1.9,3,4.2],heat:4.6,vent:2.4,n:'Arc gun'}},
  cards:{arc:{t:'gun',n:'Arc gun',d:'A beam that grabs a target and burns hotter the longer you hold on',i:'emp'},
    fork:{t:'wa',q:'arc',mt:1,n:'Forked',d:'The beam splits off to two more targets close by',i:'emp'},
    melt:{t:'wa',q:'arc',mt:1,n:'Meltdown',d:'Overheating blows up what you hold and all around it',i:'nova'},
    siphon:{t:'wa',q:'arc',n:'Siphon',d:'Holding a target charges your other weapon: up to 70% more damage',i:'heart'},
    lockdn:{t:'wa',q:'arc',n:'Lockdown',d:'The last stage kills its engine for 2 s',i:'mines'},
    aircool:{t:'wa',q:'arc',n:'Air-cooled',d:'Going fast or flying, it hardly gets hot',i:'jet'},
    whiteh:{t:'wa',q:'arc',n:'White heat',d:'While you stand still: a fourth stage that sets things on fire',i:'flame'}},
  sim(X){const {S,P,PL,GUN,DT,ev,ENEMY,foesNear,area,deal,each,airOf,spotOf,open,land1,fireRay,gunStats,gunOf,rideOf,R}=X;
    // k,o: what it holds. e: where a loose beam ends. on: when it last fired. r: 0 to 3, whole numbers are stages. h: heat. oh: too hot. off: how far the aim is from the target, 0 to 1. far: 1 at the end of its reach
    const A=S.arc=PL.map(()=>({k:'',o:null,e:null,on:-9,hit:-9,r:0,h:0,oh:0,rest:0,off:0,far:0,f:[],si:0,siT:0})),st=S.arcSt=a=>Math.min(3,a.r|0),still=i=>{const v=rideOf(i);return v?v.speed<5:Math.hypot(P.vel.x,P.vel.z)<2},
      up=v=>v?V(v.pos.x,v.pos.y+v.d.half[1]+.5,v.pos.z):V(P.pos.x,P.pos.y+1.3,P.pos.z),same=(a,k,o)=>a.k===k&&a.o===o,
      tall=(k,o,s)=>V(s.x,s.y+(k==='e'&&!ENEMY[o.type].air?ENEMY[o.type].h*.5-1:0),s.z);
    // what the aim would take hold of. o, d: the aim, m: where the beam starts
    const find=S.arcFind=(i,s,o,d,m,a)=>{let q=null,B=9,near=null,nb=s.lock*1.5;const e=i===S.me?S.ease||1:1;foesNear(i,m.x,m.z,s.range*1.6,(k,b,x,z,r)=>{if(k==='c')return;const D=Math.hypot(wr(x-m.x),wr(z-m.z)),held=same(a,k,b)&&S.t-a.hit<.6;if(D-r>s.range*1.6)return;const p=spotOf([k,b]);if(!p)return;const c=tall(k,b,p),X=wr(c.x-o.x),Y=c.y-o.y,Z=wr(c.z-o.z),l=X*d.x+Y*d.y+Z*d.z;if(l<1)return;
        const px=X-d.x*l,py=Y-d.y*l,pz=Z-d.z*l,hh=(k==='e'?ENEMY[b.type].h*.5:.6)+.7,u=Math.max(0,Math.hypot(px,pz)-r),w=Math.max(0,Math.abs(py)-hh),off=Math.hypot(u,w)/l,far=(Math.hypot(D,c.y-m.y)-r)/s.range,cone=(held?s.keep:s.lock)*e;if(off>cone)return;
        if(far>(held?s.hold:1)){if(off<nb&&!held&&open(m.x,m.y,m.z,c,1)){nb=off;near={k,o:b,p:c,D:far*s.range}}return}
        const sc=off-(held?s.lock*e:0)+far*.02;if(sc<B&&open(m.x,m.y,m.z,c,1)){B=sc;q={k,o:b,p:c,off:off/(s.keep*e),far:held?Math.max(0,(far-1)/(s.hold-1)):0}}});return q||(near?{...near,no:1}:null)};
    // one beat of the beam on q. gain: how well it is held
    const burn=(i,s,q,o,d,dmg,gain)=>{const a=A[i];if(!same(a,q.k,q.o)){if(a.o!=null&&spotOf([a.k,a.o]))a.r=Math.max(0,a.r-1);a.k=q.k;a.o=q.o}
      const was=st(a);a.on=a.hit=S.t;a.e=null;a.off=q.off;a.far=q.far;{const w=s.white&&still(i),c=w?3.6:2.6;if(a.r>c)a.r=c;a.r=Math.min(c,a.r+gain/s.rate/s.step*(w?1.8:1))}if(st(a)>was)ev('arcup',{p:q.p,i,n:st(a)});const D=dmg*s.mul[st(a)];land1(i,s,q.k,q.o,q.p,D,d,st(a)>2);a.p=q.p;a.f.length=0;
      if(s.fork){const L=[];foesNear(i,q.p.x,q.p.z,s.fork,(k,b,x,z,r)=>{if(k==='c'||b===q.o&&k===q.k)return;const l=Math.hypot(wr(x-q.p.x),wr(z-q.p.z))-r;if(l<s.fork)L.push([l,k,b])});L.sort((x,y)=>x[0]-y[0]);for(const [,k,b] of L){if(a.f.length>1)break;const c=spotOf([k,b]);if(!c||Math.abs(c.y-q.p.y)>s.fork||!open(q.p.x,q.p.y+.8,q.p.z,c,1))continue;a.f.push([k,b]);land1(i,s,k,b,V(c.x,c.y,c.z),D*.8,d)}}
      if(s.siph){a.si=Math.min(1,a.si+gain/s.rate/3);a.siT=S.t+8}};
    const warm=(i,s,n)=>{const a=A[i],v=rideOf(i);if(s.cold)n*=airOf(i)?.15:1-.8*clamp(((v?v.speed:0)-6)/18,0,1);a.h+=n/s.heat;if(a.h>=1){a.h=1;a.oh=1;a.r=0;if(s.melt&&a.o!=null&&a.p){ev('boom',{p:a.p,r:8});area(i,a.p,10,s.dmg*46);each(i,'burst',s,a.p,10)}ev('arcout',{p:{...(rideOf(i)?.pos||P.pos)},i})}};
    const s0=W=>W.melt;
    GUN.arc={
      trig:(s,g,held)=>held&&!A[S.me].oh,
      fire({i,s,o,d,v}){P.recoil=0;const a=A[i],m=up(v),q=find(i,s,o,d,m,a);if(q&&!q.no){burn(i,s,q,o,d,s.dmg,q.off<.12?1.5:1-.5*q.off);warm(i,s,1/s.rate);return}
        const L=fireRay(o,d,s.range+Math.max(0,(m.x-o.x)*d.x+(m.y-o.y)*d.y+(m.z-o.z)*d.z),s.dmg,0,'gun',[],s);a.k='';a.o=null;a.e=L[0][1];a.on=S.t;a.off=a.far=0;warm(i,s,.5/s.rate)},
      aid:()=>null,
      // bots hold less well, and let it cool in time
      bot({i,p,v,W,T,s,D,d}){const a=A[i],sr=Math.min(W.rate,6),m=up(v);if(a.oh||a.rest)return;let q=null;if(a.o!=null&&S.t-a.hit<.6){const c=spotOf([a.k,a.o]);if(c&&Math.hypot(wr(c.x-m.x),c.y-m.y,wr(c.z-m.z))-c.r<W.range*W.hold&&open(m.x,m.y,m.z,c,1))q={k:a.k,o:a.o,p:tall(a.k,a.o,c)}}
        if(!q)q={k:T[0],o:T[1],p:tall(T[0],T[1],s)};q.off=.3;q.far=0;const n=W.rate/sr;if(X.rand()<.12){a.on=S.t;warm(i,W,n/W.rate);return}
        burn(i,W,q,m,D,W.dmg*n,n);if(W.white&&a.r>.2&&v.ground&&!v.remote){const u=v.body.linvel();v.body.setLinvel(V(u.x*.7,u.y,u.z*.7),true)}warm(i,W,n/W.rate);if(a.h>.9&&!a.oh&&!s0(W)||W.siph&&a.si>=1&&X.gunsOf(i).length>1)a.rest=1}};
    // a hot arc gun is no use to a bot: it takes its other weapon
    X.AUG.arc={stat(i,s){const a=A[i];if(s.k==='arc'){if(PL[i].bot&&(a.oh||a.rest))s.bot=1}else if(a.si&&S.t<a.siT)s.dmg*=1+.7*a.si}};
    Object.assign(X.AUG,{fork:{stat(i,s){s.fork=16}},melt:{stat(i,s){s.melt=1;s.vent*=.6}},siphon:{stat(i,s){s.siph=1}},lockdn:{stat(i,s){s.lockd=1}},aircool:{stat(i,s){s.cold=1}},whiteh:{stat(i,s){s.white=1}}});
    const id=(k,o)=>k==='p'?o:o.id;
    return {step(){const W=WP.arc;for(const p of PL){const a=A[p.i],wa=S.waOf(p.i,'arc');
          // the page that drives the target stops its engine
          if(wa==='lockdn'&&S.t-a.on<.3&&st(a)>1){const o=a.o;if(a.k==='v'&&!o.remote&&!X.guarded(o)&&S.t>(o.lkT||0)){o.lkT=S.t+7;o.empT=S.t+2;ev('arclock',{p:{...o.pos},i:p.i})}else if(a.k==='e'&&S.auth&&ENEMY[o.type].spd)o.shock=S.t+.3}
          if(a.si&&S.t>a.siT)a.si=0;if(!(p.i===S.me||S.auth&&p.bot))continue;const idle=S.t-a.on;if(idle>.2){a.h=Math.max(0,a.h-DT/(wa==='melt'?W.vent*.6:W.vent)*(1+.2*R(p.i,'cd'))*(a.oh?1:idle>.5?1.25:.4));if(!a.h&&a.oh){a.oh=0;if(p.i===S.me)ev('arcok',{p:{...P.pos}})}if(a.h<.3&&!(wa==='siphon'&&a.si>=1))a.rest=0}
          if(S.t-a.hit>.45){a.r=Math.max(0,a.r-DT*1.1);if(!a.r){a.k='';a.o=null}}}
        // what the picture shows before you fire
        const a=A[S.me];if((S.arcT=(S.arcT||0)-DT)<=0){S.arcT=.06;const v=P.vehicle;S.arcQ=null;if(P.alive&&!P.out&&gunOf(S.me)==='arc'&&(!v||S.aim&&!v.d.jet)){const s=gunStats(),[o,d]=X.muzzle(s);S.arcQ=find(S.me,s,o,d,up(v),a)}}},
      // every beam this page runs: seat, kind, id, stage, or the end of a loose one
      out(){const L=[];for(const p of PL){const a=A[p.i];if((p.i===S.me||S.auth&&p.bot)&&S.t-a.on<.25&&L.length<9)L.push(a.o!=null?[p.i,a.k,id(a.k,a.o),st(a),...(L.length<3?a.f.flatMap(([k,o])=>[k,id(k,o)]):[])]:a.e?[p.i,'',Math.round(a.e.x),Math.round(a.e.y),Math.round(a.e.z)]:[p.i,'',0,-99,0])}return L.length?L:null},
      in(seat,L){if(!Array.isArray(L))return;const who=(k,o)=>k==='p'?o:k==='e'?S.enemies.find(e=>e.id===o):S.vehicles.find(v=>v.id===o);for(const [i,k,o,n,z,...F] of L){const a=A[i];if(!a||i===S.me||i!==seat&&!PL[i].bot)continue;if(k){const b=who(k,o),Q=z==null?[]:[z,...F];if(b==null)continue;a.f=[];for(let j=0;j<Q.length;j+=2){const c=who(Q[j],Q[j+1]);if(c!=null)a.f.push([Q[j],c])}if(n>st(a)&&S.t-a.on<1)ev('arcup',{p:spotOf([k,b])||V(0,-99,0),i,n});a.k=k;a.o=b;a.r=n+.5;a.e=null}else{if(n<-90)continue;a.k='';a.o=null;a.r=0;a.e=V(o,n,z)}a.on=S.t}}}},
  view(Y){const {THREE,scene,cam,puff,blast,tone,noise,distVol,$,LOW}=Y,COL=[[.02,.38,1],[.25,.08,1],[1,.05,.42],[1,.3,.02]],HEX=['#7fd0ff','#a48bff','#ff9fe6','#ffb347'];
    // all beams of all players, their arcs and glows are one mesh: strips and squares that face the camera
    const SEG=LOW?10:16,MAX=9*(5*SEG*4+16)+8,pos=new Float32Array(MAX*3),uv=new Float32Array(MAX*2),col=new Float32Array(MAX*4),idx=[];for(let i=0;i<MAX;i+=4)idx.push(i,i+1,i+2,i+2,i+1,i+3);
    const g=new THREE.BufferGeometry(),at=(n,a,k)=>g.setAttribute(n,new THREE.BufferAttribute(a,k).setUsage(THREE.DynamicDrawUsage));at('position',pos,3);at('q',uv,2);at('c',col,4);g.setIndex(idx);
    const mesh=new THREE.Mesh(g,new THREE.ShaderMaterial({transparent:true,depthWrite:false,side:2,blending:THREE.CustomBlending,blendSrc:THREE.OneFactor,blendDst:THREE.OneMinusSrcAlphaFactor,vertexShader:'attribute vec2 q;attribute vec4 c;varying vec2 Q;varying vec4 K;void main(){Q=q;K=c;\n#include <begin_vertex>\n#include <project_vertex>\n}',fragmentShader:'varying vec2 Q;varying vec4 K;void main(){float r=length(Q),a=max(0.,1.-r);float w=smoothstep(.3,.75,a);a=min(1.,a*1.7)*K.a;gl_FragColor=vec4(mix(K.rgb,vec3(1.),w),1.);\n#include <colorspace_fragment>\ngl_FragColor=vec4(gl_FragColor.rgb*a,a*.85);}'}));mesh.frustumCulled=false;mesh.renderOrder=5;mesh.visible=false;scene.add(mesh);
    let n=0;const put=(x,y,z,u,v,c,a)=>{if(n>=MAX)return;pos[n*3]=x;pos[n*3+1]=y;pos[n*3+2]=z;uv[n*2]=u;uv[n*2+1]=v;col[n*4]=c[0];col[n*4+1]=c[1];col[n*4+2]=c[2];col[n*4+3]=a;n++},rt=new THREE.Vector3(),uu=new THREE.Vector3(),
      glow=(p,r,c,a)=>{for(const [x,y] of [[-1,-1],[1,-1],[-1,1],[1,1]])put(p.x+(rt.x*x+uu.x*y)*r,p.y+(rt.y*x+uu.y*y)*r,p.z+(rt.z*x+uu.z*y)*r,x,y,c,a)},
      strip=(L,w,c,a)=>{let b=null;for(let i=0;i<L.length;i++){const p=L[i],q=L[Math.min(i+1,L.length-1)],o=L[Math.max(0,i-1)],tx=q.x-o.x,ty=q.y-o.y,tz=q.z-o.z,ex=cam.position.x-p.x,ey=cam.position.y-p.y,ez=cam.position.z-p.z;let x=ty*ez-tz*ey,y=tz*ex-tx*ez,z=tx*ey-ty*ex;const l=Math.hypot(x,y,z)||1,k=w*(.35+Math.hypot(ex,ey,ez)*.03)/l;x*=k;y*=k;z*=k;if(b){put(b[0],b[1],b[2],-1,0,c,a);put(b[3],b[4],b[5],1,0,c,a);put(p.x-x,p.y-y,p.z-z,-1,0,c,a);put(p.x+x,p.y+y,p.z+z,1,0,c,a)}b=[p.x-x,p.y-y,p.z-z,p.x+x,p.y+y,p.z+z]}};
    const B=Array.from({length:8},()=>({z:0,j:[0,1,2].map(()=>Array.from({length:SEG+1},()=>[0,0]))}));
    // around the crosshair: left the stage, right the heat. And brackets on what it can take hold of
    const el=document.createElement('div');el.id='arch';el.style.cssText='position:absolute;left:50%;top:50%;width:92px;height:92px;margin:-46px;display:none;pointer-events:none';const arc=(a,b,r=38)=>{const p=t=>(46+Math.cos(t*Math.PI/180)*r).toFixed(1)+' '+(46+Math.sin(t*Math.PI/180)*r).toFixed(1);return'M'+p(a)+'A'+r+' '+r+' 0 0 1 '+p(b)};
    const seg=[[140,163],[168.5,191.5],[197,220]].map(([a,b])=>'<path d="'+arc(a,b)+'" stroke="#0007" stroke-width="8"/><path class="s" d="'+arc(a,b)+'" pathLength="1" stroke-width="5"/>').join('');
    el.innerHTML='<svg viewBox="0 0 92 92" fill="none">'+seg+'<path d="'+arc(-40,40)+'" stroke="#0007" stroke-width="8"/><path class="h" d="'+arc(-40,40)+'" pathLength="1" stroke-width="5"/></svg><b style="position:absolute;left:0;right:0;top:78px;text-align:center;font-size:13px;color:#ff6a5a;text-shadow:0 1px 3px #000"></b>';$('cross').after(el);const C1=document.createElement('b');C1.style.cssText='position:absolute;left:50%;top:50%;transform:translate(-50%,34px);font-size:13px;color:#7fd0ff;text-shadow:0 1px 3px #000;pointer-events:none';$('cross').after(C1);const S1=[...el.querySelectorAll('.s')],H1=el.querySelector('.h'),T1=el.querySelector('b');
    const lk=new THREE.Group(),lm=Y.solid({depthTest:false});for(let i=0;i<4;i++){const s=new THREE.Mesh(new THREE.RingGeometry(.92,1.08,8,1,i*Math.PI/2+.4,.78),lm);s.renderOrder=9;lk.add(s)}lk.visible=false;scene.add(lk);
    // one steady voice for the loudest beam: it climbs with the stage and with the heat
    let snd=null;const voice=(vol,r,h)=>{const A=Y.A;if(!A?.on)return;const c=A.c;if(!snd){if(!vol)return;const f=c.createBiquadFilter(),g=c.createGain(),s=c.createBufferSource(),nf=c.createBiquadFilter(),ng=c.createGain(),am=c.createGain(),lf=c.createOscillator(),lg=c.createGain();g.gain.value=0;f.type='lowpass';f.Q.value=5;s.buffer=A.nb;s.loop=true;nf.type='bandpass';nf.Q.value=1.5;ng.gain.value=.5;am.gain.value=.75;lf.type='square';lf.frequency.value=24;lg.gain.value=.25;lf.connect(lg).connect(am.gain);
        const o=[1,1.505,2.01].map((k,i)=>{const q=c.createOscillator(),w=c.createGain();q.type='sawtooth';w.gain.value=[.5,.3,.18][i];q.connect(w).connect(f);q.start();return[q.frequency,k]});f.connect(am);s.connect(nf).connect(ng).connect(am);am.connect(g).connect(A.out);s.start();lf.start();snd={g:g.gain,f:f.frequency,nf:nf.frequency,lf:lf.frequency,o}}
      const t=c.currentTime,F=78*2**(r*.42+h*h*.3);if(A.mute)vol=0;snd.g.setTargetAtTime(vol*.3,t,vol?.02:.05);if(!vol)return;for(const [f,k] of snd.o)f.setTargetAtTime(F*k,t,.05);snd.f.setTargetAtTime(500+r*600,t,.05);snd.nf.setTargetAtTime(1300+r*500,t,.05);snd.lf.setTargetAtTime(20+r*9,t,.05)};
    const hush=()=>{mesh.visible=lk.visible=false;el.style.display='none';voice(0,0,0)};let last=0;
    setInterval(()=>{if(performance.now()-last>250)hush()},300);
    return {remote:{arc(){}},
      draw(dt){last=performance.now();const S=Y.S,P=S.player,A=S.arc;n=0;let vol=0,vr=0,vh=0;cam.updateMatrixWorld();rt.setFromMatrixColumn(cam.matrixWorld,0);uu.setFromMatrixColumn(cam.matrixWorld,1);const c=cam.position,near=p=>V(c.x+wr(p.x-c.x),p.y,c.z+wr(p.z-c.z)),place=(k,o)=>{if(k==='v'){const p=o.rp||o.pos;return V(p.x,p.y+.2,p.z)}if(k==='p'){const p=S.endAt(['p',o]);return p&&V(p.x,p.y,p.z)}const E=ENEMY[o.type];return V(o.x,o.y+(E.air?0:E.h*.5),o.z)};
        for(const p of S.players){const i=p.i,a=A[i];if(S.t-a.on>(i===S.me||S.auth&&p.bot?.16:.4)||!a.e&&a.o==null)continue;const v=S.rideOf(i),me=i===S.me,b=B[i];let o=v?V((v.rp||v.pos).x,(v.rp||v.pos).y+v.d.half[1]+.45,(v.rp||v.pos).z):me?add(S.eye(),add(mul(S.look(P.yaw-1.2,0),.25),V(0,-.2,0))):p.av&&V(p.av.x,p.av.y+1.35,p.av.z);const E=a.o!=null?place(a.k,a.o):a.e;if(!o||!E)continue;o=near(o);const e=near(E),D=Math.hypot(o.x-c.x,o.z-c.z);if(D>260)continue;
          const n0=a.o!=null?Math.min(3,a.r|0):0,C=COL[n0],L=Math.hypot(e.x-o.x,e.y-o.y,e.z-o.z),dir=me?v&&S.aim?S.aim.d:S.look(P.yaw,P.pitch):null,loose=a.o==null;
          // the beam leaves along the aim and bends over to the target: the straighter it is, the better you hold it
          let m=V((o.x+e.x)/2,(o.y+e.y)/2,(o.z+e.z)/2);if(dir&&!loose){const q=V(o.x+dir.x*L*.55,o.y+dir.y*L*.55,o.z+dir.z*L*.55),t=me?.8:.5;m=V(lerp(m.x,q.x,t),lerp(m.y,q.y,t),lerp(m.z,q.z,t))}
          if((b.z-=dt)<0){b.z=.035;for(const s of b.j)for(let k=1;k<SEG;k++){s[k][0]=Math.random()*2-1;s[k][1]=Math.random()*2-1}}
          const weak=a.far>.5&&!loose?Math.random()<a.far*.55?.35:1:1,am=(loose?.12:.1+n0*.07)*(1+L*.02),pts=(s,w)=>{const R=[];for(let k=0;k<=SEG;k++){const t=k/SEG,u=1-t,f=Math.sin(t*Math.PI)*w,j=b.j[s][k];R.push(V(u*u*o.x+2*u*t*m.x+t*t*e.x+(rt.x*j[0]+uu.x*j[1])*f,u*u*o.y+2*u*t*m.y+t*t*e.y+(rt.y*j[0]+uu.y*j[1])*f,u*u*o.z+2*u*t*m.z+t*t*e.z+(rt.z*j[0]+uu.z*j[1])*f))}return R};
          strip(pts(0,am*.35),(.24+n0*.1)*(loose?.6:1),C,(loose?.7:1)*weak);strip(pts(1,am*2.4),.09,C,.85*weak);if(n0||loose)strip(pts(2,am*3.6),.075,C,.75*weak);
          const fl=.85+Math.random()*.3;glow(o,(.35+n0*.1)*fl,C,.8);glow(e,(loose?.4:1+n0*.4)*fl,C,.75);if(!loose)a.f.forEach(([k,b2],j)=>{const t=place(k,b2);if(!t)return;const q=near(t),R=[];for(let h=0;h<=SEG;h+=2){const u=h/SEG,f=Math.sin(u*Math.PI)*.5,z=b.j[j][h];R.push(V(lerp(e.x,q.x,u)+(rt.x*z[0]+uu.x*z[1])*f,lerp(e.y,q.y,u)+(rt.y*z[0]+uu.y*z[1])*f+Math.sin(u*Math.PI)*.8,lerp(e.z,q.z,u)+(rt.z*z[0]+uu.z*z[1])*f))}strip(R,.16+n0*.05,C,.9);glow(q,.6*fl,C,.8)});
          if(!loose&&Math.random()<dt*(10+n0*10)*(LOW?.5:1))puff(e,V((Math.random()-.5)*7,Math.random()*5,(Math.random()-.5)*7),n0>1?'#ffd0f2':HEX[n0],.16+n0*.04,.3,{grav:9,a:1});
          const vo=(me?1:.7)*distVol(o)*(loose?.45:1);if(vo>vol){vol=vo;vr=loose?0:Math.min(3.3,a.r);vh=me?a.h:0}}
        voice(vol,vr,vh);mesh.visible=n>0;if(n){g.setDrawRange(0,n/4*6);for(const k of ['position','q','c']){const q=g.attributes[k];q.clearUpdateRanges();q.addUpdateRange(0,n*q.itemSize);q.needsUpdate=true}}
        {const a=A[S.me],g=P.alive&&!P.out&&a.si>0&&S.gunOf(S.me)!=='arc'?'Charged +'+Math.round(a.si*70)+'%':'';if(C1.x!==g)C1.textContent=C1.x=g}
        const a=A[S.me],on=P.alive&&!P.out&&S.gunOf(S.me)==='arc'&&(!P.vehicle||!P.vehicle.d.jet)&&$('cross').style.display!=='none',q=on&&S.arcQ;el.style.display=on?'':'none';
        if(on){const st=a.r;S1.forEach((s,i)=>{const f=clamp(a.o!=null||st?i?st-i+1:Math.max(st,.02):0,0,1),k=i<Math.min(3,(st|0)+(a.o!=null?1:0));s.style.stroke=HEX[Math.min(3,st|0)];s.style.strokeDasharray=(k?1:i?f:0)+' 2';s.style.opacity=k?1:.55});
          const t=performance.now(),h=a.h;H1.style.stroke=a.oh?(t/110&1?'#ff4a3a':'#7a2a24'):h>.75?'#ff5a45':h>.45?'#ffb12e':'#fff';H1.style.strokeDasharray='0 '+(1-h)+' '+h+' 2';H1.style.opacity=h?1:0;const w=a.oh?'Overheated':q&&q.no?Math.round(q.D)+' m, too far':'';if(T1.x!==w){T1.textContent=T1.x=w;T1.style.color=a.oh?'#ff6a5a':'#c3cbd1'}}
        lk.visible=!!q&&!a.oh;if(lk.visible){const p=near(place(q.k,q.o)||q.p),D=Math.hypot(p.x-c.x,p.y-c.y,p.z-c.z),h=a.o===q.o&&a.k===q.k&&S.t-a.on<.2,R=(q.k==='e'?Math.max(ENEMY[q.o.type].r,ENEMY[q.o.type].h*.5):q.k==='v'?q.o.d.half[2]*.75:1)+D*.008;lk.position.set(p.x,p.y,p.z);lk.quaternion.copy(cam.quaternion);lk.rotateZ(h?performance.now()/(500-120*Math.min(2,a.r|0)):Math.PI/4);lk.scale.setScalar(R*(h?1:1.2));lm.color.set(q.no?0x9aa4ab:h?HEX[Math.min(3,a.r|0)]:0xffffff);lm.opacity=q.no?.5:.95}},
      ev(e,p,vol){const me=e.i===Y.S.me,v=me?1:vol*.6;if(e.k==='arcup'){if(v<.03)return;const q=V(cam.position.x+wr(p.x-cam.position.x),p.y,cam.position.z+wr(p.z-cam.position.z));blast(q,1.2+e.n*.6,[0,0xa48bff,0xff9fe6,0xffb347][e.n],.16);const f=[0,520,780,1040][e.n];tone(f,f*1.5,.14,.4*v,'triangle');tone(f*1.5,f*2,.2,.22*v,'triangle',.06);noise(.12,3000,900,.3*v);for(let i=0;i<6*e.n;i++)puff(q,V((Math.random()-.5)*14,Math.random()*8,(Math.random()-.5)*14),'#fff',.2,.35,{grav:12,a:1});if(me)Y.shake(.08*e.n)}
        if(e.k==='arcout'&&v>.03){noise(.9,2400,250,.55*v);tone(300,60,.5,.4*v,'sawtooth');for(let i=0;i<9;i++)puff(V(p.x,p.y+1.2,p.z),V((Math.random()-.5)*5,3+Math.random()*3,(Math.random()-.5)*5),'#dfe8ee',.7,.9,{a:.7})}
        if(e.k==='arclock'&&vol>.03){tone(700,90,.5,.5*vol,'sawtooth');noise(.3,5000,600,.3*vol)}
        if(e.k==='arcok'){tone(660,990,.1,.25,'triangle');tone(990,1320,.12,.2,'triangle',.07)}}}}
});
