// ---- skateboard: arcade streets. Kicks make the speed, lips and ramps throw him high, and everything between two landings is a trick: flip, grab, grind, manual, over and over
#include "skate_street.h"
static const Course C_SKATE[3]={
 {SKATEB,T_CITY,15,0,.75,.35,.1,SLAP,"A112,1 A112,0 B112,3 A112,2 K112,6 A112,1 A112,0 B112,4 A112,2 K112,6"},
 {SKATEB,T_CITY,15,0,-.75,-1,.1,SLAP,"D112,7 D112,8 E112,9 A112,2 K112,6 D112,7 B112,4 E112,9 D112,8 K112,6"},
 {SKATEB,T_CITY,15,0,.45,-.2,.1,SLAP,"A112,1 K112,5 F112,10 A112,2 K112,5 B112,3 F112,10 K112,5 A112,0 B112,4"}};
#define LIM(s) (skRm(s)-.4)
// pt: where the foot is in a kick, 0 none; kt: since the last one; sg: speed of it still to come; uy: up was held; ma, mb: since the stick was down, up; mq: a manual was asked for; fk, fT, fD: which flip of the board, its time left, its length; tn: steps to the next look at where he lands; vs: the side of the ramp under him in the air; ws: the side of the wall he rides
static struct{F pt,kt,sg,ma,mb,mq,fT,fD,br,ya,wt,cy,ly;int vs,ws,fk,uy,tn;}K;
// how long until he lands, over whatever lies ahead
static NOIN F tLand(void){F y=P.y,u=P.v[1],x=P.x,s=P.s,T=0;while(T<3){T+=.05;u-=G*.05;y+=u*.05;s+=P.v[2]*.05;if(!K.vs){F L=LIM(s);x=clamp(x+P.v[0]*.05,-L,L);}if(u<0&&H(x,s)>y)break;}return T;}
static NOIN void fly(int tk){P.fl=0;P.airB=CB.base;P.held=tk;P.lat=0;pressOff();P.kept=0;P.air=.01;K.pt=K.sg=0;K.tn=0;P.sv=P.fv=0;}
static NOIN void sPop(F up,int tk){P.v[1]=mx(P.v[1],0)+up;ev(E_JUMP,P.ch,0,0,0);P.ch0=P.ch;fly(P.tp);P.ch=P.jb=0;P.y+=.04;P.off=9;}
#define POP (SP->pop+P.ch*(2.7+.3*UP_[1])+(SC.on?.6:0))
// something is in the way: up to the waist he hops onto it (from the air a little more), past the rest he is put, so that a bump never ends a line for long
static NOIN void sHit(F d,F os,F ox,F w){F*v=P.v;const Blok*b=bk_+hB;
  // wedged between two of them in the air: out over the top
  static F lt;static int n;n=P.air&&t>=lt&&t-lt<.02?n+1:0;lt=t;if(n>45){n=0;P.y+=d;v[1]=0;return;}
  if(d<(P.air?1.8:.9)){P.y+=d;if(d>.5)push(.85);v[1]=mx(0,v[1]);P.shk=.12;return;}
  F q=md(os,SLAP);if(q>b->s0&&q<b->s1){P.x=ox;v[0]=0;P.a=0;return;}
  F L=LIM(P.s),e=P.x-(b->x0+b->x1)/2;int d_=e>0?1:-1;if(b->x1+.8>L)d_=-1;if(b->x0-.8<-L)d_=1;P.s=os;P.x+=d_*.13;v[2]=mx(6,w*.985);v[0]=0;P.a=0;if(P.inv<=0){ev(E_BUMP,0,0,0,0);P.shk=.25;}P.inv=.6;}
