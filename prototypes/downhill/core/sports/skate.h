// ---- skateboard: a flat city, wheels that only roll where they point, legs that push, and lines through the street furniture: ollie, flip, grind, manual, over and over
#include "skate_street.h"
static const Course C_SKATE[3]={
 {SKATEB,T_CITY,15,0,.75,.35,0,SLAP,"A112,0 B112,0 A112,1 D112,0 C112,0 A112,2"},
 {SKATEB,T_CITY,15,0,-.75,-1,0,SLAP,"A112,1 D112,1 A112,2 C112,1 B112,1 A112,0"},
 {SKATEB,T_CITY,15,0,.2,-.3,0,SLAP,"W112,0 B112,1 W112,1 C112,0 D112,1 W112,2"}};
#define LIM(s) (skRm(s)-.4)
// pt: where the foot is in a push, 0 not pushing; fT, fD: time left of a flip and how long it takes; br: the slide of a stop; vs: the side of the ramp under the rider in the air; ws: the side of the wall he rides
static struct{F pt,fT,fD,br,ya,wt,cy,wc;int vs,ws,fk;}K;
static NOIN void sPop(F up,int tk){F*v=P.v;v[1]=mx(v[1],0)+up;ev(E_JUMP,P.ch,0,0,0);P.ch0=P.ch;P.held=P.tp;pressOff();P.kept=0;P.ch=P.jb=0;P.y+=.04;P.air=.01;P.fl=0;P.off=9;P.airB=CB.base;K.pt=0;if(fabs(P.sx)>.6)P.sv=P.sx*2;}
#define POP (SP->pop+P.ch*(2.7+.3*UP_[1])+(SC.on?.8:0))
static NOIN void fly(int tk){P.fl=0;P.airB=CB.base;P.held=tk;pressOff();P.kept=0;P.air=.01;K.pt=0;}
// the board against something too high to roll over: knee-high things he stumbles onto, along the others he slides to the free side; whoever got caught inside one is put on top
static NOIN void sHit(F d,F os,F ox){F*v=P.v,s=md(P.s,SLAP);const Blok*b=bk_+hB;if(d<.65||d>2.6){P.y+=d;v[1]=0;v[0]*=.3;v[2]*=.3;P.air=0;P.off=0;if(P.inv<=0){if(P.press)pressOff();bustCombo();ev(E_BUMP,0,0,0,0);P.shk=.2;}P.inv=.4;return;}
  F q=md(os,SLAP);if(q>b->s0&&q<b->s1){P.x=ox;v[0]=0;P.a=0;return;}
  F e=P.x-(b->x0+b->x1)/2;int d_=e>0?1:-1;if(b->x1+1>LIM(P.s))d_=-1;if(b->x0-1<-LIM(P.s))d_=1;P.s=os;P.x+=d_*.05;v[2]=.5;v[0]=d_*5;P.a=d_*1.3;if(P.inv<=0){bustCombo();ev(E_BUMP,0,0,0,0);P.shk=.25;}P.inv=.6;}
