MOD('swarm',{
  // tubes: missiles in a volley, lock: seconds for each lock, cone: half the lock circle (rad), turn: sideways pull (m/s2), spd: top speed, life: seconds of fuel, see: degrees off its nose where it loses you, fuse: how near is a hit, arm: seconds before it hits at full force
<<<<<<< HEAD
  wp:{swarm:{dmg:34,rate:.42,range:130,bot:70,est:3.2,n:'Missile pod',tubes:6,lock:.17,cone:.12,turn:24,spd:62,life:3.8,see:60,fuse:1.1,arm:.35}},
  cards:{swarm:{t:'gun',n:'Missile pod',d:'Hold to lock on, let go to fire missiles',i:'siege'},
    laser:{t:'wa',q:'swarm',mt:1,n:'Laser guided',d:'Aim at a rival: missiles turn twice as hard towards it',i:'crit'},
    wolf:{t:'wa',q:'swarm',mt:1,n:'Wolfpack',d:'Each hit releases three small missiles',i:'hunters'},
    javelin:{t:'wa',q:'swarm',n:'Javelin',d:'One huge missile for all locks. Going fast adds damage',i:'pierce'},
    sleeper:{t:'wa',q:'swarm',n:'Sleepers',d:'Missed missiles, and two extra, wait on the ground as mines',i:'mines'},
    battery:{t:'wa',q:'swarm',n:'Battery',d:'Stand still for a moment: ten missiles, faster locks for 4 s',i:'arsenal'},
    skyh:{t:'wa',q:'swarm',n:'Sky hunter',d:'In the air: locks at once and reloads twice as fast',i:'jet'}},
=======
  wp:{swarm:{dmg:32,rate:.42,range:130,bot:70,est:3.2,n:'Missile pod',tubes:6,lock:.17,cone:.12,turn:24,spd:62,life:3.8,see:60,fuse:1.1,arm:.35}},
  cards:{swarm:{t:'gun',n:'Missile pod',d:'Hold to lock on, let go to fire',i:'siege'},
    laser:{t:'wa',q:'swarm',mt:1,n:'Laser guided',d:'Keep the crosshair on them: missiles turn twice as hard',i:'crit'},
    wolf:{t:'wa',q:'swarm',mt:1,n:'Wolfpack',d:'Every hit lets three small missiles loose',i:'hunters'},
    javelin:{t:'wa',q:'swarm',n:'Javelin',d:'All locks make one huge missile. Your speed adds to the hit',i:'pierce'},
    sleeper:{t:'wa',q:'swarm',n:'Sleepers',d:'Misses, and two from every volley, lie in wait for who comes near',i:'mines'},
    battery:{t:'wa',q:'swarm',n:'Battery',d:'Stand still a moment: ten missiles and faster locks for 4 s',i:'arsenal'},
    skyh:{t:'wa',q:'swarm',n:'Sky hunter',d:'In the air and just after: locks at once, reloads twice as fast',i:'jet'}},
>>>>>>> origin/claude/wild-ride-plain-balance
  sim(X){const {S,P,PL,GUN,WP,ENEMY,DT,map,world,RAPIER,G,SOLID,rand,ev,AUG,airOf,area,each,foesNear,spotOf,open,land1,rideOf,trainRay,rayGround,pCross,pMap,pVec}=X,MS=[],REC=[],SEEN=new Map(),PT=[];let VN=0;
    const id=(k,o)=>k+(k==='p'?o:o.id),find=q=>{const k=q[0],n=+q.slice(1),o=k==='p'?n:k==='e'?S.enemies.find(e=>e.id===n):S.vehicles.find(v=>v.id===n);return o==null?null:[k,o]},mine=i=>i===S.me||S.auth&&PL[i].bot,rel=(a,b)=>V(wr(a.x-b.x),a.y-b.y,wr(a.z-b.z));
    const velOf=([k,o])=>k==='e'?V(o.vx||0,0,o.vz||0):k==='v'?o.vel||V():o===S.me?P.vel:V();
    // the next target to lock: near the crosshair, and rather a new one than the same again. Units never get more than it takes to kill them
    const pick=(i,s,o,d,cone,L)=>{const C=[];foesNear(i,o.x,o.z,s.range,(k,e,x,z,r)=>{if(k==='c')return;const dx=wr(x-o.x),dz=wr(z-o.z);if(dx*dx+dz*dz>s.range*s.range||dx*d.x+dz*d.z<-9)return;const p=spotOf([k,e]);if(!p)return;const q=V(dx,p.y-o.y,dz),l=len(q)||1,a=Math.max(0,Math.acos(clamp(dot(q,d)/l,-1,1))-Math.min(.1,r/l));if(l>s.range||a>cone)return;const n=L.reduce((n,t)=>n+(t.o===e&&t.k===k),0);if(k==='e'&&n&&n*s.dmg*(ENEMY[e.type].armor?.5:1)>=e.hp)return;C.push([a/cone+n*.45,k,e,p])});
      C.sort((a,b)=>a[0]-b[0]);for(const [,k,e,p] of C.slice(0,4))if(open(o.x,o.y,o.z,p,1))return{k,o:e,id:id(k,e),out:0};return null};
    const from=i=>{const v=rideOf(i);if(v)return[add(v.pos,V(0,v.d.half[1]+.7,0)),v.vel||V()];const a=i===S.me?P.pos:PL[i].av;return a?[V(a.x,a.y+1.7,a.z),V()]:null};
    // e: where the crosshair ends, for missiles without a target
    const launch=(i,s,e,L0,n)=>{let L=L0,c=Math.max(2,L.length);
      if(s.jav){const v=rideOf(i),N=new Map();for(const t of L)N.set(t.id,(N.get(t.id)||0)+1);const b=L.slice().sort((a,b)=>N.get(b.id)-N.get(a.id))[0];s={...s,dmg:s.dmg*Math.max(2,L.length)*(1+Math.min(.6,(v?.speed||0)/60))};L=b?[b]:[];c=1}
      for(let j=0;j<c;j++)MS.push({i,s,e,j,c,T:L[j]?[L[j].k,L[j].o]:null,w:j*.065,t:0,p:null,d:null,v:0,lost:0,see:0,n,mine:mine(i)});if(s.sleep){const f=from(i);if(f)for(const j of [0,1]){const u=norm(V(f[1].x,0,f[1].z)),m={i,s,e,j,c:2,T:null,w:0,t:1,p:V(f[0].x-u.x*3+(j?2:-2)*(u.z||1),0,f[0].z-u.z*3-(j?2:-2)*u.x),d:V(0,1,0),v:20,lost:0,see:0,n,mine:mine(i)};if(sleep(m))MS.push(m)}}if(mine(i)){REC.push({t:S.t,r:[n,i,Math.round(e.x*10)/10,Math.round(e.y*10)/10,Math.round(e.z*10)/10,[...L0.reduce((M,t)=>M.set(t.id,(M.get(t.id)||0)+1),new Map())].map(([k,n])=>n>1?k+'*'+n:k).join()]});if(REC.length>12)REC.shift()}};
    const start=m=>{const f=from(m.i);if(!f)return false;const E=rel(m.T&&spotOf(m.T)||m.e,f[0]),D=norm(E),F=clamp(len(E)/45,.12,1),h=Math.hypot(D.x,D.z)||1,R=V(-D.z/h,0,D.x/h),sd=m.j%2?1:-1;m.p=add(f[0],mul(R,sd*.55));m.d=m.T?norm(add(D,add(mul(R,sd*(.14+.1*(m.j>>1))*F),V(0,(.3+.06*(m.j%3))*F,0)))):norm(rel(m.e,m.p));m.v=Math.max(24,24+dot(f[1],m.d));m.o={...m.p};ev('swgo',{p:m.p,d:m.d,own:m.i===S.me,j:m.j});return true};
    // whether player i keeps the crosshair near p. Bots do most of the time
    const eyes=(m,p)=>{const i=m.i;if(PL[i].bot)return(m.n*7+m.j)%10<7;const f=from(i);if(!f)return false;const d=i===S.me?P.vehicle&&S.aim?S.aim.d:S.look():S.look(PL[i].av.yaw,PL[i].av.pitch),o=i===S.me&&P.vehicle&&S.aim?S.aim.o:f[0];return dot(norm(rel(p,o)),d)>.985};
    const sleep=m=>{const y=map.hfast(m.p.x,m.p.z);if(!m.s.sleep||m.wk||m.s.mini||y<.3)return false;m.p=V(m.p.x,y+.25,m.p.z);m.z=14;m.zt=.6;m.T=null;const Z=MS.filter(q=>q.i===m.i&&q.z>0);if(Z.length>10)Z.sort((a,b)=>a.z-b.z)[0].z=.01;return true};
    const pack=(m,k0,o0)=>{const C=[];foesNear(m.i,m.p.x,m.p.z,26,(k,o,x,z)=>{if(k==='c')return;const l=Math.hypot(wr(x-m.p.x),wr(z-m.p.z));if(l<26)C.push([l+(o===o0?30:0),k,o])});C.sort((a,b)=>a[0]-b[0]);if(!C.length)return;const s={...m.s,mini:1,wolf:0,jav:0,dmg:m.s.dmg*.3,arm:0,life:1.6,spd:44};for(let j=0;j<3;j++){const [,k,o]=C[j%C.length],a=j*2.1+m.j;MS.push({i:m.i,s,e:m.p,j,c:3,T:[k,o],w:0,t:.15,p:add(m.p,V(0,.6,0)),d:norm(V(Math.cos(a),1.1,Math.sin(a))),v:20,lost:0,see:0,n:m.n,mine:m.mine})}};
    const lose=m=>{if(m.T&&toMe(m))ev('swmiss',{p:m.p});m.T=null;m.lost=1},toMe=m=>m.T&&(m.T[0]==='p'?m.T[1]===S.me:m.T[0]==='v'&&m.T[1]===P.vehicle);
    // one tick of a missile. True when it is gone
    const fly=m=>{const s=m.s;
      if(m.z>0){if((m.z-=DT)<=0){ev('swout',{p:m.p});return true}if((m.zt-=DT)>0)return false;m.zt=.12;let b=null,D=9;foesNear(m.i,m.p.x,m.p.z,9,(k,o,x,z)=>{if(k==='c')return;const q=spotOf([k,o]);if(!q)return;const l=len(rel(q,m.p));if(l<D){D=l;b=[k,o]}});if(b){m.z=0;m.wk=1;m.T=b;m.t=.2;m.v=22;m.lost=m.hid=0;m.d=norm(add(rel(spotOf(b),m.p),V(0,5,0)));m.p=add(m.p,V(0,.6,0));ev('swgo',{p:m.p,d:m.d,own:m.i===S.me,j:5})}return false}
      m.t+=DT;m.v=Math.min(s.spd,m.v+42*DT);const p0=m.p;let q=m.T&&spotOf(m.T);if(m.T&&!q)lose(m);
      if(q&&m.t>.14){const r=rel(q,p0),l=len(r)||1,u=mul(r,1/l),c=dot(u,m.d);if(m.t>.6&&c<Math.cos(s.see*DEG)){lose(m);q=null}else{if((m.see-=DT)<=0){m.see=.15;m.hid=open(p0.x,p0.y,p0.z,q,1)?0:(m.hid||0)+1;if(m.hid>2){lose(m);q=null}m.hold=q&&s.laser&&eyes(m,q)}
        // proportional navigation: turn as fast as the line to the target turns. Nimble while still slow, stiff at speed: a late hard turn or a punch aside shakes it off
        if(q){const vr=sub(velOf(m.T),mul(m.d,m.v)),om=mul(cross(r,vr),1/(l*l)),k=clamp(1.3-m.t,0,1);let a=add(mul(cross(vr,om),3.5),mul(sub(u,mul(m.d,c)),k*160));a=sub(a,mul(m.d,dot(a,m.d)));const A=len(a),T=s.turn*(1+2.2*clamp(1.2-m.t,0,1))*(m.hold?2.2:1);if(A>T)a=mul(a,T/A);m.d=norm(add(m.d,mul(a,DT/m.v)))}}}
      const st=m.v*DT;let p=add(p0,mul(m.d,st));if(S.ports.some(q=>q&&q.p[1])){const g=pCross(p0,p);if(g){m.p=pMap(g.F,g.G,p);m.d=norm(pVec(g.F,g.G,m.d));return false}}
      const hit=(k,o,q,r)=>{const a=rel(q,p0),t=clamp(dot(a,m.d),0,st),e=sub(a,mul(m.d,t));if(len(e)>r+s.fuse)return false;m.p=add(p0,mul(m.d,t));if(m.mine)land1(m.i,s,k,o,m.p,s.dmg*(m.t<s.arm?.35:1),m.d);if(s.jav){ev('boom',{p:m.p,r:4});if(m.mine)area(m.i,m.p,6,s.dmg*.25)}if(m.mine&&(s.jav||s.wolf||m.wk))each(m.i,'burst',s,m.p,s.jav?6:4);if(s.wolf)pack(m,k,o);ev('swhit',{p:m.p,own:m.i===S.me,me:k==='v'&&o===P.vehicle||k==='p'&&o===S.me});return true};
      if(q){if(!(m.T[0]==='v'&&S.guarded(m.T[1]))&&hit(m.T[0],m.T[1],q,q.r))return true}
      else{let h=false;foesNear(m.i,p0.x,p0.z,7,(k,o,x,z,r)=>{if(h||k==='c'||Math.abs(wr(x-p0.x))>7||Math.abs(wr(z-p0.z))>7)return;const q=spotOf([k,o]);if(q)h=hit(k,o,q,q.r)});if(h)return true}
      if(!m.mine&&m.t<1){p.y=Math.max(p.y,map.hfast(p.x,p.z)+.4);m.p=p;return false} // a copy starts from a late picture of the shooter: it must not die on the ground there
      const w=world.castRay(new RAPIER.Ray(p0,m.d),st+.1,true,undefined,G(0xffff,SOLID));if(w||p.y<map.hfast(p.x,p.z)+.1||p.y<0||trainRay(p0,m.d,st)){return !sleep(m)&&(ev('swhit',{p:p0,miss:1}),true)}
      m.p=p;if(m.t>s.life)return !sleep(m)&&(ev('swout',{p}),true);return false};
    // what flies at a vehicle or player, soonest first
    const inbound=(k,o)=>{let b=null;for(const m of MS)if(m.T&&m.p&&m.T[0]===k&&m.T[1]===o){const q=spotOf(m.T);if(!q)continue;const r=rel(q,m.p),l=len(r)||1,t=l/Math.max(6,dot(sub(mul(m.d,m.v),velOf(m.T)),r)/l);if(!b||t<b.t)b={m,t,l}}return b};
    const cool=(s,n)=>(.6+.3*n)*WP.swarm.rate/s.rate;
    GUN.swarm={aid:()=>null,
      trig(s,g,held){let w=g.sw;if(!w||S.t-w.at>.1)w=g.sw={L:[],on:0,t:0};w.at=S.t;w.cone=s.cone*(S.ease||1);w.s=s;if(!held){if(!w.on)return false;w.on=0;return true}if(g.cool>0)return false;
        const v=P.vehicle,o=v&&S.aim?S.aim.o:S.eye(),d=v&&S.aim?S.aim.d:S.look();if(!w.on){w.on=1;w.L=[];w.c=null;w.t=0}
        for(let i=w.L.length;i--;){const t=w.L[i],p=spotOf([t.k,t.o]),r=p&&rel(p,o),l=p&&len(r);t.out=p&&Math.acos(clamp(dot(r,d)/l,-1,1))<w.cone*1.8+.05&&(t.ck=(t.ck||0)+1)%9||p&&t.ck&&open(o.x,o.y,o.z,p,1)?0:t.out+DT;if(!p||t.out>.5)w.L.splice(i,1)}
        if(w.L.length>=s.tubes){w.c=null;return false}
        if((w.f=(w.f||0)-DT)<=0){w.f=.05;const c=pick(S.me,s,o,d,w.cone,w.L);if(c?.id!==w.c?.id&&w.c&&(!c||!w.L.length))w.t=0;w.c=c}
        if(w.c){w.t+=DT;if(w.t>=s.lock*(w.L.length?1:1.8)){w.L.push(w.c);w.t=0;w.f=0;ev('swlock',{n:w.L.length,full:w.L.length>=s.tubes});w.c=null}}else w.t=0;return false},
      fire({i,s,o,d,g}){const L=g.sw.L,w=world.castRay(new RAPIER.Ray(o,d),s.range,true,undefined,G(0xffff,SOLID)),t=Math.min(rayGround(o,d,s.range),w?w.timeOfImpact??w.toi:1e9);launch(i,s,add(o,mul(d,t)),L,++VN);g.cool=cool(s,Math.max(2,L.length));g.sw.cd=g.cool;g.sw.L=[];g.sw.c=null},
      bot({p,W,T,o,D}){if(p.sw)return;const L=[],n=W.tubes-(rand()*3|0);for(let j=0;j<n;j++){const c=pick(p.i,W,o,D,.22,L);if(!c)break;L.push(c)}if(!L.length)L.push({k:T[0],o:T[1],id:id(...T)});p.sw={t:S.t+W.lock*(L.length+.8)+.15,s:W,L}}};
    Object.assign(AUG,{laser:{stat(i,s){s.laser=1}},wolf:{stat(i,s){s.wolf=1;s.dmg*=.85}},javelin:{stat(i,s){s.jav=1;s.spd=88;s.life=3.2;s.turn=34;s.fuse=1.8}},sleeper:{stat(i,s){s.sleep=1;s.dmg*=1.1}},
      battery:{tick(i,v){const p=PL[i],still=v?v.speed<5:i===S.me&&Math.hypot(P.vel.x,P.vel.z)<1;p.swb=still?(p.swb||0)+DT:0;if(p.swb>.5)p.swB=S.t+4},stat(i,s){if(S.t<PL[i].swB){s.tubes=10;s.est=(s.est||1)*1.5;s.lock*=.5;s.rate*=1.4}}},
      skyh:{tick(i){if(airOf(i))PL[i].swA=S.t+2.5},stat(i,s){if(S.t<PL[i].swA){s.lock*=.25;s.rate*=1.9}}}});
    S.sw={MS,inbound,toMe,PT};
    return{step(){if(S.auth)for(const p of PL)if(p.sw&&S.t>p.sw.t){const w=p.sw,v=rideOf(p.i);p.sw=null;if(!p.bot||!v||v.emp)continue;const L=w.L.filter(t=>spotOf([t.k,t.o]));if(L.length)launch(p.i,w.s,spotOf([L[0].k,L[0].o]),L,++VN)}
        for(let i=MS.length;i--;){const m=MS[i];if(!m.p){if((m.w-=DT)>0)continue;if(!start(m)){MS.splice(i,1);continue}}if(fly(m)){MS[i]=MS.at(-1);MS.pop()}}
        while(REC.length&&S.t-REC[0].t>.8)REC.shift()},
      // bots break hard to one side when a missile is close, most of the time
      drive(p,v){const b=inbound('v',v);if(!b||b.t>1.25)return;const m=b.m,k=m.i+'_'+m.n;if(p.swk!==k){p.swk=k;p.sws=rand()<.65?S.t+.15+rand()*.3:0;const f=qrot(v.q,V(0,0,-1));p.swd=f.x*m.d.z-f.z*m.d.x>0?1:-1;if(rand()<.3)p.swd*=-1}if(!p.sws||S.t<p.sws)return;const a=v.ai,L=p.swd<0;if(v.d.heli){a.tl=L?1:0;a.tr=L?0:1}else{a.l=L?1:0;a.r=L?0:1}a.f=1;a.b=0},
      out(){const K=new Set();if(S.gun.sw&&S.t-S.gun.sw.at<.1)for(const t of S.gun.sw.L)if(t.k!=='e')K.add(t.id);if(S.auth)for(const p of PL)if(p.bot&&p.sw)for(const t of p.sw.L)if(t.k!=='e')K.add(t.id);if(!K.size&&!REC.length)return null;const R=REC.slice().sort((a,b)=>(b.r[1]===S.me)-(a.r[1]===S.me)||b.t-a.t),o=[[...K].slice(0,5).join()];let l=o[0].length+6;for(const {r} of R){l+=JSON.stringify(r).length+1;if(l>195||o.length>3)break;o.push(r)}return o},
      in(seat,x){PT[seat]=x?String(x[0]).split(','):null;if(!x)return;for(const [n,i,a,b,c,l] of x.slice(1,4)){if(!PL[i]||mine(i)||n<=(SEEN.get(seat+'_'+i)||0))continue;SEEN.set(seat+'_'+i,n);launch(i,{...X.gunStats(i,'swarm')},V(+a,+b,+c),String(l).split(',').filter(q=>q).flatMap(q=>{const [k,n]=q.split('*');return Array(Math.min(12,+n||1)).fill(k)}).slice(0,12).map(q=>{const t=find(q);return t&&{k:t[0],o:t[1],id:q}}).filter(q=>q),n)}}}},
  view(Y){const {THREE,scene,cam,puff,tone,noise,distVol,blast,CNUM,LOW}=Y,N=72,TR=LOW?4:7,O=new THREE.Object3D(),c=new THREE.Color(),im=new THREE.InstancedMesh(new THREE.BoxGeometry(1,1,1),new THREE.MeshBasicMaterial({color:0xffffff,fog:false}),N*(TR+3)),br=new THREE.InstancedMesh(new THREE.RingGeometry(.86,1,4,1),new THREE.MeshBasicMaterial({color:0xffffff,transparent:true,side:2,depthTest:false,depthWrite:false,fog:false}),24);
    for(const m of [im,br]){m.frustumCulled=false;m.visible=false;m.setColorAt(0,c);scene.add(m)}br.renderOrder=9;
    const st=document.createElement('style');st.textContent='#swc,#sww{position:absolute;left:50%;top:50%;pointer-events:none;display:none}#swc i{position:absolute;box-sizing:border-box;border:2px solid #fff9;border-radius:50%;transform:translate(-50%,-50%)}#swc.on i{border-color:#ffb13a}#swc.full i{border-color:#ff5a48;border-width:3px}#swc b{position:absolute;top:33px;width:7px;height:12px;border-radius:2px;background:#fff3}#sww{color:#ff5a48;font-weight:700}#sww i{position:absolute;left:-17px;top:-150px;transform-origin:17px 150px;border:17px solid #0000;border-top:0;border-bottom:26px solid currentColor;filter:drop-shadow(0 0 3px #000)}#sww span{position:absolute;top:-112px;transform:translateX(-50%);font-size:24px;white-space:nowrap;text-shadow:0 1px 4px #000}';document.head.append(st);
    const mk=(i,h)=>{const e=document.createElement('div');e.id=i;e.innerHTML=h;document.getElementById('hud').append(e);return e},hc=mk('swc','<i></i>'+'<b></b>'.repeat(12)),hw=mk('sww','<i></i><span></span>'),ci=hc.firstChild,pips=[...hc.querySelectorAll('b')],ar=hw.firstChild,wt=hw.lastChild,pc=cam.position,near=p=>{O.position.set(pc.x+wr(p.x-pc.x),p.y,pc.z+wr(p.z-pc.z))};let bt=0;
    const rod=(n,a,b,w,col)=>{near({x:(a.x+b.x)/2,y:(a.y+b.y)/2,z:(a.z+b.z)/2});const x=O.position;O.lookAt(x.x+b.x-a.x,x.y+b.y-a.y,x.z+b.z-a.z);O.scale.set(w,w,Math.max(.05,Math.hypot(b.x-a.x,b.y-a.y,b.z-a.z)));O.updateMatrix();im.setMatrixAt(n,O.matrix);im.setColorAt(n,c.set(col))};
    const mark=(n,p,r,a,col)=>{near(p);O.quaternion.copy(cam.quaternion);O.rotateZ(a);const D=O.position.distanceTo(pc);O.scale.setScalar(Math.max(r,D*.02*cam.fov/66));O.updateMatrix();br.setMatrixAt(n,O.matrix);br.setColorAt(n,c.set(col))};
    return{remote:{swarm(){}},
      draw(dt){const S=Y.S,W=S?.sw;if(!W)return;let n=0,k=0,k0=0;const P=S.player,me=P.vehicle;
        for(const m of W.MS){if(!m.p||k0>=N||Math.abs(wr(m.p.x-pc.x))+Math.abs(wr(m.p.z-pc.z))>330)continue;k0++;
          // the flight is straight in the rules; the corkscrew is only drawn
          const a=m.t*11+m.j*2.1,w=Math.min(.55,m.t)*(m.T?1:.4),h=Math.hypot(m.d.x,m.d.z)||1,R=V(-m.d.z/h,0,m.d.x/h),U=cross(R,m.d),q=add(m.p,add(mul(R,Math.cos(a)*w),mul(U,Math.sin(a)*w))),H=m.H??=[];if(H.length&&Math.abs(H[0].x-q.x)>30)H.length=0;if(!(m.ht>0)){m.ht=.03;H.unshift(q);if(H.length>TR)H.pop()}m.ht-=dt;
          if(m.z>0){rod(n++,add(m.p,V(0,-.2,0)),add(m.p,V(0,.35,0)),.35,0x4a5058);rod(n++,add(m.p,V(0,.35,0)),add(m.p,V(0,.5,0)),.22,(m.z*3+m.j*.3)%1<.4?0xffffff:CNUM[m.i]);continue}
          const G=m.s.jav?2.1:m.s.mini?.55:1,tip=add(q,mul(m.d,.55*G)),tail=add(q,mul(m.d,-.55*G));rod(n++,tail,tip,.2*G,m.lost?0x8a9096:0xf4f6f8);rod(n++,add(q,mul(m.d,.2*G)),add(q,mul(m.d,.42*G)),.26*G,CNUM[m.i]);rod(n++,add(tail,mul(m.d,(-.5-.4*Math.random())*G)),tail,.17*G,m.lost?0x777777:0xffb02e);
          let b=tail;for(let j=0;j<H.length;j++){if(!j)continue;const e=H[j];rod(n++,e,b,(.15*(1-j/TR)+.03)*G,m.lost?0x9aa0a5:j<2?0xffd9a0:0xe9edf0);b=e}
          if(W.toMe(m)&&k<12)mark(k++,m.p,.9,0,0xff3a28)}
        const g=S.gun.sw,on=g&&S.t-g.at<.1&&P.alive&&!P.out;
        if(on&&g.on){const seen=new Map();for(const t of g.L){const p=spot(S,t);if(!p||k>22)continue;const j=seen.get(t.o)||0;seen.set(t.o,j+1);mark(k++,p,p.r+.8+j*.3,0,g.L.length>=g.s.tubes?0xff4a38:0xffb13a)}if(g.c){const p=spot(S,g.c),f=clamp(g.t/(g.s.lock*(g.L.length?1:1.8)),0,1);if(p)mark(k++,p,(p.r+.8)*(3-2*f),(1-f)*2,0xffffff)}}
        im.count=n;im.visible=n>0;br.count=k;br.visible=k>0;if(n){im.instanceMatrix.needsUpdate=true;im.instanceColor.needsUpdate=true}if(k){br.instanceMatrix.needsUpdate=true;br.instanceColor.needsUpdate=true}
        hc.style.display=on?'block':'none';if(on){const r=Math.tan(g.cone)/Math.tan(cam.fov*DEG/2)*hc.parentNode.clientHeight+'px',T=g.s.tubes,cd=S.gun.cool>0?1-S.gun.cool/(g.cd||1):1;if(hc.r!==r){hc.r=r;ci.style.width=ci.style.height=r}const cl=g.on?g.L.length>=T?'full':'on':'';if(hc.className!==cl)hc.className=cl;ci.style.opacity=S.gun.cool>0?.35:1;for(let j=0;j<12;j++){const b=pips[j],s=j>=T?'':g.on&&j<g.L.length?'#ffb13a':cd*T>=j+1||cd>=1?'#fff':'#fff3';if(b.s!==s){b.s=s;b.style.display=s?'':'none';b.style.background=s;b.style.left=(j-T/2)*10+'px'}}}
        const B=P.alive&&!P.out&&(me?W.inbound('v',me):W.inbound('p',S.me)),key=me?'v'+me.id:'p'+S.me,pt=!B&&P.alive&&(S.players.some(p=>p.bot&&p.sw?.L.some(t=>t.id===key))||W.PT.some(L=>L?.includes(key)));hw.style.display=B||pt?'block':'none';bt-=dt;
        if(B){const p=B.m.p,x=wr(p.x-pc.x),z=wr(p.z-pc.z),e=cam.matrixWorld.elements,a=Math.atan2(x*e[0]+z*e[2],-(x*e[8]+z*e[10]));ar.style.display='';ar.style.transform='rotate('+a+'rad) scale('+clamp(1.5-B.t*.35,.7,1.5)+')';hw.style.color='#ff5a48';if(wt.s!=='Missile')wt.textContent=wt.s='Missile';if(bt<=0){bt=clamp(B.t*.16,.055,.4);tone(1450,1450,.045,.22,'triangle')}}
        else if(pt){ar.style.display='none';hw.style.color='#ffb13a';if(wt.s!=='Locking on you')wt.textContent=wt.s='Locking on you';if(bt<=0){bt=.32;tone(760,760,.05,.14,'triangle')}}},
      ev(e,p,vol){switch(e.k){case'swlock':tone(620+e.n*110,620+e.n*110,.05,.16,'triangle');if(e.full){tone(1500,1500,.09,.16,'triangle',.06);tone(1500,1500,.09,.16,'triangle',.18)}break;
        case'swgo':{const v=e.own?.8:vol*.6;if(v<.02)break;noise(.42,700+e.j*90,3800,.34*v,'bandpass',.8);tone(150,60,.12,.24*v);for(let i=0;i<(LOW?2:4);i++)puff(p,add(mul(e.d,-7),Y.rv(4)),i?'#d9dde0':'#ffc46a',.6,.5,{a:.7,grav:-1});if(e.own)Y.shake(.1);break}
        case'swhit':{if(vol<.02)break;blast(p,e.miss?1.6:2.4,0xff9a3c,.2);noise(.3,1300,70,(e.me?.8:.42)*vol);tone(130,40,.2,.34*vol);for(let i=0;i<(LOW?3:6);i++)puff(p,Y.rv(9),i%2?'#5a5a5a':'#ffab3d',.8,.5);if(e.me)Y.shake(.4);break}
        case'swmiss':noise(.3,3200,500,.45*Math.max(vol,.2),'bandpass',1.5);break;case'swout':if(vol>.02)puff(p,V(0,1,0),'#9aa0a5',.7,.6);break}}};
    function spot(S,t){if(t.k==='p'){const a=S.players[t.o].av;return a&&a.on?{x:a.x,y:a.y+1.1,z:a.z,r:.4}:null}if(t.k==='v'){const p=t.o.rp||t.o.pos;return{x:p.x,y:p.y+.2,z:p.z,r:t.o.d.half[2]*.7}}return t.o.hp>0?{x:t.o.x,y:t.o.y+(t.o.type==='flyer'||t.o.type==='drone'?0:1),z:t.o.z,r:.8}:null}}
})