static void sWall(int e){K.ws=e;K.wt=0;P.v[0]=0;P.v[1]=clamp(P.v[1],1.5,4);P.a=0;P.grab=-1;K.fT=0;P.sv=P.fv=0;P.spin=P.flip=0;trick("Wallride",200,1,0);}
static void sMove(F dt){F*v=P.v;P.inv-=dt;P.fall=mx(0,P.fall-dt*1.5);F sx=clamp(in.x,-1,1),sy=clamp(in.y,-1,1);int jp=in.j,tk=in.t,hit=tk&&!P.tp,rel=P.jp&&!jp,up=sy>.35,kick=up&&!K.uy;P.jp=jp;P.sy=sy;P.sx=sx;K.uy=up;if(jp)P.ch=mn(1,P.ch+dt*3.4);stk=0;int snow=0;
  // down and up within a moment, about to land or just landed: a manual
  K.ma=sy<-.5?0:K.ma+dt;K.mb=sy>.5?0:K.mb+dt;K.mq=K.ma+K.mb<.26&&K.ma+K.mb>0?.4:K.mq-dt;K.kt+=dt;
  K.br+=((sy<-.4&&!P.air&&!P.press&&!P.g.r&&!tk&&!jp&&!P.fall&&K.mq<0&&!CB.live)-K.br)*(1-exp(-9*dt));static const F U[3]={0,1,0};
  if(P.fall)K.vs=K.ws=0;
  // so many tricks a minute: what is special here must be over sooner
  if(SC.on)SC.special=mx(0,SC.special-dt*.09);
  // the pole is kind for the first seconds of a grind or a manual
  if((P.g.r?P.g.t:P.press?P.pT:9)<1.8){P.bal*=1-2.5*dt;P.balV*=1-2.5*dt;}
  if(P.g.r){Rail*r=P.g.r;Hit q=sAt(r,P.g.u);P.g.hv=1;P.g.v=clamp(P.g.v-(q.dy*9+(P.g.v-15)*.12)*dt,8,24);P.g.u+=P.g.v*dt;F g=P.g.v;
    if(P.g.u>=r->len){grindOff();P.railT=.12;v[0]=q.dx*g+sx*2;v[2]=q.ds*g;v[1]=q.dy*g+3.6;P.y+=.04;fly(tk);P.off=0;P.x=q.x+P.ox;}
    else{q=sAt(r,P.g.u);F k=exp(-18*dt);P.ox*=k;P.oy*=k;P.x=q.x+P.ox;P.s=q.s;P.y=q.y+P.oy;v[0]=q.dx*g;v[1]=q.dy*g;v[2]=q.ds*g;P.a=0;FOR(i,3)P.n[i]=U[i];P.gy=H(P.x,P.s);P.gap=P.y-P.gy;P.air=0;P.off=0;FOR(i,2)if(rnd()<.5)puff(P.x,P.y+.03,P.s-.3,(rnd()-.5)*5,1+rnd()*3,g*.55);
      if(rel){grindOff();P.railT=.15;v[0]=sx*4;v[1]=mx(-1,v[1]);F u=POP;sPop(u,tk);P.off=0;}}}
  else if(K.ws){F X=K.ws*(skRm(P.s)-.12);K.wt+=dt;stk=1;v[1]-=6.5*dt;P.x+=(X-P.x)*(1-exp(-25*dt));P.s+=v[2]*dt;P.y+=v[1]*dt;P.gy=H(P.x,P.s);P.gap=P.y-P.gy;P.air=.2;P.ttg=.2;P.n[0]=-K.ws*.9;P.n[1]=.45;P.n[2]=0;P.a=0;grow(260*dt);
    if(rel){v[0]=-K.ws*4.5;v[1]=0;K.ws=0;trick("Wallie",150,1,0);sPop(6,tk);}else if(K.wt>.85||P.gap<.5||skRm(P.s+1)>skRm(P.s)+.05){v[0]=-K.ws*3.5;K.ws=0;P.air=.13;K.tn=0;}}
  else if(P.air||P.fall>.5&&P.y>H(P.x,P.s)+.1){F os=P.s,ox=P.x;P.air+=dt;P.off+=dt;
    if(K.vs){v[0]=0;stk=1;P.a=atan2(K.vs*v[1],mx(v[2],1));}else v[0]+=sx*4*dt;
    v[1]-=G*dt;P.x+=v[0]*dt;P.y+=v[1]*dt;P.s+=v[2]*dt;F L=LIM(P.s);if(fabs(P.x)>L){P.x=sgn(P.x)*L;v[0]=0;}
    F y=H(P.x,P.s),d=y-P.y;P.gy=y;P.gap=mx(0,-d);if(K.tn--<=0){K.tn=8;P.ttg=tLand();}else P.ttg=mx(0,P.ttg-dt);
    if(zK[(int)(md(P.s,SLAP)/SKB)]==Z_PARK&&P.gap>5.4)v[1]=mn(v[1],0);
    if(d>=0){int b=hB,sl=b>=0&&bk_[b].k&&d<1;if(d>.45&&!sl)sHit(d,os,ox,v[2]);else if(v[1]<=0||d>.02){snow=1;P.y=y;P.gap=0;F g[2],im=mx(0,-v[1]),w;lead(b,P.x,P.s,g);
        // back into the ramp the fall is speed again; on a slope that falls away some of it is
        if(sl&&fabs(g[0])>.6){int e=g[0]>0?1:-1;w=hyp(im,v[2])+.6;P.a=atan2(-e*im,mx(v[2],.5));im*=.4;}else{F h=hyp(v[0],v[2]),z=clamp(g[1],-.5,0);w=mn((h-z*im)/hyp(1,z),h+(h<15?3:1));im=mx(0,im+z*h);P.a=clamp(atan2(v[0],v[2]),-1.2,1.2);}
        w=mn(w,23.5);if(P.fall<=0){F air=P.air;if(P.grab>=0){grabOff();P.held=tk;}F b0=P.airB;int q=trickLand(im),rv=K.vs&&tk;if(!q)hurt("Bad landing");else{w*=q==1?.95:1;if(CB.base>b0)w=mx(w,mn(w+.4+(CB.base-b0)/500,SP->top-3.5));if(rv)trick("Revert",150,1,0);dust(im>6?9:4,.05,3,1.5,.4,0);P.shk=mn(.3,im*.017);CB.hold=.55;ev(E_LAND,air,q>2,q==1,im);if(rv)P.held=1;}}
        else w=mx(w,9);P.spin=P.flip=P.sv=P.fv=0;P.grab=-1;K.fT=0;K.vs=0;P.air=P.off=0;v[0]=w*sin(P.a);v[1]=w*clamp(g[1],-1,.4)*cos(P.a);v[2]=w*cos(P.a);if(P.jb>0&&!P.fall){P.ch=mx(P.ch,P.jc);if(!tk)bankCombo();v[1]=0;sPop(POP,tk);}}}
    else if(!P.fall){
      if(P.railT<=0&&!K.vs){Hit q=sNear(P.x,P.s,P.y,tk?2.1:.55,tk?1.2:.3,tk?1.7:.4);if(q.r&&v[2]>3&&(tk||v[1]<0)&&v[1]<(tk?6:9)){F w=hyp(v[0],v[2]);if(P.grab>=0)grabOff();K.fT=0;P.flip=0;if(grindOn(q,sx,sy)){P.g.v=mx(9,w*1.02);P.ox=P.x-q.x;P.oy=P.y-q.y;P.gap=0;}}}
      if(!P.g.r&&tk&&!K.vs&&P.gap>.35&&P.railT<=0&&v[2]>4){int e=P.x>0?1:-1,z=zK[(int)(md(P.s,SLAP)/SKB)];if(fabs(P.x)>LIM(P.s)-.8&&(sx*e>.3||v[0]*e>1.2)&&z!=Z_PIER&&md(P.s,SKB)<92)sWall(e);}
      if(!P.g.r&&!K.ws){if(rel){if(P.off<.13&&P.air<.14&&!K.vs)sPop(POP,tk);else{P.jb=.16;P.jc=P.ch;P.ch=0;}}
        if(P.air>.03){// a tap is enough: a turn once begun goes all the way
          F c=P.spin/PI,e=P.flip/TAU;airTurn(dt,!sx&&fabs(c-rnd0(c))>.08&&fabs(P.sv)>2?sgn(P.sv):sx,!sy&&fabs(e-rnd0(e))>.04&&fabs(P.fv)>2?sgn(P.fv):sy);}}}
    if(P.jb>0)P.jb-=dt;}
  else{snow=1;P.off=0;F os=P.s,ox=P.x,g[2],h0=H(P.x,P.s);int b0=hB;lead(b0,P.x,P.s,g);F cx=1/hyp(1,g[0]),sn=g[0]*cx,cs=1/hyp(1,g[1]),ss_=g[1]*cs,w=spd(),a=P.a;int br=K.br>.3;
    // lean and the board turns along an arc: at once, and tighter the slower it goes
    F r=P.press?sx*.9+P.bal*.5:sx*(SP->turn+.14*UP_[2])*(1-.25*P.dk)/(1+w*.026);if(P.fall)r=0;K.ya+=(r-K.ya)*(1-exp(-16*dt));a+=K.ya*dt;if(!sx&&fabs(g[0])<.05)a*=exp(-2.2*dt);if(g[0]==0)a=clamp(a,-1.1,1.1);else a=clamp(a,-1.5,1.5);
    F sa=sin(a),ca=cos(a);w-=(sa*sn*4.5+ca*ss_*9)*dt;a-=(ca*sn*4.5-sa*ss_*2)/mx(w,3)*dt;
    // legs: every push of the stick up is a kick, best in a calm beat; held it kicks by itself, a little weaker. Hands off he only kicks to keep rolling
    F top=(SP->top+.5*UP_[0])*(1+.07*P.dk)+(SC.on?1.5:0)+(bst>0?.7:0),k=0;if(!br&&!P.fall){if(kick&&!P.press){P.lat=0;k=3.6*clamp(K.kt/.36,.15,1)*clamp((top-w)/5,0,1);}else if(!P.press&&up&&K.kt>.52)k=2.6*clamp((top-1.5-w)/5,0,1);else if(!P.press&&!up&&!jp&&!tk&&w<11&&K.kt>.85)k=2;
      if(k||kick&&!P.press){K.sg+=k;K.kt=0;K.pt=1e-4;if(up){ev(E_KICK,k,0,0,0);P.fov+=.012*k;P.shk=mx(P.shk,.03);dust(2,.03,1,.6,.5,0);}}}
    if(K.pt>0&&(K.pt+=dt/.42)>=1)K.pt=0;if(jp||br||P.press)K.pt=0;k=K.sg*mn(1,13*dt);K.sg-=k;w+=k;if(jp&&!P.press&&w<14)w+=(w<9?8:5)*dt;
    w-=(.25+w*(P.press?.02:.045-.02*P.dk)+mx(0,w-top)*.5+(K.kt>1.2&&!P.press?mx(0,w-11.5-3*P.dk)*(.35-.15*P.dk):0))*dt;if(br)w-=mn(14,mx(0,w-2)*8)*dt;w=mx(w,P.fall?8:g[1]>.02||g[0]?3.2:.4);
    if(b0<0&&g[1]<-.44&&zK[(int)(md(P.s,SLAP)/SKB)]/2==Z_ST2/2){P.shk=mx(P.shk,.07);w=mx(6,w-4*dt);}
    P.a=a;sa=sin(a);ca=cos(a);F u=sa*sn+ca*ss_;P.x+=w*sa*cx*dt;P.s+=w*ca*cs*dt;const Blok*b=b0<0?0:bk_+b0;
    // over the lip of a ramp at the side: straight up, and straight back in
    int e=sa>0?1:-1;if(b&&b->k==K_QP&&b->a*e>0&&g[0]*e>.8&&(e>0?P.x>b->x1-.03:P.x<b->x0+.03)){F q=mx(3.2,fabs(w*sa));P.x=e>0?b->x1-.04:b->x0+.04;P.y=mx(P.y,h0);v[0]=0;v[2]=w*ca;v[1]=q*.95;if(rel||jp||P.jb>0){P.ch=mx(P.ch,P.jb>0?P.jc:.3);if(!P.press&&!P.kept)bankCombo();sPop(1.5+P.ch*(3+.3*UP_[1]),tk);}else fly(tk);K.vs=e;K.ya=0;P.n[0]=-e*VERT_;P.n[1]=.31;P.n[2]=0;stk=1;}
    else{F L=LIM(P.s);if(fabs(P.x)>L){P.x=sgn(P.x)*L;if(P.a*P.x>0){w*=1-sa*sa*.3;P.a=K.ya=0;}}
      F y=H(P.x,P.s),d=y-P.y,v1=w*u;int b1=hB;v[0]=w*sin(P.a)*cx;v[1]=v1;v[2]=w*cos(P.a)*cs;P.gy=y;P.gap=0;P.air=0;lead(b1,P.x,P.s,g);
      if(b1!=b0&&d>.24&&!(b1>=0&&bk_[b1].k==K_QP))sHit(d,os,ox,w);
      // the ground falls away faster than he does: he flies
      else if(d<-.24||!g[0]&&v1-w*(cos(P.a)*g[1]/hyp(1,g[1]))>2.1){P.gap=mx(0,-d);v[1]=mn(v[1],8.6);fly(tk);P.ttg=tLand();}
      else{P.y=y;P.n[0]=-g[0];P.n[1]=1;P.n[2]=-g[1];norm(P.n);cx=1/hyp(1,g[0]);cs=1/hyp(1,g[1]);v[0]=w*sin(P.a)*cx;v[2]=w*cos(P.a)*cs;v[1]=w*(sin(P.a)*g[0]*cx+cos(P.a)*g[1]*cs);push(w/mx(spd(),.1));
        if(!P.fall&&!P.press&&K.mq>0&&w>5){P.lat=1;K.mq=0;}if(P.press&&(w<4||hit&&P.lat&&P.pT>.3))P.lat=0;
        // Trick beside a rail: he hops onto it
        if(hit&&!P.press&&!P.fall&&w>4){Hit q=sNear(P.x,P.s,P.y,1.5,1.1,.1);if(q.r&&grindOn(q,sx,sy)){P.g.v=mx(9,w);P.ox=P.x-q.x;P.oy=P.y-q.y;P.tb=0;goto on;}}
        if(rel&&fabs(g[0])>.5){P.jb=.35;P.jc=P.ch;P.ch=0;}else if(!P.fall&&fabs(g[0])<=.5&&(rel||P.jb>0)){if(P.jb>0)P.ch=mx(P.ch,P.jc);if(!P.press&&!P.kept)bankCombo();sPop(POP,tk);P.ttg=tLand();}}}
    on:P.jb-=dt;}
  onSnow=snow;}
