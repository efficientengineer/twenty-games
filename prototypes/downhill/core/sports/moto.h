// ---- motocross. A flat, closed track of dirt: its middle line is a real curve in the plane that comes back to its start, so you see the other legs across the infield. The ride is a machine on two sprung wheels: the engine makes the speed, the ground only takes it.
// Everything still lives along the middle line: s metres on it, x metres to its right. moto_trk.h makes the ground and what stands on it, moto_rid.h the bike on the screen, this file how it rides
static const Course C_MOTO_[2]={{MOTO,T_DIRT,5.5,0,.95,.55,0,1120,""},{MOTO,T_DIRT,5.5,0,-.9,-.9,0,LOOP/3,""}};
#define NITE (CR==C_MOTO_+1)
// F flat | T bend: degrees, radius | A tabletop | D double | H triple | U step up | W whoops | R rhythm | L rollers: metres, height in dm
static const char*const MREC[2]={"F113 T160,13 F15 A34,24 F15 T-170,12 F25 D36,22 F20 W52,7 F18 T100,18 F15 U44,28 F15 T80,22 F15 H46,27 F16 T-60,30 F14 R64,11 F18 T140,14 F62 L40,9 F50 A32,21 F43 T-50,25 F18 T160,14 F43",
 "F42 A34,24 F16 D34,21 F18 T180,12 F22 R72,11 F24 T-180,11 F13 W48,7 F16 A28,18 F13 T180,12 F28 H46,27 F24 L32,8 F30 T90,12 F46 T90,12 F13"};
#include "moto_trk.h"
// ---- the ride. th: nose up, om: how fast it tips; c: how deep each wheel's spring is pressed, front and back; N: what the ground carries, in m/s2
#define MSAG .065
static F SN[11];static struct{F pq,th,om,N,rpm,gas,slip,roll,yr,sag,thL,fl,wm,top;F c[2];int scr,pop;}M;
#include "moto_rid.h"
static void mStart(void){memset(&M,0,sizeof M);P.v[2]=2;P.x=0;P.y=P.gy=gh(0,P.s);M.c[0]=M.c[1]=MSAG;FOR(i,NRV){Riv*r=rv+i;r->v=2;r->q=0;r->x=mRX[i];r->h=gh(r->x,20);r->lane=r->x/4.4;}cam[0]=0;cam[1]=P.y+2.4;cam[2]=P.s-6;}
// seconds to the nearest lip, behind or ahead
static F mLip(void){F b=9;FOR(i,nMJ)b=mn(b,fabs(mWr(MJ[i].s-P.s)));return b/mx(4,P.v[2]);}
// where this flight ends: seconds from now, and the slope there
static void mFall(void){F*v=P.v,m=mx(.4,1-mKap(P.s)*P.x),T=0,y;for(int i=0;i<26;i++){T+=.09;y=P.y+v[1]*T-.5*G*T*T;if(y<gh(P.x+v[0]*T,P.s+v[2]/m*T))break;}P.ttg=T-.05;F s=P.s+v[2]/m*P.ttg,x=P.x+v[0]*P.ttg;M.thL=atan2(gh(x,s+.8)-gh(x,s-.8),1.6);}
// what the flight was worth
static void mAir(F z){int f=(int)floor((fabs(M.fl)+1)/TAU);char b[28];if(f){cat(cat(b,f>2?"Triple ":f>1?"Double ":""),M.fl>0?"Backflip":"Front flip");trick(b,FLIP[f<4?f:4]*(SC.on?2:1),f,SC.on);}
  int S=(int)floor((fabs(P.spin)+1)/TAU);if(S){num(cat(b,P.spin>0?"Frontside ":"Backside "),S*360);trick(b,SPIN[S*2<7?S*2:7],S,0);}else if(M.wm>.8)trick(M.wm>1.12?"Big whip":"Whip",M.wm>1.12?250:150,1,0);if(M.scr&&P.air>.35)trick("Scrub",120,1,0);if(P.air>1.5&&(f||S||CB.live))trick("Big air",rnd0(P.air*100),1,0);
  if(!SC.b1st&&!CB.live&&P.air>.4&&P.d>60)trick("First air",500,1,0);else if(!CB.live&&P.air>.6){char s[28];int d=(int)rnd0(P.air*10);char*e=num(cat(s,"Air "),d/10);*e++='.';e=num(e,d%10);cat(e," s");trick(s,P.air*30,1,0);}}
