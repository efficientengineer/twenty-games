// ---- the rider: how the board moves. Tricks and points are in tricks.h
static F over(F w){F o=w-(SC.on?40:34)-UP_[0]*.9-(bst>0?5:0);return o>0?o*1.1:0;}
static int clean,tkA=1<<30,tkB=-1,tkL,tkR;static F lastLean;
static void track(void){F X=(P.x+HW)/C_*TQ+.5,Y=P.s/C_*TQ+.5;int i=(int)clamp(floor(X)-1,0,W*TQ-4),j=(int)floor(Y)-1;FOR(b,4)FOR(a,4){int k=imod(j+b,R*TQ)*W*TQ+i+a;F v=255*clamp(1.5-hyp(i+a-X,(j+b-Y)*.6),0,1);if(v>T2[k])T2[k]=(u8)v;}
  if(tkB<0){tkA=j;tkB=j+3;tkL=i;tkR=i+3;}else{if(j<tkA)tkA=j;if(j+3>tkB)tkB=j+3;if(i<tkL)tkL=i;if(i+3>tkR)tkR=i+3;}}
// the camera pulls back and looks down when the snow is far below
static void view(F dt,F sx){F*v=P.v,l=hyp(v[0],v[2]),A=l>3?atan2(v[0],v[2]):0,h=clamp(P.y-P.gy-1,0,14),e=1-exp(-4*dt),q=1-exp(-7*dt);camA+=(A*.75-camA)*(1-exp(-3.2*dt));P.up=lerp(P.up,h,e);F D=(tall?7.4:6.2)+l*.05+P.up*.42,x=P.x-sin(camA)*D,s=P.s-cos(camA)*D,y=P.y+(tall?4.2:2.7)+P.up*.22+SL*(P.s-s);
  cam[0]=lerp(cam[0],x,1-exp(-14*dt));cam[2]=s;cam[1]=lerp(cam[1]+v[1]*dt,y,q);cam[1]=mx(cam[1],bil(B,cam[0],s)-SL*s+1.3);P.look=-P.up*.42-(tall?1.6:0);P.roll=lerp(P.roll,P.air||P.g.r?0:-P.lean*.055,e);P.fov=lerp(P.fov,(SC.on?.09:0)+mx(0,l-26)*.004,e);P.shk*=exp(-9*dt);}
static void reset(void){if(!clean){memset(T2,0,sizeof T2);tkA=tkL=0;tkB=R*TQ-1;tkR=W*TQ-1;}clean=0;lineReset();railReset();hoopReset();memset(&P,0,sizeof P);P.x=mid(20);P.s=20;P.v[2]=16;P.inv=2;P.n[1]=1;P.off=9;P.y=P.gy=gh(P.x,P.s);P.tree=-1;t=0;cam[0]=P.x;cam[1]=P.y+5;cam[2]=P.s-7;camA=0;trickReset();raceReset();lineBack();for(int s=2;s<20;s+=3)thAdd(P.x,s,gh(P.x,s));}
static void dust(int n,F up,F a,F b,F c,F d){FOR(i,n){F x=(rnd()-.5)*a;puff(P.x,P.y+up,P.s,x,rnd()*b,P.v[2]*c+(d?(rnd()-.5)*d:0));}}
// a tree only costs speed: snow falls off it and it pushes you back to the run
static void bump(void){F*v=P.v;push(.7);v[0]=sgn(mid(P.s)-P.x)*7;P.a=atan2(v[0],v[2]);P.inv=.5;P.bl=0;P.shk=.25;FOR(i,24){F h=P.y+1.5+rnd()*2,a=(rnd()-.5)*7;puff(P.x,h,P.s,a,rnd()*3,v[2]*.6);}ev(E_BUMP,0,0,0,0);}
static void hurt(const char*why){if(P.fall||!run)return;if(P.g.r)grindOff();if(P.press)pressOff();grabOff();bustCombo();P.inv=1.9;P.bl=1;P.fall=.9;P.red=.22;P.spin=P.flip=P.sv=P.fv=P.ch=P.jb=0;P.rail0=0;F l=spd();push(mx(11,l*.5)/(l?l:1));P.v[1]=mx(P.v[1],3);dust(40,.5,9,7,.6,9);P.shk=.5;ev(E_FALL,nm(why),0,0,0);}
// off the snow or a rail: n is the way up
static void hop(const F*n,int r,int tk){F*v=P.v,u=5+P.ch*(4.4+.35*UP_[1])+(SC.on?.8:0);P.fl=!r&&ramp(P.x,P.s)<.1;FOR(i,3)v[i]+=n[i]*u;ev(E_JUMP,P.ch,0,0,0);P.ch0=P.ch;P.held=P.tp;pressOff();P.kept=0;P.ch=0;P.jb=0;P.y+=.05;P.air=.01;P.off=9;P.airB=CB.base;
  // a direction held while the jump winds up is wound up too: it turns at once
  if(fabs(P.sx)>.25)P.sv=P.sx*(2.5+P.ch0*3.5);if(fabs(P.sy)>.35&&P.ch0>.3)P.fv=P.sy*6;}