static void sWall(int e){K.ws=e;K.wt=0;P.v[0]=0;P.v[1]=clamp(P.v[1],1.5,4);P.a=0;P.grab=-1;K.fT=0;P.sv=0;P.spin=0;trick("Wallride",200,1,0);}
static void sMove(F dt){F*v=P.v;P.inv-=dt;P.fall=mx(0,P.fall-dt);F sx=clamp(in.x,-1,1),sy=clamp(in.y,-1,1);int jp=in.j,tk=in.t,rel=P.jp&&!jp;P.jp=jp;P.sy=sy;P.sx=sx;if(jp)P.ch=mn(1,P.ch+dt*3);stk=0;int snow=0;K.br+=((sy<-.4&&!P.air&&!P.press&&!P.g.r&&!tk&&!jp&&!P.fall)-K.br)*(1-exp(-12*dt));static const F U[3]={0,1,0};
  if(P.fall){F l=spd();if(l>5)push(5/l);K.vs=K.ws=0;}
  if(P.g.r){Rail*r=P.g.r;Hit q=sAt(r,P.g.u);P.g.hv=1;P.g.v=clamp(P.g.v-(q.dy*9-(P.g.v<16?3.2:-.4))*dt,7,18.5);P.g.u+=P.g.v*dt;F g=P.g.v;
    if(P.g.u>=r->len){grindOff();P.railT=.12;v[0]=q.dx*g+sx*2;v[2]=q.ds*g;v[1]=mx(0,q.dy*g)+2.2;P.y+=.04;fly(tk);P.off=0;P.x=q.x+P.ox;}
    else{q=sAt(r,P.g.u);F k=exp(-18*dt);P.ox*=k;P.oy*=k;P.x=q.x+P.ox;P.s=q.s;P.y=q.y+P.oy;v[0]=q.dx*g;v[1]=q.dy*g;v[2]=q.ds*g;P.a=0;FOR(i,3)P.n[i]=U[i];P.gy=H(P.x,P.s);P.gap=P.y-P.gy;P.air=0;P.off=0;if(rnd()<.2)puff(P.x,P.y,P.s,(rnd()-.5)*3,rnd()*2,g*.6);
      if(rel){grindOff();P.railT=.15;P.off=0;v[0]=sx*4;v[1]=0;F u=POP;sPop(u,tk);P.off=0;}}}
  else if(K.ws){F X=K.ws*(skRm(P.s)-.12);K.wt+=dt;stk=1;v[1]-=6.5*dt;P.x+=(X-P.x)*(1-exp(-25*dt));P.s+=v[2]*dt;P.y+=v[1]*dt;P.gy=H(P.x,P.s);P.gap=P.y-P.gy;P.air=.2;P.ttg=.2;P.n[0]=-K.ws*.9;P.n[1]=.45;P.n[2]=0;P.a=clamp(-v[1]*.0,-1,1);grow(260*dt);
    if(rel){v[0]=-K.ws*4.5;v[1]=0;K.ws=0;trick("Wallie",150,1,0);sPop(6,tk);}else if(K.wt>.85||P.gap<.5||skRm(P.s+1)>skRm(P.s)+.05){v[0]=-K.ws*3.5;K.ws=0;P.air=.13;}}
  else if(P.air||P.fall>.6&&P.y>H(P.x,P.s)+.1){F os=P.s,ox=P.x;P.air+=dt;P.off+=dt;
    if(K.vs){v[0]=0;stk=1;P.a=atan2(K.vs*v[1],mx(v[2],1));}else v[0]+=sx*3*dt;
    v[1]-=G*dt;P.x+=v[0]*dt;P.y+=v[1]*dt;P.s+=v[2]*dt;F L=LIM(P.s);if(fabs(P.x)>L){P.x=sgn(P.x)*L;v[2]=mx(4,v[2]-fabs(v[0])*.4);v[0]=0;}
    F y=H(P.x,P.s),d=y-P.y;P.gy=y;P.gap=mx(0,-d);P.ttg=(v[1]+sqrt(v[1]*v[1]+2*G*P.gap))/G;
    if(d>=0){int b=hB,sl=b>=0&&bk_[b].k>K_STAIR&&d<.8;if(d>.45&&!sl)sHit(d,os,ox);else if(v[1]<=0||d>.02){snow=1;P.y=y;P.gap=0;F g[2],im=mx(0,-v[1]),w;lead(b,P.x,P.s,g);
        if(sl&&fabs(g[0])>.6){int e=g[0]>0?1:-1;w=hyp(im,v[2])+.6;P.a=atan2(-e*im,mx(v[2],.5));im*=.4;}else{w=hyp(v[0],v[2])+(g[1]<0?im*-g[1]*.8:0);P.a=clamp(atan2(v[0],v[2]),-1.2,1.2);}
        w=mn(w,18);if(P.fall<=0){F air=P.air;int q=trickLand(im),rv=K.vs&&tk;if(!q)hurt("Bad landing");else{w*=q==1?.93:1;if(q>2)w=mn(w+1.8,mx(w,17.5));if(rv)trick("Revert",150,1,0);dust(3,.05,3,1.5,.4,0);P.shk=mn(.2,im*.012);CB.hold=HOLD+.1;ev(E_LAND,air,q>2,q==1,im);if(rv)P.held=1;}}
        P.spin=P.flip=P.sv=P.fv=0;P.grab=-1;K.fT=0;K.vs=0;P.air=P.off=0;v[0]=w*sin(P.a);v[1]=0;v[2]=w*cos(P.a);if(P.jb>0){P.ch=mx(P.ch,P.jc);if(!tk)bankCombo();sPop(POP,tk);}}}
    else if(!P.fall){
      if(P.railT<=0&&!K.vs){Hit q=sNear(P.x,P.s,P.y,tk?1.5:.42,tk?.75:.25,tk?1.3:.35);if(q.r&&v[2]>3&&(tk||v[1]<0)&&v[1]<(tk?5:9)){if(K.fT>0){P.grabT=9;GM->airt(0,sx,sy,0,0);}F w=hyp(v[0],v[2]);if(grindOn(q,sx,sy)){P.g.v=mx(7,w*.99);P.ox=P.x-q.x;P.oy=P.y-q.y;P.gap=0;K.vs=0;}}}
      if(!P.g.r&&tk&&!K.vs&&P.gap>.35&&P.railT<=0&&v[2]>4){int e=P.x>0?1:-1;const Course*c=CR;int k=SC2[(int)(md(P.s,SLAP)/SKB)].k;if(fabs(P.x)>LIM(P.s)-.8&&(sx*e>.3||v[0]*e>1.2)&&k!='C'&&!(k=='W'&&e<0)&&md(P.s,SKB)<92)sWall(e);}
      if(!P.g.r&&!K.ws){if(rel){P.jb=.14;P.jc=P.ch;P.ch=0;}
        if(P.air>.05){F X=fabs(sx)<.4||P.ttg<.13?0:sx;if(X&&!P.fall)P.sv+=(X*SP->spin*(1+.05*UP_[3])-P.sv)*(1-exp(-7*dt));else{F a=rnd0((P.spin+P.sv*.12)/PI)*PI;P.sv+=((a-P.spin)*150-P.sv*21)*dt;}P.spin+=P.sv*dt;}}}
    if(P.jb>0)P.jb-=dt;}
  else{snow=1;P.off=0;F os=P.s,ox=P.x,g[2],h0=H(P.x,P.s);int b0=hB;lead(b0,P.x,P.s,g);F cx=1/hyp(1,g[0]),sn=g[0]*cx,cs=1/hyp(1,g[1]),ss_=g[1]*cs,w=spd(),a=P.a,lvl=fabs(g[0])+fabs(g[1])<.04,br=K.br>.3;
    // lean and the board turns along an arc: at once, and tighter the slower it goes
    F r=P.press?sx*1.1+P.bal*.8:sx*(SP->turn+.14*UP_[2])/(1+w*.028);if(P.fall)r=0;K.ya+=(r-K.ya)*(1-exp(-16*dt));a+=K.ya*dt;if(!sx&&fabs(g[0])<.05)a*=exp(-1.5*dt);if(g[0]==0)a=clamp(a,-1.15,1.15);else a=clamp(a,-1.5,1.5);
    F sa=sin(a),ca=cos(a);w-=(sa*sn*4.5+ca*ss_*8)*dt;a-=(ca*sn*4.5-sa*ss_*8)/mx(w,3)*dt;
    // legs: a push every now and then, as long as he is under his cruising speed
    F top=SP->top+.35*UP_[0]+(SC.on?1.8:0)+(bst>0?3.8:0)+(sy>.3?.8:0);if(K.pt>0){K.pt+=dt/.6;if(K.pt>.22&&K.pt<.68)w+=dt*(w<6?12:8);if(K.pt>=1)K.pt=0;}else if(w<top-.5&&lvl&&!jp&&!P.press&&!br&&!P.fall&&!tk&&(w<7||fabs(sx)<.8))K.pt=1e-4;if(jp||br||P.press)K.pt=0;
    // crouched for a jump he still gathers speed
    if((jp||bst>0)&&!P.press&&w<top)w+=(w<9?8:5.5)*dt;
    w-=(.28+w*.012+mx(0,w-top)*.45)*dt;if(br)w-=mn(11,mx(0,w-2)*8)*dt;if(P.fall)w=mx(w-6*dt,3);w=mx(w,g[1]>.02||g[0]?3.2:.4);if(b0>=0&&bk_[b0].k==K_STAIR){w=mx(4,w-7*dt);P.shk=mx(P.shk,.07);if(P.press)pressOff();}
    P.a=a;sa=sin(a);ca=cos(a);F up=sa*sn+ca*ss_;P.x+=w*sa*cx*dt;P.s+=w*ca*cs*dt;const Blok*b=b0<0?0:bk_+b0;
    // over the lip of a ramp: straight up, and straight back in
    int e=sa>0?1:-1;if(b&&(b->k==K_POOL||b->k==K_QP&&b->a*e>0)&&g[0]*e>.8&&(e>0?P.x>b->x1-.03:P.x<b->x0+.03)){F q=mx(3.2,fabs(w*sa));P.x=e>0?b->x1-.04:b->x0+.04;P.y=mx(P.y,b->k==K_POOL?0:b->h1);v[0]=0;v[2]=w*ca;v[1]=q*.92;if(rel||jp||P.jb>0){P.ch=mx(P.ch,P.jb>0?P.jc:.3);if(!P.press&&!P.kept)bankCombo();sPop(1.5+P.ch*(3+.3*UP_[1]),tk);}else fly(tk);K.vs=e;K.ya=0;P.n[0]=-e*VERT_;P.n[1]=.31;P.n[2]=0;stk=1;}
    else{F L=LIM(P.s);if(fabs(P.x)>L){P.x=sgn(P.x)*L;if(P.a*P.x>0){w*=1-sa*sa*.3;P.a=K.ya=0;}}
      F y=H(P.x,P.s),d=y-P.y,y1=P.y;int b1=hB;v[0]=w*sin(P.a)*cx;v[1]=w*up;v[2]=w*cos(P.a)*cs;P.gy=y;P.gap=0;P.air=0;
      if(b1!=b0&&d>.24&&!(b1>=0&&bk_[b1].k==K_QP))sHit(d,os,ox);else if(b1!=b0&&(d<-.24||d<-.1&&w>5&&b1>=0&&bk_[b1].k==K_STAIR)){P.gap=-d;fly(tk);P.ttg=.3;}
      else{if(b1!=b0&&fabs(d)>.09&&!(b1>=0&&bk_[b1].k==K_STAIR)){P.shk=mx(P.shk,.06);w*=.985;}P.y=y;lead(b1,P.x,P.s,g);P.n[0]=-g[0];P.n[1]=1;P.n[2]=-g[1];norm(P.n);cx=1/hyp(1,g[0]);cs=1/hyp(1,g[1]);v[0]=w*sin(P.a)*cx;v[2]=w*cos(P.a)*cs;v[1]=w*(sin(P.a)*g[0]*cx+cos(P.a)*g[1]*cs);push(w/mx(spd(),.1));
        if(rel&&fabs(g[0])>.5){P.jb=.35;P.jc=P.ch;P.ch=0;}else if(!P.fall&&fabs(g[0])<=.5&&(rel||P.jb>0)){if(P.jb>0)P.ch=mx(P.ch,P.jc);if(!P.press&&!P.kept)bankCombo();v[1]=mx(0,v[1])*.7;sPop(POP,tk);}}}
    P.jb-=dt;}
  onSnow=snow;}
