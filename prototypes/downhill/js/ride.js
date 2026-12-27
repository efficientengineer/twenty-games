// ---- the rider: how the board moves. Tricks and points are in tricks.js
const G=21,K={},ip={x:0,y:0,j:0,t:0};let P={},run=0,t=0,cam=[0,0,0],camA=0,fps=[],SND=null;
const gh=(x,s)=>bil(P.inv>0?B:H,x,s)-SL*s,spd=()=>Math.hypot(P.v[0],P.v[1],P.v[2]),push=k=>{const v=P.v;v[0]*=k;v[1]*=k;v[2]*=k};
const over=w=>{const o=w-(SC.on?40:34);return o>0?o*1.1:0};
let clean=0;function reset(){const I=hz.filter(h=>h.g>0);for(const h of I)h.g=0;for(const h of I)stamp(h);hz.length=0;if(!clean){T2.fill(0);TK[0]=TK[2]=1e9;TK[1]=TK[3]=-1e9;gl.activeTexture(gl.TEXTURE2);gl.texSubImage2D(gl.TEXTURE_2D,0,0,0,W*TQ,R*TQ,gl.RED,gl.UNSIGNED_BYTE,T2)}clean=0;lineReset();railReset();
  P={x:mid(20),s:20,y:0,v:[0,0,16],a:0,air:0,spin:0,flip:0,ch:0,inv:2,fall:0,d:0,lap:0,e:0,red:0,sw:0,lean:0,n:[0,1,0],gap:0,gy:0,ttg:0,off:9,jb:0,jt:0,cv:0,ox:0,oy:0,sy:0,stuck:0,smash:0,shk:0,up:0,look:0,roll:0,fov:0};P.y=P.gy=gh(P.x,P.s);t=0;cam=[P.x,P.y+5,P.s-7];camA=0;fps=[];trickReset();lineBack();for(let s=2;s<20;s+=3)thAdd(P.x,s,gh(P.x,s));hzStart()}
function hurt(why){const p=P;if(p.fall||!run)return;if(p.grind)grindOff();if(p.press)pressOff();grabOff();bustCombo();p.inv=1.9;p.bl=1;p.fall=.9;p.red=.22;p.spin=p.flip=p.sv=p.fv=p.ch=p.jb=0;p.rail0=null;const l=spd();push(Math.max(11,l*.5)/(l||1));p.v[1]=Math.max(p.v[1],3);if(why==='Tree')p.v[0]=Math.sign(mid(p.s)-p.x)*8;for(let i=0;i<40;i++)puff(p.x,p.y+.5,p.s,(Math.random()-.5)*9,Math.random()*7,p.v[2]*.6+(Math.random()-.5)*9);p.shk=.5;emit('fall',{why})}
// off the snow or a rail: n is the way up
function hop(n,r){const p=P,v=p.v,u=5+p.ch*4.4+(SC.on?.8:0);p.fl=!r&&bil(RM,p.x,p.s)<.1;for(let i=0;i<3;i++)v[i]+=n[i]*u;emit('jump',{pow:p.ch});p.ch0=p.ch;p.held=p.tp;pressOff();p.kept=0;p.ch=0;p.jb=0;p.y+=.05;p.air=.01;p.off=9;p.airB=CB.base;
  // a direction held while the jump winds up is wound up too: it turns at once
  if(Math.abs(p.sx)>.25)p.sv=p.sx*(2.5+p.ch0*3.5);if(Math.abs(p.sy)>.35&&p.ch0>.3)p.fv=p.sy*6}
