// ---- ice cross: hockey skates down a walled track, shoulder to shoulder. Not a slope to slide down: speed comes from the legs (pushes left and right, best in time with the stick), a bend is a real bend that has to be held on the edges, and whoever comes too fast meets the boards
static const Course C_ICE_[2]={
 {BLADES,T_ICE,4.6,1,-.75,-1,.09,1120,"S60 L45,-40,80 L50,100,70 D60,0,45 L50,-115,70 R62,0,10 L46,95,90 U70,0,17 L30,-40,60 D70,0,60 L36,45,80 L36,-90,80 L36,90,80 L40,-45,70 D44,0,28 D44,0,30 L58,-70,70 L62,135,80 R50,0,9 L50,-65,80 J60,0,16 L61,0,95"},
 {BLADES,T_ICE,4.9,0,.35,-.1,.1,1120,"S60 L60,60,110 J64,0,17 L60,-120,80 D70,0,65 L44,75,80 R70,0,11 L40,-60,90 L56,110,70 U76,0,20 L54,-110,80 L40,45,80 D60,0,40 D50,0,35 L60,-75,90 L70,140,80 J64,0,18 L60,-65,100 L62,0,95"}};
#include "ice_world.h"
// bt: how long the stick has been back; e: edges, -1..1; ln: how far he leans; sk: how much the skates slide; ph: where the legs are, half a turn is one push; rm: how well the stick keeps time with them, tc: since its last swing, sd: to which side; w: push shown, crs: crossing over, tu: tuck, br: stop, gt: since the landing; wl: since the boards; cv: the hollow under him
static struct{F bt,bo,e,ln,sk,ph,rm,tc,w,crs,tu,br,gt,wl,dr,wk;int sd,fly,hold;}IC;
static SM void icEz(F*a,F b,F k){*a+=(b-*a)*(1-exp(-k));}
static SM F imet(F k,F x){return k*x>0?1+k*x:1/(1+fabs(k*x));}
// YD: how long each of the others still keeps away after a touch
// the coach's first picture, the stick from side to side, comes back here in the time of the legs, until that has worked once
static int beat_;
static F YD[NRV];static void iceStart(void){memset(YD,0,sizeof YD);if(!beat_)CO.N[0]=0;memset(&IC,0,sizeof IC);IC.gt=IC.tc=9;static const F X[]={-3.9,-2.3,-.75,2.35,3.9};FOR(i,NRV){Riv*r=rv+i;r->x=X[i];r->q=.2*(i&1);r->v=5;r->lane=X[i]/5;r->h=iG(r->x,20);r->lt=2+i*.7;}P.x=.8;P.v[2]=5;P.inv=0;P.y=P.gy=iG(P.x,20)-SL*20;cam[0]=P.x;cam[1]=P.y+2;cam[2]=16;IC.ph=PI;}
static SM void chips(int n,F side,F up){FOR(i,n)puff(P.x+(rnd()-.5)*.6,P.y+.05,P.s+(rnd()-.5)*.8,side*(.4+rnd())+(rnd()-.5)*1.5,rnd()*up,P.v[2]*(.55+rnd()*.3));}
// he runs into the boards at u m/s: they give a third of it back, and the ice under him loses speed. Whoever steers away as he comes gets it all back
static void boards(F d,F u){F*v=P.v;int away=P.sx*d<-.4&&u>1.2&&u<8&&IC.wk<=0;v[0]=-d*u*(away?.95:.3);if(away){v[2]+=1.2;IC.wk=1.5;trick("Off the boards",80,1,0);}else v[2]-=v[2]>0&&u>.9?mn(v[2]*.5,u*.2):0;
  if(u>2&&IC.wl<=0){IC.wl=.35;P.shk=mx(P.shk,mn(.3,u*.03));ev(E_BUMP,0,0,0,0);FOR(i,10+(int)u)puff(P.x+d*.3,P.y+.3+rnd()*1.2,P.s,-d*rnd()*3,rnd()*2.5,v[2]*.5);}if(P.a*d>0)P.a*=.6;}
