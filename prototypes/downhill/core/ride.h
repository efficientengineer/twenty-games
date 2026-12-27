// ---- the rider: how the board moves. Tricks and points are in tricks.h
static F over(F w){F o=w-(SC.on?6:0)-SP->top-UP_[0]*.9-(bst>0?5:0);return o>0?o*1.1:0;}
static int onSnow;
// the strip of snow behind the rider: a row is wiped as he comes to it. tkA..tkB: rows to send to the chip, tkJ the furthest one so far
static int tkA=0,tkB=TRH-1,tkJ=1<<30;
static F trW=1.6;// how wide it is, for the sports that change it
static void track(int on){int j=(int)floor(P.s/C_*TQ+.5)+4,c=0;if(j<tkJ-TRH||j>tkJ+TRH)tkJ=j-1;for(;tkJ<j;c=1)memset(T2+imod(++tkJ,TRH)*TW,0,TW);if(!on&&!c)return;j-=4;F X=(P.x+HW)/C_*TQ,Y=P.s/C_*TQ;int i=(int)clamp(floor(X)-1,0,TW-4),J=(int)floor(Y)-1;if(on)FOR(b,4)FOR(a,4){int k=imod(J+b,TRH)*TW+i+a;F v=255*clamp(trW-hyp(i+a-X,(J+b-Y)*.6),0,1);if(v>T2[k])T2[k]=(u8)v;}
  if(tkB<tkA){tkA=J;tkB=j+4;}else{if(J<tkA)tkA=J;if(j+4>tkB)tkB=j+4;}if(tkB-tkA>=TRH){tkA=0;tkB=TRH-1;}}
// the camera pulls back and looks down when the snow is far below
static void view(F dt,F sx){F*v=P.v,l=hyp(v[0],v[2]),A=l>3?atan2(v[0],v[2]):0,h=clamp(P.y-P.gy-1,0,14),e=1-exp(-4*dt),q=1-exp(-7*dt);camA+=(A*.75-camA)*(1-exp(-3.2*dt));P.up=lerp(P.up,h,e);F D=(tall?7.4:6.2)+l*.05+P.up*.42,x=P.x-sin(camA)*D,s=P.s-cos(camA)*D,y=P.y+(tall?4.2:2.7)+P.up*.22+SL*(P.s-s);
  cam[0]=lerp(cam[0],x,1-exp(-14*dt));cam[2]=s;cam[1]=lerp(cam[1]+v[1]*dt,y,q);cam[1]=mx(cam[1],bil(B,cam[0],s)-SL*s+1.3);P.look=-P.up*.42-(tall?1.6:0);P.roll=lerp(P.roll,P.air||P.g.r?0:-P.lean*.055,e);P.fov=lerp(P.fov,(SC.on?.09:0)+mx(0,l-26)*.004,e);P.shk*=exp(-9*dt);}
