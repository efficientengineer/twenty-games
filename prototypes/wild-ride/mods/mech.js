// The mech: walks and strafes slowly up anything, crouches on Space and leaps where you look, drops with Space in the air and stomps
MOD('mech',{
  veh:{mech:{name:'Mech',mass:2900,half:[.9,1.1,.9],hub:-.9,com:-.5,r:.3,rest:.4,hp:395,mountPos:[[0,2.02,.1]],seat:[0,1,0],cam:[10.5,6],look:1,brk:'Leap',lab:(v,S)=>v.ground||S.R(v.o,'sprung')&&!v.dj?'Leap':'Drop',slot:0,
    top:18,run:1.3,back:.8,leap:[13,29],full:.8,wait:.3,air:11,push:12,drop:34,st:[34,105],sr:[5,4],
    tree:2,treeLoss:.08,treeHurt:0,crash:[10,1.5],ramD:4.5,unitD:[2,.3],rmD:4,shove:.7,dot:11,snd:[40,1.6],
    how:'<kbd>W</kbd><kbd>A</kbd><kbd>S</kbd><kbd>D</kbd> walk <kbd>Space</kbd> hold and let go to leap, look up to go higher, press in the air to drop <kbd>Shift</kbd> run, jets in the air <kbd>Mouse</kbd> aim and shoot <kbd>R</kbd> zoom <kbd>F</kbd> get out'}},
  cards:{mech:{t:'veh',n:'Mech',d:'Slow, but climbs anything. Hold Space to leap on rivals',i:'walker'},
    sprung:{t:'va',q:'mech',n:'Second leap',d:'Press Space in the air to leap a second time',i:'jet'},
    magma:{t:'va',q:'mech',mt:1,n:'Magma boots',d:'Landing sets the ground on fire',i:'flame'},
    highgr:{t:'va',q:'mech',n:'High ground',d:'Up to 90% more damage to rivals below you',i:'crown'},
    brace:{t:'va',q:'mech',n:'Brace',d:'Crouching: fires 50% faster, you take half damage',i:'shield'},
    kanga:{t:'va',q:'mech',n:'Kangaroo',d:'Leap right after landing: further and more damage each time',i:'bolt'}},
  sim(X){const {S,P,map,h,DT,ev,TUNE,VEH,ENEMY}=X,H=1.5,D=VEH.mech,FALL=1.35,A=Math.PI/180,flat=v=>V(v.x,0,v.z),has=(v,k)=>S.R(v.o,k),row=v=>has(v,'kanga')&&v.cn||0;
    Object.assign(X.AUG,{sprung:{},magma:{},kanga:{},
      highgr:{hit(i,s,k,o,p,D){const v=X.rideOf(i),e=v?v.pos.y-p.y-4:0;if(e>0){X.deal(i,k,o,D/(s.pw||1)*Math.min(.9,e/14),'gun');S.sig(i,'highgr',e>4?p:0)}}},
      brace:{stat(i,s){if(X.rideOf(i)?.ch>.25)s.rate*=1.5},hurt(i,v,d,why){if(v.ch>.25&&why!=='crash')return d*.5}}});
    // the arc of a leap, the same sums as the flight: points every .06 s until it meets the ground
    const arc=S.mechArc=(p,u,g=TUNE.gravity)=>{const L=[p],t=.06;let q=p,w=u;for(let i=0;i<110;i++){w=V(w.x,w.y-g*(w.y<0?FALL:1)*t,w.z);q=add(q,mul(w,t));const y=Math.max(map.hfast(q.x,q.z),-.5)+H;if(q.y<y&&i>2){q.y=y;L.push(q);break}L.push(q)}return L};
    const grav=v=>TUNE.gravity*v.body.gravityScale(),keys=(v,inp)=>{const y=v.hy,F=V(-Math.sin(y),0,-Math.cos(y)),x=v.bot?v.sf||0:inp.r-inp.l,z=inp.f-inp.b,l=Math.max(1,Math.hypot(x,z));return{F,z:z/l,m:V((F.x*z-F.z*x)/l,0,(F.z*z+F.x*x)/l)}};
    // where a leap goes: along the keys, or straight ahead without any; looking up or down makes it steep or flat
    const aim=S.mechAim=(v,inp,c)=>{const k=keys(v,inp),d=v.bl?v.bl.d:len(k.m)>.2?norm(k.m):k.F,e=v.bl?v.bl.e:clamp(38*A+(S.aim?S.aim.pitch+.04:0)*1.15,14*A,80*A),s=v.bl?v.bl.s:lerp(...D.leap,c)*(1+.07*row(v)),w=s*Math.cos(e),o=v.body.linvel();return V(d.x*Math.max(w,Math.min(o.x*d.x+o.z*d.z,34)*Math.cos(e)),s*Math.sin(e),d.z*Math.max(w,Math.min(o.x*d.x+o.z*d.z,34)*Math.cos(e)))};
    function leap(v,inp){const c=v.ch;v.cj=row(v);const u=aim(v,inp,c),p=v.body.translation();v.ch=0;v.body.setLinvel(u,true);v.ground=false;v.air=.01;v.up=S.t+.2;v.lp=1;v.pk=p.y;v.latJ=1;v.tw=null;ev('mleap',{p:{...p},c,id:v.id})}
    function land(v,p,vel,wet){const g=grav(v),fall=Math.max(0,(v.pk??p.y)-p.y),imp=Math.max(0,-vel.y),s=clamp((Math.sqrt(2*g*fall)*.5+imp*.5-6)/19,0,1);v.imp=imp;v.lcT=S.t+D.wait;v.lp=v.dj=0;v.lnT=S.t;if(v.bot)v.ai.way=null,v.ai.kt=0,v.bl=null;
      if(s>0&&!wet&&(v===P.vehicle||v.bot)){if(!v.bot)P.safe=0;const r=D.sr[0]+D.sr[1]*s,q=V(p.x,p.y-H+.6,p.z);X.area(v.o,q,r,(D.st[0]+D.st[1]*s)*(1+.22*(v.cj||0))*X.atkOf(v.o)*(1+.6*S.R(v.o,'ram')));ev('stomp',{p:q,r,s,id:v.id});if(has(v,'magma'))for(let i=0;i<9+9*s;i++){const a=i*2.4,l=r*Math.sqrt(i/18),x=wr(q.x+Math.cos(a)*l),z=wr(q.z+Math.sin(a)*l);S.fire.push({x,y:map.hfast(x,z)+.3,z,o:v.o,t:S.t+5,d:24*X.atkOf(v.o)})}}else if(imp>3)ev('land',{v:imp,id:v.id,p:{...p},air:v.air,type:v.type})}
    X.DRV.mech=(v,inp)=>{const b=v.body,edge=inp.jump&&!v.jp;v.jp=inp.jump;if(X.pre(v,inp)){v.ch=v.buf=v.lp=v.cgT=0;v.pk=-99;v.hy=v.bot?undefined:v.hy;return}
      const p=b.translation(),q=b.rotation(),vel=b.linvel(),g=grav(v),me=v===P.vehicle&&!v.bot,f0=qrot(q,V(0,0,-1)),on=v.driver&&!v.emp;v.hy??=Math.atan2(-f0.x,-f0.z);if(me&&S.aim)v.hy=S.aim.yaw;else v.hy+=clamp(inp.l-inp.r,-1,1)*3.2*h;
      if(!(v.cgT>S.t)){v.cgT=S.t+.4;v.col.setCollisionGroups(X.G(X.VEHICLE,X.STATIC|X.VEHICLE|X.TRAIN))} // the legs carry it over the ground, the box only meets solid things
      const {F,z,m}=keys(v,inp),go=len(m)>.1,vh=flat(vel),sp=len(vh),loose=S.t<(v.pun||0)||v.pw&&!v.pw.on||me&&!!S.myRope();
      // what it stands on: under it, and just ahead, so it steps up on walls, rocks and wrecks
      if((v.gk=!v.gk)||v.gy===undefined){const y=p.y+1.3,l=sp>1?1/sp+.12:0;v.gy=X.groundAt(p.x,p.z,y,b);if(l){const x=p.x+vh.x*l,z=p.z+vh.z*l,a=X.groundAt(x,z,y,b);if(a>map.hfast(x,z)+.4)v.gy=Math.max(v.gy,a)}}
      const T=map.hfast(p.x,p.z),n=v.gy<T+.5?map.normal(p.x,p.z):V(0,1,0),st=Math.min(2.5,Math.hypot(n.x,n.z)/n.y),hy=v.gy+H+st*.15,ff=-(n.x*vel.x+n.z*vel.z)/n.y,wet=p.y<-.7?1:p.y<H-.4?(T<0?.5:0):0;v.wet=wet;
      const gnd=S.t>(v.up||0)&&p.y<hy+(v.ground?1.5:.02)&&vel.y<ff+(v.ground?9:4)&&!(loose&&vel.y>3);
      const bo=on&&inp.shift&&v.boost>.02&&(go||!gnd)&&!v.bot;v.boosting=!!bo;v.boost=clamp(v.boost+(bo?-h/(gnd?3:1.7):gnd?h/9*(1+.5*S.R(v.o,'nitro')):0),0,1);
      if(edge&&!gnd&&!v.ch&&!v.dj&&!v.fl&&on&&has(v,'sprung')&&p.y>hy+1.5||v.bj){v.bj=0;v.dj=1;v.ch=.62;v.fl=v.sup=0;leap(v,inp);v.lastV=b.linvel();return turn(v,q)}
      if(gnd&&v.air===0)v.dj=0;if(edge)v.ch||(gnd&&S.t>=(v.lcT||0)?v.ch=.001:v.buf=gnd||p.y+vel.y*.28<hy||!v.lp&&!v.fl&&v.air<.5&&p.y<hy+4?1:0);
      if(!inp.jump&&!v.bl)v.buf=0;if(gnd&&S.t>=(v.lcT||0)&&(v.buf&&inp.jump||(v.bl||v.bc)&&!v.ch)){v.ch=.001;v.buf=0}
      if(v.ch===.001)v.cn=has(v,'kanga')&&S.t-(v.lnT??-9)<.75?Math.min(4,(v.cj||0)+1):0;
      if(v.ch){const c=v.ch;v.ch=Math.min(1,c+h/D.full*(v.cn?1.7:1));if(me&&(c*8|0)<(v.ch*8|0))ev('charge',{c:v.ch});if(!on||!gnd&&v.air>.3)v.ch=0;else if(v.bot&&!v.bl&&!v.bc)v.ch=0;else if(v.bl?v.ch>=v.bl.c:v.bot?0:!inp.jump){leap(v,inp);v.lastV=b.linvel();return turn(v,q)}}
      if(gnd){
        if(!v.ground&&v.air>.12){const a=v.air;v.landV=-vel.y;X.trickLand(v,inp,V(0,1,0),n,f0,vel);land(v,p,vel,wet)}v.ground=true;v.air=v.landV=0;v.pk=p.y;v.latJ=inp.jump;v.airB=0;v.groundN=n;if(v.sup&&!inp.f)v.sup=0;
        let x=vel.x,y=ff,k=vel.z;if(!v.sup&&!loose){const top=D.top*(bo?D.run:1)*(v.ch?.6:1)*(wet?wet===1?.35:.7:1)*(v.flat>S.t?.6:1)*(z<0?D.back:1)*lerp(1,n.y,ff>0?.75:0),a=sub(mul(on?m:V(),top),vh),l=len(a),c=(sp>top*1.12&&go?13:go?42:v.driver?36:20)*h,s=Math.min(l*10*h,c)/(l||1);x+=a.x*s;k+=a.z*s}
        b.setLinvel(V(x,clamp(y+(hy-p.y)*15,-32,26)+g*h,k),true)
      }else{if(v.ground){v.wk=v.soft<S.t+6.8&&!v.sup&&!v.fl&&!loose&&vel.y<30;if(v.wk&&vel.y>1.5)vel.y=1.5}if(loose||bo||v.lp||v.fl)v.wk=0; // walking off something it drops, it never floats
        v.ground=false;v.air+=h;v.pk=Math.max(v.pk??p.y,p.y);v.landV=Math.max(v.landV,-vel.y);if(!inp.jump)v.latJ=0;
        const br=v.airB=on&&(v.bot?v.bd:inp.jump&&!v.latJ&&!v.buf&&!v.ch)?1:0;
        if(!v.fl){let a=V();if(v.wk)a.y-=g*1.2;else if(v.lp&&vel.y<0&&!loose)a.y-=g*(FALL-1);if(br){const k=5;a=V(-vel.x*k,-D.drop*(vel.y>-34?1:0),-vel.z*k);v.soft=0;v.wk=0}
          else if(on){const w=v.bot&&v.bl?v.bl.w||V():m;if(len(w)>.1&&dot(vh,w)<(loose?0:19))a=add(a,mul(w,D.air));if(bo){const d=go?m:F;if(dot(vh,d)<28)a=add(a,mul(d,D.push));if(vel.y<3)a.y+=g*(vel.y<-4?1.5:.9)}}
          b.setLinvel(add(vel,mul(a,h)),true)}}
      if(wet===1)b.setLinvel(mul(b.linvel(),1-h*1.5),true);
      // no faster into a cliff than the legs can lift it up there
      {const u=b.linvel(),t=.07,r=map.hfast(p.x+u.x*t,p.z+u.z*t)-(p.y-H);if(r>1.6){const k=Math.max(.06,1.6/r);b.setLinvel(V(u.x*k,Math.max(u.y,v.ground?20:u.y),u.z*k),true)}}
      v.fwd=dot(vel,F);v.speed=len(vel);v.beta=v.drift=v.slip=0;v.rt=0;v.thr=go?1:0;v.nGround=gnd?2:0;v.rpm=lerp(v.rpm||0,v.ch?.5+v.ch*1.6:bo?1.1:gnd?sp/40+.1:.3,h*9);turn(v,q)};
    function turn(v,q){const y=qyaw(v.hy),e=qmul(y,{x:-q.x,y:-q.y,z:-q.z,w:q.w}),o=e.w<0?-2:2;let w=mul(V(e.x,e.y,e.z),o*16);const l=len(w);if(l>11)w=mul(w,11/l);v.body.setAngvel(w,true)}
    const qyaw=y=>({x:0,y:Math.sin(y/2),z:0,w:Math.cos(y/2)}),qmul=(a,b)=>({x:a.w*b.x+a.x*b.w+a.y*b.z-a.z*b.y,y:a.w*b.y-a.x*b.z+a.y*b.w+a.z*b.x,z:a.w*b.z+a.x*b.y-a.y*b.x+a.z*b.w,w:a.w*b.w-a.x*b.x-a.y*b.y-a.z*b.z});
    // the push that lands on T, the flattest arc that clears the hills between. null when it can't get there
    function plan(v,T){const p=v.pos,x=wr(T.x-p.x),z=wr(T.z-p.z),R=Math.hypot(x,z),dy=Math.max(T.y??map.hfast(T.x,T.z),0)+H-p.y,g=grav(v);if(R<9)return null;
      for(const e of [36*A,50*A,66*A]){const C=Math.cos(e),Q=Math.sin(e),rng=s=>{const k=(s*Q)**2/(2*g);return k<dy+.5?-1:s*C*(s*Q/g+Math.sqrt(2*(k-dy)/(g*FALL)))};let a=D.leap[0],b=D.leap[1];if(rng(b)<R)continue;for(let i=0;i<12;i++){const s=(a+b)/2;rng(s)<R?a=s:b=s}
        const d=V(x/R,0,z/R),L=arc({...p},V(d.x*b*C,b*Q,d.z*b*C),g),l=L.at(-1);if(Math.hypot(wr(l.x-T.x),wr(l.z-T.z))>6)continue;return{d,e,s:b,c:clamp((b-D.leap[0])/(D.leap[1]-D.leap[0]),.15,1),t:L.length*.06}}return null}
    // bots: onto a rival or a pack, away when outgunned, to a hill with a view of the target, else along the road over what is in between
    function think(v){const a=v.ai,p=v.pos;if(!v.driver||v.emp||v.ic||v.pw){v.bl=v.pw?v.bl:null;return}
      if(S.t>(v.nfT||0)){v.nfT=S.t+.4;v.nf=0;X.foesNear(v.o,p.x,p.z,45,(k,o,x,z)=>{if(k!=='c'&&Math.hypot(wr(x-p.x),wr(z-p.z))<45)v.nf=1})}v.bc=has(v,'brace')&&v.nf&&!a.f&&v.ground?1:0;
      v.sf=!v.ch&&v.ground&&!a.f&&v.nf?Math.sin(S.t*2.1+v.id)>0?1:-1:0;
      if(v.bl&&!v.ground&&v.air>.1){
        if(!v.dj&&has(v,'sprung')&&v.vel.y<0){let T=v.bl.T;const e=a.way?.at(-1);if(!v.bl.k&&e&&X.dxz(e,p)>70){const x=wr(e.x-p.x),z=wr(e.z-p.z),l=Math.hypot(x,z);T={x:wr(p.x+x/l*50),z:wr(p.z+z/l*50)};T.y=map.hfast(T.x,T.z)}if(X.dxz(T,p)>14&&T.y>.4){const L=plan(v,T);if(L){v.bl={...L,T,k:v.bl.k};v.bj=1;return}}}
        const T=v.bl.k&&X.spotOf(v.bl.k)||v.bl.T,x=wr(T.x-p.x),z=wr(T.z-p.z),l=Math.hypot(x,z)||1,u=v.vel,t=l/Math.max(6,Math.hypot(u.x,u.z));v.bl.w=l>3?V(clamp(x/l-u.x/40,-1,1),0,clamp(z/l-u.z/40,-1,1)):V();v.bd=v.bl.k&&l<4.5&&p.y-(T.y||0)>4||!v.bl.k&&l<3&&p.y-(T.y||0)>6?1:v.bd&&1;return}v.bd=0;
      if(!v.ground||v.bl||S.t<(v.bT||0))return;v.bT=S.t+.35+X.rand()*.3;const go=(T,k)=>{const L=plan(v,T);if(!L||T.y===undefined&&map.hfast(T.x,T.z)<.4)return 0;v.bl={...L,T:{...T,y:T.y??map.hfast(T.x,T.z)},k};v.bT=S.t+(has(v,'kanga')?.2:1.8+X.rand()*1.6);return 1};
      if(a.og>=200&&a.goal>=200&&a.goal<400)return;
      if(a.dg&&a.fp){const x=wr(a.fp.x-p.x),z=wr(a.fp.z-p.z),l=Math.hypot(x,z)||1;if(go({x:wr(p.x+x/l*42),z:wr(p.z+z/l*42)}))return}
      let B=null,b=0;X.foesNear(v.o,p.x,p.z,56,(k,o,x,z,r,air)=>{if(k==='c'||k==='p'||air||k==='e'&&!ENEMY[o.type].spd)return;const R=Math.hypot(wr(x-p.x),wr(z-p.z));if(R<13||R>56)return;let s=k==='v'?o.hp<140?5:3.4:0;if(k==='e')X.foesNear(v.o,x,z,6,(K,q,X1,Z1,r,w)=>{if(K==='e'&&!w&&Math.hypot(wr(X1-x),wr(Z1-z))<6)s+=ENEMY[q.type].hp>400?1.2:.8});s*=1.3-R/90;if(s>b){b=s;B=[k,o,x,z]}});
      if(B&&b>2.2&&X.rand()<.75){const [k,o,x,z]=B,u=k==='v'?o.vel:V(o.vx||0,0,o.vz||0),t=D.full*.7+2.2,T={x:wr(x+u.x*t*.8),z:wr(z+u.z*t*.8)};v.safe=0;if(go({...T,y:Math.max(0,map.hfast(T.x,T.z))},[k,o]))return}
      const pr=S.vehicles.find(o=>o.o!==v.o&&o.driver&&X.dxz(o.pos,p)<70&&X.dxz(o.pos,p)>25);
      if(pr&&X.rand()<(has(v,'highgr')?.85:.35)){let q=null,m=p.y-H+5;for(let i=0;i<12;i++){const t=i*Math.PI/6+v.id,r=24+i%3*11,x=wr(p.x+Math.cos(t)*r),z=wr(p.z+Math.sin(t)*r),y=map.hfast(x,z);if(y>m&&X.dxz({x,z},pr.pos)<62){m=y;q={x,z}}}if(q&&go(q))return}
      const w=a.way;if(!w||!a.f||a.goal>=300&&a.goal<400)return;const e=w.at(-1),R=e?X.dxz(e,p):0;if(R<38)return;let q=null;for(let i=a.k;i<w.length&&i<a.k+6;i++){const r=X.dxz(w[i],p);if(r>28&&r<58)q=w[i]}
      if(!q&&w[a.k]&&X.dxz(w[a.k],p)>=58){const x=wr(w[a.k].x-p.x),z=wr(w[a.k].z-p.z),l=Math.hypot(x,z);q={x:wr(p.x+x/l*46),z:wr(p.z+z/l*46)}}if(q&&X.dxz(e,q)<R-15)go({x:q.x,z:q.z})}
    return{step(){for(const v of S.vehicles)if(v.type==='mech'&&v.bot&&!v.remote&&v.alive&&v.ai)think(v)},
      // others see the crouch before the leap
      out(){let o=null;for(const v of S.vehicles)if(v.type==='mech'&&!v.remote&&v.ch)(o??=[]).push(v.id,Math.round(v.ch*9));return o},
      in(seat,L){for(const v of S.vehicles)if(v.type==='mech'&&v.remote&&v.src===seat){const i=Array.isArray(L)?L.findIndex((x,j)=>j%2===0&&x===v.id):-1;v.ch=i<0?0:clamp(+L[i+1]/9||0,0,1)}}}},
  view(Y){const {THREE,scene,Mesh,Group,puff,blast,chunk,tone,noise,distVol,rv,hoop,solid,map}=Y,H=1.5,HX=.62,HY=.12,L1=1.05,L2=1.2,Q=new THREE.Quaternion(),Qi=new THREE.Quaternion(),UP=new THREE.Vector3(0,1,0),W=new THREE.Vector3(),mt=new THREE.MeshLambertMaterial({vertexColors:true,flatShading:true}),GC={};
    // many coloured blocks as one shape, so a mech is seven draw calls
    const blk=(g,c,x=0,y=0,z=0,rx=0,ry=0,rz=0,s=[1,1,1])=>{g=g.toNonIndexed();g.applyMatrix4(new THREE.Matrix4().compose(new THREE.Vector3(x,y,z),new THREE.Quaternion().setFromEuler(new THREE.Euler(rx,ry,rz)),new THREE.Vector3(...s)));const k=new THREE.Color(c),n=g.attributes.position.count,a=new Float32Array(n*3);for(let i=0;i<n;i++)a.set([k.r,k.g,k.b],i*3);g.setAttribute('color',new THREE.BufferAttribute(a,3));return g},
      join=L=>{const g=new THREE.BufferGeometry();for(const k of ['position','normal','color']){const n=L.reduce((s,q)=>s+q.attributes[k].array.length,0),a=new Float32Array(n);let i=0;for(const q of L){a.set(q.attributes[k].array,i);i+=q.attributes[k].array.length}g.setAttribute(k,new THREE.BufferAttribute(a,3))}return g},
      bx=(w,h,d)=>new THREE.BoxGeometry(w,h,d),cy=(a,b,h,n=8)=>new THREE.CylinderGeometry(a,b,h,n);
    const DK=0x2b3138,GR=0x5b646d,CR=0xf1efe4,YE=0xffc33d,GL=0x9ff0ff;
    const geo=tc=>GC[tc]??={
      body:join([blk(cy(.5,.4,.42),GR,0,.12,0),blk(cy(.34,.34,1.5),DK,0,.12,0,0,0,Math.PI/2),
        blk(cy(.72,1.02,.62),tc,0,.78,0,0,Math.PI/8,0,[1,1,1.12]),blk(cy(.98,.72,.62),tc,0,1.38,0,0,Math.PI/8,0,[1.02,1,1.12]),blk(cy(.6,.96,.2),CR,0,1.78,.05,0,Math.PI/8,0,[1,1,1.12]),
        blk(bx(1.16,.42,.4),DK,0,1.32,-.92,-.18),blk(bx(.92,.13,.1),GL,0,1.35,-1.13,-.18),blk(bx(.5,.24,.3),GR,0,.82,-1,.35),
        ...[-1,1].flatMap(s=>[blk(cy(.36,.36,.34),DK,s*1.12,1.36,.05,0,0,Math.PI/2),blk(bx(.46,.74,1.02),tc,s*1.42,1.34,.08,0,0,s*-.1),blk(bx(.5,.16,1.06),CR,s*1.44,1.76,.08,0,0,s*-.1),blk(cy(.13,.13,1),DK,s*1.42,1.14,-.8,Math.PI/2),blk(cy(.18,.18,.24),YE,s*1.42,1.14,-1.2,Math.PI/2),
          blk(cy(.24,.17,.8),GR,s*.42,1.2,1.12,.25),blk(cy(.17,.27,.26),DK,s*.42,.74,1.0,.25)]),
        blk(bx(.05,.8,.05),DK,.5,2.2,.5),blk(bx(.12,.12,.12),YE,.5,2.6,.5)]),
      thigh:join([blk(bx(.36,L1*.86,.46),tc,0,L1*.5,0),blk(cy(.27,.27,.46),DK,0,0,0,0,0,Math.PI/2),blk(bx(.4,.2,.5),CR,0,L1*.72,0)]),
      shin:join([blk(bx(.24,L2*.92,.3),GR,0,L2*.5,0),blk(cy(.22,.22,.42),YE,0,0,0,0,0,Math.PI/2),blk(bx(.3,L2*.42,.12),tc,0,L2*.5,.18),blk(cy(.05,.05,L2*.7),CR,0,L2*.45,-.2)]),
      foot:join([blk(bx(.5,.16,.62),DK,0,.1,.02),blk(bx(.2,.15,.5),tc,-.17,.1,-.46,.1,.16),blk(bx(.2,.15,.5),tc,.17,.1,-.46,.1,-.16),blk(bx(.2,.14,.3),tc,0,.1,.42),blk(cy(.15,.2,.2),GR,0,.24,0)])};
    const frac=x=>x-Math.floor(x),ez=x=>x*x*(3-2*x),gh=(x,z,b)=>{const y=map.hfast(x,z);return Math.abs(y-b)>1.3?b:y};
    const bone=(m,a,b)=>{m.position.set(a.x,a.y,a.z);W.set(b.x-a.x,b.y-a.y,b.z-a.z);const l=W.length()||1;W.multiplyScalar(1/l);m.quaternion.setFromUnitVectors(UP,W)};
    function pose(v,m,dt,paused){const S=Y.S,p=v.rp,u=v.vel,sp=Math.hypot(u.x,u.z);let G=v.lg;if(!G||paused&&!G)G=v.lg={ph:0,sq:0,sv:0,px:0,pr:0,ax:0,az:0,b:0,f:[-1,1].map(s=>({s,sw:0,x:p.x+s*.6,y:p.y-H,z:p.z,L:V(s*.6,-H,0)}))};if(paused)dt=0;
      Q.copy(m.quaternion);Qi.copy(Q).invert();const loc=(x,y,z)=>{W.set(wr(x-p.x),y-p.y,wr(z-p.z)).applyQuaternion(Qi);return V(W.x,W.y,W.z)},out=o=>{W.set(o.x,o.y,o.z).applyQuaternion(Q);return V(p.x+W.x,p.y+W.y,p.z+W.z)};
      const up=v.remote?p.y-Math.max(map.hfast(p.x,p.z),-9)-H>.55:!v.ground&&v.air>.06,air=up&&!v.ic,lu=loc(p.x+u.x,p.y,p.z+u.z);
      if(v.remote){if(air){G.at=(G.at||0)+dt;G.vy=Math.min(G.vy||0,u.y)}else if(G.at>.6&&G.vy<-9){const s=clamp((-G.vy-6)/22,0,1);stomp({p:V(p.x,p.y-H+.5,p.z),r:5+4*s,s},distVol(p));v.imp=-G.vy;G.at=G.vy=0}else G.at=G.vy=0}
      if(G.air&&!air){G.sv+=Math.min(9,(v.imp||6)*.34);v.imp=0;for(const f of G.f){const o=out(V(f.s*.72,-H,-.1));f.x=o.x;f.z=o.z;f.y=gh(o.x,o.z,p.y-H);f.sw=0}}G.air=air;
      // the body on its spring: low while it charges, down on landing, a dip with every step
      const ch=v.ch||0,tg=ch*.72;G.sv+=((tg-G.sq)*190-G.sv*17)*dt;G.sq=clamp(G.sq+G.sv*dt,-.25,.95);
      if(v.ic){for(const f of G.f)f.L=V(f.s*.6,-H+.05,f.s*.55)}
      else if(air){const up=u.y>1&&v.air<.9?1:0,dn=clamp(-u.y/14,0,1);for(const f of G.f){const t=v.airB?V(f.s*.5,-1.75,-.1):up?V(f.s*.5,-1.85,.75+f.s*.12):V(f.s*lerp(.62,.72,dn),lerp(-1.0,-1.6,dn),lerp(.35,-.35,dn)+f.s*.16),k=1-Math.exp(-dt*9);f.L=add(f.L,mul(sub(t,f.L),k));const o=out(f.L);f.x=o.x;f.y=o.y;f.z=o.z}}
      else{const st=2.4+sp*.26,du=clamp(2.3/st,.3,.62),cyc=st/Math.max(sp,.1);if(sp>.8)G.ph+=dt/cyc;
        G.f.forEach((f,i)=>{const h=out(V(f.s*(.62-.012*sp),-H,0)),b=p.y-H;if(sp<=.8){if(f.sw>0&&!f.id){f.id=1;f.u=0;f.o=V(f.x,f.y,f.z)}if(!f.id&&!G.f[1-i].id&&Math.hypot(wr(f.x-h.x),wr(f.z-h.z))>.32){f.id=1;f.u=0;f.o=V(f.x,f.y,f.z)}
            if(f.id){f.u=Math.min(1,f.u+dt/.22);const k=ez(f.u);f.x=f.o.x+wr(h.x-f.o.x)*k;f.z=f.o.z+wr(h.z-f.o.z)*k;f.y=lerp(f.o.y,gh(h.x,h.z,b),k)+Math.sin(k*Math.PI)*.28;if(f.u>=1){f.id=f.sw=0;step(v,f,.35)}}}
          else{f.id=0;const q=frac(G.ph+i*.5);if(q<du){if(f.sw){f.sw=0;f.y=gh(f.x,f.z,b);step(v,f,clamp(sp/20,.4,1));G.sv+=.5+sp*.045}}else{if(!f.sw){f.sw=1;f.o=V(f.x,f.y,f.z)}const k=(q-du)/(1-du),t=(1-k)*(1-du)*cyc+du*cyc*.5,x=h.x+u.x*t,z=h.z+u.z*t,e=ez(k);f.x=f.o.x+wr(x-f.o.x)*e;f.z=f.o.z+wr(z-f.o.z)*e;f.y=lerp(f.o.y,gh(x,z,b),e)+Math.sin(k*Math.PI)*(.38+sp*.022)}}
          f.L=loc(f.x,f.y,f.z)})}
      // it leans into the way it goes
      const k=1-Math.exp(-dt*7),lx=air?clamp(u.y/40,-.35,.35)*(v.airB?0:1):clamp(-lu.z/60,-.12,.3)+ch*.16,lz=clamp(lu.x/70,-.2,.2);G.px=lerp(G.px,-lx,k);G.pr=lerp(G.pr,-lz,k);
      const by=-G.sq+(sp>.8&&!air&&!v.ic?Math.abs(Math.sin(G.ph*Math.PI*2))*.07:0)+(ch>=1?(Math.random()-.5)*.035:0),bm=m.bm;bm.position.y=by;for(const c of m.children)if(c!==bm&&!m.legs.some(l=>l.includes(c)))c.position.y=(c.userData.y0??=c.position.y)+by;bm.rotation.set(G.px,0,G.pr+(sp>.8&&!air?Math.sin(G.ph*Math.PI*2)*.035:0));
      // two bones, the knee points backwards
      G.f.forEach((f,i)=>{const l=m.legs[i],hp=V(f.s*HX,HY+by,0);let t=add(f.L,V(0,.26,0)),d=sub(t,hp),D=len(d)||.01;if(D>L1+L2-.03){d=mul(d,(L1+L2-.03)/D);D=L1+L2-.03;t=add(hp,d)}D=Math.max(D,.35);const n=mul(d,1/D),a=(L1*L1-L2*L2+D*D)/(2*D),h=Math.sqrt(Math.max(0,L1*L1-a*a));let o=sub(V(0,.15,1),mul(n,dot(V(0,.15,1),n)));o=norm(o);const kn=add(add(hp,mul(n,a)),mul(o,h));
        bone(l[0],hp,kn);bone(l[1],kn,t);l[2].position.set(t.x,t.y-.26,t.z);l[2].rotation.set(air?.5-clamp(-u.y/20,0,.5):f.sw?-.35*Math.sin(frac(G.ph+i*.5)*6.28):0,0,0)})}
    const step=(v,f,k)=>{const d=distVol(v.pos)*(v===Y.S.player.vehicle?1:.6);if(d<.05)return;tone(62,30,.1,.34*k*d);noise(.05,900,500,.45*k*d,'bandpass',1.5);if(d>.25)for(let i=0;i<3;i++)puff(V(f.x,f.y+.1,f.z),V((Math.random()-.5)*3,.7,(Math.random()-.5)*3),f.y<.05?'#dff':'#b9a67c',.45*k+.2,.5,{a:.5})};
    // a flat ring that runs out over the ground
    const RG=[0,1,2,3].map(()=>{const m=new Mesh(hoop(.03,40),solid({color:0xffe2a8}));m.rotation.x=-Math.PI/2;m.visible=false;scene.add(m);return{m,t:0,r:1}});let ri=0;
    function stomp(e,vol){const p=e.p,s=e.s,q=RG[ri=(ri+1)%4];q.t=.38;q.r=e.r;q.m.position.set(p.x,p.y,p.z);q.m.visible=true;blast(V(p.x,p.y-.3,p.z),e.r*.38,0xffd9a0,.2);noise(.35+.3*s,600,34,(.5+.7*s)*vol);tone(95-25*s,22,.3+.3*s,(.45+.5*s)*vol);
      const n=Math.round(12+16*s);for(let i=0;i<n;i++){const a=i/n*6.283,c=Math.cos(a),z=Math.sin(a);puff(V(p.x+c*1.6,p.y,p.z+z*1.6),V(c*e.r*2.3,1.6+s*2,z*e.r*2.3),'#c9b68c',1+.5*s,.6)}for(let i=0;i<4+8*s;i++)chunk(p,add(rv(9),V(0,5+4*s,0)),'#8d7c5a',.16+Math.random()*.22,1.4)}
    // the arc while you charge, and the circle it will hit
    const N=16,ln=new THREE.InstancedMesh(new THREE.SphereGeometry(.17,8,6),solid({}),N),rg=new Mesh(hoop(.03,48),solid({depthTest:false})),mx=new THREE.Matrix4();ln.frustumCulled=false;rg.rotation.x=-Math.PI/2;ln.visible=rg.visible=false;scene.add(ln,rg);
    function guide(){const S=Y.S,v=S?.player.vehicle,on=v?.type==='mech'&&v.ch>.12&&S.player.alive;ln.visible=rg.visible=!!on;if(!on)return;const L=S.mechArc({...v.rp},S.mechAim(v,S.input,v.ch),13*v.body.gravityScale()),e=L.at(-1);for(let i=0;i<N;i++){const t=(L.length-1)*(i+1.4+S.t*2.5%1)/(N+2),j=Math.min(L.length-2,Math.floor(t)),q=L[j],w=L[j+1],k=.55+i/N*.9;mx.makeScale(k,k,k).setPosition(lerp(q.x,w.x,t-j),lerp(q.y,w.y,t-j)-.8,lerp(q.z,w.z,t-j));ln.setMatrixAt(i,mx)}ln.instanceMatrix.needsUpdate=true;
      const r=v.d.sr[0]+v.d.sr[1]*.7;let foe=0;S.foes(S.me,(k,o,x,z)=>{if(k!=='c'&&Math.hypot(wr(x-e.x),wr(z-e.z))<r)foe=1});rg.position.set(e.x,e.y-H+.35,e.z);rg.scale.setScalar(r);const c=foe?0xff5a3c:v.ch>=1?YE:0xffffff;ln.material.color.set(c);rg.material.color.set(c)}
    return{model:{mech(g,d,tc){const q=geo(tc),mk=(k,p)=>{const m=new Mesh(q[k],mt);m.castShadow=m.receiveShadow=true;p.add(m);return m};g.bm=mk('body',g);g.legs=[0,1].map(()=>[mk('thigh',g),mk('shin',g),mk('foot',g)])}},
      pose:{mech:pose},
      vfx:{mech(v,dt){const jet=!v.ground&&(v.boosting||v.lp&&v.air<.28)||v.remote&&v.lg?.air&&v.lg.at<.3;if(jet||v.airB&&v.air>.1||v.boosting)for(const s of [-1,1]){if(v.boosting&&v.ground&&Math.random()<.5)continue;const o=add(v.rp,qrot(v.q,V(s*.42,v.airB?2:.55,1.02))),d=qrot(v.q,V(0,v.airB?1:-1,.35));puff(o,add(add(mul(v.vel,.75),mul(d,8)),rv(1.4)),Math.random()<.45?'#fff0a8':v.boosting?'#6fd3ff':'#ff8a2a',jet?.6:.4,.2,{a:1,grav:0})}
        if(v.ch&&v.ground&&Math.random()<dt*30*v.ch)puff(add(v.rp,V((Math.random()-.5)*2.4,-1.3,(Math.random()-.5)*2.4)),V(0,1.4,0),v.ch>=1?'#ffd27a':'#c9b68c',.4,.4,{a:.6})}},
      draw(dt){guide();for(const q of RG)if(q.t>0){q.t-=dt;const k=1-q.t/.38;q.m.scale.setScalar(Math.max(.1,q.r*(1-(1-k)**3)));q.m.material.opacity=.9*(1-k);if(q.t<=0)q.m.visible=false}},
      ev(e,p,vol){if(e.k==='stomp'){stomp(e,vol);if(Y.S.player.vehicle?.id===e.id)Y.shake(.25+.6*e.s)}
        if(e.k==='mleap'){noise(.3+.3*e.c,1800,200,(.3+.4*e.c)*vol,'bandpass');tone(70,150+190*e.c,.25,(.3+.3*e.c)*vol);for(let i=0;i<14;i++){const a=i*.45;puff(V(p.x,p.y-1.2,p.z),V(Math.cos(a)*7,1,Math.sin(a)*7),'#c9b68c',.9,.5)}}}}}
})