// ---- Trick in the air: a tap turns the board once under his feet, the stick says how; held on, he catches it and grabs it. Held from before the jump it is a grab at once. Close to the ground the hand lets go by itself
static const char*const FN_[][5]={{"Heelflip","Kickflip","Hardflip","Pop shove-it","360 flip"},{"Laser flip","Double kickflip","Dragon flip","Bigspin flip","Nightmare flip"}};
static void sAirT(F dt,F x,F y,int tk,int hit){if(K.ws)return;if(P.grab>=0){P.grabT+=dt;if(!tk||P.ttg<.16){int t_=tk;grabOff();P.held=t_;return;}
    if(!P.grabF&&P.grabT>.12){int s=P.spc=SC.on;P.grabF=trick(s?GSPC[P.grab]:GRAB[P.grab],s?500:120,1,s);}else if(P.grabF)grow(dt*(P.grabT<1?300:100)*P.grabF);return;}
  if(K.fT>0){if((K.fT-=dt)>0)return;K.fT=0;trickSw(FN_[(int)SC.on][K.fk],SC.on?400:K.fk==4?250:150,1);if(tk&&P.ttg>.3){P.grab=pick(x,y);P.grabT=P.grabF=0;}return;}
  // pressed a moment too early it counts as well
  if((hit||P.tb>0)&&P.ttg>.22){K.fk=pick(x,y);if(K.fk==4)K.fk=(int)(rnd()*2)*3+1;K.fD=K.fT=mn(.36,P.ttg-.1);P.held=P.tb=0;}else if(tk&&P.held&&P.ttg>.45){P.grab=pick(x,y);P.grabT=P.grabF=0;P.held=P.tb=0;}}