static void reset(void){memset(T2,0,sizeof T2);tkA=0;tkB=TRH-1;tkJ=(int)(20/C_*TQ);railReset();hoopReset();memset(&P,0,sizeof P);P.x=mid(20);P.s=20;P.v[2]=16;P.inv=2;P.n[1]=1;P.off=9;P.y=P.gy=gh(P.x,P.s);P.tree=-1;t=0;cam[0]=P.x;cam[1]=P.y+5;cam[2]=P.s-7;camA=0;trickReset();raceReset();if(GM->start)GM->start();}
static void dust(int n,F up,F a,F b,F c,F d){FOR(i,n){F x=(rnd()-.5)*a;puff(P.x,P.y+up,P.s,x,rnd()*b,P.v[2]*c+(d?(rnd()-.5)*d:0));}}
// a tree only costs speed: snow falls off it and it pushes you back to the run
static void bump(void){F*v=P.v;push(.7);v[0]=sgn(mid(P.s)-P.x)*7;P.a=atan2(v[0],v[2]);P.inv=.5;P.bl=0;P.shk=.25;FOR(i,24){F h=P.y+1.5+rnd()*2,a=(rnd()-.5)*7;puff(P.x,h,P.s,a,rnd()*3,v[2]*.6);}ev(E_BUMP,0,0,0,0);}
static void hurt(const char*why){if(P.fall||!run)return;if(P.g.r)grindOff();if(P.press)pressOff();grabOff();bustCombo();P.inv=1.9;P.bl=1;P.fall=.9;P.red=.22;P.spin=P.flip=P.sv=P.fv=P.ch=P.jb=0;P.rail0=0;F l=spd();push(mx(11,l*.5)/(l?l:1));P.v[1]=mx(P.v[1],3);dust(40,.5,9,7,.6,9);P.shk=.5;ev(E_FALL,nm(why),0,0,0);}
// off the snow or a rail: n is the way up
static void hop(const F*n,int r,int tk){F*v=P.v,u=SP->pop+P.ch*(4.4+.35*UP_[1])+(SC.on?.8:0);P.fl=!r&&ramp(P.x,P.s)<.1;FOR(i,3)v[i]+=n[i]*u;ev(E_JUMP,P.ch,0,0,0);P.ch0=P.ch;P.held=P.tp;pressOff();P.kept=0;P.ch=0;P.jb=0;P.y+=.05;P.air=.01;P.off=9;P.airB=CB.base;
  // a direction held while the jump winds up is wound up too: it turns at once
  if(fabs(P.sx)>.25)P.sv=P.sx*(2.5+P.ch0*3.5);if(fabs(P.sy)>.35&&P.ch0>.3)P.fv=P.sy*6;}
// ---- pieces of a ride, for the common one and for a sport with its own: what the hands do; gives back 1 when Jump was let go
static int hands_(F dt){P.inv-=dt;P.fall=mx(0,P.fall-dt);P.sx=clamp(in.x,-1,1);P.sy=clamp(in.y,-1,1);int rel=P.jp&&!in.j;P.jp=in.j;if(in.j)P.ch=mn(1,P.ch+dt*2.4);return rel;}
static const F UP[3]={0,1,0};
static void onRail(F dt,int rel){F*v=P.v,sx=P.sx;int tk=in.t;Rail*r=P.g.r;Hit q=railAt(r,P.g.u);if(!P.g.hv){P.g.v=mx(18,v[0]*q.dx+v[2]*q.ds);P.g.hv=1;}P.g.v=clamp(P.g.v+((SL*q.ds-q.dy)*G*.9-P.g.v*.03)*dt,17,SC.on?46:42);P.g.u+=P.g.v*dt;F gv=P.g.v;
    if(P.g.u>=r->len){F vy=(q.dy-SL*q.ds)*gv;v[0]=q.dx*gv+sx*2;v[2]=q.ds*gv;v[1]=vy+4.4;grindOff();P.y+=.05;P.air=.01;P.off=9;P.airB=CB.base;P.held=tk;}
    else{Hit e=railAt(r,P.g.u);F k=exp(-16*dt);P.ox*=k;P.oy*=k;P.x=e.x+P.ox;P.s+=wr(e.s-P.s);P.y=e.y-SL*P.s+P.oy;v[0]=e.dx*gv;v[2]=e.ds*gv;v[1]=(e.dy-SL*e.ds)*gv;P.a=atan2(e.dx,e.ds);FOR(i,3)P.n[i]=UP[i];P.gy=gh(P.x,P.s);P.gap=P.y-P.gy;P.air=0;P.off=0;
      if(rnd()<.35){F a=(rnd()-.5)*4;puff(P.x,P.y,P.s,a,1+rnd()*2,v[2]*.7);}if(rel){grindOff();v[0]+=sx*6;v[1]=mx(v[1],-4);hop(UP,1,tk);}}}