// ---- Trick in the air is one flip of the board, started by a tap and caught by itself: the stick says which. It is as quick as the time to the ground asks for
static const char*SPF[]={"Laser flip","Nightmare flip","Bigspin flip","Double kickflip","Dragon flip"};
static void sAirT(F dt,F x,F y,int tk,int hit){if(K.ws)return;if(P.grab>=0){P.grabT+=dt;K.fT-=dt;if(K.fT<=0||P.grabT>8){int s=P.spc,q=P.grab;P.grab=-1;K.fT=0;P.spc=0;trickSw(s?SPF[q]:GRAB[q],s?600:q==1?300:q==4?120:180,1);}return;}
  F T=P.ttg-.06;if((hit&&P.air>.03||tk&&P.held&&P.ttg>.4)&&T>.2){P.grab=pick(x,y);P.spc=SC.on;K.fD=K.fT=mn(T,P.spc||P.grab==1?.46:.36);P.grabT=0;P.held=0;P.tb=0;}}
// ---- the camera of a friend who rolls along behind with a wide lens: low and close; it looks up at him when he jumps
static void sView(F dt,F sx){F l=hyp(P.v[0],P.v[2]),q=1-exp(-8*dt);if(cam[2]>P.s||cam[2]<P.s-20)K.cy=P.gy;K.cy+=(P.gy+(P.y-P.gy)*.35-K.cy)*(1-exp(-7*dt));camA+=((K.vs?0:P.a*.5)-camA)*(1-exp(-4*dt));F D=(tall?5.1:3.9)+l*.045,x=P.x-sin(camA)*D,s=P.s-cos(camA)*D,L=skRm(s)-2.3;x=clamp(x,-L,L);if(K.vs||K.ws)x-=(K.vs+K.ws)*1.6;
  cam[0]=lerp(cam[0],x,1-exp(-12*dt));cam[2]=s;cam[1]=lerp(cam[1],K.cy+(tall?2.2:1.55),1-exp(-12*dt));cam[1]=mx(cam[1],H(cam[0],s)+.75);P.look=K.cy+(tall?1.5:.55)-P.y;P.roll=lerp(P.roll,P.air||P.g.r?0:-P.lean*.04,q);P.fov=lerp(P.fov,.10+clamp((l-8)*.022,0,.24),q*.3);P.shk*=exp(-10*dt);}
