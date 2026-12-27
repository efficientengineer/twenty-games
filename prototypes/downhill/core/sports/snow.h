// ---- snowboard: a ride on one edge or the other. The stick tips the board over; tipped, it bites and draws an arc, and an arc costs nothing. Ask for more than the edge holds and the tail breaks away: spray, and speed gone. Push the stick for a tuck, pull it to scrub.
// The combed piste is fast and hard; the powder beside it is slow, deep and forgiving. Speed is only the mountain: straight down is fast, across is not, and a jump pays when you come down on its far slope
#include "snow_world.h"
// eg: how far the board is tipped, -1 heel .. 1 toe; wd: how far the body is wound up for a spin; pw: how deep the snow is, 0..1; sk: how much the tail slides; wnd: a wound spin still runs; hit: the knees after a hard landing; tu: he left the snow in his tuck, so the stick still held up is no flip
static struct{F eg,wd,pw,sk,sl,wnd,hit,tu;}SB_;
static void snStart(void){memset(&SB_,0,sizeof SB_);P.v[2]=18;}
static void snHop(const F*n,int tk){F w=SB_.wd,c=P.ch,x=P.sx;SB_.tu=0;P.sx=0;hop(n,0,tk);P.sx=x;if(fabs(w)>.3){P.sv=w*(3.6+c*6.2);SB_.wnd=1;}}
static void snMove(F dt){F*v=P.v;needle(dt);F pn=pinch(P.s);
  // a bend throws the rider to its outside, a bit more than its bank holds him: he has to lean on the edge
  if(!P.g.r){F a=kap(P.s)*v[2]*dt*(P.air?.15:.36),x=v[0]-v[2]*a;v[2]+=v[0]*a;v[0]=x;P.a-=a;}
  P.inv-=dt;P.fall=mx(0,P.fall-dt);F sx=clamp(in.x,-1,1),sy=clamp(in.y,-1,1);int jp=in.j,tk=in.t,rel=P.jp&&!jp;P.jp=jp;P.sy=sy;P.sx=sx;if(jp)P.ch=mn(1,P.ch+dt*2.4);int snow=0;static const F UP[3]={0,1,0};
  // wind up: Jump held and the stick to a side turns the shoulders back, letting go lets it all out
  SB_.wd+=((jp?sx:0)-SB_.wd)*(1-exp(-(jp?5:9)*dt));SB_.hit*=exp(-5*dt);
  if(P.g.r){Rail*r=P.g.r;Hit q=railAt(r,P.g.u);if(!P.g.hv){P.g.v=mx(18,v[0]*q.dx+v[2]*q.ds);P.g.hv=1;}P.g.v=clamp(P.g.v+((SL*q.ds-q.dy)*G*.9-P.g.v*.03)*dt,17,SC.on?46:42);P.g.u+=P.g.v*dt;F gv=P.g.v;SB_.eg=SB_.sk=0;
    if(P.g.u>=r->len){F vy=(q.dy-SL*q.ds)*gv;v[0]=q.dx*gv+sx*2;v[2]=q.ds*gv;v[1]=vy+4.4;grindOff();P.y+=.05;P.air=.01;P.off=9;P.airB=CB.base;P.held=tk;}
    else{Hit e=railAt(r,P.g.u);F k=exp(-16*dt);P.ox*=k;P.oy*=k;P.x=e.x+P.ox;P.s+=wr(e.s-P.s);P.y=e.y-SL*P.s+P.oy;v[0]=e.dx*gv;v[2]=e.ds*gv;v[1]=(e.dy-SL*e.ds)*gv;P.a=atan2(e.dx,e.ds);FOR(i,3)P.n[i]=UP[i];P.gy=gh(P.x,P.s);P.gap=P.y-P.gy;P.air=0;P.off=0;if(rel){grindOff();v[0]+=sx*6;v[1]=mx(v[1],-4);hop(UP,1,tk);}}}
  else{
    if(P.air){F w=hyp(v[0],v[2]),k=1-(.0016*w*w+over(w)*.8)*dt/(w?w:1);v[0]*=k;v[2]*=k;}
    v[1]-=G*dt;P.x+=v[0]*dt;P.y+=v[1]*dt;P.s+=v[2]*dt;if(fabs(P.x)>HW-3){P.x=clamp(P.x,3-HW,HW-3);v[0]*=-.3;P.a*=-.3;}
    F e=.6,y=gh(P.x,P.s),n[3]={gh(P.x-e,P.s)-gh(P.x+e,P.s),2*e,gh(P.x,P.s-e)-gh(P.x,P.s+e)};norm(n);F gap=P.y-y,vnn=v[0]*n[0]+v[1]*n[1]+v[2]*n[2];FOR(i,3)P.n[i]=n[i];P.gy=y;
    SB_.pw=pn>.3?0:ss(.3,4,-groom(P.x,P.s));F pw=SB_.pw;
    if(gap>0&&gap<.4&&!P.air&&vnn<(P.press?5:3.4)){P.y=y;gap=0;FOR(i,3)v[i]-=vnn*n[i];vnn=0;}
    F gv=chasm(P.s)<0?gap:P.y-gh(0,lipOf(P.s))-SL*wr(P.s-lipOf(P.s));P.ttg=gap>0?(vnn+sqrt(vnn*vnn+40*mx(0,gv)))/20:0;P.gap=gap;
    if(gap<=0){snow=1;F l0=spd();P.y=y;P.gap=0;if(vnn<0)FOR(i,3)v[i]-=vnn*n[i];
      if(P.air>.12&&!P.fall){F air=P.air;
        // deep snow takes in a board that comes down crooked
        if(pw>.4){P.spin=lerp(P.spin,rnd0(P.spin/PI)*PI,.45*pw);P.flip=lerp(P.flip,rnd0(P.flip/TAU)*TAU,.45*pw);}
        int q=trickLand(-vnn*(1-.5*pw));if(!q)hurt(P.grab>=0?"Let go before you land":"Bad landing");else{F l=spd();if(!l)l=1;F big=mn(4,CB.base>P.airB?(CB.base-P.airB)/200:0),soft=1-ss(5,13,-vnn);
          // down the far side of a jump the drop turns into speed; on the flat the knees take it, and it is gone
          push(q==1?.72:mn(1.3,(l+(l0-l)*(l<36?.35:.1)*soft-(1-soft)*(1-pw)*4+(q>2&&l<42?1.5+big*.7:0)+(soft>.6&&air>.6&&l<40?1.5:0))/l));dust(12+(int)(14*pw+10*(1-soft)),.1,6+4*pw,3+2*pw,.7,3);P.shk=mn(.4,-vnn*.02*(1-.7*pw));SB_.hit=mn(1,-vnn*.075);CB.hold=HOLD;}
        P.spin=P.flip=P.sv=P.fv=0;P.a=atan2(v[0],v[2]);if(q)ev(E_LAND,air,q>2,q==1,-vnn);if(P.grab>=0)grabOff();}
      P.air=0;P.off=0;SB_.wnd=0;}
    else{if(gap>.3||P.air){if(!P.air){P.fl=0;P.airB=CB.base;P.held=tk;pressOff();P.kept=0;}P.air+=dt;}P.off+=dt;}
    if(!P.fall&&P.railT<=0&&(P.air>.1||gap<.35)){Hit q=railNear(P.x,P.s,P.y+SL*P.s,tk?2.7:1.7,tk?1.9:1.3);if(q.r){F al=v[0]*q.dx+v[2]*q.ds,dy=P.y+SL*P.s-q.y,up=v[1]-(q.dy-SL*q.ds)*al,m=hyp(v[0],v[2]);if(al>6&&al>m*.55&&up<(gap<.35?9:2)&&q.i+q.f<q.r->n-.5&&dy>-1.5)if(grindOn(q,sx,sy)){P.g.hv=1;P.g.v=mx(20,m*.98);P.ox=P.x-q.x;P.oy=P.y+SL*P.s-q.y;P.gap=0;}}}
    if(!P.g.r){
      if(P.inv<=0)FOR(i,nTree){Tree*q=trees+i;F dx=fabs(q->x-P.x);if(dx>4)continue;F ds=fabs(wr(q->s-P.s));if(dx<.65*q->k&&ds<.7*q->k&&P.y-(q->y-SL*(P.s+wr(q->s-P.s)))<5*q->k){bump();break;}else if(P.tree!=i&&gap<.35&&dx<2.9&&ds<.4&&v[2]>20){P.tree=i;trick("Close shave",150,1,0);}}
      if(gap<.35&&!P.fall){SB_.tu=sy>.3;F l=spd();int br=sy<-.4&&!P.press&&!tk&&!jp,tu=sy>.3&&!P.press;if(l<.1)l=.1;
        // from edge to edge the board has to come up flat and go over: that takes a moment, longer in deep snow
        F E=P.press?P.bal*.5+sx*.2:sx*(tu?.55:1)*(1-.5*fabs(SB_.wd));SB_.eg+=clamp((E-SB_.eg)*11,-1,1)*(6.8-2.2*pw)*dt;F eg=SB_.eg,vd=atan2(v[0],v[2]);
        // the nose goes where the edge points it, the rider follows as fast as the edge can hold him; what is left between the two is the slide
        P.a+=eg*(2.35+.14*UP_[2])/(1+l*.011)*dt;F sl=P.a-vd,hold=(37+2.5*UP_[2])*(1-.2*pw),m=br?1.15:.36,w=clamp(sl*(fabs(eg)>.1||br?7:14),-hold/l,hold/l);
        if(!br&&fabs(eg)<.1&&!sx)P.a-=sl*5*dt;if(br)sl+=(sgn(sl?sl:P.x>0?-1:1)*.95-sl)*(1-exp(-6*dt)),P.a=vd+sl;if(fabs(sl)>m){sl=lerp(sl,sgn(sl)*m,1-exp(-14*dt));P.a=vd+sl;}
        if(!br){vd+=w*dt;}
        // no edge, no line: a flat board looks for the way down. And the run has soft sides
        if(!sx){F k=1-exp(-.45*dt);vd-=vd*k;P.a-=P.a*k;}{F o=fabs(P.x)-half(P.s);if(o>0&&vd*P.x>-.35*fabs(P.x)&&pn<.05){F k=-sgn(P.x)*mn(2.6,o*.45)*dt;vd+=k;P.a+=k;}}if(!SC.b1st&&P.d<115){F o=P.x-mid(P.s),k=-sgn(o)*ss(5,14,fabs(o))*4*dt;vd+=k;P.a+=k;}
        vd=clamp(vd,-1.3,1.3);P.a=clamp(P.a,-2.2,2.2);SB_.sl=P.a-vd;F sk=SB_.sk=ss(.20,.36,fabs(SB_.sl))*(1-.6*pw);
        {F h=hyp(v[0],v[2]);v[0]=sin(vd)*h;v[2]=cos(vd)*h;}
        // out of a clean arc into the next: the board springs back
        if(sx*P.cv<-.05){if(fabs(P.cv)>.25&&l<39)push(1+SP->pump*fabs(P.cv)*(1-sk)/l);P.cv=0;}P.cv=clamp(P.cv+sx*dt*1.4,-1,1);if(!sx)P.cv*=1-dt;
        F W_=spd();if(!W_)W_=1;F dr=.2+W_*W_*(tu?.76:1)*SP->drag*(SC.on?.75:1)*(1-.055*UP_[0])*(1+.30*pw)+over(W_)+sk*(br?14:5.5)+(br?2:0)-(bst>0&&!br?12:0);push(mx(0,1-dr*dt/W_));if(W_<21&&!br)v[2]+=(W_<8?11:6)*dt;
        // what the snow does: a thin fan off a carving edge, a wall of it off a slide, a wave over the knees in the deep
        F g=fabs(eg),ed=sgn(eg?eg:SB_.sl);if(sk>.15){FOR(i,sk>.6?3:1){F u=(rnd()-.5)*1.4;puff(P.x+sin(P.a)*u-ed*.25,P.y+.05,P.s+cos(P.a)*u,-ed*(3+rnd()*7)*sk,1.2+rnd()*4.6*sk,v[2]*(.72+.2*rnd()));}}else if(g>.45&&l>14&&rnd()<g*.5)puff(P.x+ed*.2,P.y+.03,P.s-.4,-ed*(1+rnd()*2.5),.6+rnd()*1.6,v[2]*.8);
        if(pw>.3&&l>10&&rnd()<pw*.85){F u=rnd()-.5;puff(P.x+u*.9,P.y+.1+rnd()*.25,P.s-.3,u*4-ed*g*3,1.4+rnd()*2.4,v[2]*(.55+.3*rnd()));}
        if(pw>.6&&l>20)fuel(dt*.025*g);
        P.stuck=W_<5&&!br?P.stuck+dt:0;if(P.stuck>.8){v[0]+=sgn(mid(P.s)-P.x)*8;v[2]+=6;P.inv=1;P.stuck=0;P.a=0;}
        if(rel||P.jb>0){if(P.jb>0)P.ch=mx(P.ch,P.jc);if(!P.press&&!P.kept)bankCombo();snHop(n,tk);}}
      else if(!P.fall){SB_.sk=0;
        if(rel){if(P.off<.12&&P.air<.13){v[1]=mx(v[1],-SL*v[2]);snHop(n,tk);}else{P.jb=.16;P.jc=P.ch;P.ch=0;}}
        SB_.eg*=1-4*dt;
        if(sy<.3)SB_.tu=0;if(P.air>.03){int g=P.grab>=0;F X=fabs(sx)<.25?0:sx,Y=SB_.tu||fabs(sy)<.35||(!P.fv&&P.ttg<.7)||(g&&fabs(P.fv)<2)?0:sy;
          // a spin that was wound up runs on by itself, as many half turns as there is air for; the stick takes it over
          if(X)SB_.wnd=0;
          if(X)P.sv+=(X*SP->spin*(g?.9:1)*(1+.05*UP_[3])-P.sv)*(1-exp(-4*dt));else if(SB_.wnd){F T=mx(.10,P.ttg-.10),a=rnd0((P.spin+P.sv*T)/PI)*PI;P.sv+=(clamp((a-P.spin)/T,-11,11)-P.sv)*(1-exp(-14*dt));}else{F a=rnd0((P.spin+P.sv*.16)/SP->snap)*SP->snap;P.sv+=((a-P.spin)*70-P.sv*14)*dt;}
          if(Y)P.fv+=(Y*SP->flip*(g?.87:1)*(1+.05*UP_[3])-P.fv)*(1-exp(-4*dt));else{F a=rnd0((P.flip+P.fv*.2)/TAU)*TAU;P.fv+=((a-P.flip)*50-P.fv*12)*dt;}P.spin+=P.sv*dt;P.flip+=P.fv*dt;}
        v[0]+=sx*(P.grab<0&&P.air>.1?3.4:4)*dt;if(gap>.3){F w=pull(P.x,P.s);if(w&&sx*w>=0)v[0]+=w*dt;}}
      P.jb-=dt;}}
  onSnow=snow;trW=1.15+1.0*SB_.sk+.9*SB_.pw;}