static void iceMove(F dt){F*v=P.v,sx=clamp(in.x,-1,1),sy=clamp(in.y,-1,1);int jp=in.j,tk=in.t,rel=P.jp&&!jp,snow=0;static const F UP[3]={0,1,0};P.inv-=dt;P.fall=mx(0,P.fall-dt);IC.wl-=dt;IC.wk-=dt;IC.gt+=dt;P.jp=jp;P.sy=sy;P.sx=sx;if(jp)P.ch=mn(1,P.ch+dt*2.8);
  F k=irow(IK,P.s);
  if(P.g.r){Rail*r=P.g.r;F gv=P.g.v=clamp(P.g.v+(1.5-P.g.v*.03)*dt,11,30);P.g.u+=gv*imet(k,P.x)*dt;Hit e=railAt(r,mn(P.g.u,r->len));F z=exp(-16*dt);P.ox*=z;P.oy*=z;P.x=e.x+P.ox;P.s+=wr(e.s-P.s);P.y=e.y-SL*P.s+P.oy;v[0]=e.dx*gv;v[2]=e.ds*gv;v[1]=(e.dy-SL*e.ds)*gv;P.a=atan2(e.dx,e.ds);FOR(i,3)P.n[i]=UP[i];P.gy=iG(P.x,P.s)-SL*P.s;P.gap=P.y-P.gy;P.air=0;P.off=0;if(rnd()<.4)puff(P.x,P.y,P.s,(rnd()-.5)*4,1+rnd()*2,v[2]*.7);
    F in_=-sgn(P.x)*3.4;if(P.g.u>=r->len){grindOff();v[0]=in_;v[1]+=3;P.y+=.05;P.air=.01;P.off=9;P.airB=CB.base;P.held=tk;}else if(rel){grindOff();v[0]=in_;hop(UP,1,tk);}onSnow=0;return;}
  // the track turns under him: x and s go along it, so whoever does nothing drifts to the outside
  F m=imet(k,P.x),q=k*v[2]*m*dt,x0=v[0];v[1]-=G*dt;P.x+=v[0]*dt*(k*P.x>0?m*m:1);P.s+=v[2]*m*dt;P.y+=v[1]*dt;v[0]-=v[2]*q;v[2]+=x0*q;P.a-=q;
  {F w=ihw(irow(IK,P.s))-.32,d=sgn(P.x);if(fabs(P.x)>w){P.x=d*w;if(v[0]*d>0)boards(d,v[0]*d);IC.bo=d;}else if(fabs(P.x)<w-.15)IC.bo=0;}
  F e=C_,h0=iG(P.x,P.s),ha=iG(P.x,P.s+e),hb=iG(P.x,P.s-e),y=h0-SL*P.s,l=hyp(v[0],v[2]),n[3]={(iG(P.x-.3,P.s)-iG(P.x+.3,P.s))/.6,1,-((ha-hb)/(2*e)-SL)*m};norm(n);F gap=P.y-y,vnn=v[0]*n[0]+v[1]*n[1]+v[2]*n[2],cv=(ha-2*h0+hb)/(e*e)*v[2]*v[2];FOR(i,3)P.n[i]=n[i];P.gy=y;
  // bent knees follow the ice over a crest, up to a point; a lip throws everybody off
  int tuck=sy>.3&&l>11,low=jp||tuck;if(gap<=0)IC.fly=0;else if(cv<-G*(low?2.2:1.1))IC.fly=1;if(gap>0&&gap<.4&&!P.air&&!IC.fly){P.y=y;gap=0;FOR(i,3)v[i]-=vnn*n[i];vnn=0;}
  P.ttg=gap>0?(vnn+sqrt(vnn*vnn+2*G*gap))/G:0;P.gap=gap;
  if(gap<=0){snow=1;F l0=spd();P.y=y;P.gap=0;if(vnn<0)FOR(i,3)v[i]-=vnn*n[i];
    if(P.air>.12&&!P.fall){F air=P.air;int z=trickLand(-vnn);if(!z)hurt(P.grab>=0?"Let go before you land":"Bad landing");else{F u=spd()+.01,b=mn(3,CB.base>P.airB?(CB.base-P.airB)/250:0);push((z==1?.8:1-(vnn<-8&&!low?(-8-vnn)*.012:0))*(1+(z>2?.8+b*.5:0)/u));chips(10,0,2);P.shk=mn(.22,-vnn*.014);sv_-=mn(3,-vnn*.2);CB.hold=HOLD;IC.gt=0;}P.spin=P.flip=P.sv=P.fv=0;P.a=atan2(v[0],v[2]);if(z)ev(E_LAND,air,z>2,z==1,-vnn);if(P.grab>=0)grabOff();}P.air=0;P.off=0;}
  else{if(gap>.3||P.air||IC.fly){if(!P.air){P.fl=0;P.airB=CB.base;P.held=tk;pressOff();P.kept=0;IC.hold=1;}P.air+=dt;}P.off+=dt;}
  if(!P.fall&&P.railT<=0&&(P.air>.1||tk)){Hit q=railNear(P.x,P.s,P.y+SL*P.s,tk?2.4:.9,tk?1.7:.9);if(q.r&&l>7&&q.i+q.f<q.r->n-.7&&grindOn(q,sx,sy)){P.g.hv=1;P.g.v=mx(12,l);P.ox=P.x-q.x;P.oy=P.y+SL*P.s-q.y;P.gap=0;onSnow=0;return;}}
  int sd_=sx>.4?1:sx<-.4?-1:0,on=gap<.35&&!IC.fly&&!P.fall,br=on&&sy<-.4&&!P.press&&!tk&&!jp&&IC.bt>.2;IC.bt=sy<-.4?IC.bt+dt:0;IC.tc+=dt;
  if(on){l=hyp(v[0],v[2]);F psi=atan2(v[0],v[2]),Am=16.5+UP_[2]*.9+(br?3:tuck?-3.5:0),need=k*l*l;
    // swinging the stick from side to side sets the pace of the legs: a push lasts about half a second
    if(sd_&&sd_!=IC.sd){int ok=IC.sd&&IC.tc>.2&&IC.tc<.85;IC.rm=ok?mn(1,IC.rm+.3):IC.rm*.5;if(ok)IC.ph=sd_>0?PI:0;IC.sd=sd_;IC.tc=0;if(IC.rm>.85&&!beat_){beat_=1;won_(0,2);}}if(IC.tc>.85)IC.rm=mx(0,IC.rm-1.6*dt);
    // edges: with the stick let go he follows an easy bend by himself, no more. Over the limit the skates let go: he slides wide and loses speed
    icEz(&IC.e,sx*(1-.5*IC.rm*(IC.tc<.6)),9*dt);if(P.press)IC.e=P.bal*.35+sx*.2;F al=IC.e*Am*1.12+clamp(need-psi*l*2.2,-6.5,6.5)*(1-fabs(IC.e));
    IC.sk=clamp(IC.sk+(fabs(al)>Am&&IC.bo==0&&l>8?1.8:-4)*dt,0,1);al*=1-.2*IC.sk;F w=clamp(al/mx(l,1),-3.2,3.2);{F W_=ihw(k)-.5,f=.12+ss(5,10,l)*1.2;psi=clamp(psi+w*dt,-mn(1.3,f+.3*mx(0,P.x+W_)),mn(1.3,f+.3*mx(0,W_-P.x)));}
    // leaning on the boards he scrapes along them, and it costs
    int sc=psi*IC.bo>0;if(sc)psi=0;
    F dv=0,T=lerp(.34,.56,ss(4,18,l)),c=fabs(IC.e)>.3&&IC.sk<.2&&k*IC.e>.012&&!jp;IC.ph=md(IC.ph+PI/T*dt,TAU);int go=!br&&!tuck&&!P.press;
    // the legs: strong from a standstill, nothing left at top speed. In time with the stick they reach further, and stepping over in a bend pushes too
    if(go){dv=4.6*fabs(sin(IC.ph))*mx(0,1-l/18.7)+6.4*IC.rm*mx(0,1-l/25);}if(c)dv+=2.6*mx(0,1-l/23);if(low&&cv>0)dv+=mn(3,cv*.12);if(bst>0||SC.on)dv+=2.6;
    // right behind somebody the air is thin
    F dr=1;if(rLen)FOR(i,NRV){F d=rv[i].q-rGo();if(d>1.4&&d<9&&fabs(rv[i].x-P.x)<1.1)dr=.7;}icEz(&IC.dr,dr,5*dt);
    dv-=.12+l*l*(tuck?.0062:.0076)*IC.dr*(1-.05*UP_[0])+IC.sk*4.5+(br?12:0)+(sc?mn(1.6,l*.14):0);l=mx(0,l+dv*dt);v[0]=l*sin(psi);v[2]=l*cos(psi);v[1]=-(n[0]*v[0]+n[2]*v[2])/n[1];
    F ta=psi+(br?(psi+IC.e<0?-1.2:1.2):clamp(IC.e*.12+sgn(IC.e)*IC.sk*.45,-.6,.6));icEz(&P.a,ta,12*dt);icEz(&IC.ln,clamp(atan2(al,G*.8),-1.02,1.02),10*dt);
    #define EASE(a,b) icEz(&a,(b),9*dt)
    EASE(IC.w,go&&!c?mn(1,.45+.55*IC.rm+.5*(l<12)):0);EASE(IC.crs,c?1:0);EASE(IC.tu,low?1:0);EASE(IC.br,br?1:0);
    if(br||IC.sk>.25){if(rnd()<.8)chips(br?4:2,br?(P.a>0?3:-3):-sgn(IC.e)*3.5,3.4);}else if(go&&fabs(sin(IC.ph))>.93&&rnd()<.3+.7*IC.rm)chips(1+(IC.rm>.6),sin(IC.ph)>0?2:-2,1.2+IC.rm);
    if(rel||P.jb>0){if(P.jb>0)P.ch=mx(P.ch,P.jc);push(1+2.5*mx(0,1-l/18)/mx(4,l));if(!P.press&&!P.kept)bankCombo();hop(n,0,tk);}}
  else if(!P.fall){IC.rm=mx(0,IC.rm-.4*dt);IC.ln*=exp(-6*dt);if(rel){if(P.off<.12&&P.air<.13)hop(n,0,tk);else{P.jb=.16;P.jc=P.ch;P.ch=0;}}
    if(P.air>.03){int g=P.grab>=0;// thrown off a lip he turns nothing until the stick has been let go once: it was held for the bend or the tuck
      if(fabs(sx)<.25&&fabs(sy)<.35)IC.hold=0;if(IC.hold&&!g)sx=sy=0;F X=fabs(sx)<.25?0:sx,Y=fabs(sy)<.35||(!P.fv&&P.ttg<.55)||(g&&fabs(P.fv)<2)?0:sy;
      if(X&&P.air>.12)icEz(&P.sv,X*SP->spin*(1+.05*UP_[3]),5*dt);else{F a=rnd0((P.spin+P.sv*.12)/PI)*PI;P.sv+=((a-P.spin)*90-P.sv*16)*dt;}
      if(Y)icEz(&P.fv,Y*SP->flip*(1+.05*UP_[3]),4*dt);else{F a=rnd0((P.flip+P.fv*.2)/TAU)*TAU;P.fv+=((a-P.flip)*60-P.fv*13)*dt;}P.spin+=P.sv*dt;P.flip+=P.fv*dt;}
    // in the air he keeps to the track by himself
    v[0]+=(clamp(k*l*l,-9,9)-v[0]*.8+sx*2.5)*dt;}
  P.jb-=dt;onSnow=snow;}
