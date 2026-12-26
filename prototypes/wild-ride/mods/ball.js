// A steel ball under a level cradle. The keys push it where you look, it keeps what speed it has, bounces off walls and bowls over what it meets.
// Rolling after Marble Blast (a push toward a top speed, weak in the air, restitution .5) and Sonic (little friction, a hill costs less than its other side gives)
const BALL={R:1.25,top:32,boost:40,max:56,push:9.5,kick:27,turn:18,dig:34,brake:24,roll:.45,hot:20,bounce:.62,up:.65,down:.35};
MOD('ball',{
  veh:{ball:{name:'Ball',mass:3000,half:[1.1,1.1,1.1],hub:-.65,com:0,hp:400,mountPos:[[0,1.62,.55]],seat:[0,1.3,.1],grip:1,cam:[7,3],
    tree:13,treeLoss:.1,treeHurt:0,crash:[99,0],ramD:4.2,plow:.25,unitD:[1.2,.12],rmD:4.6,shove:.6,dot:11,skid:.3,snd:[38,2.4],qt:4,slot:1,look:1,
    how:'<kbd>W</kbd><kbd>A</kbd><kbd>S</kbd><kbd>D</kbd> roll where you look <kbd>Mouse</kbd> aim and shoot <kbd>R</kbd> zoom <kbd>Space</kbd> brake, with a side a hard turn <kbd>Shift</kbd> boost <kbd>F</kbd> get out'}},
  cards:{ball:{t:'veh',n:'Ball',d:'Slow to start, hard to stop. Bounces off walls and bowls units over',i:'ball'}},
  sim(X){const {S,P,PL,RAPIER,TUNE,VEH,ENEMY,h,DT,ev,foes,exec,wheelContact,pre,trickLand,hitEnemy,hurtVehicle,atkOf,guarded,open,ram,alive}=X,B=BALL,UP=V(0,1,0),Q=(q,v)=>qrot(q,v),yawOf=d=>Math.atan2(-d.x,-d.z),
    angD=(a,b)=>{let d=(a-b)%(2*Math.PI);return d>Math.PI?d-2*Math.PI:d<-Math.PI?d+2*Math.PI:d},
    shape=v=>{v.shp=1;v.col.setShape(new RAPIER.Ball(B.R-.12));v.col.setTranslationWrtParent(V());v.col.setFriction(0);v.col.setRestitution(0)};
    const D=X.DRV.ball=(v,inp)=>{
      if(!v.shp)shape(v);if(pre(v,inp))return;
      const b=v.body,d=v.d,p=b.translation(),q=b.rotation(),w=b.angvel(),g=TUNE.gravity,me=v===P.vehicle&&!v.bot;let u=b.linvel();
      const nose=yawOf(Q(q,V(0,0,-1))),look=me&&S.aim?S.aim.yaw:nose,F=V(-Math.sin(look),0,-Math.cos(look)),side=V(-F.z,0,F.x);
      let W=add(mul(F,inp.f-inp.b),mul(side,inp.r-inp.l)),m=Math.min(1,len(W));if(v.goT&&S.t<v.goT){W=v.go;m=1}W=m>.05?norm(W):V();if(m<=.05)m=0;
      const wet=p.y-.2<0,deep=p.y<-.7,rope=S.ropes.length?S.ropes.find(r=>r.a[1]===v.id&&r.a[0]==='v'):0;v.wet=deep?1:wet?.5:0;v.bn=Math.max(0,(v.bn||0)-h);
      const bo=inp.shift&&v.boost>.02&&m&&!deep;v.boosting=!!bo;v.boost=clamp(v.boost+(bo?-h/2.6:h/11*(1+.5*S.R(v.o,'nitro'))+(v.air>.4?h/3:0)),0,1);
      const top=(bo?B.boost:B.top)*(v.topK||1)*(v.flat>S.t?.5:1),c=wheelContact(v,p,UP,B.R/.5+.6),n=c?c.n:UP,gap=c?c.t*n.y-B.R:9,vn=dot(u,n),was=v.ground;
      v.ground=gap<.08||was&&gap<.5&&vn<3.5;v.surf=c?.surf||'grass';v.slip=0;
      if(v.ground){
        u=add(u,mul(n,(clamp(-gap*230-vn*27,-1.3*g,150)+g*n.y)*h));
        if(!was&&v.air>.25){v.landV=-vn;ev('land',{v:v.landV,id:v.id,p:{...p},air:v.air,type:v.type});if(v.landV>1)v.lastLand=v.landV}
        trickLand(v,inp,UP,n,F,u);v.air=0;v.landV=0;v.groundN=n;
        const T=m?norm(sub(W,mul(n,dot(W,n)))):V();let t=sub(u,mul(n,dot(u,n))),s=len(t),f=s>.3?mul(t,1/s):T;const al=m?dot(T,f):0,st=dot(t,T),hb=inp.jump;let a=0;
        if(m){
          if(al>-.5&&s>2.5&&!v.bn&&!rope?.in){const x=dot(cross(f,T),n),an=Math.atan2(x,al),r=Math.min((hb?B.dig:B.turn)*m/Math.max(s,5),4)*h,th=clamp(an,-r,r);t=add(mul(t,Math.cos(th)),mul(cross(n,t),Math.sin(th)));if(hb){v.slip=clamp(Math.abs(an)*1.5,0,1);a-=5}else v.slip=clamp((Math.abs(an)-.5)*.6,0,.6)}
          const A=al<-.2&&s>2?B.brake*.85:(bo?B.kick:B.push)*Math.max(0,1-(Math.max(0,st)/top)**2);if(!(hb&&al>.3))t=add(t,mul(T,A*m*(deep?.12:1)*(v.bn?.4:1)*(rope?.in&&al<0?0:1)*h))}
        else if(hb){a-=B.brake;v.slip=clamp(s/12,0,1)}
        a-=B.roll+(v.surf==='grass'?.35:0)+(!v.driver?3:0);
        const G=dot(V(0,-g,0),f);if(s>1&&Math.abs(G)>.3)a+=G<0?m&&al>0?-G*B.up:0:G*B.down;
        s=len(t);if(s>.01)t=mul(t,Math.max(0,s+Math.max(a*h,-s))/s);u=add(t,mul(n,dot(u,n)))}
      else{v.air+=h;if(!inp.jump)v.latJ=0;v.airB=v.driver&&inp.jump&&!v.latJ&&!v.bot?1:0;
        if(m){const s=dot(u,W),k=bo?13:5;if(s<(bo?B.boost:24))u=add(u,mul(W,k*h))}
        if(v.airB){const k=Math.exp(-1.7*h);u=V(u.x*k,u.y,u.z*k)}trickLand}
      if(v.ground)v.latJ=inp.jump;
      const l=len(u);u=mul(u,1-(.0006*l+(wet?.35:0)+(deep?2.2:0))*h);if(deep)u.y+=g*.55*h;if(l>B.max)u=mul(u,B.max/l);
      b.setLinvel(u,true);
      // the cradle stays level and turns to where it rolls, or to where you look when that's behind you
      const hs=Math.hypot(u.x,u.z),mv=yawOf(u),ty=hs>3&&Math.abs(angD(mv,look))<2.1?mv:v.bot?nose:look,cu=cross(Q(q,UP),UP);
      b.setAngvel(add(mul(cu,14),V(0,clamp(angD(ty,nose)*11,-7,7),0)),true);
      v.speed=l;v.fwd=dot(u,Q(q,V(0,0,-1)));v.beta=v.drift=0;v.thr=m;v.rpm=lerp(v.rpm,l/B.top,h*8)};
    // right after the world moved it: what it ran into. Low things it rolls over, walls throw it back
    D.hit=(v,a)=>{const o=v.lastV,j=V(a.x-o.x,a.y-o.y+TUNE.gravity*h,a.z-o.z),l=len(j),s=len(o);if(l<2||s<3)return;const n=mul(j,1/l);if(n.y>.85)return;
      if(n.y>.3){const k=len(a);if(k>1&&k<s*.94)v.body.setLinvel(mul(a,s*.94/k),true);return}
      const T=S.vehicles.find(q=>q!==v&&dxz(q.pos,v.pos)<B.R+q.d.half[2]+1),e=T?.25:B.bounce;if(l<4)return;
      v.body.setLinvel(add(a,mul(n,l*e)),true);v.bn=.3;v.trk=v.tw=null;v.fl=0;if(S.t<(v.clT||0))return;v.clT=S.t+.2;v.lastCrash=l;ev('clang',{v:l,p:add(v.body.translation(),mul(n,-B.R)),n});if(!T)hurtVehicle(v,(1-.25*S.R(v.o,'ram'))*Math.max(0,l-24)*1.5,'crash')};
    const say=(i,c)=>i===S.me?S.cmd(c):exec(i,c),r1=x=>Math.round(x*10)/10;
    // pins: what it hits flies into what stands behind it
    function bowl(v){const s=len(v.vel),i=v.o;if(s<8)return;const f=norm(V(v.vel.x,0,v.vel.z));let N=0;
      for(const e of S.enemies)if(e.ramT===S.t&&dxz(e,v.pos)<9){const E=ENEMY[e.type];if(E.mass>50){v.body.setLinvel(add(mul(f,-s*.6),V(0,3,0)),true);v.bn=.4;continue}N++;const c=['kn','e',e.id,r1(f.x*s*.5),r1(f.z*s*.5)];say(i,c);
        if(s>=16)for(const q of S.enemies){if(N>7)break;const Q=ENEMY[q.type];if(q===e||q.o===i||q.gone||q.hp<=0||Q.mass>50||S.t-(q.ramT||-9)<.35)continue;const x=wr(q.x-e.x),z=wr(q.z-e.z),D=Math.hypot(x,z);if(D>6.5||x*f.x+z*f.z<-1||Math.abs(q.y-e.y)>3)continue;q.ramT=S.t-.1;N++;hitEnemy(q,s*3.4*atkOf(i),'ram','ram',mul(f,s*.7),i);say(i,['kn','e',q.id,r1(f.x*s*.3),r1(f.z*s*.3)])}}
      if(N)ev('bowl',{p:{...v.pos},n:N});
      if((v.rmT||0)!==(v.rm0||0)){v.rm0=v.rmT;let T=null,b=9;for(const q of S.vehicles)if(q!==v&&q.o!==i&&dxz(q.pos,v.pos)<b){b=dxz(q.pos,v.pos);T=q}if(T){const k=Math.min(s,34)*.4;say(i,['kn','v',T.id,r1(f.x*k),r1(f.z*k)]);ev('clang',{v:s,p:{...T.pos},n:f,big:1})}}}
    // a bot goes for what stands in the open ahead: a rival, or the thick of a pack. It rolls through, turns wide and comes again
    function prey(v){v.goT=0;const a=v.ai,i=v.o;if(!a||a.dg||v.ic||v.gapT||!v.ground||v.hp<v.maxHp*.3||a.goal>=200&&a.goal<400)return;const f=norm(V(v.vel.x,0,v.vel.z)),s=len(v.vel);let b=0,T=null;
      const see=(x,y,z,vx,vz,w,R)=>{const X=wr(x-v.pos.x),Z=wr(z-v.pos.z),D=Math.hypot(X,Z);if(D>R||D<1||Math.abs(y-v.pos.y)>5)return;const k=w*(1.3-D/R)*(s>6?.75+.5*(X*f.x+Z*f.z)/D:1);if(k<=b||!open(v.pos.x,v.pos.y+.6,v.pos.z,V(x,y+.8,z),1))return;const t=D/Math.max(s,14);b=k;T=V(X+vx*t,0,Z+vz*t)};
      for(const q of S.vehicles)if(q.o!==i&&q.driver&&q.alive&&!guarded(q)&&!(q.d.heli&&q.alt>2))see(q.pos.x,q.pos.y,q.pos.z,q.vel.x,q.vel.z,3,60);
      for(const e of S.enemies)if(e.o!==i&&!e.gone&&e.hp>0&&!ENEMY[e.type].air&&ENEMY[e.type].mass<50)see(e.x,e.y,e.z,e.vx||0,e.vz||0,e.type==='brute'?1:1.6,40);
      if(T){v.go=norm(T);v.goT=S.t+.3}}
    return{step(){for(const v of S.vehicles)if(v.type==='ball'){if(!v.shp)shape(v);if(v.remote||!v.driver)continue;bowl(v);if(v.bot&&(v.pyT=(v.pyT||0)-DT)<0){v.pyT=.15;prey(v)}}}}},
  view(Y){const {THREE,B,C,M,Mesh,Group,puff,noise,tone,distVol}=Y,R=BALL.R,q1=new THREE.Quaternion(),q2=new THREE.Quaternion(),ax=new THREE.Vector3(),HC=new THREE.Color(0xffb03a);if(Y.ICON)Y.ICON.ball='M12 4a9 9 0 1 0 .01 0zM12 7a6 6 0 0 1 6 6h-2.600A3.400 3.400 0 0 0 12 9.600zM1 12h2v2H1zM21 12h2v2h-2zM8 1h8v2H8z';
    const SM=M(0xffffff).clone();SM.vertexColors=true;const G=new Map(),shell=tc=>{if(G.has(tc))return G.get(tc);const g=new THREE.SphereGeometry(R,24,15).rotateZ(Math.PI/2).toNonIndexed(),p=g.attributes.position,c=new Float32Array(p.count*3),a=new THREE.Color(tc),k=[0x59636c,0x3a4249,0xe9edf0].map(x=>new THREE.Color(x));
        for(let i=0;i<p.count;i+=3){const x=(p.getX(i)+p.getX(i+1)+p.getX(i+2))/3,y=(p.getY(i)+p.getY(i+1)+p.getY(i+2))/3,z=(p.getZ(i)+p.getZ(i+1)+p.getZ(i+2))/3,o=Math.floor((Math.atan2(y,z)/Math.PI+1)*4),q=Math.abs(x)<.2?a:Math.abs(x)<.45?k[2]:k[o&1];for(let j=0;j<3;j++)c.set([q.r,q.g,q.b],(i+j)*3)}
        g.setAttribute('color',new THREE.BufferAttribute(c,3));G.set(tc,g);return g};
    return{model:{ball(g,d,tc){const s=g.ball=new Mesh(shell(tc),SM);s.castShadow=true;g.add(s);g.sq=new THREE.Quaternion();
        const r=g.ring=new Mesh(new THREE.TorusGeometry(R+.13,.09,8,32),new THREE.MeshLambertMaterial({color:tc,emissive:0}));r.rotation.x=Math.PI/2;r.position.y=.1;g.add(r);g.tc=new THREE.Color(tc);
        for(const x of [-1,1]){C(.34,.34,.16,0x24282c,x*(R+.12),.1,0,g,14).rotation.z=Math.PI/2;const a=B(.12,1.25,.4,tc,x*(R-.12),.78,.05,g);a.rotation.z=x*.52}
        B(1.5,.14,1.25,0x24282c,0,1.33,.1,g);B(1.3,.34,.14,tc,0,1.5,-.55,g).rotation.x=-.3;B(.5,.5,.12,0x24282c,0,1.62,.42,g);g.rider=Y.figure();g.rider.position.set(0,1.05,.12);g.rider.scale.setScalar(.85);g.add(g.rider);for(const x of [-1,1])B(.22,.12,.06,0xfff6cf,x*.48,1.5,-.64,g)}},
      pose:{ball(v,m,dt,paused){if(!paused){const s=Math.hypot(v.vel.x,v.vel.z);if(v.ground||v.remote||s<1)m.w=s/R;if(v.airB)m.w*=1-dt*2;if(s>.3)ax.set(v.vel.z,0,-v.vel.x).normalize();else ax.set(1,0,0);m.sq.premultiply(q1.setFromAxisAngle(ax,(m.w||0)*dt)).normalize();
          const k=clamp((len(v.vel)-BALL.hot+4)/8,0,1);m.ring.material.color.copy(m.tc).lerp(HC,k);m.ring.material.emissive.copy(HC).multiplyScalar(k*.9);v.hk=k}
        m.ball.quaternion.copy(q2.copy(m.quaternion).invert()).multiply(m.sq)}},
      vfx:{ball(v,dt){const p=v.rp||v.pos,s=len(v.vel),at=V(p.x,p.y-R+.1,p.z);
          if(v.ground&&s>4){const hard=v.surf==='asphalt';if(p.y-R<.1&&Math.random()<dt*50)puff(at,add(mul(v.vel,.3),V((Math.random()-.5)*6,5,(Math.random()-.5)*6)),'#e6f6ff',.6,.5,{grav:9});else if(Math.random()<dt*(v.slip>.3?45:hard?0:s*.8))puff(at,add(mul(v.vel,.15),V((Math.random()-.5)*3,1,(Math.random()-.5)*3)),hard?'#eef0f0':v.surf==='grass'?'#9a9a62':'#c2a273',.8,.9,{a:.5})}
          if(v.hk>.5&&Math.random()<dt*40){const n=norm(v.vel),a=Math.random()*6.3;puff(V(p.x-n.x*.9+Math.cos(a)*n.z,p.y+Math.sin(a),p.z-n.z*.9-Math.cos(a)*n.x),mul(v.vel,.5),Math.random()<.5?'#ff9d3c':'#ffd27a',.45,.3,{a:.8,grav:0})}
          if(v.airB)puff(p,mul(v.vel,.35),'#ffffff',.4,.35,{a:.5,grav:0});
          if(v.boosting){const n=norm(v.vel);for(const x of [-1,1])puff(V(p.x-n.x*1.1+n.z*x*1.2,p.y+.1,p.z-n.z*1.1-n.x*x*1.2),mul(v.vel,.6),Math.random()<.5?'#ffd27a':'#6fd3ff',.45,.17,{a:1,grav:0})}}},
      ev(e,p,vol){if(e.k==='clang'){const k=clamp(e.v/30,.2,1)*vol;tone(170,95,.5,.35*k);tone(431,390,.35,.18*k);noise(.12,2600,500,.4*k);Y.shake(k*.7);for(let i=0;i<(e.big?16:9);i++)puff(p,add(mul(e.n,4),Y.rv(12)),i%2?'#ffd27a':'#fff6cf',.22,.35,{a:1,grav:9})}
        else if(e.k==='bowl'){for(let i=0;i<Math.min(e.n,5);i++)setTimeout(()=>{tone(620-i*60,300,.09,.22*vol);noise(.05,3000,900,.25*vol)},i*45);if(e.n>2)Y.shake(.35*vol)}}}}
});