// the pop: the better the moment and the longer the press, the nearer it carries to the slope behind this jump. Off a jump it is a plain hop
static void mPop(F q){F a=(.3+(.7+2.3*q)*P.ch)*(1+.06*UP_[1]),b=.6;int j=-1;FOR(i,nMJ){F e=fabs(mWr(MJ[i].s-P.s))/mx(4,P.v[2]);if(e<b){b=e;j=i;}}
  if(j<0)a*=.55;else{F D=mWr(MJ[j].s-P.s)+MJ[j].d,U=D/mx(5,P.v[2]);a=clamp((gh(P.x,P.s+D)-P.y)/U+.5*G*U-P.v[1],-1.6*q,a);}P.v[1]+=a;ev(E_JUMP,P.ch,0,0,0);P.ch0=P.ch;P.ch=0;if(P.press)pressOff();}
static F mSk;static F mG(F x,F s){return gh(x,s)+mSk*mV(5,s);}
static void mMove(F dt){F*v=P.v,k=mKap(P.s),m=mx(.3,1-k*P.x),sx=clamp(in.x,-1,1),sy=clamp(in.y,-1,1);int jp=in.j,tk=in.t,rel=P.jp&&!jp;P.jp=jp;P.sx=sx;P.sy=sy;P.inv-=dt;P.fall=mx(0,P.fall-dt);
  // the middle line turns away under the bike: whoever does not steer goes straight on
  {F w=k*v[2]/m*dt,c=cos(w),s=sin(w),x=v[0]*c-v[2]*s;v[2]=v[2]*c+v[0]*s;v[0]=x;P.a-=w;}
  F wz=mV(5,P.s)>0?2.1:fabs(k)>.03&&P.off<.25&&!M.pop&&P.x*k<0?2.4:1;v[1]-=G*wz*dt;P.x+=v[0]*dt;P.s+=v[2]/m*dt;P.y+=v[1]*dt;M.th+=M.om*dt;
  F sa=sin(P.a),ca=cos(P.a),st=sin(M.th),ct=cos(M.th),vf=v[2]*ca+v[0]*sa,vl=v[0]*ca-v[2]*sa,gs=0,gl=0,l=hyp(v[0],v[2]);if(jp&&!P.fall)P.ch=mn(1,P.ch+dt*2.6);M.sag+=(MSAG-(P.off<.05?.09*P.ch:0)-M.sag)*mn(1,dt*(jp?9:40));
  // in whoops at speed the wheels only touch the tops: all of it with the gas on, not at all on the brake
  // two springs. A wheel pushes along the way up of the ground under it: a face throws you up, a bank turns you, and what the damper eats is lost. Going up takes half of the speed it would, or a rhythm lost is never found again
  int n=0;mSk=ss(8,14,vf)*(sy>.35?1:sy<-.4?0:.65);M.N=0;FOR(i,2){F e=i?-.7:.7,al=e*ct+.85*st,X=P.x+sa*al,S=P.s+ca*al/m,g=mG(X,S),c=g-(P.y+.85+e*st-.85*ct)+M.sag;if(c<=0){M.c[i]+=(-.05-M.c[i])*mn(1,dt*14);continue;}
    F a=(mG(X+sa*.35,S+ca*.35)-mG(X-sa*.35,S-ca*.35))/.7,b=(mG(X+ca*.4,S-sa*.4)-mG(X-ca*.4,S+sa*.4))/.8,cd=a*vf+b*vl-v[1]-M.om*al;gs+=a;gl+=b;n++;
    if(c>.4){P.y+=c-.4;c=.4;if(cd>0)v[1]+=cd*.5;}F f=mx(0,(200*c+(cd>0?10:15)*cd)*.5+(c>.24?700*(c-.24):0));f=mn(f,150);M.c[i]=c;M.N+=f;
    v[1]+=f*dt;F d=a*vf>0?a*.5:a;v[0]-=f*(d*sa+b*ca)*dt;v[2]-=f*(d*ca-b*sa)*dt;M.om+=f*(al-.85*a)*dt/.5;}
  if(n){gs/=n;gl/=n;}P.gy=gh(P.x,P.s);P.gap=n?0:mx(0,P.y-P.gy);
  // down again: how the wheels meet the slope decides. Along it the speed stays, flat or into the next face it goes
  if(n&&P.air){F e=M.th-atan2(gs,1);e-=TAU*rnd0(e/TAU);F vn=(gs*vf+gl*vl-v[1])/sqrt(1+gs*gs);M.th-=TAU*rnd0(M.th/TAU);
    if(P.air>.12&&!P.fall){const char*w=P.grab>=0&&P.grabT>.4?"Let go before you land":P.air<.4?0:e<-1.1?"Over the bars":e>1.25?"Looped out":fabs(P.spin-TAU*rnd0(P.spin/TAU))>.95?"Crossed up":vn>23?"Too flat":0;
      if(w)hurt(w);else{F b0=CB.base;mAir(1);if(P.grab>=0)grabOff();int bad=vn>8.6||fabs(e)>.62,ok=!bad&&vn<5.2&&P.air>.5;if(bad){push(clamp(1-(vn-7)*.045,.6,.94));if(CB.live&&fabs(e)>.62)CB.base*=.6;}else if(ok&&CB.live&&(CB.base>b0+90)){SC.cl++;grow((CB.base-b0)*.25);}
        CB.hold=mx(CB.hold,HOLD);P.shk=mn(.3,mx(0,vn-3)*.028);if(P.air>.35){ev(E_LAND,P.air,ok&&M.pop,bad,vn);dust(vn>5?14:6,.1,5,2.5,.6,0);}M.om*=.4;}}
    P.air=0;P.fv=0;M.fl=M.wm=M.scr=M.pop=0;P.sv=0;P.spin=(P.spin-TAU*rnd0(P.spin/TAU))*.5;}
  if(n&&!P.air){F q=atan2(gs,1),e=M.th-q;if(fabs(e)>.75){M.th=q+sgn(e)*.75;if(M.om*e>0)M.om=0;}}
  if(n)P.off=0;else P.off+=dt;
  if(!n&&P.off>.05){if(!P.air){P.airB=CB.base;P.held=tk;M.fl=0;P.sv=P.fv=0;pressOff();P.kept=0;
      // laid over on the lip without a preload: lower and sooner down
      if(fabs(sx)>.5&&!jp&&v[1]>3&&mLip()<.25&&P.ch<.2){v[1]*=.76;M.scr=1;}}P.air=P.off;}
  // the preload: pressed down on the way up the face, let go at the lip. Held over the lip it gives half of it
  // let go just before the lip, it waits for the lip
  if(M.pq>0){if(!n||P.fall||mLip()>.4){F q=M.pq;M.pq=0;if(!P.fall)mPop(q);}}
  else if(P.ch>0&&!P.fall){F q=clamp(1.2-mLip()/.26,0,1);if(rel){if(P.off<.13){F b=9;FOR(i,nMJ){F e=mWr(MJ[i].s-P.s);if(e>-.5)b=mn(b,e);}M.pop=q>.5;if(b<P.v[2]*.3&&P.off<=0){M.pq=q+.01;P.jp=0;}else mPop(q);}else P.ch=0;}else if(jp&&P.off>=.13&&P.off<.13+dt*1.5){mPop(q*.35);P.ch=0;}else if(jp&&P.air>.2)P.ch=0;}
  int press=P.press;if(press<0)press=P.press=1;F gas=0;
  if(n&&!P.fall){F N=mn(M.N,G*2.2),mu=(1.32+.03*UP_[2])*(1-.3*M.slip),vt=mn(NITE?16.2:20.5,mVc(P.s+vf*.1)*.94);int br=sy<-.4&&!tk&&!press;
    // the stick turns it, the rut takes you round half of the bend by itself, and along a straight it runs true. Full gas without a hand on the bars runs wide
    F fd=k*v[2]/m,W_=mn(2.6,(15+UP_[2])/mx(4,l))*(br?1.25:1)*(1-.25*P.dk),fr=sy>.35&&sx*k<.2*fabs(k)?.45:1,yr=fd*.8*fr+(press?sx*.25:sx)*W_;if(fabs(sx)<.1)yr-=P.a*1.1;else if(P.a*sx>.75)yr*=.2;{F o=fabs(P.x)-4.2;if(o>0&&P.a*P.x>-.25*fabs(P.x))yr-=sgn(P.x)*mn(2.4,o*1.2)*fr;}
    F be=l>3?atan2(vl,mx(1,vf)):0;yr+=be*(fabs(be)>.4?6:1.6);M.yr=yr;P.a=clamp(P.a+yr*dt,-1.35,1.35);
    F ay=-clamp(vl*13,-mu*N,mu*N);v[0]+=ay*ca*dt;v[2]-=ay*sa*dt;
    // the engine. Left alone it takes each bend at a speed the flat ground holds; stick up is all of it, and then you need the bank
    gas=sy>.35||in.k?1:clamp((vt-vf)*.45,0,.92);if(press)gas=mx(gas,.5);F pw=((NITE?64:112)+2.6*UP_[0]+(SC.on?14:0)+(bst>0?16:0)),wt=gas*mn(11,pw/mx(vf,2)),gr=mu*N*.8;M.slip+=(clamp((wt-gr)*.35+(gas>.9&&fabs(fd)>.4?.35:0),0,1)-M.slip)*(1-exp(-8*dt));
    F ax=mn(wt,gr)-(.35+.0046*vf*vf*(1-.03*UP_[0])*(1-.28*P.dk));if(br)ax=-mn(11,mu*N)*mn(1,vf*.5);else if(gas<.02&&vf>vt+.7)ax-=mn(8,(vf-vt)*3);v[2]+=ax*ca*dt;v[0]+=ax*sa*dt;v[1]+=ax*gs*dt*.5;M.om+=(ax*.12+(atan2(gs,1)-M.th)*9)*dt;
    M.om*=exp(-(press?7:5)*dt);if(press)M.om+=((gs+.5+P.bal*.22-M.th)*70-M.om*8)*dt;
    
    P.spin*=exp(-9*dt);if(vf>5&&rnd()<.12+M.slip*.6+(br?.4:0)+fabs(vl)*.12){F a=(rnd()-.5)*2-ay*.12;puff(P.x-sa*.8,P.y+.1,P.s-ca*.8,a,1.2+rnd()*(2+3*gas),v[2]*(br?.8:.35));}
    P.stuck=l<2.5&&!br?P.stuck+dt:0;if(P.stuck>1.2){v[2]=6;v[0]=0;P.a=0;P.stuck=0;}}
  else if(n){M.om+=((atan2(gs,1)-M.th)*40-M.om*8)*dt;P.a*=exp(-2*dt);push(1-.8*dt);}
  else if(P.air&&!P.fall){mFall();M.N=0;
    // the same turns as everywhere, on top of a bike that settles itself on the slope it comes down to; too little air for a whole turn sideways is a whip. M.fl: how far it has flipped, back is up
    {int g=P.grab>=0;F T=P.ttg-.06,f=-M.fl,X=fabs(sx)<.25||g&&fabs(P.sv)<2?0:sx,Y=fabs(sy)<.35||g&&fabs(P.fv)<2?0:sy;turn1(&f,&P.fv,Y,TAU,8.4,T,.30,dt);M.th-=f+M.fl;M.fl=-f;turn1(&P.spin,&P.sv,X,TAU,7.6,T,1.15,dt);
      F b=M.th-M.fl,z=M.thL*.85;b-=TAU*rnd0(b/TAU);M.om+=((z-b)*15-M.om*6)*dt;M.wm=mx(M.wm,fabs(P.spin));}
    v[0]+=(sx*2.6-(fabs(P.x)>4.6?sgn(P.x)*3:0))*dt;gas=sy>.35?1:.25;}
  else if(!n)M.om*=1-2*dt;
  // off the edge it is soft; the bales stop you
  {F o=fabs(P.x)-6.3-(P.x*k<0?mn(.6,fabs(k)*12):0);if(o>0&&n){push(1-mn(.9,o*.5)*dt);v[0]-=sgn(P.x)*o*5*dt;}if(fabs(P.x)>8.3){P.x=sgn(P.x)*8.3;if(v[0]*P.x>0){if(fabs(v[0])>3&&P.inv<0){P.inv=.6;push(.8);ev(E_BUMP,0,0,0,0);P.shk=.2;}v[0]*=-.25;P.a*=.3;}}}
  if(v[2]<-1)v[2]=-1;P.flip=-M.th;P.n[0]=-gl;P.n[1]=1;P.n[2]=-gs;norm(P.n);onSnow=n>0;
  // how far it lies over: as far as the turn needs, more with the back end out
  {F r=n?clamp(atan2(M.yr*vf,G)*.9+sx*.12,-.95,.95):P.spin*.35;M.roll+=(r-M.roll)*(1-exp(-(n?7:4)*dt));}
  // gears for the ear
  {static const F GT_[]={7,11,15.5,20,27};int i=0;while(i<4&&vf>GT_[i]*.97)i++;F r=n?mx(.3,vf/GT_[i])+M.slip*.3:.62+.5*gas;M.rpm+=(r-M.rpm)*(1-exp(-(n?16:7)*dt));M.gas+=(gas-M.gas)*(1-exp(-12*dt));SN[9]=M.rpm;SN[10]=M.gas;}}