static void sStart(void){memset(&K,0,sizeof K);stk=0;P.v[2]=.5;P.y=P.gy=H(P.x,P.s);cam[1]=P.y+1.6;cam[2]=P.s-4.2;K.cy=P.y;FOR(i,NRV){rv[i].v=.5+.2*i;static const F X[]={-2.6,2.3,-3.4,3.2,-1.5};rv[i].x=X[i];rv[i].q=2.2+i*1.3;rv[i].lane=X[i];rv[i].lt=2+i*.5;rv[i].h=H(rv[i].x,20+rv[i].q);}}
// ---- the others: each keeps to a lane, pushes, and ollies what stands in his way; onto a ledge if there is one
static Rail*rG[NRV];static void sRivals(F dt){F me=rGo();FOR(i,NRV){Riv*r=rv+i;F s=md(20+r->q,LOOP),d=r->q-me,vt=rSkill+r->bias*.45+.5*sin(t*.5+i*2.1)+clamp(-d*.02,-1.1,1.3),g;
    if(t<.1)rG[i]=0;if((r->lt-=dt)<0){r->lt=3+rnd()*4;static const F LN_[]={-10.4,-2.4,0,2.4,10.2,-9,9};r->lane=LN_[(int)(rnd()*7)];}
    if(rG[i]){Rail*e=rG[i];F z=md(s,SLAP),f=(z-e->s0)/(e->s1-e->s0);r->q+=r->v*dt;if(f>=.98){rG[i]=0;r->hv=2.4;r->air=.01;}else{f=mx(f,0);r->x=lerp(r->x,lerp(e->x0,e->x1,f),.2);r->h=lerp(r->h,lerp(e->up,e->t,f),.3);r->spin=lerp(r->spin,PI/2*(i&1),.2);}r->a*=.9;goto on;}
    if(!r->air){F T=clamp(r->lane,-LIM(s+8),LIM(s+8)),w=clamp((T-r->x)*.9,-3.2,3.2);
      // look ahead: low things are jumped, a car is steered around
      F h0=r->h,s1=s+r->v*.42;for(F z=.6;z<r->v*1.1;z+=.7){F h=H(r->x+r->vx*z/mx(r->v,1),s+z);if(h-h0>1.12){r->lane=r->x+(r->x>0?-1:1)*2.6;w=clamp((r->lane-r->x)*3,-4.5,4.5);r->lt=1.4;break;}h0=mx(h,h0-9);if(z<r->v*.36&&h-r->h>.24&&hB>=0&&bk_[hB].k!=K_QP&&bk_[hB].k!=K_HUMP){r->air=.01;r->hv=7.6;r->sv=rnd()<.4?(rnd()<.5?-1:1)*PI/.62:0;break;}}
      if(!r->air&&rnd()<dt*.35&&r->v>8){r->air=.01;r->hv=7;r->sv=rnd()<.5?PI/.58:0;}
      r->v+=clamp(vt-r->v,-5*dt,(r->v<6?3.4:1.8)*dt);r->vx+=(w-r->vx)*(1-exp(-6*dt));}
    r->q+=r->v*dt;r->x+=r->vx*dt;{F L=LIM(s);r->x=clamp(r->x,-L,L);}g=H(r->x,md(20+r->q,LOOP));
    if(r->air){r->air+=dt;r->hv-=G*dt;r->h+=r->hv*dt;r->spin+=r->sv*dt;if(r->hv<2)FOR(z,nSR){Rail*e=SR+z;F q=md(s,SLAP);if(q<e->s0-.4||q>e->s1-2.5||fabs(r->x-e->x0)>.9)continue;F y=lerp(e->up,e->t,(q-e->s0)/(e->s1-e->s0));if(fabs(r->h-y)<.5){rG[i]=e;r->air=0;r->sv=0;break;}}
      if(r->h<=g){r->h=g;r->hv=r->air=r->spin=r->sv=0;}}
    else if(g<r->h-.3){r->air=.01;r->hv=0;}else{if(g>r->h+.3)r->v*=.6;r->h=g;}
    on:r->a+=(atan2(r->vx,mx(r->v,1))*(!rG[i])-r->a)*(1-exp(-8*dt));r->lean+=(clamp(r->vx*.2,-1,1)-r->lean)*(1-exp(-5*dt));r->on+=((r->air>.05)-r->on)*(1-exp(-9*dt));
    // they make skRm, nobody shoves
    F dx=r->x-P.x;if(fabs(d)<1.4&&fabs(dx)<.9&&!rG[i])r->x+=sgn(dx?dx:1)*2.5*dt;}}