function step(dt){t+=dt;const p=P,v=p.v;p.inv-=dt;if(p.inv<=0&&p.inv>-dt*2&&bil(HM,p.x,p.s)>.15)p.inv=dt*3;p.fall=Math.max(0,p.fall-dt);
  let sx=ip.x+(K.KeyD||K.ArrowRight?1:0)-(K.KeyA||K.ArrowLeft?1:0),sy=ip.y+(K.KeyW||K.ArrowUp?1:0)-(K.KeyS||K.ArrowDown?1:0);sx=clamp(sx,-1,1);sy=clamp(sy,-1,1);const jp=ip.j||K.Space?1:0,tk=ip.t||K.KeyJ||K.KeyK?1:0,rel=p.jp&&!jp;p.jp=jp;p.sy=sy;p.sx=sx;
  if(jp)p.ch=Math.min(1,p.ch+dt*2.4);
  let snow=0;
  if(p.grind){const g=p.grind,r=g.r,q=railAt(r,g.u);g.v=clamp((g.v??Math.max(18,v[0]*q.dx+v[2]*q.ds))+((SL*q.ds-q.dy)*G*.9-g.v*.03||0)*dt,17,SC.on?46:42);g.u+=g.v*dt;
    if(g.u>=r.len){const vy=(q.dy-SL*q.ds)*g.v;v[0]=q.dx*g.v+sx*2;v[2]=q.ds*g.v;v[1]=vy+4.4;grindOff();p.y+=.05;p.air=.01;p.off=9;p.airB=CB.base;p.held=tk}
    else{const e=railAt(r,g.u),k=Math.exp(-16*dt);p.ox*=k;p.oy*=k;p.x=e.x+p.ox;p.s+=wr(e.s-p.s);p.y=e.y-SL*p.s+p.oy;v[0]=e.dx*g.v;v[2]=e.ds*g.v;v[1]=(e.dy-SL*e.ds)*g.v;p.a=Math.atan2(e.dx,e.ds);p.n=[0,1,0];p.gy=gh(p.x,p.s);p.gap=p.y-p.gy;p.air=0;p.off=0;
      if(Math.random()<.35)puff(p.x,p.y,p.s,(Math.random()-.5)*4,1+Math.random()*2,v[2]*.7);
      if(rel){grindOff();v[0]+=sx*6;v[1]=Math.max(v[1],-4);hop([0,1,0],1)}}}
  else{
    if(p.air){const w=Math.hypot(v[0],v[2]),k=1-(.0016*w*w+over(w)*.8)*dt/(w||1);v[0]*=k;v[2]*=k}
    v[1]-=G*dt;p.x+=v[0]*dt;p.y+=v[1]*dt;p.s+=v[2]*dt;if(Math.abs(p.x)>HW-3){p.x=clamp(p.x,3-HW,HW-3);v[0]*=-.3;p.a*=-.3}
    const e=.6,y=gh(p.x,p.s),n=nrm([gh(p.x-e,p.s)-gh(p.x+e,p.s),2*e,gh(p.x,p.s-e)-gh(p.x,p.s+e)]);let gap=p.y-y,vn=dot(v,n);p.n=n;p.gy=y;
    // the board follows small bumps; a real edge throws it off
    if(gap>0&&gap<.4&&!p.air&&vn<(p.press?5:3.4)){p.y=y;gap=0;for(let i=0;i<3;i++)v[i]-=vn*n[i];vn=0}
    p.ttg=gap>0?(vn+Math.sqrt(vn*vn+40*gap))/20:0;p.gap=gap;
    if(gap<=0){snow=1;const l0=spd();p.y=y;p.gap=0;if(vn<0)for(let i=0;i<3;i++)v[i]-=vn*n[i];
      if(p.air>.12&&!p.fall){const air=p.air,q=trickLand(-vn);if(!q)hurt(p.grab>=0?'Let go before you land':'Bad landing');else{const l=spd()||1,big=Math.min(4,CB.base>p.airB?(CB.base-p.airB)/200:0);
          // some of the drop turns into speed, a clean one gives more, a bad one costs
          push(q===1?.72:Math.min(1.3,(l+(l0-l)*(l<34?.35:.1)+(q>2&&l<40?1.5+big*.7:0))/l));for(let i=0;i<12;i++)puff(p.x,p.y+.1,p.s,(Math.random()-.5)*6,Math.random()*3,v[2]*.7);p.shk=Math.min(.35,-vn*.018);CB.hold=HOLD;if(air>.5)p.smash=.28}
        p.spin=p.flip=p.sv=p.fv=0;p.a=Math.atan2(v[0],v[2]);if(q)emit('land',{air,clean:q>2,sketchy:q===1,vn:-vn});p.grab>=0&&grabOff()}
      p.air=0;p.off=0}
    else{if(gap>.3||p.air){if(!p.air){p.fl=0;p.airB=CB.base;p.held=tk;pressOff();p.kept=0}p.air+=dt}p.off+=dt}
    if(!p.fall&&p.railT<=0&&(p.air>.1||gap<.35)){const w=tk?2.7:1.7,q=railNear(p.x,p.s,p.y+SL*p.s,w,tk?1.9:1.3);if(q){const al=v[0]*q.dx+v[2]*q.ds,dy=p.y+SL*p.s-q.y,up=v[1]-(q.dy-SL*q.ds)*al;if(al>6&&al>Math.hypot(v[0],v[2])*.55&&up<(gap<.35?9:2)&&q.i+q.f<q.r.pts.length-1.5&&dy>-1.5){const m=Math.hypot(v[0],v[2]);if(grindOn(q,sx,sy)){p.grind.v=Math.max(20,m*.98);p.ox=p.x-q.x;p.oy=p.y+SL*p.s-q.y;p.gap=0}}}}
    if(!p.grind){
      // a landing smashes through whatever ice is right there
      if(p.inv<=0&&gap<.35&&(p.smash-=dt)<=0&&bil(HM,p.x,p.s)>.5)hurt('Ice');
      if(p.inv<=0)for(const q of trees)if(Math.abs(q[0]-p.x)<.75*q[2]&&Math.abs(wr(q[1]-p.s))<.8*q[2]&&p.y-(q[3]-SL*(p.s+wr(q[1]-p.s)))<5*q[2]){hurt('Tree');break}
      if(gap<.35&&!p.fall){const l=spd();
        if(p.press)p.a+=(p.bal*1.5+sx*.35)/(1+l*.012)*dt;else p.a+=sx*2.6/(1+l*.021)*dt;p.a=clamp(p.a,-1.3,1.3);if(!sx||p.press)p.a*=Math.exp(-.4*dt);if(!GT.b1&&p.d<115){const o=p.x-mid(p.s);p.a-=Math.sign(o)*ss(5,14,Math.abs(o))*4*dt}
        let f=[Math.sin(p.a),0,Math.cos(p.a)];const k=dot(f,n)/n[1];f=nrm([f[0],-k,f[2]]);const g=dot(v,f),r0=v[0]-g*f[0],r1=v[1]-g*f[1],r2=v[2]-g*f[2],rl=Math.hypot(r0,r1,r2),c=1-Math.exp(-6*dt),keep=g+rl*c*.65*Math.sign(g||1);v[0]=f[0]*keep+r0*(1-c);v[1]=f[1]*keep+r1*(1-c);v[2]=f[2]*keep+r2*(1-c);
        // from one edge to the other: the turn gives its pressure back as speed
        if(sx*p.cv<-.05){if(Math.abs(p.cv)>.25&&l<38)push(1+2.4*Math.abs(p.cv)/l);p.cv=0}p.cv=clamp(p.cv+sx*dt*1.4,-1,1);if(!sx)p.cv*=1-dt;
        const w=spd()||1,br=sy<-.4&&!p.press&&!tk&&!jp,dr=.2+w*w*(sy>.3&&!p.press?.0048:.0061)*(SC.on?.75:1)+over(w)+(br?10:0);push(Math.max(0,1-dr*dt/w));if(w<21&&!br)v[2]+=(w<8?11:6)*dt;
        if(rl>2.2||br)for(let i=0;i<2;i++)puff(p.x,p.y+.05,p.s,-r0*.2+(Math.random()-.5)*2+Math.sign(sx)*-2,1+Math.random()*2.2,v[2]*.75);
        p.stuck=w<5&&!br?p.stuck+dt:0;if(p.stuck>.8){v[0]+=Math.sign(mid(p.s)-p.x)*8;v[2]+=6;p.inv=1;p.stuck=0;p.a=0}
        if(rel||p.jb>0){if(p.jb>0)p.ch=Math.max(p.ch,p.jc);if(!p.press&&!p.kept)bankCombo();hop(n)}}
      else if(!p.fall){
        if(rel){if(p.off<.12&&p.air<.13){v[1]=Math.max(v[1],-SL*v[2]);hop(n)}else{p.jb=.16;p.jc=p.ch;p.ch=0}}
        if(p.air>.03){const g=p.grab>=0,X=Math.abs(sx)<.25?0:sx,Y=Math.abs(sy)<.35||!p.fv&&p.ttg<.7||g&&Math.abs(p.fv)<2?0:sy;
          // turning has weight: it builds up, and with the stick let go it settles on the nearest way to land
          if(X)p.sv+=(X*(g?8.2:9.2)-p.sv)*(1-Math.exp(-4*dt));else{const a=Math.round((p.spin+p.sv*.16)/Math.PI)*Math.PI;p.sv+=((a-p.spin)*70-p.sv*14)*dt}
          if(Y)p.fv+=(Y*(g?7.5:8.6)-p.fv)*(1-Math.exp(-4*dt));else{const a=Math.round((p.flip+p.fv*.2)/TAU)*TAU;p.fv+=((a-p.flip)*50-p.fv*12)*dt}
          p.spin+=p.sv*dt;p.flip+=p.fv*dt}
        v[0]+=sx*(p.grab<0&&p.air>.1?2:4)*dt;if(gap>.3){const w=pull(p.x,p.s);if(w&&sx*w>=0)v[0]+=w*dt}}
      p.jb-=dt}}
  trickStep(dt,{x:sx,y:sy,j:jp,t:tk});
  p.lean+=(clamp(p.press?p.bal*.8:sx,-1,1)-p.lean)*(1-Math.exp(-7*dt));p.d+=v[2]*dt;p.e+=Math.max(0,v[2])*dt;
  if(p.e>3){p.e-=3;const q=(md(p.s,LOOP)/3|0)*2;LT[q]=p.x;LT[q+1]=p.y+SL*p.s-bil(B,p.x,p.s);thAdd(p.x,p.s,p.y);lineAdd(p.x,p.s,p.y,p.fall||p.grind?1:0,p.d)}
  if(snow&&!p.grind){const X=(p.x+HW)/C*TQ+.5,Y=p.s/C*TQ+.5,i=clamp(Math.floor(X)-1,0,W*TQ-4),j=Math.floor(Y)-1,F=T2;for(let b=0;b<4;b++)for(let a=0;a<4;a++){const k=md(j+b,R*TQ)*W*TQ+i+a;F[k]=Math.max(F[k],255*clamp(1.5-Math.hypot(i+a-X,(j+b-Y)*.6),0,1))}if(TK[3]-j>99){upload();TK[0]=i;TK[1]=i+3;TK[2]=j;TK[3]=j+3}else{TK[0]=Math.min(TK[0],i);TK[1]=Math.max(TK[1],i+3);TK[2]=Math.min(TK[2],j);TK[3]=Math.max(TK[3],j+3)}}
  // the ice comes up while you ride at it, five seconds away
  for(const h of hz){const d=wr(h.s-p.s);if(h.g<1&&(h.up||wake(d))){h.up=1;h.u=Math.min(1,(h.u||0)+dt*1.1);h.g=h.u>=1?1:1-(1-h.u)**3*Math.cos(h.u*5);if(h.g===1||(t*120+.5&1))stamp(h)}if(d<0&&h.d>0&&d>-5)icePast(h,h.x-p.x);h.d=d}
  railStep(dt);
  for(let i=0;i<PN;i++)if(pp[i*4+3]>0){pp[i*4+3]-=dt*1.5;pv[i*3+1]-=9*dt;for(let a=0;a<3;a++)pp[i*4+a]+=pv[i*3+a]*dt}
  view(dt,sx);
  // once round: everything moves back up by one mountain
  if(p.s>LOOP){p.s-=LOOP;p.y+=SL*LOOP;p.gy+=SL*LOOP;cam[2]-=LOOP;cam[1]+=SL*LOOP;p.lap++;FR=.01;thUp();lnG=Math.min(lnG,8);for(let i=0;i<PN;i++){pp[i*4+2]+=LOOP;pp[i*4+1]+=SL*LOOP}emit('round',{lap:p.lap})}
  p.red=Math.max(0,p.red-dt);if(run&&SC.left<=0&&!CB.live&&(p.fall||!p.air&&!p.grind))endRun()}