// falls and glides; gives back how far the ground is, n its slope, VN how fast he comes to it
static F VN;static F glide(F dt,F*n){F*v=P.v;
    if(P.air){F w=hyp(v[0],v[2]),k=1-(.0016*w*w+over(w)*.8)*dt/(w?w:1);v[0]*=k;v[2]*=k;}
    v[1]-=G*dt;P.x+=v[0]*dt;P.y+=v[1]*dt;P.s+=v[2]*dt;{F E=THM==T_SNOW&&CR->hw==27?half(P.s)+4:HW-3;if(fabs(P.x)>E){P.x=clamp(P.x,-E,E);v[0]*=-.3;P.a*=-.3;}}
    F e=.6,y=gh(P.x,P.s);n[0]=gh(P.x-e,P.s)-gh(P.x+e,P.s);n[1]=2*e;n[2]=gh(P.x,P.s-e)-gh(P.x,P.s+e);norm(n);F gap=P.y-y,vnn=v[0]*n[0]+v[1]*n[1]+v[2]*n[2];FOR(i,3)P.n[i]=n[i];P.gy=y;
    // the board follows small bumps; a real edge throws it off
    if(gap>0&&gap<.4&&!P.air&&vnn<(P.press?5:3.4)){P.y=y;gap=0;FOR(i,3)v[i]-=vnn*n[i];vnn=0;}
    F gv=chasm(P.s)<0?gap:P.y-gh(0,lipOf(P.s))-SL*wr(P.s-lipOf(P.s));P.ttg=gap>0?(vnn+sqrt(vnn*vnn+40*mx(0,gv)))/20:0;P.gap=gap;
  VN=vnn;return gap;}
// a rail within reach takes him: 1. Else a tree may
static int reach(F gap){F*v=P.v,sx=P.sx,sy=P.sy;int tk=in.t;
    if(!P.fall&&P.railT<=0&&(P.air>.1||gap<.35)){Hit q=railNear(P.x,P.s,P.y+SL*P.s,tk?2.7:1.7,tk?1.9:1.3);if(q.r){F al=v[0]*q.dx+v[2]*q.ds,dy=P.y+SL*P.s-q.y,up=v[1]-(q.dy-SL*q.ds)*al,m=hyp(v[0],v[2]);if(al>6&&al>m*.55&&up<(gap<.35?9:2)&&q.i+q.f<q.r->n-.5&&dy>-1.5)if(grindOn(q,sx,sy)){P.g.hv=1;P.g.v=mx(20,m*.98);P.ox=P.x-q.x;P.oy=P.y+SL*P.s-q.y;P.gap=0;}}}
    if(P.g.r)return 1;
      if(P.inv<=0)FOR(i,nTree){Tree*q=trees+i;F dx=fabs(q->x-P.x);if(dx>4)continue;F ds=fabs(wr(q->s-P.s));if(dx<.75*q->k&&ds<.8*q->k&&P.y-(q->y-SL*(P.s+wr(q->s-P.s)))<5*q->k){bump();break;}else if(P.tree!=i&&gap<.35&&dx<2.7&&ds<.4&&v[2]>22){P.tree=i;trick("Close shave",150,1,0);}}
  return 0;}
// ---- turning in the air, one for all sports: up and down flip, left and right spin, at once, also when the key was already held at the jump. A turn is only begun when it can be finished before the ground, and goes as
// fast as that takes; what is left of the air is a lean into the key. Let go, and it closes at the nearest way to land. a, w: angle and speed; in: the key; q: one whole turn; R: the usual speed; T: time to the ground; lean: how far
static int turn1(F*a,F*w,F in,F q,F Rt,F T,F lean,F dt){F s=sgn(in),p=*a*s,l=(floor(p/q+.04)+1)*q-p,to;Rt*=1+.05*UP_[3];
  if(in&&l<Rt*1.75*T){*w+=(s*mx(Rt*mx(.75,fabs(in)),l/mx(T,.05))-*w)*(1-exp(-11*dt));*a+=*w*dt;return 1;}
  to=rnd0((*a+(in?0:*w*.22))/q)*q+in*lean*ss(.10,.38,T);*w+=(clamp((to-*a)/clamp(T*.6,.05,.13),-15,15)-*w)*(1-exp(-22*dt));*a+=*w*dt;return 0;}