// ---- the body: sideways on the board; to push, the back foot steps off, sweeps along the ground and steps on again
static void sPose(const void*q,F now){const Player*p=q;int me=p==&P;F u=me?K.pt:0;ftW[0]=ftW[1]=0;bRoll=bYaw=0;if(!run)return;
  if(!me){F z=md(t*.62+p->ph*.37,1.5);u=!p->air&&z<1&&fabs(p->y-H(p->x,p->s))<.05?z:0;}
  if(p->air||p->g.r||p->fall||p->press)u=0;
  if(me&&P.grab>=0){static const F RL_[]={-1,1,.0,0,1},YW[]={0,1,.5,.5,0};F f=ss(0,1,1-K.fT/mx(.05,K.fD));int i=P.grab;F k=P.spc?2:1;bRoll=TAU*f*RL_[i]*(i==3?1:k);bYaw=TAU*f*YW[i];if(i==2)T_[BP]+=sin(f*PI)*1.3;if(P.spc&&i>1)bRoll+=TAU*f;T_[HY]=.80;T_[TB]=.5;}
  // the pop: the tail hits the ground, the nose comes up, the front foot levels it
  if(p->air>0&&!(me&&(K.vs||K.ws||P.grab>=0))&&!p->fall){T_[BP]=.75*(1-ss(.06,.26,p->air));T_[HY]=lerp(.62,.72,ss(.1,.4,p->air));}
  if(me&&K.ws){T_[HY]=.55;T_[TB]=.7;T_[LEAN]=0;}
  if(me&&!p->air&&!p->g.r&&!p->press&&K.br>.02&&!p->fall){T_[RW]=-1.25*K.br;T_[LEAN]=0;T_[HX]=-.16*K.br;T_[TB]=.55;T_[AY]=1.1;T_[BY]=1.1;}
  if(!p->air&&!p->g.r&&!p->press&&!p->fall){T_[LEAN]=p->lean*.34;T_[TY]+=.25;}
  if(u>0){F on=ss(0,.2,u)*(1-ss(.72,1,u)),z=lerp(-.12,.72,ss(.16,.70,u)),y=u<.2?.05+.1*(1-u/.2):u>.62?.05+.35*ss(.62,.85,u):.05;ftP[1][0]=.27;ftP[1][1]=y;ftP[1][2]=z;ftW[1]=on;ftW[0]=on;ftP[0][0]=0;ftP[0][1]=.115;ftP[0][2]=-.16;
    T_[HY]=lerp(T_[HY],.69,on);T_[HZ]=-.10*on;T_[HX]=.10*on;T_[TB]=lerp(T_[TB],.42,on);T_[TR]=.22*on;T_[TY]=lerp(T_[TY],1.15,on);F w=sin((u-.45)*4)*on;T_[AX]=lerp(T_[AX],.35,on);T_[AY]=lerp(T_[AY],.85,on);T_[AZ]=lerp(T_[AZ],-.35-w*.3,on);T_[BXX]=lerp(T_[BXX],-.3,on);T_[BZ]=lerp(T_[BZ],.2+w*.4,on);}}
static const Game GM_SKATE={.sp={3.4,0,5.6,24,12.3,0,9.5,0,0,0,PI,0,{"Heelflip","360 flip","Impossible","Pop shove-it","Kickflip"},{"50-50","Boardslide","Nosegrind","5-0","Bluntslide"},{"Manual","Nose manual"}},.world=sWorld,.park=sPark,.hoop=sHoop,.mesh=sMesh,.start=sStart,.move=sMove,.view=sView,.rivals=sRivals,.ground=sGround,.pose=sPose,.ht=H,.airt=sAirT};