// the camera pulls back and looks down when the snow is far below
function view(dt,sx){const p=P,v=p.v,l=Math.hypot(v[0],v[2]),A=l>3?Math.atan2(v[0],v[2]):0,h=clamp(p.y-p.gy-1,0,14),e=1-Math.exp(-4*dt),q=1-Math.exp(-7*dt);camA+=(A*.75-camA)*(1-Math.exp(-3.2*dt));p.up=lerp(p.up,h,e);const tall=innerWidth<innerHeight,D=(tall?7.4:6.2)+l*.05+p.up*.42,x=p.x-Math.sin(camA)*D,s=p.s-Math.cos(camA)*D,y=p.y+(tall?4.2:2.7)+p.up*.22+SL*(p.s-s);
  cam[0]=lerp(cam[0],x,1-Math.exp(-14*dt));cam[2]=s;cam[1]=lerp(cam[1]+v[1]*dt,y,q);cam[1]=Math.max(cam[1],bil(H,cam[0],s)-SL*s+1.3);
  p.look=-p.up*.42-(tall?1.6:0);p.roll=lerp(p.roll,p.air||p.grind?0:-p.lean*.055,e);p.fov=lerp(p.fov,(SC.on?.09:0)+Math.max(0,l-26)*.004,e);p.shk*=Math.exp(-9*dt)}