static void snAfter(F dt){if(!P.air&&!P.g.r&&!P.fall)P.lean+=(SB_.eg*(P.press?.4:1)-P.lean)*(1-exp(-16*dt));}
// the camera sits low behind the line he rides, not behind the board: in an arc the board swings across the picture and the horizon tips with it; over a drop it hangs back and looks at the landing
static void snView(F dt,F sx){F*v=P.v,l=hyp(v[0],v[2]),A=l>3?atan2(v[0],v[2]):0,h=clamp(P.y-P.gy-1,0,16),e=1-exp(-4*dt),q=1-exp(-8*dt);camA+=(A*.8-camA)*(1-exp(-3.4*dt));P.up=lerp(P.up,h,e);F D=(tall?7.6:5.9)+l*.055+P.up*.42,x=P.x-sin(camA)*D,s=P.s-cos(camA)*D,y=P.y+(tall?4.2:2.5)+P.up*.24+SL*(P.s-s);
  cam[0]=lerp(cam[0],x,1-exp(-13*dt));cam[2]=s;cam[1]=lerp(cam[1]+v[1]*dt,y,q);cam[1]=mx(cam[1],bil(B,cam[0],s)-SL*s+1.2);P.look=.45-P.up*.45-(tall?1.6:0);P.roll=lerp(P.roll,P.air||P.g.r?0:-SB_.eg*.10*ss(10,30,l),1-exp(-5*dt));P.fov=lerp(P.fov,(SC.on?.09:0)+(P.sy>.3&&!P.air?.05:0)+mx(0,l-22)*.007,e);P.shk*=exp(-9*dt);}