// ---- the camera of a friend who rolls along behind: low and close, its lens wider the faster he goes; it looks down the hill, and up at him when he flies
static void sView(F dt,F sx){F l=hyp(P.v[0],P.v[2]),q=1-exp(-8*dt),h=P.y-P.gy,z=P.gy;if(cam[2]>P.s||cam[2]<P.s-20){K.cy=P.gy;K.ly=P.y;}camA+=((K.vs?0:P.a*.5)-camA)*(1-exp(-4*dt));F D=(tall?4.7:3.3)+l*.035+mn(h,6)*.12,x=P.x-sin(camA)*D,s=P.s-cos(camA)*D,L=skRm(s)-1.6;x=clamp(x,-L,L);if(K.vs||K.ws)x-=(K.vs+K.ws)*1.8;
  // the height of the hill itself, without what stands on it; it keeps up with him through the air
  F n=floor(s/SLAP),y=mx(zp(s-n*SLAP)-n*zD-.2,z)+h*.7;K.cy+=(y-K.cy)*(1-exp(-9*dt));n=floor((P.s+9)/SLAP);y=zp(P.s+9-n*SLAP)-n*zD;K.ly+=((mx(y,P.y-1.6-h*.14)*.7+P.y*.3-P.y)-K.ly)*(1-exp(-5*dt));
  cam[0]=lerp(cam[0],x,1-exp(-12*dt));cam[2]=s;cam[1]=K.cy+(tall?1.9:1.25);cam[1]=mx(cam[1],H(cam[0],s)+.7);P.look=K.ly+SL*7+(tall?1.9:1.05);P.roll=lerp(P.roll,P.air||P.g.r?0:-P.lean*.05,q);P.fov=lerp(P.fov,.10+clamp((l-7)*.026,0,.42),q*.3);P.shk*=exp(-10*dt);}