static void step(F dt){t+=dt;F*v=P.v;needle(dt);
  // a bend carries the rider to its outside, onto the wall there
  if(!P.g.r){F a=kap(P.s)*v[2]*dt*.55,x=v[0]-v[2]*a;v[2]+=v[0]*a;v[0]=x;P.a-=a;}
 P.inv-=dt;P.fall=mx(0,P.fall-dt);F sx=clamp(in.x,-1,1),sy=clamp(in.y,-1,1);int jp=in.j,tk=in.t,rel=P.jp&&!jp;P.jp=jp;P.sy=sy;P.sx=sx;if(jp)P.ch=mn(1,P.ch+dt*2.4);int snow=0;static const F UP[3]={0,1,0};
  if(P.g.r){Rail*r=P.g.r;Hit q=railAt(r,P.g.u);if(!P.g.hv){P.g.v=mx(18,v[0]*q.dx+v[2]*q.ds);P.g.hv=1;}P.g.v=clamp(P.g.v+((SL*q.ds-q.dy)*G*.9-P.g.v*.03)*dt,17,SC.on?46:42);P.g.u+=P.g.v*dt;F gv=P.g.v;
    if(P.g.u>=r->len){F vy=(q.dy-SL*q.ds)*gv;v[0]=q.dx*gv+sx*2;v[2]=q.ds*gv;v[1]=vy+4.4;grindOff();P.y+=.05;P.air=.01;P.off=9;P.airB=CB.base;P.held=tk;}
    else{Hit e=railAt(r,P.g.u);F k=exp(-16*dt);P.ox*=k;P.oy*=k;P.x=e.x+P.ox;P.s+=wr(e.s-P.s);P.y=e.y-SL*P.s+P.oy;v[0]=e.dx*gv;v[2]=e.ds*gv;v[1]=(e.dy-SL*e.ds)*gv;P.a=atan2(e.dx,e.ds);FOR(i,3)P.n[i]=UP[i];P.gy=gh(P.x,P.s);P.gap=P.y-P.gy;P.air=0;P.off=0;
      if(rnd()<.35){F a=(rnd()-.5)*4;puff(P.x,P.y,P.s,a,1+rnd()*2,v[2]*.7);}if(rel){grindOff();v[0]+=sx*6;v[1]=mx(v[1],-4);hop(UP,1,tk);}}}
  else{
    if(P.air){F w=hyp(v[0],v[2]),k=1-(.0016*w*w+over(w)*.8)*dt/(w?w:1);v[0]*=k;v[2]*=k;}
    v[1]-=G*dt;P.x+=v[0]*dt;P.y+=v[1]*dt;P.s+=v[2]*dt;if(fabs(P.x)>HW-3){P.x=clamp(P.x,3-HW,HW-3);v[0]*=-.3;P.a*=-.3;}
    F e=.6,y=gh(P.x,P.s),n[3]={gh(P.x-e,P.s)-gh(P.x+e,P.s),2*e,gh(P.x,P.s-e)-gh(P.x,P.s+e)};norm(n);F gap=P.y-y,vnn=v[0]*n[0]+v[1]*n[1]+v[2]*n[2];FOR(i,3)P.n[i]=n[i];P.gy=y;
    // the board follows small bumps; a real edge throws it off
    if(gap>0&&gap<.4&&!P.air&&vnn<(P.press?5:3.4)){P.y=y;gap=0;FOR(i,3)v[i]-=vnn*n[i];vnn=0;}
    F gv=chasm(P.s)<0?gap:P.y-gh(mid(NDL[P.s>900]),NDL[P.s>900])+SL*(P.s-NDL[P.s>900]);P.ttg=gap>0?(vnn+sqrt(vnn*vnn+40*mx(0,gv)))/20:0;P.gap=gap;
    if(gap<=0){snow=1;F l0=spd();P.y=y;P.gap=0;if(vnn<0)FOR(i,3)v[i]-=vnn*n[i];
      if(P.air>.12&&!P.fall){F air=P.air;int q=trickLand(-vnn);if(!q)hurt(P.grab>=0?"Let go before you land":"Bad landing");else{F l=spd();if(!l)l=1;F big=mn(4,CB.base>P.airB?(CB.base-P.airB)/200:0);
          // some of the drop turns into speed, a clean one gives more, a bad one costs
          push(q==1?.72:mn(1.3,(l+(l0-l)*(l<34?.35:.1)+(q>2&&l<40?1.5+big*.7:0))/l));dust(12,.1,6,3,.7,0);P.shk=mn(.35,-vnn*.018);CB.hold=HOLD;}
        P.spin=P.flip=P.sv=P.fv=0;P.a=atan2(v[0],v[2]);if(q)ev(E_LAND,air,q>2,q==1,-vnn);if(P.grab>=0)grabOff();}
      P.air=0;P.off=0;}
    else{if(gap>.3||P.air){if(!P.air){P.fl=0;P.airB=CB.base;P.held=tk;pressOff();P.kept=0;}P.air+=dt;}P.off+=dt;}
    if(!P.fall&&P.railT<=0&&(P.air>.1||gap<.35)){Hit q=railNear(P.x,P.s,P.y+SL*P.s,tk?2.7:1.7,tk?1.9:1.3);if(q.r){F al=v[0]*q.dx+v[2]*q.ds,dy=P.y+SL*P.s-q.y,up=v[1]-(q.dy-SL*q.ds)*al,m=hyp(v[0],v[2]);if(al>6&&al>m*.55&&up<(gap<.35?9:2)&&q.i+q.f<q.r->n-.5&&dy>-1.5)if(grindOn(q,sx,sy)){P.g.hv=1;P.g.v=mx(20,m*.98);P.ox=P.x-q.x;P.oy=P.y+SL*P.s-q.y;P.gap=0;}}}
    if(!P.g.r){
      if(P.inv<=0)FOR(i,nTree){Tree*q=trees+i;F dx=fabs(q->x-P.x);if(dx>4)continue;F ds=fabs(wr(q->s-P.s));if(dx<.75*q->k&&ds<.8*q->k&&P.y-(q->y-SL*(P.s+wr(q->s-P.s)))<5*q->k){bump();break;}else if(P.tree!=i&&gap<.35&&dx<2.7&&ds<.4&&v[2]>22){P.tree=i;trick("Close shave",150,1,0);}}
      if(gap<.35&&!P.fall){F l=spd();
        if(P.press)P.a+=(P.bal*1.5+sx*.35)/(1+l*.012)*dt;else P.a+=sx*(2.6+.16*UP_[2])/(1+l*.021)*dt;P.a=clamp(P.a,-1.3,1.3);if(!sx||P.press)P.a*=exp(-.4*dt);if(!SC.b1st&&P.d<115){F o=P.x-mid(P.s);P.a-=sgn(o)*ss(5,14,fabs(o))*4*dt;}
        F f[3]={sin(P.a),0,cos(P.a)},k=(f[0]*n[0]+f[2]*n[2])/n[1];f[1]=-k;norm(f);F g=v[0]*f[0]+v[1]*f[1]+v[2]*f[2],r0=v[0]-g*f[0],r1=v[1]-g*f[1],r2=v[2]-g*f[2],rl=hyp3(r0,r1,r2),c=1-exp(-6*dt),kp=g+rl*c*.65*(g?sgn(g):1);v[0]=f[0]*kp+r0*(1-c);v[1]=f[1]*kp+r1*(1-c);v[2]=f[2]*kp+r2*(1-c);
        // from one edge to the other: the turn gives its pressure back as speed
        if(sx*P.cv<-.05){if(fabs(P.cv)>.25&&l<38)push(1+2.4*fabs(P.cv)/l);P.cv=0;}P.cv=clamp(P.cv+sx*dt*1.4,-1,1);if(!sx)P.cv*=1-dt;
        F w=spd();if(!w)w=1;int br=sy<-.4&&!P.press&&!tk&&!jp;F dr=.2+w*w*(sy>.3&&!P.press?.0048:.0061)*(SC.on?.75:1)*(1-.055*UP_[0])+over(w)+(br?10:0)-(bst>0&&!br?12:0);push(mx(0,1-dr*dt/w));if(w<21&&!br)v[2]+=(w<8?11:6)*dt;
        if(rl>2.2||br)FOR(i,2){F a=-r0*.2+(rnd()-.5)*2+sgn(sx)*-2;puff(P.x,P.y+.05,P.s,a,1+rnd()*2.2,v[2]*.75);}
        P.stuck=w<5&&!br?P.stuck+dt:0;if(P.stuck>.8){v[0]+=sgn(mid(P.s)-P.x)*8;v[2]+=6;P.inv=1;P.stuck=0;P.a=0;}
        if(rel||P.jb>0){if(P.jb>0)P.ch=mx(P.ch,P.jc);if(!P.press&&!P.kept)bankCombo();hop(n,0,tk);}}
      else if(!P.fall){
        if(rel){if(P.off<.12&&P.air<.13){v[1]=mx(v[1],-SL*v[2]);hop(n,0,tk);}else{P.jb=.16;P.jc=P.ch;P.ch=0;}}
        if(P.air>.03){int g=P.grab>=0;F X=fabs(sx)<.25?0:sx,Y=fabs(sy)<.35||(!P.fv&&P.ttg<.7)||(g&&fabs(P.fv)<2)?0:sy;
          // turning has weight: it builds up, and with the stick let go it settles on the nearest way to land
          if(X)P.sv+=(X*(g?8.2:9.2)*(1+.05*UP_[3])-P.sv)*(1-exp(-4*dt));else{F a=rnd0((P.spin+P.sv*.16)/PI)*PI;P.sv+=((a-P.spin)*70-P.sv*14)*dt;}
          if(Y)P.fv+=(Y*(g?7.5:8.6)*(1+.05*UP_[3])-P.fv)*(1-exp(-4*dt));else{F a=rnd0((P.flip+P.fv*.2)/TAU)*TAU;P.fv+=((a-P.flip)*50-P.fv*12)*dt;}P.spin+=P.sv*dt;P.flip+=P.fv*dt;}
        v[0]+=sx*(P.grab<0&&P.air>.1?3.4:4)*dt;if(gap>.3){F w=pull(P.x,P.s);if(w&&sx*w>=0)v[0]+=w*dt;}}
      P.jb-=dt;}}
  trickStep(dt,sx,sy,tk);P.lean+=(clamp(P.press?P.bal*.8:sx,-1,1)-P.lean)*(1-exp(-7*dt));P.d+=v[2]*dt;P.e+=mx(0,v[2])*dt;
  if(P.e>3){P.e-=3;int q=(int)(md(P.s,LOOP)/3)*2;LT[q]=P.x;LT[q+1]=P.y+SL*P.s-bil(B,P.x,P.s);thAdd(P.x,P.s,P.y);lineAdd(P.x,P.s,P.y,P.fall||P.g.r,P.d);}
  if(snow&&!P.g.r)track();railStep(dt);hoopStep(dt);raceStep(dt);
  FOR(i,PN)if(pp[i*4+3]>0){pp[i*4+3]-=dt*1.5;pv[i*3+1]-=9*dt;FOR(a,3)pp[i*4+a]+=pv[i*3+a]*dt;}
  view(dt,sx);
  // once round: everything moves back up by one mountain
  if(P.s>LOOP){P.s-=LOOP;P.y+=SL*LOOP;P.gy+=SL*LOOP;cam[2]-=LOOP;cam[1]+=SL*LOOP;P.lap++;FR=.01;thUp(0);lnG=mn(lnG,8);FOR(i,PN){pp[i*4+2]+=LOOP;pp[i*4+1]+=SL*LOOP;}ev(E_ROUND,P.lap,0,0,0);}
  P.red=mx(0,P.red-dt);if(run&&SC.left<=0&&!CB.live&&(P.fall||(!P.air&&!P.g.r))){run=0;SC.b0=SC.b0;ev(E_END,0,0,0,0);}}