// what the ear hears of the skates: the lean of a bend, and each push
static void iceAfter(F dt){if(!P.air)IC.hold=0;P.lean=P.air||P.g.r?0:clamp(IC.ln+IC.w*.5*sin(IC.ph),-1,1);}
// low and close behind, over his shoulder into the bend; it tips with him
static void iceView(F dt,F sx){F*v=P.v,l=hyp(v[0],v[2]),e=1-exp(-6*dt),k=irow(IK,P.s),A=l>2?atan2(v[0],v[2]):0;icEz(&camA,clamp(A*.8,-.8,.8)+k*2.5,5*dt);P.up=lerp(P.up,clamp(P.y-P.gy,0,5),e);F D=(tall?4.7:3.5)+l*.035+P.up*.35,s=P.s-cos(camA)*D,w=ihw(irow(IK,s))-.5,x=clamp(P.x-sin(camA)*D,-w,w),g=iG(x,s)-SL*s;
  cam[0]=lerp(cam[0],x,1-exp(-16*dt));cam[2]=s;F y=P.y+(tall?2.3:1.5)+.3*(g-P.y)+P.up*.1;cam[1]=lerp(cam[1]+v[1]*dt,y,1-exp(-9*dt));cam[1]=mx(cam[1],g+1.25);
  P.look=lerp(P.look,(iG(0,P.s+11)-SL*(P.s+11)-P.y+SL*7)*.55+(tall?-.1:.55)-P.up*.2,e);P.roll=lerp(P.roll,P.air||P.g.r?0:-IC.ln*.17,e);P.fov=lerp(P.fov,(SC.on?.06:0)+clamp((l-13)*.018,0,.24),e);P.shk*=exp(-9*dt);}