// ---- the others: each keeps to a lane, kicks and ollies; lips throw them like the rider, and they flip over the big ones. Height is map height: over the hill as a straight line
static Rail*rG[NRV];static F rF[NRV],rFv[NRV];
static void sStart(void){memset(&K,0,sizeof K);P.lat=0;stk=0;P.v[2]=.5;P.y=P.gy=H(P.x,P.s);K.ly=0;K.cy=P.y;cam[2]=P.s-4;FOR(i,NRV){static const F X[]={-2.6,2.3,-3.4,3.2,-1.5};rG[i]=0;rF[i]=rFv[i]=0;rv[i].v=.5+.2*i;rv[i].x=X[i];rv[i].q=2.2+i*1.3;rv[i].lane=X[i];rv[i].lt=2+i*.5;rv[i].h=H(rv[i].x,20+rv[i].q)+SL*(20+rv[i].q);}}
static void sRiv(int i,Player*z){z->flip=rF[i];}
static void sRivals(F dt){F me=rGo();FOR(i,NRV){Riv*r=rv+i;F s=20+r->q,d=r->q-me,vt=rSkill+r->bias*.5+.5*sin(t*.5+i*2.1)+clamp(-d*.02,-1.2,1.4),z=md(s,SLAP),up=(z-s)*-SL,g;
    if((r->lt-=dt)<0){r->lt=2+rnd()*4;static const F LN_[]={-5,-2,0,0,0,2,5};r->lane=LN_[(int)(rnd()*7)];}
    if(rG[i]){Rail*e=rG[i];F f=(z-e->s0)/(e->s1-e->s0);r->q+=r->v*dt;if(f>=.98){rG[i]=0;r->hv=e->t<e->up-1?0:3;r->air=.01;}else{f=mx(f,0);r->x=lerp(r->x,lerp(e->x0,e->x1,f),.2);r->h=lerp(r->h,lerp(e->up,e->t,f)+SL*z,.3);r->spin=lerp(r->spin,PI/2*(i&1),.2);}r->a*=.9;goto on;}
    if(!r->air){F L=LIM(s+8),w=clamp((clamp(r->lane,-L,L)-r->x)*.9,-3.5,3.5);r->v+=clamp(vt-r->v,-5*dt,(r->v<8?4.5:2.4)*dt);r->vx+=(w-r->vx)*(1-exp(-6*dt));}
    r->q+=r->v*dt;s+=r->v*dt;r->x+=r->vx*dt;{F L=LIM(s);r->x=clamp(r->x,-L,L);}g=H(r->x,s)+SL*s;
    if(r->air){r->air+=dt;r->hv-=G*dt;r->h+=(r->hv+SL*r->v)*dt;r->spin+=r->sv*dt;rF[i]+=rFv[i]*dt;if(r->hv<1)FOR(k,nSR){Rail*e=SR+k;F q=md(s,SLAP);if(q<e->s0-.4||q>e->s1-4||fabs(r->x-e->x0)>1)continue;if(fabs(r->h-SL*q-lerp(e->up,e->t,(q-e->s0)/(e->s1-e->s0)))<.5){rG[i]=e;r->air=r->sv=rF[i]=0;break;}}
      if(r->h<=g){r->h=g;r->hv=r->air=r->spin=r->sv=rF[i]=0;}}
    else{// hv: how fast the ground carries him up; when it ends, off he goes
      F k=(g-r->h)/dt-SL*r->v;if(g<r->h-.3||r->hv-k>2.6){r->air=.01;r->hv=mx(r->hv,-3)+(rnd()<.6?4.5:0);r->h+=.02;F T=(r->hv+sqrt(mx(0,r->hv*r->hv)+2*G*3))/G;int q=(int)(rnd()*3);r->sv=q==1?TAU/T:0;rFv[i]=q==2&&T>.75?TAU/T*(rnd()<.4?-1:1):0;}else{r->hv=g>r->h+.25?0:lerp(r->hv,k,1-exp(-30*dt));r->h=g;}}
    on:r->a+=(atan2(r->vx,mx(r->v,1))*(!rG[i])-r->a)*(1-exp(-8*dt));r->lean+=(clamp(r->vx*.2,-1,1)-r->lean)*(1-exp(-5*dt));r->on+=((r->air>.05)-r->on)*(1-exp(-9*dt));
    // they make room, nobody shoves
    F dx=r->x-P.x;if(fabs(d)<1.6&&fabs(dx)<1&&!rG[i])r->x+=sgn(dx?dx:1)*4*dt;}}
