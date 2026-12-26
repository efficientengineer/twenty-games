// Saw disc. Hold shows the way, let go throws: it runs along the ground, cuts through what it meets, bounces off walls, and flies home to wherever you are by then.
// A press while it is out calls it back. Let go just as it lands in your hand and the next throw is hot.
MOD('disc',{
  wp:{disc:{dmg:44,rate:2,range:80,sp:0,bot:42,n:'Saw disc',spd:66,bn:3,keep:.85,hot:1.25,hotT:.35,re:.45,fatW:1.1,pull:8,min:20}},
  cards:{disc:{t:'gun',n:'Saw disc',d:'Cuts through all, bounces, comes back to you',i:'disc'}},
  sim(X){const {S,P,PL,GUN,WP,RAPIER,world,map,ENEMY,DT,rand,ev,foes,foesNear,spotOf,open,land1,rideOf,gunStats,gunOf,groundAt,rayGround,trainRay,pCross,pMap,pVec,strikeAt,G,SOLID}=X,W=WP.disc,H=.65,
    D=S.discs=[],st=S.discMe={h:0,lt:-9,dn:0,tap:0,q:0,cd:0,hotT:0,wait:0,hot:0},
    home=i=>{const v=rideOf(i);if(v)return v.alive===false?null:V(v.pos.x,v.pos.y+v.d.half[1]*.6,v.pos.z);if(i===S.me)return P.alive&&!P.out?V(P.pos.x,P.pos.y+1.1,P.pos.z):null;const a=PL[i].av;return a?.on?V(a.x,a.y+1.1,a.z):null},
    flat=d=>{const l=Math.hypot(d.x,d.z);return l>.05?V(d.x/l,0,d.z/l):null},
    bounce=(q,n)=>{if(q.sk)n=flat(n)||n;const k=dot(q.d,n);if(k<0)q.d=norm(sub(q.d,mul(n,2*k)));q.n++;return'b'};
  // one step of the way out. Used for the flight and for the preview. 'b': bounced, 's': came down on the ground
  const fly=(q,dt)=>{const left=q.max-q.path,L=q.sp*clamp(left/14,.3,1)*dt,p0=q.p,d=q.d;q.path+=L;q.t+=dt;
    const w=world.castRayAndGetNormal(new RAPIER.Ray(p0,d),L+.6,true,undefined,G(0xffff,SOLID)),tw=w?w.timeOfImpact??w.toi:1e9,tr=trainRay(p0,d,L+.6);
    if(tr&&tr.t<tw){const y=S.tc[tr.id/10|0][tr.id%10].yaw,s=V(Math.cos(y),0,-Math.sin(y)),k=dot(d,s);q.p=add(p0,mul(d,Math.max(0,tr.t-.6)));return bounce(q,Math.abs(k)>.12?mul(s,-Math.sign(k)):mul(d,-1))}
    if(w&&w.normal.y<.6){q.p=add(p0,mul(d,Math.max(0,tw-.6)));return bounce(q,V(w.normal.x,w.normal.y,w.normal.z))}
    let p=add(p0,mul(d,L));const c=pCross(p0,p);if(c){q.p=pMap(c.F,c.G,p);q.d=norm(pVec(c.F,c.G,d));q.sk=0;q.vy=0;return'p'}
    const g=(p0.y>map.SKY-1&&map.onSky(p.x,p.z)?map.SKY:Math.max(groundAt(p.x,p.z,p0.y+.9),0))+H;
    if(q.sk){const up=g-p0.y;if(up>L*1.3+.1){const n=map.normal(p.x,p.z);q.p=p0;return bounce(q,flat(n)||mul(d,-1))}if(up>-L*.8-.1){p.y=g;q.vy=0}else{q.vy-=20*dt;p.y=Math.max(g,p0.y+q.vy*dt);if(p.y===g)q.vy=0}}
    else if(p.y>=g)q.d=norm(V(d.x,d.y-.16*dt,d.z));else{p.y=g;q.sk=1;q.vy=0;q.d=flat(d)||q.hd;q.p=p;return's'}
    q.p=p;return''};
  // the way home. Nothing stops it, and it takes at most about a second and a half
  const back=(q,h)=>{const to=V(wr(h.x-q.p.x),h.y-q.p.y,wr(h.z-q.p.z)),l=len(to);q.rt+=DT;q.sp=Math.max(Math.min(q.sp+150*DT,105),q.rt>.9?l/Math.max(.12,1.5-q.rt):0);const L=q.sp*DT;if(l<L+2.4)return true;let e=mul(to,1/l);
    // it bends a little towards what it hasn't cut yet
    if(!q.g){if((q.pt=(q.pt||0)-1)<0){q.pt=4;q.mk=null;let b=1e9;foesNear(q.i,q.p.x,q.p.z,60,(k,o,x,z)=>{if(k==='c'||q.see.has(k+(k==='p'?o:o.id)))return;const X=wr(x-q.p.x),Z=wr(z-q.p.z),f=X*e.x+Z*e.z;if(f<3||f>l-4||f>b||Math.abs(X*e.z-Z*e.x)>Math.min(W.pull,f*.5))return;b=f;q.mk=[k,o]})}
      const s=q.mk&&!q.see.has(q.mk[0]+(q.mk[0]==='p'?q.mk[1]:q.mk[1].id))&&spotOf(q.mk);if(s){const m=V(wr(s.x-q.p.x),s.y-q.p.y,wr(s.z-q.p.z));if(dot(m,e)>1.5)e=norm(m)}}
    q.d=e;const p=add(q.p,mul(q.d,L));p.y=Math.max(p.y,Math.max(map.hfast(p.x,p.z),0)+H);q.p=p;q.t+=DT;return false};
  const turn=S.discTurn=q=>{if(q.ret)return;q.ret=1;q.rt=0;q.sp=22;q.k=1;q.see.clear();ev('dturn',{p:q.p})};
  // everyone the blade touched between a and b, nearest first
  const touch=(i,a,b,f)=>{const dx=wr(b.x-a.x),dy=b.y-a.y,dz=wr(b.z-a.z),L=dx*dx+dy*dy+dz*dz||1;foesNear(i,b.x,b.z,8,(k,o,x,z,r,air)=>{if(k==='c')return;const X=wr(x-a.x),Z=wr(z-a.z);if(X*X+Z*Z>400)return;const s=spotOf([k,o]);if(!s)return;let y=s.y,h=1;if(k==='e'){const E=ENEMY[o.type];if(E.air)h=E.r;else{h=E.h/2+.2;y=o.y+E.h/2}}else if(k==='v'){y=o.pos.y+.2;h=o.d.half[1]+.6;r=o.d.half[2]*.75}const Y=y-a.y,t=clamp((X*dx+Y*dy+Z*dz)/L,0,1);if((X-dx*t)**2+(Z-dz*t)**2<(r+W.fatW)**2&&Math.abs(Y-dy*t)<h+.35)f(k,o,V(a.x+X,y,a.z+Z),t)})};
  const cut=(q,a)=>touch(q.i,a,q.p,(k,o,p)=>{const id=k+(k==='p'?o:o.id);if(q.see.has(id))return;if(q.ret&&!open(a.x,a.y+.4,a.z,p,1))return;q.see.add(id);const at=V(p.x,q.p.y,p.z);land1(q.i,q.s,k,o,at,q.s.dmg*q.k*(q.hot?W.hot:1),q.d);q.k=Math.max(.4,q.k*W.keep);ev('dcut',{p:at,hot:q.hot,big:k==='v'})});
  const things=q=>{for(let j=0;j<S.booms.length;j++){const b=S.booms[j];if(b.up&&Math.abs(wr(b.x-q.p.x))<2&&Math.abs(wr(b.z-q.p.z))<2&&Math.abs(b.y+.6-q.p.y)<1.8)strikeAt('b',j,1)}
    for(const M of S.mines)if(M.o!==q.i&&Math.abs(wr(M.x-q.p.x))<12&&Math.abs(wr(M.z-q.p.z))<12)for(let j=0;j<5;j++)if(!(M.d>>j&1)){const m=S.mineAt(M,j);if(Math.hypot(wr(m.x-q.p.x),wr(m.z-q.p.z))<1.8&&Math.abs(m.y-q.p.y)<2)strikeAt('m',M.n*5+j,200)}};
  const make=(i,s,o,d,v,hot,far)=>{const u=v?dot(v.vel,d):0;return{i,s,p:o,d,hd:flat(d)||flat(v?qrot(v.q,V(0,0,-1)):V(0,0,-1))||V(1,0,0),sp:Math.max(40,W.spd*(s.rate/W.rate)*(hot?1.2:1)+Math.max(0,u)*.8),max:s.range,path:0,t:0,n:0,k:1,sk:0,vy:0,ret:0,rt:0,see:new Set(),hot,far}};
  // from the roof to the spot under the crosshair
  const aimed=(s,o,d,v)=>{const m=v?add(v.pos,V(0,v.d.half[1]+.5,0)):add(P.pos,V(0,1.3,0)),w=world.castRay(new RAPIER.Ray(o,d),s.range,true,undefined,G(0xffff,SOLID));let t=Math.min(rayGround(o,d,s.range),w?w.timeOfImpact??w.toi:1e9);
    foes(S.me,(k,e,x,z,r)=>{if(k==='c'||(wr(x-o.x)*d.z-wr(z-o.z)*d.x)**2>60)return;const p=spotOf([k,e]);if(!p)return;const X=wr(x-o.x),Y=p.y-o.y,Z=wr(z-o.z),l=X*d.x+Y*d.y+Z*d.z;if(l>4&&l<t&&(X-d.x*l)**2+(Y-d.y*l)**2+(Z-d.z*l)**2<(r+.5)**2)t=l});
    const e=add(o,mul(d,t)),q=V(wr(e.x-m.x),e.y-m.y,wr(e.z-m.z));return[m,len(q)>2?norm(q):d]};
  const throwIt=(i,s,o,d,v,hot,far)=>{D[i]=make(i,s,o,d,v,hot,far);ev('dthrow',{p:o,hot,own:i===S.me})};
  GUN.disc={
    aid:()=>null,
    trig(s,g,held){const q=D[S.me],T=S.t,on=T-st.lt<.1,dn=held&&!(on&&st.h),up=on&&st.h&&!held;st.lt=T;st.h=held;if(!on)st.wait=st.q=0;if(dn){st.dn=T;st.tap=0}
      if(q){if(dn&&!q.ret){q.rc=1;st.tap=1}if(up&&!(st.tap&&T-st.dn<.22)){const h=home(S.me),l=h?Math.hypot(wr(h.x-q.p.x),h.y-q.p.y,wr(h.z-q.p.z)):99;if(q.ret&&l/q.sp<.13)st.q=T+.4;else st.wait=1}return false}
      const go=hot=>{st.hot=hot;st.wait=st.q=st.hotT=0;g.cool=Math.min(g.cool,0);return true};
      if(st.q>T)return go(1);if(up){if(T<st.hotT)return go(1);st.wait=1}if(st.wait&&T>=st.cd&&g.cool<=0)return go(0);return false},
    fire({i,s,o,d,v,g}){const [m,e]=aimed(s,o,d,v);throwIt(i,s,m,e,v,st.hot,0);g.cool=0},
    bot({i,p,v,W:s,T,s:at,o,far}){if(D[i]||S.t<(p.dcT||0))return;const t=far/W.spd,u=T[0]==='v'?T[1].vel:T[0]==='e'?{x:T[1].vx||0,z:T[1].vz||0}:{x:0,z:0},e=.045*far,q=V(wr(at.x-o.x)+u.x*t+(rand()-.5)*e,at.y-o.y,wr(at.z-o.z)+u.z*t+(rand()-.5)*e);throwIt(i,s,o,norm(q),v,rand()<.4&&S.t<(p.dcT||0)+.7?1:0,far)}};
  // where a throw would go now
  S.discPath=()=>{const v=P.vehicle;if(!S.input.fire||!P.alive||P.out||v&&(!S.aim||v.d.jet)||gunOf(S.me)!=='disc')return null;const s=gunStats(),[m,e]=aimed(s,v?S.aim.o:S.eye(),v?S.aim.d:S.look(),v),q=make(S.me,s,m,e,v,0,0),L=[q.p],B=[],hit=[];
    while(q.path<q.max-1&&q.n<=W.bn&&L.length<90){const a=q.p,r=fly(q,2*DT);if(r==='b'){B.push(q.p);if(q.n>W.bn)break}L.push(q.p);if(r==='p')break;touch(S.me,a,q.p,(k,o,p)=>{if(hit.length<12&&!hit.some(h=>h[1]===o))hit.push([p,o,k==='v'?o.d.half[2]:k==='e'?ENEMY[o.type].r+.5:1])})}return{L,B,hit}};
  const caught=q=>{D[q.i]=null;if(q.g)return;if(q.i===S.me){st.cd=S.t+W.re/(q.s.rate/W.rate);st.hotT=S.t+W.hotT;if(gunOf(S.me)==='disc'&&st.q>S.t)st.cd=0}else PL[q.i].dcT=S.t+W.re/(q.s.rate/W.rate);ev('dcatch',{p:q.p,own:q.i===S.me})};
  const r4=x=>Math.round(x*4);
  return{
    step(){for(let i=0;i<D.length;i++){const q=D[i];if(!q)continue;const h=home(i);if(!h){D[i]=null;ev('dlost',{p:q.p});if(i===S.me)st.cd=S.t+1;continue}
      const a=q.p;if(q.ret){if(back(q,h)){caught(q);continue}}else{const r=fly(q,DT);if(r==='b'){q.see.clear();ev('dbounce',{p:q.p,n:q.n})}else if(r==='s')ev('dskim',{p:q.p});if(q.n>W.bn||q.path>=q.max-.5||q.rc&&q.path>=W.min||q.far&&q.path>q.far+12&&!q.g)turn(q)}
      if(Math.abs(q.p.x-wr(q.p.x))+Math.abs(q.p.z-wr(q.p.z))>1)q.p=V(wr(q.p.x),q.p.y,wr(q.p.z));
      if(q.g){if(q.er){const e=mul(q.er,.12);q.p=add(q.p,e);q.er=sub(q.er,e)}}else{cut(q,a);if(i===S.me)things(q)}}},
    // your disc, and the bots' if this page runs them: owner, place, heading, pitch, speed, state
    out(){const L=[];for(const q of D)if(q&&!q.g&&L.length<6)L.push([q.i,r4(q.p.x),r4(q.p.y),r4(q.p.z),Math.round(Math.atan2(q.d.z,q.d.x)*99),Math.round(Math.asin(clamp(q.d.y,-1,1))*99),Math.round(q.sp),q.ret|q.hot<<1|q.sk<<2]);return L.length?L:null},
    in(seat,l){const see=new Set();for(const c of Array.isArray(l)?l.slice(0,8):[]){if(!Array.isArray(c)||c.length!==8||!c.every(isFinite))continue;const [i,x,y,z,a,b,sp,f]=c;if(i===S.me||!PL[i]||D[i]&&!D[i].g)continue;see.add(i);const h=Math.cos(b/99),p=V(x/4,y/4,z/4),d=V(Math.cos(a/99)*h,Math.sin(b/99),Math.sin(a/99)*h);let q=D[i];
        if(!q){q=D[i]=make(i,gunStats(i,'disc'),p,d,null,f>>1&1,0);q.g=1;q.src=seat;ev('dthrow',{p,hot:q.hot})}
        if((f&1)&&!q.ret)turn(q);const er=V(wr(p.x-q.p.x),p.y-q.p.y,wr(p.z-q.p.z));if(len(er)>14){q.p=p;q.er=null}else q.er=er;if(!q.ret){q.d=d;q.sk=f>>2&1}q.sp=sp}
      for(let i=0;i<D.length;i++)if(D[i]?.g&&D[i].src===seat&&!see.has(i)){ev('dcatch',{p:D[i].p});D[i]=null}}}},
  view(Y){Y.ICON.disc='M12 1l2.200 3.600 4.200-.9.4 4.300 4 1.600-2 3.900 2 3.900-4 1.100-1 4.200-4.100-1-3.200 2.800-2.600-3.400-4.300.4L3.400 17 .5 14.400 3 11 1.500 7l4.200-1L7 1.800l3.600 1.700zM12 9a3.200 3.200 0 1 0 .01 0z';const {THREE,scene,cam,puff,tone,noise,tracer,distVol,CNUM,LOW,Mesh,wr}=Y,N=16,TR=9,PN=64,O=new THREE.Object3D(),O2=new THREE.Object3D(),col=new THREE.Color(),ax=new THREE.Vector3(),hot=new THREE.Color(0xff8a1c),X1=new THREE.Color(0xffffff),RED=new THREE.Color(0xff5040),GOLD=new THREE.Color(0xffd24a);
    const sh=new THREE.Shape(),K=14;for(let i=0;i<K;i++){const a=i/K*6.2832,b=(i+.75)/K*6.2832;sh[i?'lineTo':'moveTo'](Math.cos(a)*.72,Math.sin(a)*.72);sh.lineTo(Math.cos(b)*1.02,Math.sin(b)*1.02)}sh.closePath();const ho=new THREE.Path();ho.absarc(0,0,.2,0,6.2832,true);sh.holes.push(ho);
    const g=new THREE.ExtrudeGeometry(sh,{depth:.16,bevelEnabled:false,curveSegments:6}).translate(0,0,-.08).rotateX(-Math.PI/2),P=g.attributes.position,c=new Float32Array(P.count*3);for(let i=0;i<P.count;i++){const r=Math.hypot(P.getX(i),P.getZ(i)),k=r>.9?1.5:r<.3?.35:.75;c.set([k,k,k],i*3)}g.setAttribute('color',new THREE.BufferAttribute(c,3));
    const m=new THREE.InstancedMesh(g,new THREE.MeshLambertMaterial({vertexColors:true,emissive:0x222428,side:2}),N),t=new THREE.InstancedMesh(new THREE.BoxGeometry(1,1,1),new THREE.MeshBasicMaterial({transparent:true,opacity:.75,depthWrite:false,fog:false}),N*TR+PN);
    for(const q of [m,t]){q.frustumCulled=false;q.count=0;q.setColorAt(0,col);scene.add(q)}
    const R=new Map();let hum=0,spin=0,told=0;
    const put=(M,i,c)=>{O.updateMatrix();M.setMatrixAt(i,O.matrix);M.setColorAt(i,c)};
    const bar=(i,a,b,w,h,c)=>{const dx=wr(b.x-a.x),dy=b.y-a.y,dz=wr(b.z-a.z),l=Math.hypot(dx,dy,dz);O.position.set(a.x+dx/2,a.y+dy/2,a.z+dz/2);O.lookAt(a.x+dx,a.y+dy,a.z+dz);O.scale.set(w,h,l);put(t,i,c)};
    return{remote:{disc(){}},
      draw(dt){const S=Y.S;if(!S?.discs)return;let n=0,k=0;spin+=dt*26;hum-=dt;const D=S.discs,tick=hum<0;if(tick)hum=.07;
        for(const p of S.players){const i=p.i,q=D[i];if(q){let r=R.get(q);if(!r){r={p:{...q.p},L:[]};R.set(q,r)}
            const v=q.d,e=1-Math.exp(-dt*28);r.p.x+=v.x*q.sp*dt;r.p.y+=q.ret?v.y*q.sp*dt:0;r.p.z+=v.z*q.sp*dt;const X=wr(q.p.x-r.p.x),Z=wr(q.p.z-r.p.z);if(X*X+Z*Z>100){r.p={...q.p};r.L=[]}else{r.p.x+=X*e;r.p.y+=(q.p.y-r.p.y)*e;r.p.z+=Z*e}
            r.L.unshift({...r.p});if(r.L.length>TR+1)r.L.pop();const far=Math.hypot(wr(r.p.x-cam.position.x),wr(r.p.z-cam.position.z)),z=(q.hot?1.25:1.1)*(1+far/110);
            O.position.set(r.p.x,r.p.y,r.p.z);{const l=Math.hypot(v.x,v.z)||1;O.quaternion.setFromAxisAngle(ax.set(-v.z/l,0,v.x/l),q.ret?-.5:.42);O2.rotation.set(0,spin*(q.hot?1.6:1),0);O.quaternion.multiply(O2.quaternion)}O.scale.set(z,z,z);col.set(CNUM[i]).lerp(hot,q.hot?.7:0).lerp(X1,.45);if(n<N)put(m,n++,col);
            col.set(CNUM[i]).lerp(hot,q.hot?.8:0);for(let j=0;j<r.L.length-1;j++)bar(k++,r.L[j],r.L[j+1],z*1.3*(1-j/TR),.05,col);
            if(far<130){if(q.sk&&!q.ret&&Math.random()<(LOW?.4:.8))puff(r.p,Y.V(-v.x*9+(Math.random()-.5)*7,3+Math.random()*4,-v.z*9+(Math.random()-.5)*7),q.hot?'#ff9a3c':'#ffd98a',.16,.3,{grav:14,a:1,grow:-.1});
              if(tick){const f=(q.ret?300+420*Math.max(0,1-far/80):250)*(q.hot?1.3:1);tone(f,f*.9,.1,(i===S.me?.16:.1)*distVol(r.p),'triangle')}}}
          else if(S.gunOf(i)==='disc'&&n<N){const v=i===S.me?S.player.vehicle:S.vehicles.find(v=>v.o===i&&(v.bot||v.driver)),b=v&&(v.rp||v.pos);if(!v||v.d.jet||S.zm&&i===S.me||Math.hypot(wr(b.x-cam.position.x),wr(b.z-cam.position.z))>140)continue;const u=Y.qrot(v.q,Y.V(0,v.d.half[1]+(v.d.heli?.1:.62),v.d.heli?0:.25));O.position.set(b.x+u.x,b.y+u.y,b.z+u.z);O.quaternion.set(v.q.x,v.q.y,v.q.z,v.q.w);O2.rotation.set(0,spin*(S.input.fire&&i===S.me?1:.25),0);O.quaternion.multiply(O2.quaternion);O.scale.setScalar(.55);col.set(CNUM[i]).lerp(X1,.6);if(i===S.me&&S.t<S.discMe.hotT){col.copy(hot);O.scale.setScalar(.85)}put(m,n++,col)}}
        for(const q of R.keys())if(D[q.i]!==q)R.delete(q);
        const A=S.discPath();if(A){const w=A.hit.length?RED:X1,L=A.L,s=S.player.vehicle?.rp?Y.sub(S.player.vehicle.rp,S.player.vehicle.pos):Y.V(),st=Math.max(1,Math.ceil(L.length/46));for(let j=0;j+st<L.length&&k<N*TR+46;j+=st){const a=L[j],b=L[j+st];if(Math.hypot(wr(b.x-a.x),wr(b.z-a.z))>12)continue;const f=1-j/L.length,q=Math.hypot(wr(a.x-cam.position.x),wr(a.z-cam.position.z)),e={x:a.x+wr(b.x-a.x)*.6,y:a.y+(b.y-a.y)*.6,z:a.z+wr(b.z-a.z)*.6};const sx=s.x*f,sy=s.y*f,sz=s.z*f;bar(k++,{x:a.x+sx,y:a.y+sy,z:a.z+sz},{x:e.x+sx,y:e.y+sy,z:e.z+sz},.16+.006*q,.05,w)}
          for(const p of [...A.B,...A.hit.map(h=>h[0])]){if(k>=N*TR+PN)break;const q=Math.hypot(wr(p.x-cam.position.x),wr(p.z-cam.position.z));O.position.set(p.x,p.y+(A.B.includes(p)?0:2.4),p.z);O.rotation.set(.78,spin*.1,.62);O.scale.setScalar(.35+.012*q);put(t,k++,A.B.includes(p)?GOLD:RED)}}
        m.count=n;t.count=k;m.instanceMatrix.needsUpdate=t.instanceMatrix.needsUpdate=true;m.instanceColor&&(m.instanceColor.needsUpdate=true);t.instanceColor&&(t.instanceColor.needsUpdate=true)},
      ev(e,p,vol){const r=()=>Y.rv(9);switch(e.k){
        case'dthrow':noise(.22,5200,500,.4*vol,'bandpass',1.2);tone(e.hot?820:560,150,.2,.4*vol,'square');tone(e.hot?2100:1500,1100,.3,.14*vol);if(e.own){Y.shake(e.hot?.28:.16);if(!told){told=1;Y.msg('Press again to call the saw back. Let go as you catch it for a stronger throw')}}if(e.hot)for(let i=0;i<8;i++)puff(p,r(),'#ff9a3c',.35,.3,{a:1,grav:0});break;
        case'dbounce':tone(2600+e.n*300,1500,.22,.32*vol);tone(1180+e.n*160,700,.12,.3*vol,'square');noise(.06,7000,2500,.35*vol,'highpass');for(let i=0;i<10;i++)puff(p,Y.rv(14),'#ffe2a0',.2,.3,{a:1,grav:12,grow:-.1});break;
        case'dskim':noise(.16,2600,600,.25*vol,'bandpass',2);for(let i=0;i<6;i++)puff(p,Y.add(r(),Y.V(0,4,0)),'#c9b28a',.5,.4);break;
        case'dcut':noise(.13,e.big?3800:2400,300,.42*vol,'bandpass',3);tone(e.big?330:210,70,.14,.42*vol,'sawtooth');for(let i=0;i<(e.big?10:6);i++)puff(p,Y.rv(11),e.big?'#ffd27a':'#c33',.22,.35,{a:1,grav:12});break;
        case'dturn':tone(300,760,.22,.2*vol,'triangle');break;
        case'dcatch':noise(.07,3000,500,.4*vol);tone(150,60,.12,.55*vol,'square');if(e.own){tone(1320,1320,.16,.2);tone(1980,1980,.2,.13,'sine',.04);Y.shake(.14)}break;
        case'dlost':noise(.2,1800,200,.2*vol);for(let i=0;i<5;i++)Y.chunk(p,Y.rv(7),'#99a',.2);break}}}}
})
