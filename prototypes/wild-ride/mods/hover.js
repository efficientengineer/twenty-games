// Hovercraft: floats, keeps its momentum every way, faces the crosshair while it drifts another way. Space with a direction carves (the speed turns, it doesn't go), Space alone brakes. Shift kicks where the keys point.
// d.look: the nose follows the crosshair and the keys go as you look, for camera, stick and super jumps
MOD('hover',{
<<<<<<< HEAD
  veh:{hover:{name:'Hovercraft',mass:900,half:[1,.32,1.75],hub:0,com:-.25,r:.3,rest:.95,track:0,hp:310,mountPos:[[0,.62,.75],[0,.5,-.9]],seat:[0,.5,0],look:true,lab:(v,S)=>S.R(v.o,'hang')&&!v.ground&&v.air>.2?'Hang':'Brake',ramK:1,cam:[7.4,2.7],slot:1,
    top:30,acc:18,side:.92,back:.75,grip:1.5,coast:.3,carve:3.4,brake:27,kick:7,turn:5,lift:1,crash:[5.5,1.8],tree:14,treeLoss:.5,ramD:2.4,rmD:3,dot:9,snd:[66,1.5],qt:4}},
  cards:{hover:{t:'veh',n:'Hovercraft',d:'Glides any way while you aim, over water too',i:'hover'},
    sidew:{t:'va',q:'hover',n:'Sidewinder',d:'Gliding sideways: +50% damage',i:'crit'},
    ghosts:{t:'va',q:'hover',n:'Ghost step',d:'Starting a boost: nothing hurts you for a moment',i:'shield'},
    layer:{t:'va',q:'hover',mt:1,n:'Bomb layer',d:'Starting a boost drops a bomb behind you',i:'mines'},
    hang:{t:'va',q:'hover',n:'Hang time',d:'Boost to hop. Hold Space in the air to hover: +60% damage',i:'jet'},
    press:{t:'va',q:'hover',mt:1,n:'Pressure cooker',d:'Stand still to charge up, then drive off: a blast',i:'nova'}},
=======
  veh:{hover:{name:'Hovercraft',mass:900,half:[1,.32,1.75],hub:0,com:-.25,r:.3,rest:.95,track:0,hp:345,mountPos:[[0,.62,.75],[0,.5,-.9]],seat:[0,.5,0],look:true,ramK:1,cam:[7.4,2.7],slot:1,
    top:30,acc:18,side:.92,back:.75,grip:1.5,coast:.3,carve:3.4,brake:27,kick:7,turn:5,lift:1,crash:[5.5,1.5],tree:14,treeLoss:.5,ramD:2.4,rmD:3,dot:9,snd:[66,1.5],qt:4}},
  cards:{hover:{t:'veh',n:'Hovercraft',d:'Glides any way while you aim, also over water. Hates bumps',i:'hover'},
    sidew:{t:'va',q:'hover',n:'Sidewinder',d:'Gliding sideways: 50% more damage',i:'crit'},
    ghosts:{t:'va',q:'hover',n:'Ghost step',d:'Starting a boost: nothing hits you for a moment',i:'shield'},
    layer:{t:'va',q:'hover',mt:1,n:'Bomb layer',d:'Starting a boost leaves a bomb behind',i:'mines'},
    hang:{t:'va',q:'hover',n:'Hang time',d:'Boost hops. Hold Space in the air to hang there and hit harder',i:'jet'},
    press:{t:'va',q:'hover',mt:1,n:'Pressure cooker',d:'Stand still to charge up, move off to let out a blast',i:'nova'}},
>>>>>>> origin/claude/wild-ride-plain-balance
  sim(X){const {S,P,PL,R:RK,AUG,area,atkOf,DRV,TUNE,h,DT,map,world,wheelContact,pre,trickLand,ev,foesNear,spotOf,gunStats,gate,rand,NOIN}=X,D=Math.PI/180;
    const ang=(a,b)=>{let d=(a-b)%(2*Math.PI);if(d>Math.PI)d-=2*Math.PI;if(d<-Math.PI)d+=2*Math.PI;return d},yawOf=u=>Math.atan2(-u.x,-u.z),dxz2=(a,b)=>Math.hypot(wr(a.x-b.x),wr(a.z-b.z));
    // bots: along their way, round what they fight or hold, nose on the nearest rival
    function think(v){const a=v.ai,p=v.pos,B=v.hb??={s:rand()<.5?1:-1,t:0,q:null,r:20};a.hv=0;if(!a)return;
      if((B.t-=DT)<=0){B.t=.3;let d=gunStats(v.o).bot+6;B.q=PL[v.o].T||null;if(!B.q)foesNear(v.o,p.x,p.z,d+4,(k,o,x,z)=>{if(k==='c')return;const l=Math.hypot(wr(x-p.x),wr(z-p.z));if(l<d){d=l;B.q=[k,o]}});if(rand()<.05)B.s=-B.s}
      const e=a.way?.at(-1)||a.ft,q=a.ft||a.way?.[a.k],J=a.goal>=200&&a.goal<400,u=v.vel,sp=Math.hypot(u.x,u.z);if(!q)return;
      const to=(q,s=1)=>{const x=wr(q.x-p.x),z=wr(q.z-p.z),l=Math.hypot(x,z)||1;return{x:x/l*s,z:z/l*s,l}},E=to(e),f=B.q&&!J&&spotOf(B.q);
      let w,jump=0,shift=0;
      if(!J&&(a.jump||a.b&&!a.f)&&E.l<42){if(!B.on){B.on=1;B.r=clamp(E.l-3,3,18)}const k=clamp((E.l-B.r)/(B.r*.4),-1,1),c=clamp(B.r/18,.17,.55);w={x:E.z*B.s+E.x*k,z:-E.x*B.s+E.z*k};const l=Math.hypot(w.x,w.z);w.x*=c/l;w.z*=c/l;jump=sp>4?1:0;if(sp>36*c)w.x=w.z=0}
      else{B.on=0;if(a.b&&!a.f&&map.spikes.some(k=>{const x=wr(k.x-p.x),z=wr(k.z-p.z),l=Math.hypot(x,z);return l>3&&l<15&&(x*u.x+z*u.z)/(sp||1)>l*.5})){a.hv={x:0,z:0,jump:1,shift:0,y:v.hy};return}const g=to(gate(p,q)),al=sp>3?(u.x*g.x+u.z*g.z)/sp:1,nx=!a.ft&&a.way[a.k+1],n=nx&&to(nx),bend=n&&!J?g.x*n.x+g.z*n.z:1,m=sp>18&&bend<.6&&g.l<sp*1.1?.45:1;w={x:g.x*m,z:g.z*m};jump=sp>8&&al<.85||m<1&&sp>16?1:0;shift=!J&&al>.97&&g.l>45&&v.boost>.5||v.boosting&&al>.9&&v.boost>.1?1:0;if(m<1&&sp>16||!J&&!a.ft&&a.k>=a.way.length-1&&sp>13&&g.l<12+sp*sp/46){w.x=w.z=0;jump=1;shift=0}
        if(f&&!jump&&g.l>18){const s=Math.sin(S.t*2.2+v.id)*.55;w={x:w.x+g.z*s,z:w.z-g.x*s}}}
      if(a.rev>0){w.x*=-1;w.z*=-1;const s=.8*B.s;w={x:w.x+w.z*s,z:w.z-w.x*s};jump=shift=0}
      if(f&&!J&&v.boost>.35&&v.ground&&!v.shL&&(S.t-(v.dmgT||-9)<.2||RK(v.o,'layer')&&E.l<30||RK(v.o,'hang')&&dxz2(f,p)<45)&&S.t>(v.dgT||0)){v.dgT=S.t+(RK(v.o,'ghosts')||RK(v.o,'layer')||RK(v.o,'hang')?2.2:6);const l=to(f);w={x:-l.z*B.s,z:l.x*B.s};shift=1;jump=0;B.s=-B.s}
      if(f&&RK(v.o,'press')&&!(a.rev>0)){const l=to(f).l,n=PL[v.o].h?.press?.n||0;if(l<13&&n<2.5&&S.t>(v.prT||0)){w={x:0,z:0};jump=1;shift=0}else if(n>=2.5)v.prT=S.t+4}
      const F=f&&to(f);a.hv={x:w.x,z:w.z,jump,shift,y:F?yawOf(F):Math.hypot(w.x,w.z)>.1?yawOf(w):v.hy}}
    const H=(i,k)=>((PL[i].h??={})[k]??={t:0,n:0}),kick=(i,k,v,cd)=>{const h=H(i,k);if(!v?.kT||v.kT===h.k||S.t<h.t)return 0;h.k=v.kT;h.t=S.t+cd;return h};
    Object.assign(AUG,{
      sidew:{stat(i,s){const v=X.rideOf(i);if(!v||v.speed<12)return;const r=qrot(v.q,V(1,0,0));if(Math.abs(dot(v.vel,r))>v.speed*.75)s.dmg*=1.5}},
      ghosts:{tick(i,v,mine,at){const h=mine&&kick(i,'ghosts',v,2.5);if(h)h.u=S.t+.9},hurt(i,v,d,why){if(why!=='crash'&&S.t<H(i,'ghosts').u)return 0}},
      layer:{tick(i,v,mine,at){const h=H(i,'layer');if(!mine)return;if(kick(i,'layer',v,1.2)){const p={x:at.x,y:at.y-.6,z:at.z};(h.q??=[]).push([S.t+.7,p]);ev('hbomb',{p})}if(h.q?.length&&S.t>h.q[0][0]){const [,p]=h.q.shift();ev('boom',{p,r:9});area(i,p,11,125*atkOf(i))}}},
      hang:{tick(i,v,mine,at){const h=H(i,'hang');h.on=0;if(!v||!mine)return;if(v.ground||v.ic){h.n=0;return}const go=PL[i].bot?v.hb?.q&&!v.fl&&v.vel.y<2:S.input.jump&&!v.lj;if(!go||v.air<.2||h.n>3.5||v.vel.y>4)return;h.n+=DT;h.on=1;const u=v.body.linvel(),k=1-Math.exp(-9*DT);v.body.setLinvel(V(u.x,u.y-u.y*k+TUNE.gravity*DT,u.z),true)},stat(i,s){if(H(i,'hang').on)s.dmg*=1.6}},
      press:{tick(i,v,mine,at){const h=H(i,'press');if(!v){h.n=0;return}if(v.speed<4&&v.ground){const n=h.n;h.n=Math.min(3,h.n+DT);if(n<3&&(n*2|0)<(h.n*2|0))ev('hpress',{p:{...at},n:h.n});return}if(h.n>.8&&v.speed>6){const k=h.n/3,q=8+9*k;h.n=0;ev('pulse',{p:{...at},r:q,o:i});if(mine)area(i,at,q,210*k*atkOf(i))}else if(v.speed>6)h.n=0}}});
    DRV.hover=(v,inp)=>{if(pre(v,inp)){v.hy=yawOf(qrot(v.body.rotation(),V(0,0,-1)));return}
      const d=v.d,b=v.body,p=b.translation(),q=b.rotation(),u=b.linvel(),w=b.angvel(),g=TUNE.gravity*(v.body.gravityScale?.()??1),m=d.mass,on=v.driver&&!v.emp,me=v===P.vehicle&&!v.bot;
      const f=qrot(q,V(0,0,-1)),r=qrot(q,V(1,0,0)),up=qrot(q,V(0,1,0)),sp0=len(u);v.rt=0;v.wet=0;v.speed=sp0;v.fwd=dot(u,f);v.beta=0;v.slip=0;
      if(v.bot&&v.thT!==S.t){v.thT=S.t;think(v)}const A=v.bot&&on&&v.ai?.hv;
      v.hy??=yawOf(f);if(me&&S.aim)v.hy=S.aim.yaw;else if(A)v.hy=A.y??v.hy;else if(on)v.hy+=(inp.l-inp.r)*2.4*h;
      // air jets: four corners and one ahead
      const H=(on?1:.55)*(d.r+d.rest*.74),R=H+1.2,T=[],c=(x,z,dx=0,dz=0)=>{const o=add(p,qrot(q,V(x,0,z)));o.x+=dx;o.z+=dz;let t=null,n=null;const k=wheelContact(v,o,up,R);if(k){t=k.t;n=k.n}if(up.y>.3&&!v.gap&&o.y>-.6){const y=Math.max(0,o.y/up.y);if(y<R&&(t===null||y<t)){t=y;n=V(0,1,0);v.ow=1}}return t===null?null:{t,n}};
      v.ow=0;let gr=0,lift=0,n=V(),wet=0;for(const [x,z] of [[-.85,-1.5],[.85,-1.5],[-.85,1.5],[.85,1.5]]){v.ow=0;const k=c(x,z);T.push(k?k.t:R);if(k){gr++;n=add(n,k.n);wet+=v.ow;const e=H-k.t;lift+=g*k.n.y+92*d.lift*e*(e>.35?1+(e-.35)*3:1)-10.5*dot(u,k.n)}}
      v.ow=wet>2?1:0;n=gr?norm(n):V(0,1,0);const ah=sp0>8&&gr?c(0,-0,u.x*.11,u.z*.11):null;if(ah&&ah.t<H*.75)lift+=gr*90*(H*.75-ah.t);
      const was=v.ground;v.ground=gr>0;v.nGround=gr;if(!v.ground||!was&&v.air>.1)v.landV=Math.max(v.landV,-u.y);
      const tq=(ax,t)=>b.applyTorqueImpulse(mul(ax,t*h),true),I=v.I,wx=dot(w,r),wy=dot(w,up),wz=dot(w,f);
      if(gr)b.applyImpulse(mul(n,m*clamp(lift/4,0,g*4.5)*h),true);
      // keys as you look, along the ground
      const y=v.hy,F=V(-Math.sin(y),0,-Math.cos(y)),Q=V(-F.z,0,F.x);let kf=on?inp.f-inp.b:0,kr=on?inp.r-inp.l:0,W=A?V(A.x,0,A.z):v.bot?mul(F,kf):add(mul(F,kf*(kf<0?d.back:1)),mul(Q,kr*d.side));let sh=A?A.shift:inp.shift,sb=on&&(A?A.jump:inp.jump)?1:0;if(sh&&on&&len(W)<.1&&!sb&&!v.bot)W=F;
      let ml=len(W);if(ml>1){W=mul(W,1/ml);ml=1}const go=ml>.08,hi=p.y-Math.max(map.hfast(p.x,p.z),0)>3.8;
      const bo=on&&sh&&go&&v.boost>.02;v.boosting=!!bo;const dr=sp0>7&&gr?Math.atan2(-dot(u,r),dot(u,f)):0;const sl=Math.abs(dr);v.drift=0;
      if(bo&&!v.shL&&v.boost>.3&&gr){v.boost-=.16;b.applyImpulse(mul(W,m*d.kick),true);v.kT=S.t;if(RK(v.o,'hang'))b.applyImpulse(V(0,m*10,0),true);ev('hkick',{p:{...p},d:W,own:me})}v.shL=sh?1:0;
      v.boost=clamp(v.boost+(bo?-h/2.6:h/11*(1+.5*S.R(v.o,'nitro'))+(sl>.5&&sl<2.6?h/9:0)+(v.air>.4?h/3:0)),0,1);
      const loose=S.t<(v.pun||0)||me&&S.myRope(),top=d.top*(v.topK||1)*(bo?1.27:1)*(v.flat>S.t?.5:1);
      if(gr){
        if(v.air>.25){ev('land',{v:v.landV,id:v.id,p:{...p},air:v.air,type:v.type});v.lastLand=v.landV}
        trickLand(v,inp,up,n,f,u);v.air=0;v.landV=0;v.groundN=n;v.lf=inp.f;v.lb=inp.b;v.ll=inp.l;v.lr=inp.r;v.lj=inp.jump;
        const vt=sub(u,mul(n,dot(u,n))),sp=len(vt);let a=V();
        if(go){let t=sub(W,mul(n,dot(W,n)));t=mul(norm(t),1);const al=dot(vt,t),pe=sub(vt,mul(t,al)),lp=len(pe);
          a=mul(t,ml*d.acc*(bo?1.7:1)*(loose?.4:al<0?1.5:clamp((top*Math.max(ml,.3)-al)/(top*.16),0,1)*(sb&&sp>3?Math.max(0,al/sp)**2:1)));
          if(sb&&!loose&&sp>3){const th=Math.atan2(lp,al),s=Math.min(th,d.carve*h*(sp>20?20/sp:1)),e=lp>.01?mul(pe,-1/lp):Q,ns=sp*(1-.16*s);
            const nv=add(mul(vt,Math.cos(s)*ns/sp),mul(norm(sub(e,mul(norm(vt),dot(e,norm(vt))))),Math.sin(s)*ns));b.applyImpulse(mul(sub(nv,vt),m),true)}
          else if(!loose)a=add(a,mul(pe,-d.grip*(kf||A?1:1.6)))}
        else if(sb)a=mul(vt,-Math.min(d.brake,sp/h*.5)/(sp||1));
        else if(!loose)a=mul(vt,-(on?d.coast+(sp<4?1.6:0):v.emp?1.2:6));
        if(sp>top*1.04&&!loose)a=add(a,mul(vt,-(sp-top)*.7/sp));
        // stands still on a gentle slope, slides down a steep one
        if((!go||!on)&&(sp<3||sb)&&(n.y>.95||sb||!on))a=add(a,sub(V(0,g,0),mul(n,g*n.y)));
        b.applyImpulse(mul(a,m*h),true);
        // flat over what the four jets feel
        const pit=clamp(Math.atan((T[2]+T[3]-T[0]-T[1])/6),-.7,.7),rol=clamp(Math.atan((T[1]+T[3]-T[0]-T[2])/3.4),-.7,.7);tq(r,I.x*(pit*95-wx*13));tq(f,I.z*(rol*95-wz*13));
        tq(up,I.y*(clamp(ang(v.hy,yawOf(f))*10,-d.turn,d.turn)-wy)*(on?16:3));
      }else{v.air+=h;let i=inp,ip=0,iy=0;if(A)A.jump&&(i={...i,jump:1});for(const [k,l] of [['f','lf'],['b','lb'],['l','ll'],['r','lr'],['jump','lj']])if(!inp[k])v[l]=0;
        if(v.bot){i=NOIN;v.lf=v.lb=v.ll=v.lr=0;const k=v.plan;if(k&&v.air>.15){if(Math.abs((v.tw||[0,0])[k.i])<k.to)i={...NOIN,[['b','l'][k.i]]:k.d>0?1:0,[['f','r'][k.i]]:k.d<0?1:0};else v.plan=null}}
        // high up a fresh key flips and spins it as any vehicle; a key held since the ground, or low over it, pushes
        if(on&&hi){ip=clamp((v.lb?0:i.b)-(v.lf?0:i.f),-1,1);iy=clamp((v.ll?0:i.l)-(v.lr?0:i.r),-1,1)}const tr=ip||iy;
        v.airB=on&&!v.bot&&inp.jump&&!v.lj?1:0;if(v.airB){const k=1-Math.exp(-1.7*h);b.applyImpulse(V(-u.x*k*m,0,-u.z*k*m),true)}
        else if(on&&go&&!tr&&!v.fl&&dot(u,W)<(bo?42:top))b.applyImpulse(mul(W,m*(bo?13:6)*h),true);
        tq(r,I.x*(ip*15-wx*(ip?2.6:3)));const sn=v.tw&&Math.abs(v.tw[1])>1;if(iy||v.bot||sn)tq(V(0,1,0),I.y*(iy*(v.bot?11:12)-w.y*(iy?2.2:2.4)));else tq(V(0,1,0),I.y*(clamp(ang(v.hy,yawOf(f))*7,-d.turn,d.turn)-w.y)*8);
        const L=cross(up,V(0,1,0));if(up.y>-.3){if(!ip)tq(r,dot(L,r)*I.x*12);tq(f,dot(L,f)*I.z*12)}tq(f,-wz*I.z*4);
        if(on&&(v.air>.25)){const k=v.tw??=[0,0];k[0]+=wx*h;if(iy||sn)k[1]+=wy*h}}
      b.applyImpulse(mul(u,-m*.0007*sp0*h),true);
      v.thr=go?1:0;v.rpm=lerp(v.rpm,on?.35+.45*clamp(sp0/d.top,0,1)+(go?.2:0)+(bo?.3:0):.05,h*7);v.load=0};
    return{}},
  view(Y){const {B,C,M,THREE,Mesh,puff,noise,distVol,rv,wr,map}=Y;
    const hull=new THREE.SphereGeometry(1,20,12),skirt=new THREE.TorusGeometry(1,.26,8,28),fan=new THREE.TorusGeometry(.62,.1,8,22),glow=new THREE.MeshBasicMaterial({color:0x8fe9ff});
    return{icon:{hover:'M12 3c3 0 5 1.500 6 4l4 3.500v3H2v-3L6 7c1-2.500 3-4 6-4zM12 5c-2 0-3.300 1-4 2.500h8C15.300 6 14 5 12 5zM1.500 15h21l-2 3h-17zM5 19.500h2V22H5zM11 19.500h2V22h-2zM17 19.500h2V22h-2z'},
      how:{hover:'<kbd>W</kbd><kbd>A</kbd><kbd>S</kbd><kbd>D</kbd> glide as you look <kbd>Space</kbd> brake, with a direction turn sharp <kbd>Shift</kbd> boost any way '},
      bake:1,model:{hover(g,d,tc){const t=new Y.Group(),k=new Mesh(skirt,M(0x24282c));k.rotation.x=Math.PI/2;k.scale.set(.88,1.62,1.05);k.position.y=-.3;k.castShadow=true;t.add(k);
        const h=new Mesh(hull,M(tc));h.scale.set(.98,.4,1.85);h.position.y=.02;h.castShadow=true;t.add(h);const w=new Mesh(hull,M(0x1d2830));w.scale.set(.5,.38,.72);w.position.set(0,.3,-.32);t.add(w);
        B(1.9,.05,.34,0xf6f0e2,0,.14,-1.02,t).rotation.x=.16;
        for(const s of [-1,1]){B(.12,.62,.7,tc,s*.68,.5,1.42,t).rotation.x=-.25;B(.3,.12,.9,0x24282c,s*.92,.1,.1,t)}
        const r=new Mesh(fan,M(0x24282c));r.position.set(0,.72,1.5);t.add(r);g.fan=B(1.12,.13,.05,0xf6f0e2,0,.72,1.5,t);
        const u=new Mesh(skirt,glow);u.rotation.x=Math.PI/2;u.scale.set(.74,1.42,.3);u.position.y=-.52;t.add(u);g.glow=u;g.tilt=t;g.add(t)}},
      // it leans into where it pushes, for show only
      pose:{hover(v,m,dt,paused){if(paused||!dt)return;const f=qrot(v.q,V(0,0,-1)),r=qrot(v.q,V(1,0,0)),o=m.v0||v.vel,a=mul(sub(v.vel,o),1/Math.max(dt,.008)),k=1-Math.exp(-7*dt),on=v.driver;m.v0={...v.vel};
        m.ax=lerp(m.ax||0,clamp(dot(a,r)/26,-1,1),k*.5);m.az=lerp(m.az||0,clamp(dot(a,f)/26,-1,1),k*.5);const g=m.tilt;g.rotation.z=-m.ax*.38-clamp(dot(v.vel,r)/30,-1,1)*.13;g.rotation.x=-m.az*.2;g.position.y=on?Math.sin(Y.S.t*2.6+v.id)*.035:0;m.fan.rotation.z+=dt*(on?14+v.speed*.8:0);m.glow.visible=on&&!v.emp}},
      vfx:{hover(v,dt){if(!v.driver||v.emp)return;const p=v.rp||v.pos,g=map.hfast(p.x,p.z),w=g<0,y=Math.max(g,0);if(p.y-y<2.4&&Math.random()<dt*(w?26:9)*(.35+v.speed/18)){const a=Math.random()*6.3,s=w?5:3.5;puff(V(p.x+Math.cos(a)*1.2,y+.15,p.z+Math.sin(a)*1.7),add(mul(v.vel,.25),V(Math.cos(a)*s,w?1.8:.5,Math.sin(a)*s)),w?'#e6f6ff':'#cdbb92',w?.6:.7,.7,{a:w?.6:.35,grav:w?6:0})}
        if(v.boosting){const u=mul(v.vel,-1/(len(v.vel)||1));puff(add(p,mul(u,1.7)),add(mul(v.vel,.6),rv(1)),Math.random()<.5?'#c8f6ff':'#6fd3ff',.45,.2,{a:1,grav:0})}
        if(v.airB)for(const x of [-1,1])puff(add(p,qrot(v.q,V(x,0,1.4))),mul(v.vel,.35),'#ffffff',.35,.35,{a:.5,grav:0})}},
      ev(e,p,vol){const {tone}=Y;if(e.k==='hbomb'){for(let i=0;i<10;i++)puff(e.p,V(0,.4,0),i%2?'#ff5a45':'#ffc33d',.9,.7,{a:1,grav:0});tone(900,1500,.6,.15*(vol??1),'square');return}
        if(e.k==='hpress'){for(let i=0;i<8;i++){const a=i*.785,r=2+e.n*2;puff(V(e.p.x+Math.cos(a)*r,e.p.y,e.p.z+Math.sin(a)*r),V(-Math.cos(a)*r*1.6,0,-Math.sin(a)*r*1.6),'#8fe9ff',.4,.5,{a:.9,grav:0})}tone(200+e.n*140,260+e.n*160,.15,.12*(vol??1));return}
        if(e.k!=='hkick')return;noise(.22,2600,500,.35*(vol??1));for(let i=0;i<8;i++)puff(add(e.p,mul(e.d,-1.4)),add(mul(e.d,-9),rv(4)),'#c8f6ff',.5,.35,{a:.8,grav:0})}}}
});