// ---- the others: they skate the short way round (wide, in to the middle of the bend, wide again), brake for the hairpins, and use their shoulders
static SM F turnAt(F s){return clamp(irow(IK,s)/.05,-1,1);}
// SPD_: how much faster than the race's speed each of them is
static const F SPD_[]={-3,-2.2,-1.4,-.3,.25};
static void check(Riv*r,F dx,F d){F*yd=YD+(r-rv);F side=dx<0?-1:1,to=(P.v[0]-r->vx)*side,g=P.sx*side;
  // steering into him is a check: he goes to the boards. Otherwise both bounce, and he may be the one who hits
  if(g>.35&&to>1.4&&r->fall<=0&&t>2){int b=fabs(r->x)>CR->hw-1.7;r->vx=side*(6+to*.5);r->v*=b?.62:.78;r->fall=b?1.3:.8;P.v[0]=-side*1.4;P.v[2]+=.7;trick(b?"Board check":"Body check",b?500:300,1,0);P.shk=.14;ev(E_BUMP,1,0,0,0);chips(14,side*2,3);*yd=9;}
  else{if((to>1||r->lt<.25)&&*yd<=0){*yd=9;if(IC.wl<=0){IC.wl=.4;ev(E_BUMP,1,0,0,0);P.shk=mx(P.shk,.1);}P.v[0]-=side*mn(3,.8+fabs(to)*.6);r->vx+=side*1.2;r->lt=1+rnd()*2;}else{P.v[0]-=side*.25;r->vx+=side*.6;}}
  r->x+=side*mx(0,.78-fabs(dx))*.6;}