// low behind the back wheel, looking through the bend; in the air it stays up a little less and looks down at the landing
static void mView(F dt,F sx){F l=hyp(P.v[0],P.v[2]),A=l>3?atan2(P.v[0],P.v[2]):0,h=clamp(P.y-P.gy-.3,0,9),e=1-exp(-5*dt);camA+=(A*.8-camA)*(1-exp(-4*dt));P.up=lerp(P.up,h,e);F D=(tall?6.6:5.0)+l*.045+P.up*.25,p[3],q[3],a=mPlan(P.s,P.x,p)+camA;q[0]=p[0]-sin(a)*D;q[1]=p[1]+cos(a)*D;F s=P.s-D,x=P.x;
  FOR(i,4){F c[3],h_=mPlan(s,0,c),dx=q[0]-c[0],dz=q[1]-c[1];x=dx*cos(h_)+dz*sin(h_);s+=clamp((dx*sin(h_)-dz*cos(h_))/mx(.35,1-mKap(s)*x),-4,4);}
  cam[0]=x;cam[2]=s;F y=P.y+(tall?3.3:2.05)+P.up*.10;cam[1]=lerp(cam[1]+P.v[1]*dt*.8,y,1-exp(-8*dt));cam[1]=mx(cam[1],gh(clamp(x,-9,9),s)+1.1);P.look=-P.up*.5+(tall?.2:.5);P.roll=lerp(P.roll,-M.roll*.10,e);P.fov=lerp(P.fov,clamp(l-14,0,12)*.008,e);P.shk*=exp(-9*dt);}