// ---- the body: sideways on the board; to kick, the back foot steps off, sweeps along the ground and steps on again
static void sPose(const void*q,F now){const Player*p=q;int me=p==&P;F u=me?K.pt:0;ftW[0]=ftW[1]=0;bRoll=bYaw=0;bFlip=me&&K.fT>0;if(!run)return;
  if(!me){F z=md(t*.9+p->ph*.37,1.4);u=!p->air&&z<1&&fabs(p->y-H(p->x,p->s))<.05?z:0;}
  if(p->air||p->g.r||p->fall||p->press)u=0;
  if(bFlip){static const F RL_[]={-1,1,-1,0,1},YW[]={0,0,.5,.5,1};F f=ss(0,1,1-K.fT/mx(.05,K.fD));int i=K.fk;F k=SC.on?2:1;bRoll=TAU*f*RL_[i]*k;bYaw=TAU*f*YW[i]*k;T_[HY]=.82;T_[TB]=.45;T_[LIFT]=.34;}
  // the pop: the tail hits the ground, the nose comes up, the front foot levels it
  if(p->air>0&&!(me&&(K.vs||K.ws||P.grab>=0||bFlip))&&!p->fall&&!p->fv){T_[BP]=.75*(1-ss(.06,.26,p->air));T_[HY]=lerp(.62,.72,ss(.1,.4,p->air));}
  if(me&&K.ws){T_[HY]=.55;T_[TB]=.7;T_[LEAN]=0;}
  if(me&&!p->air&&!p->g.r&&!p->press&&K.br>.02&&!p->fall){T_[RW]=-1.25*K.br;T_[LEAN]=0;T_[HX]=-.16*K.br;T_[TB]=.55;T_[AY]=1.1;T_[BY]=1.1;}
  if(!p->air&&!p->g.r&&!p->press&&!p->fall){T_[LEAN]=p->lean*.38;T_[TY]+=.25;}
  if(!p->air&&!p->g.r&&!p->press&&!p->fall&&p->dk>p->ch)pose(p->dk*.95,CH);
  if(u>0){F on=ss(0,.12,u)*(1-ss(.78,1,u)),z=lerp(-.30,.80,ss(.10,.62,u)),y=u<.12?.05+.1*(1-u/.12):u>.62?.05+.35*ss(.62,.85,u):.05;ftP[1][0]=.27;ftP[1][1]=y;ftP[1][2]=z;ftW[1]=on;ftW[0]=on;ftP[0][0]=0;ftP[0][1]=.115;ftP[0][2]=-.16;
    T_[HY]=lerp(T_[HY],.67,on);T_[HZ]=-.12*on;T_[HX]=.10*on;T_[TB]=lerp(T_[TB],.62,on);T_[TR]=.22*on;T_[TY]=lerp(T_[TY],1.15,on);F w=sin((u-.45)*4)*on;T_[AX]=lerp(T_[AX],.35,on);T_[AY]=lerp(T_[AY],.85,on);T_[AZ]=lerp(T_[AZ],-.35-w*.45,on);T_[BXX]=lerp(T_[BXX],-.3,on);T_[BZ]=lerp(T_[BZ],.2+w*.6,on);}}
static const Game GM_SKATE={.sp={2.7,0,5.2,18,21,0,0,0,0,0,PI,0,{"Indy","Melon","Nosegrab","Tailgrab","Method"},{"50-50","Boardslide","Nosegrind","5-0","Bluntslide"},{"Manual","Nose manual"}},.world=sWorld,.park=sPark,.hoop=sHoop,.mesh=sMesh,.start=sStart,.move=sMove,.view=sView,.rivals=sRivals,.riv=sRiv,.ground=sGround,.pose=sPose,.ht=H,.airt=sAirT};