static void iceRiv(F dt){F me=rGo();
  FOR(i,NRV){Riv*r=rv+i;F s=20+r->q,k=irow(IK,s),d=r->q-me,m=imet(k,r->x),w=ihw(k)-.5,kk=mx(fabs(k),fabs(irow(IK,s+9))),gr=(iG(r->x,s-2)-iG(r->x,s+2))/4+SL,vt=mn(rSkill+SPD_[i]+sin(t*.5+i*2.1)*.7+clamp((gr-.1)*12,-3,4.5),sqrt((14.5+r->bias)/mx(kk,.01))*(rSkill/19))+clamp(-d*.04,-1.6,1.3);r->fall=mx(0,r->fall-dt);if(r->fall)vt*=.7;
    if((r->lt-=dt)<0){r->lt=2+rnd()*3;r->lane=(rnd()*2-1)*.8;
      // one who is level leans on him now and then
      if(fabs(d)<2.2&&rnd()<.2)r->lane=clamp(P.x/w,-1,1);}
    if(!r->air)r->v+=clamp(vt-r->v,-9*dt,(3.6+mx(0,gr)*G*.9)*dt);F T=clamp(turnAt(s+5)-.7*turnAt(s+32),-1,1)*.62+r->lane*.42,want=clamp((clamp(T,-1,1)*w-r->x)*2,-4.5,4.5);
    // they leave him an arm's length of room, or wait behind him, but in a hairpin there is none. After a touch they keep away for a while
    YD[i]-=dt;{F o=r->x-P.x,z=YD[i]>0?2.6:1.8;if((kk<.05||YD[i]>0)&&fabs(d)<3.5&&fabs(o)<z){if(d<0)r->v-=5*dt;want=mx(want*sgn(o),(z-fabs(o))*3)*sgn(o);}}
   if(!r->air)icEz(&r->vx,want,(r->fall?1.2:4)*dt);
    FOR(j,i){Riv*o=rv+j;F a=r->x-o->x;if(fabs(r->q-o->q)<1.2&&fabs(a)<.8){F z=(a<0?-1:1)*(.8-fabs(a))*7;r->vx+=z*dt*8;o->vx-=z*dt*8;}}
    r->q+=r->v*m*dt;r->x+=r->vx*dt;if(fabs(r->x)>w){r->x=sgn(r->x)*w;if(fabs(r->vx)>3){r->v*=.93;r->vx*=-.35;if(fabs(d)<50)FOR(z,8)puff(r->x,iG(r->x,s)-SL*(P.s+d)+rnd(),P.s+d,-sgn(r->x)*rnd()*3,rnd()*2,r->v*.5);}else r->vx=0;}
    F s1=20+r->q,g=iG(r->x,s1),up=(g-r->h)/dt;if(r->air){r->air+=dt;r->hv-=G*dt;r->h+=r->hv*dt;r->spin+=r->sv*dt;if(r->h<=g){r->h=g;r->air=r->spin=r->sv=0;r->hv=up;}}
    else if(r->hv-G*dt>up+.9){r->air=.01;r->hv+=rnd()*1.5;F a=2*(r->h-iG(r->x,s1+12)+r->hv*.4)/G,Ta=.4+sqrt(mx(0,a));r->sv=Ta>.75&&rnd()<.35?(rnd()<.5?-1:1)*TAU/Ta:0;}else{r->hv=up;r->h=g;}
    icEz(&r->a,atan2(r->vx,r->v),8*dt);icEz(&r->lean,clamp(atan2(k*r->v*r->v+(want-r->vx)*3,G*.8),-1,1),7*dt);icEz(&r->on,(r->air>.12),9*dt);
    F dx=r->x-P.x,dy=r->h-SL*(P.s+d)-P.y;if(!P.fall&&!P.g.r&&fabs(d)<1.25&&fabs(dx)<.78&&fabs(dy)<1.5)check(r,dx,d);}}