// ---- the rivals ride the same line and jump the same jumps. rSkill: percent of the speed the bends allow. on: nose up
static void mRivals(F dt){F me=rGo();FOR(i,NRV){Riv*r=rv+i;F s=md(20+r->q,LOOP),d=r->q-me,k=mKap(s),ka=mKap(s+r->v*.35),s1,g;r->fall=mx(0,r->fall-dt);
    F vt=mn(20.5,mVc(s))*(rSkill*.01+r->bias*.034)+.5*sin(t*.5+i*2.1)+clamp(-d*.02,-1.6,1.6);if(r->air<=0)r->v+=clamp(vt-r->v,-9*dt,mn(9,95/mx(r->v,3)-1.5)*dt);
    if((r->lt-=dt)<0){r->lt=2+rnd()*3;r->lane=(rnd()*2-1);}F T=fabs(ka)>.03?-sgn(ka)*(1.6+i*.75):r->lane*4;
    FOR(j,NRV+1){F e=j<NRV?rv[j].q-r->q:-d,x=j<NRV?rv[j].x:P.x;if(j!=i&&fabs(e)<4.5&&fabs(x-r->x)<1.7)T+=(r->x<x||(r->x==x&&i&1)?-1:1)*(1.8-fabs(e)*.3);}
    F w=clamp((clamp(T,-5,5)-r->x)*1.5,-4,4);if(!r->air)r->vx+=(w-r->vx)*(1-exp(-4*dt));F q0=r->q;r->q+=r->v*dt/mx(.4,1-k*r->x);r->x+=r->vx*dt;s1=md(20+r->q,LOOP);g=gh(r->x,s1);
    if(r->air){r->air+=dt;r->hv-=G*dt;r->h+=r->hv*dt;if(r->h<=g){if(r->air>.3&&fabs(d)<50)FOR(z,3)puff(r->x,g,P.s+d,rnd()*2-1,2,r->v*.5);r->h=g;r->air=r->hv=0;r->sv=0;}}
    else{F up=(g-r->h)/dt;FOR(z,nMJ){F e=mWr(MJ[z].s-s);if(e>0&&e<=r->q-q0+.02){F D=MJ[z].d*(rnd()<.14?.8:1),U=D/r->v;F hv=(gh(r->x,s+D)-g)/U+.5*G*U;if(hv<13){r->hv=hv;r->air=.01;r->h=g;r->sv=rnd()<.4?(rnd()<.5?-1:1):0;}}}
      if(!r->air){if(r->hv-G*dt>up+1.6&&r->v>9){r->air=.01;r->h+=r->hv*dt;}else{r->hv=lerp(r->hv,up,1-exp(-30*dt));r->h=g;}if(rnd()<.10&&fabs(d)<60)puff(r->x,g+.1,P.s+d-.8,rnd()*2-1,1+rnd()*3,r->v*.3);}}
    F a=r->air?atan2(r->hv,r->v)*.75:atan2(gh(r->x,s1+.7)-gh(r->x,s1-.7),1.4);r->on+=(a-r->on)*(1-exp(-(r->air?5:16)*dt));r->spin+=((r->air>.1&&r->hv>-4?r->sv*.9:0)-r->spin)*(1-exp(-5*dt));
    r->a+=(atan2(r->vx,r->v)-r->a)*(1-exp(-8*dt));F b=k*r->v*r->v+(w-r->vx)*2;r->lean+=(clamp(atan2(b,G)*.9,-.9,.9)*(r->air?.3:1)-r->lean)*(1-exp(-6*dt));
    // bar to bar: both give way a little, nobody is thrown
    F dx=r->x-P.x;if(fabs(d)<1.7&&fabs(dx)<.8&&fabs(r->h-P.y)<1.2){F z=dx<0?-1:1;r->x+=z*2*dt;P.v[0]-=z*6*dt;r->vx=z*2;if(!r->fall){r->fall=1.5;P.shk=.08;}}}}
static void mRiv(int i,Player*z){z->flip=-rv[i].on;}
static const Game GM_MOTO_={.sp={2.2,7.5,4.6,13,26,.0046,6.2,7.4,6,0,TAU,1,{"Can-can","Nac-nac","Superman","Cliffhanger","Heel clicker"},{"","","","",""},{"Wheelie","Wheelie"}},
 .world=mWorld,.park=mPark,.hoop=mHoop,.mesh=mMesh,.start=mStart,.move=mMove,.view=mView,.rivals=mRivals,.ground=mGround,.pose=mPose,.light=mLight,.riv=mRiv};
static void mTest(F*o){F b=99;FOR(i,nMJ){F d=mWr(MJ[i].s-P.s);if(d>-1)b=mn(b,d);}o[5]=P.y-P.gy;o[6]=M.th;o[7]=mKap(P.s+P.v[2]*.3);o[8]=b;o[9]=P.ttg;o[10]=M.c[0];o[11]=M.c[1];o[12]=mVc(P.s+P.v[2]*.25);}