// the others keep clear of the trees
static void snRivals(F dt){static int n;static F av[NRV];rivals_(dt);if(++n%8==0)FOR(i,NRV){Riv*r=rv+i;av[i]=0;if(!r->air)FOR(j,nTree){Tree*q=trees+j;F d=wr(q->s-20-r->q),x=r->x-q->x;if(d>0&&d<16&&fabs(x)<2.2){av[i]=x<0?-26:26;break;}}}FOR(i,NRV)rv[i].vx+=av[i]*dt;}
// the body. A board has a toe side and a heel side, and they look nothing alike: over the toes the hips go in and a hand reaches for the snow, over the heels he sits back with his arms out in front
static void snPose(const void*p_,F now){const Player*p=p_;if(p->fall||p->g.r||!run)return;int me=p==&P||p->s==P.s;F l=hyp(p->v[0],p->v[2]),face=cos(p->sw?PI-p->spin:-p->spin)>=0?1:-1;
  static const F ST[]={-.06,.70,.02,.30,.04,.55,.40,.92,-.55,-.30,1.00,.50,0,0,0,0},TOE[]={.12,.55,.02,.42,.02,.35,.66,.42,-.34,-.05,1.12,.72,0,0,0,0},HEEL[]={-.34,.52,.03,.92,.06,.45,.50,.98,-.40,-.42,.62,.60,0,0,0,0},TK[]={-.16,.50,-.03,1.02,.16,.30,.46,.60,-.46,-.26,.66,.52,0,0,0,0},BRK[]={-.36,.58,.02,.75,.02,.10,.30,1.12,-.62,.10,1.10,.70,0,0,0,0};
  if(!p->air&&!p->press){F c=p->lean*face,k=ss(.12,.85,fabs(c)),w=me?SB_.wd:0,ch=p->ch;if(ch<=0){pose(1,ST);T_[HY]+=.010*sin(t*9)-.05*ss(20,40,l);}if(p->sy>.3&&me)pose(1-k,TK);pose(k*(1-.5*ch),c>0?TOE:HEEL);T_[LEAN]=p->lean*mn(1,.25+l*.028)*.92;
    if(me){F d=SB_.pw,s=SB_.sk;if(p->sy<-.4&&ch<=0)pose(s,BRK);T_[TR]-=.16*d;T_[HZ]+=.09*d;T_[BP]+=.07*d;T_[LIFT]-=.02*d;T_[HY]-=.16*SB_.hit;T_[TB]+=.3*SB_.hit;
      // wound up: the shoulders and both arms go round against the spin to come
      if(fabs(w)>.05){F f=w*face;T_[TY]-=f*1.05;T_[AX]+=f*.05;T_[AZ]+=f*.55;T_[BZ]+=f*.30;T_[AY]+=.25*fabs(f);T_[BY]+=.25*fabs(f);T_[TB]-=.15*fabs(f);}}}
  else if(p->air&&me&&p->grab<0&&fabs(p->sv)<2&&fabs(p->fv)<2){F q=ss(.45,.1,p->ttg);if(p->ttg<.45){T_[HY]+=.10*(1-q);T_[LIFT]*=.4;T_[TB]*=.7;}}}