// ---- the body. FT_: where each foot goes beside its place under the hip: ahead, up, out, toes out
static const F GO_[]={-.16,.64,0,.86,0,0,.34,.62,-.42,.34,.62,.42,0,0,0,0},TK_[]={-.26,.47,0,1.22,0,0,.50,.46,-.16,-.30,.80,.12,0,0,0,0};
static F legs(F u){return u<.45?ss(0,.45,u):1-ss(.45,.95,u);}
static void icePose(const void*q,F now){const Player*p=q;int me=p==&P;F l=hyp(p->v[0],p->v[2]),w,c,tu,br=0,sk=0,ln,ph;memset(FT_,0,sizeof FT_);if(!run||p->fall>0&&me||p->g.r)return;
  if(p->air>.12){FOR(e,2){F s=e?1:-1;FT_[e][0]=-.12*s*(p->grab<0);FT_[e][1]=.10;FT_[e][2]=s*.08;}return;}
  if(me){w=IC.w*ss(0,.25,IC.gt);c=IC.crs;tu=IC.tu;br=IC.br;sk=IC.sk;ln=IC.ln;ph=IC.ph;}else{ln=p->lean;c=ss(.45,.7,fabs(ln));tu=ss(19,21.5,l)*(1-c);w=1-mx(c,tu);ph=md(p->s*.42,TAU);}
  if(p->press){F s=p->press>0;if(s){T_[HY]=.36;T_[TB]=1.0;T_[HX]=-.22;T_[BP]=0;FT_[1][0]=.62;FT_[1][1]=.22;FT_[0][0]=-.1;}else{T_[BP]=0;T_[HY]=.62;T_[TB]=.1;T_[AX]=0;T_[AY]=1.2;T_[AZ]=-.75;T_[BXX]=0;T_[BY]=1.2;T_[BZ]=.75;FOR(e,2){FT_[e][2]=e?.34:-.34;FT_[e][3]=e?1.3:-1.3;}}return;}
  F S=sin(ph),d=ln<0?-1:1;pose(1,GO_);pose(tu,TK_);T_[LEAN]=ln+w*S*.13;
  // a push: one leg goes out to the side until it is straight while the hips sit over the other; the arms swing against it
  T_[HZ]-=w*S*.15;T_[HY]-=w*.05*fabs(S);T_[TY]=w*S*.30;T_[TR]=-w*S*.10;T_[AX]-=w*S*.42;T_[BXX]+=w*S*.42;T_[AY]+=w*S*-.05;T_[AZ]+=w*mx(0,-S)*.2;T_[BZ]-=w*mx(0,S)*.2;
  FOR(e,2){F s=e?1:-1,u=md(ph/TAU+(e?0:.5),1),x=legs(u),r=u>.45&&u<.95?sin((u-.45)*TAU):0;F*f=FT_[e];f[0]=w*(-.34*x-.10*r);f[1]=w*.17*r;f[2]=w*s*(.62*x-.05);f[3]=w*s*.75*x;}
  // deep in a bend: down low, a hand on the ice, the outer leg steps over the inner one
  F a=fabs(ln);if(a>.3){F z=ss(.3,.95,a);T_[HY]-=.13*z;T_[TB]+=.12*z;T_[HX]-=.03*z;int o=d>0?AX:BXX,i=d>0?BXX:AX;F h=ss(.72,.95,a);T_[i]=lerp(T_[i],.22,h);T_[i+1]=lerp(T_[i+1],.70,h);T_[i+2]=lerp(T_[i+2],d*.62,h);T_[o]-=.3*z;T_[o+1]+=.2*z;T_[o+2]-=d*.25*z;}
  if(c>.01){F C=cos(ph),up=mx(0,S)*.2;FOR(e,2){int out=(e?1:-1)*d<0;F*f=FT_[e];if(out){f[2]+=c*d*(.26-.40*C);f[0]+=c*(.16-.12*C);f[1]+=c*up;}else{f[2]+=c*-d*(.08-.26*C);f[0]-=c*(.10+.14*C);f[1]+=c*mx(0,-S)*.10;}}T_[HY]-=c*.03*C;}
  // a hockey stop: across the way, leaning back against it
  if(br>.01||sk>.01){F z=mx(br,sk*.5);T_[HY]-=.10*z;T_[TB]-=.2*z;if(br>.1)T_[LEAN]=lerp(T_[LEAN],P.a>0?-.5:.5,br);FOR(e,2)FT_[e][2]+=(e?.12:-.12)*z;T_[AY]+=.2*z;T_[BY]+=.2*z;T_[AZ]-=.2*z;T_[BZ]+=.2*z;}}
static const Game GM_ICE_={.sp={3.2,4.2,3.5,22,24,.0072,10.6,8.6,1,3.2,PI,1,{"Mute","Safety","Japan","Stale","Liu kang"},{"Blade grind","Board slide","Toe pick","Heel drag","Backslide"},{"Shoot the duck","Spread eagle"}},.world=iceWorld,.park=icePark,.hoop=iceHoop,.mesh=iceMesh,.start=iceStart,.move=iceMove,.after=iceAfter,.view=iceView,.rivals=iceRiv,.ground=iceGround,.draw=iceDraw,.pose=icePose};