static int airTurn(F dt,F x,F y){F T=P.ttg-.05;int g=P.grab>=0;x=fabs(x)<.25||g&&fabs(P.sv)<2?0:x;y=fabs(y)<.35||g&&fabs(P.fv)<2?0:y;turn1(&P.flip,&P.fv,y,TAU,8.4,T,.32,dt);return turn1(&P.spin,&P.sv,x,PI,7.6,T,.5,dt);}
// one step of the common ride down a slope
static void ride_(F dt){F*v=P.v;needle(dt);
  // a bend carries the rider to its outside, onto the wall there
  if(!P.g.r){F a=kap(P.s)*v[2]*dt*.15,x=v[0]-v[2]*a;v[2]+=v[0]*a;v[0]=x;P.a-=a;}
 int rel=hands_(dt),jp=in.j,tk=in.t,snow=0;F sx=P.sx,sy=P.sy;
  if(P.g.r)onRail(dt,rel);
  else{F n[3],gap=glide(dt,n),vnn=VN,y=P.gy;
    if(gap<=0){snow=1;F l0=spd();P.y=y;P.gap=0;if(vnn<0)FOR(i,3)v[i]-=vnn*n[i];
      if(P.air>.12&&!P.fall){F air=P.air;int q=trickLand(-vnn);if(!q)hurt(P.grab>=0?"Let go before you land":"Bad landing");else{F l=spd();if(!l)l=1;F big=mn(4,CB.base>P.airB?(CB.base-P.airB)/200:0);
          // some of the drop turns into speed, a clean one gives more, a bad one costs
          push(q==1?.72:mn(1.3,(l+(l0-l)*(l<34?.35:.1)+(q>2&&l<40?1.5+big*.7:0))/l));dust(12,.1,6,3,.7,0);P.shk=mn(.35,-vnn*.018);CB.hold=HOLD;}
        P.spin=P.flip=P.sv=P.fv=0;P.a=atan2(v[0],v[2]);if(q)ev(E_LAND,air,q>2,q==1,-vnn);if(P.grab>=0)grabOff();}
      P.air=0;P.off=0;}
    else{if(gap>.3||P.air){if(!P.air){P.fl=0;P.airB=CB.base;P.held=tk;pressOff();P.kept=0;}P.air+=dt;}P.off+=dt;}
    if(!reach(gap)){
      if(gap<.35&&!P.fall){F l=spd();
        if(P.press)P.a+=(P.bal*1.5+sx*.35)/(1+l*.012)*dt;else P.a+=sx*(SP->turn+.16*UP_[2])/(1+l*.021)*dt;P.a=clamp(P.a,-1.3,1.3);if(!sx||P.press)P.a*=exp(-.4*dt);{F o=fabs(P.x)-half(P.s);if(o>0&&P.a*P.x>-.35*fabs(P.x)&&pinch(P.s)<.05)P.a-=sgn(P.x)*mn(2.6,o*.45)*dt;}if(!SC.b1st&&P.d<115){F o=P.x-mid(P.s);P.a-=sgn(o)*ss(5,14,fabs(o))*4*dt;}
        F f[3]={sin(P.a),0,cos(P.a)},k=(f[0]*n[0]+f[2]*n[2])/n[1];f[1]=-k;norm(f);F g=v[0]*f[0]+v[1]*f[1]+v[2]*f[2],r0=v[0]-g*f[0],r1=v[1]-g*f[1],r2=v[2]-g*f[2],rl=hyp3(r0,r1,r2),c=1-exp(-SP->grip*dt),kp=g+rl*c*.65*(g?sgn(g):1);v[0]=f[0]*kp+r0*(1-c);v[1]=f[1]*kp+r1*(1-c);v[2]=f[2]*kp+r2*(1-c);
        // from one edge to the other: the turn gives its pressure back as speed
        if(sx*P.cv<-.05){if(fabs(P.cv)>.25&&l<38)push(1+SP->pump*fabs(P.cv)/l);P.cv=0;}P.cv=clamp(P.cv+sx*dt*1.4,-1,1);if(!sx)P.cv*=1-dt;
        F w=spd();if(!w)w=1;int br=sy<-.4&&!P.press&&!tk&&!jp;F dr=.2+w*w*(sy>.3&&!P.press?.79:1)*SP->drag*(SC.on?.75:1)*(1-.055*UP_[0])+over(w)+(br?10:0)-(bst>0&&!br?12:0)-(!br&&w<SP->top?SP->acc:0);push(mx(0,1-dr*dt/w));if(w<21&&!br)v[2]+=(w<8?11:6)*dt;
        if(rl>2.2||br)FOR(i,2){F a=-r0*.2+(rnd()-.5)*2+sgn(sx)*-2;puff(P.x,P.y+.05,P.s,a,1+rnd()*2.2,v[2]*.75);}
        P.stuck=w<5&&!br?P.stuck+dt:0;if(P.stuck>.8){v[0]+=sgn(mid(P.s)-P.x)*8;v[2]+=6;P.inv=1;P.stuck=0;P.a=0;}
        if(rel||P.jb>0){if(P.jb>0)P.ch=mx(P.ch,P.jc);if(!P.press&&!P.kept)bankCombo();hop(n,0,tk);}}
      else if(!P.fall){
        if(rel){if(P.off<.12&&P.air<.13){v[1]=mx(v[1],-SL*v[2]);hop(n,0,tk);}else{P.jb=.16;P.jc=P.ch;P.ch=0;}}
        if(P.air>.03)airTurn(dt,sx,sy);
        v[0]+=sx*(P.grab<0&&P.air>.1?3.4:4)*dt;if(gap>.3){F w=pull(P.x,P.s);if(w&&sx*w>=0)v[0]+=w*dt;}}
      P.jb-=dt;}}
  onSnow=snow;}