// three mountains. The first: a resort on a fine day, a wide combed piste, jumps in a row, the park and the pipe. The second: a glacier high above the trees at the end of the day, steep, all cornices and gullies, two chasms. The third: the forest at dusk and by lantern light, deep snow
static const Course C_SNOW[3]={
 {SNOWB,T_SNOW,31,3,1,.55,.32,LOOP,"S110 J150,1,4 T150,42 L130 J170,2,2 T140,-46 R170 J150,1,1 P200 T150,40 J160,2,6 C330 T150,-38 J150,1"},
 {SNOWB,T_SNOW,36,8,.30,-.12,.38,LOOP,"S90 X110,35 T150,-52 G230,62 K120,42 J190,3,6 T140,48 C330 L120,1 T140,-50 X110,45 G210,68 T150,55 K110,36 C330 T130,-40"},
 {SNOWB,T_SNOW,31,6,.02,-.95,.33,LOOP,"S80 L120 T150,48 F190 J160,2,2 G220,56 T140,-52 R150,1 F190 K120,30 T150,50 J180,3,6 C330 T140,-45"}};
static const Game GM_SNOW={.sp={2.6,6,5,21,36,.0058,9.2,8.6,0,2.0,PI,0,{"Indy","Melon","Nose grab","Tail grab","Method"},{"50-50","Boardslide","Nose slide","Tail slide","Blunt"},{"Tail press","Nose press"}},.world=snWorld,.park=snPark,.mesh=snMesh,.start=snStart,.move=snMove,.after=snAfter,.view=snView,.rivals=snRivals,.draw=snDraw,.pose=snPose};