// one step of everything
static void step(F dt){t+=dt;(GM->move?GM->move:ride_)(dt);
  // on his knees for speed: Shift, on a phone the stick pushed all the way up
  P.dk+=((!P.air&&!P.fall&&!P.press&&!P.g.r&&(in.k||(in.y>.6&&(touch||CR->sport==SNOWB||CR->sport==BLADES))))-P.dk)*(1-exp(-10*dt));F*v=P.v,sx=P.sx,sy=P.sy;int tk=in.t|P.lat,snow=onSnow;trickStep(dt,sx,sy,tk);P.lean+=(clamp(P.press?P.bal*.8:sx,-1,1)-P.lean)*(1-exp(-7*dt));P.d+=v[2]*dt;P.e+=mx(0,v[2])*dt;
  rlT+=dt;track(snow&&!P.g.r);hoopStep(dt);raceStep(dt);
  FOR(i,PN)if(pp[i*4+3]>0){pp[i*4+3]-=dt*1.5;pv[i*3+1]-=9*dt;FOR(a,3)pp[i*4+a]+=pv[i*3+a]*dt;}
  if(GM->after)GM->after(dt);(GM->view?GM->view:view)(dt,sx);
  // once round: everything moves back up by one mountain
  if(P.s>LOOP){P.s-=LOOP;P.y+=SL*LOOP;P.gy+=SL*LOOP;cam[2]-=LOOP;cam[1]+=SL*LOOP;P.lap++;tkJ-=(int)(LOOP/C_*TQ);tkA-=(int)(LOOP/C_*TQ);tkB-=(int)(LOOP/C_*TQ);FOR(i,PN){pp[i*4+2]+=LOOP;pp[i*4+1]+=SL*LOOP;}}
  {int l=(int)((rGo()+20)/CR->lap);if(l>P.rnd){P.rnd=l;ev(E_ROUND,l,0,0,0);}}
  P.red=mx(0,P.red-dt);if(SP->snap>4)P.sw=0;if(run&&SC.left<=0&&!CB.live&&(P.fall||(!P.air&&!P.g.r))){run=0;SC.b0=SC.b0;ev(E_END,0,0,0,0);}}
