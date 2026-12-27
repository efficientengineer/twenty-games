// ---- surf. Nothing here goes downhill: the sea is flat, and all speed comes from a wave that breaks along the beach at its own pace. Point the stick where the board should go on the face: down for speed, a turn at the foot turns it into more, up spends it at the lip. The break behind drives those who stay near it and swallows those who are slow; far ahead of it the wave is weak, so you cut back
#include "surf_wave.h"
// called, not copied into every line: that keeps the file small
#undef NOIN
#define NOIN static __attribute__((noinline)) F
NOIN clamp_(F x,F a,F b){return clamp(x,a,b);}NOIN lerp_(F a,F b,F t){return a+(b-a)*t;}NOIN ss_(F a,F b,F x){return ss(a,b,x);}static F DT_;NOIN ez(F k){return 1-exp(-k*DT_);}NOIN to_(F*x,F a,F k){return*x+=(a-*x)*(1-exp(-k*DT_));}NOIN mx_(F a,F b){return mx(a,b);}NOIN mn_(F a,F b){return mn(a,b);}NOIN rn_(void){return rnd();}
#define clamp clamp_
#define lerp lerp_
#define ss ss_
#define mx mx_
#define mn mn_
#define rnd rn_
// four stretches make a wave (six waves in a race): W wall, F it runs, B tube, S slow, R lip for airs, C a part ahead breaks early
static const Course C_SURF_[2]={
 {SURF,T_SEA,46,0,1,.62,0,LOOP/3,"W110 S70 R90 F90 W80 B90 S70 R100 W90 C80,20 R90 F90 W70 B110 S70 F100 W80 R90 C80,22 F100 W70 B100 R90 F120"},
 {SURF,T_SEA,50,0,.34,-.02,0,LOOP/3,"W90 F90 B110 R80 W70 C80,24 B110 F90 W70 R100 S60 B130 F90 C80,26 R90 B100 W70 B120 S60 R90 F90 C80,24 B130 R110"}};
// the board on the wave: z along the crest, a up the face, th the way it points: 0 along the crest, up is plus, half a turn is back to the break
static struct{F z,a,V,th,om,X,y,vz,vX,vy,tb,fl,flT,cb,hi,ox,oy,top,gt;F fw[3],n[3];int cov,brk;}SF;
// the rivals' own: place on the face, heading, height in the air
static struct{F a,th,X,ph,jt,jy,n[3],fw[3],flat;}RS_[NRV];
static F big_(void){return CR->day0<.5?1:0;}
static void link_(void){CB.hold=mx(CB.hold,1.6);}
static F tr_(const char*s,F p){F f=trick(s,p,1,0);link_();return f;}
static void spr_(int n,F up,F back,F wd){FOR(i,n){F q=rnd();puff(P.x+(rnd()-.5)*wd,P.y+.1+rnd()*.3,P.s+(rnd()-.5)*wd,P.v[0]*.5-back*q*CAL+(rnd()-.5)*2,up*(.4+rnd()*.8),P.v[2]*.55-back*q*SAL+(rnd()-.5)*2);}}
static void lapSync(void){if(SE.lap!=P.lap){SE.Sb-=LOOP*(P.lap-SE.lap);SE.lap=P.lap;}}
// a new wave stands up out at sea and comes in: wT seconds of it are over
#define TWAIT 2.8
#define DZ0 8.
static F wT;static void newWave(int k,F w){SE.k=k;SE.e=wEnd(k);SE.st=0;wT=w;SF.brk=0;SF.cb=0;SF.top=0;SF.fl=0;SF.cov=0;SF.tb=0;}
static F wX0(void){return .36*SE.H;}
static void surfStart(void){F ck=SE.ck;memset(&SE,0,sizeof SE);memset(&SF,0,sizeof SF);SE.ck=ck;SE.H=big_()?4.9:3.7;newWave(0,.5);SE.zb=1000;SF.z=SE.zb+DZ0;SE.fz=SF.z;SF.V=5;SF.fw[2]=1;SF.n[1]=1;P.v[2]=5;P.inv=0;P.y=0;P.x=xW(SF.z,wX0());SE.Sb=20-DZ0*CAL-wX0()*SAL;SE.off=-SWG*.9;SE.A=.3;
  FOR(i,NRV){rv[i].q=2.5+i*2.6;rv[i].v=5;rv[i].h=0;memset(RS_+i,0,sizeof*RS_);RS_[i].ph=i*1.9;RS_[i].a=.6;RS_[i].jt=6+i*3.3;}}
// the board stands on the water at z, a: place, where it points and the way up
static void stand(const Wc*c,F a,F th,F*X,F*y,F*fw,F*n){F o[2],p[2],q[2],m[2];Wc b;wcol(c->z+.6,&b);wat(c,a,o);wat(c,mn(a+.05,1),p);wat(c,mx(a-.05,0),q);wat(&b,a,m);*X=o[0];*y=o[1];
  F ta[]={0,p[0]-q[0],p[1]-q[1]},tz[]={.6,clamp(m[0]-o[0],-.4,.4),clamp(m[1]-o[1],-.3,.3)};if(ta[2]<.02){ta[2]=.02;if(ta[1]>-.05)ta[1]=-.05;}norm(ta);norm(tz);F cc=cos(th),s=sin(th),f[3],w[3];FOR(i,3)f[i]=tz[i]*cc+ta[i]*s;norm(f);crs(tz,ta,w);FOR(i,3)w[i]=-w[i];if(w[2]*.8+w[1]<0)FOR(i,3)w[i]=-w[i];norm(w);
  // along the crest, to the shore, up  ->  x, y, s
  fw[0]=-f[0]*SAL+f[1]*CAL;fw[1]=f[2];fw[2]=f[0]*CAL+f[1]*SAL;n[0]=-w[0]*SAL+w[1]*CAL;n[1]=w[2];n[2]=w[0]*CAL+w[1]*SAL;}
static void paddle(F dt,F sx,int go){Wc c;F t0=wT;wT+=dt;F u=1-mn(1,wT/TWAIT);SE.off=-SWG*pow(u,1.4);SE.A=lerp(1,.3,u*u);to_(&SF.V,(sx>.3?11:sx<-.3?7:9)+(go?.6:0),1.4);P.s+=SF.V*dt;SE.zb+=SF.V/CAL*dt;SF.z=SE.zb+DZ0;SE.Sb=P.s-DZ0*CAL-wX0()*SAL;SE.vb=SF.V;
  to_(&P.x,-DZ0*SAL+wX0()*CAL,2.5);wcol(SF.z,&c);F X=wX0()-SE.off,y=wTop(&c,X);to_(&SF.y,y,12);P.y=SF.y;P.gap=P.ttg=P.off=0;P.gy=P.y;
  F t=ss(.5,2.4,SF.y),N[]={t*.5,1,t*.2},f[]={-SAL*.6,-t*.5,1},e=ez(6);norm(N);norm(f);FOR(i,3){SF.n[i]+=(N[i]-SF.n[i])*e;SF.fw[i]+=(f[i]-SF.fw[i])*e;}
  if(rnd()<.10+t*.3)puff(P.x+(rnd()-.5),P.y+.1,P.s-.5,0,1+rnd(),SF.V*.6);
  // up on his feet, down the face
  if(wT>=TWAIT){SE.st=1;SE.off=0;F o[2];SF.a=clamp(aAt(&c,wX0(),SF.y),.3,.92);wat(&c,SF.a,o);SF.ox=wX0()-o[0];SF.oy=SF.y-o[1];SF.th=-.55;SF.om=0;SF.V=mx(SF.V,11);if(go||P.jb>0){SF.V+=2;tr_("Late drop",150);}P.ch=P.jb=0;P.air=0;spr_(16,3,1,1.5);}}
static void surfMove(F dt){DT_=dt;lapSync();F*v=P.v,sx=clamp(in.x,-1,1),sy=clamp(in.y,-1,1),x0=P.x,s0=P.s,y0=P.y,q[4],D;int jp=in.j,rel=P.jp&&!jp;P.jp=jp;P.sx=sx;P.sy=sy;Wc c;
  // seen from behind the wave stands on the left: left is up the face, right is down it, up is on along it, down is back to the break
  F rx=sx,ry=sy;sx=ry;sy=-rx;
  if(jp)P.ch=mn(1,P.ch+dt*2.2);P.inv-=dt;if(P.fall>0&&(P.fall-=dt)<=0){P.fall=0;SF.V=mx(SF.V,10);SF.th=0;SF.a=mx(SF.a,.35);}
  SE.ck+=dt;onSnow=0;F ms=hyp(sx,sy);secs(rGo(),q);
  if(!SE.st){if(rel){P.jb=.5;P.ch=0;}P.jb-=dt;paddle(dt,sx,jp);
  }else{
    wcol(SF.z,&c);D=c.d;F Vb=(big_()?11.3:10.4)*q[0],z0=SF.z;
    if(P.air>0){
      // in the air: thrown up by the lip, down again onto the face
      P.air+=dt;P.off+=dt;SF.vz*=1-.05*dt;SF.vy-=G*dt;SF.z+=SF.vz*dt;SF.X+=SF.vX*dt;SF.y+=SF.vy*dt;wcol(SF.z,&c);F h=wTop(&c,SF.X),o[2];P.gap=SF.y-h;P.gy=h;(void)o;{F T=mx(.05,SF.vy/G);FOR(i,3){Wc e;wcol(SF.z+SF.vz*T,&e);F y=wTop(&e,SF.X+SF.vX*T);T=(SF.vy+sqrt(mx(0,SF.vy*SF.vy+2*G*(SF.y-y))))/G;}P.ttg=mx(0,T);}
      if(rel){P.jb=.2;P.ch=0;}
      if(!P.fall)airTurn(dt,rx,ry);
      if(SF.y<=h&&SF.vy<0){int r=P.fall?2:trickLand(4);if(!r)hurt(P.grab>=0?"Let go before you land":"Bad landing");SF.V=SF.vz*(r==1?.8:P.fl?.98:1)+(CB.base>P.airB+90?r==3?3:1.6:0);if(!r)SF.V=8;SF.a=clamp(aAt(&c,SF.X,SF.y),.12,.8);wat(&c,SF.a,o);SF.ox=SF.X-o[0];SF.oy=SF.y-o[1];SF.th=-.35;SF.om=0;spr_(26,5,2,2);P.shk=.14;if(r)ev(E_LAND,P.air,r>2,r==1,4);if(P.grab>=0)grabOff();P.spin=P.flip=P.sv=P.fv=0;P.air=0;P.off=0;link_();}
      F e=ez(7),f[]={-SAL,clamp(SF.vy*.05,-.4,.5),CAL};norm(f);F N[]={.25,1,.1};norm(N);FOR(i,3){SF.fw[i]+=(f[i]-SF.fw[i])*e;SF.n[i]+=(N[i]-SF.n[i])*e;}
    }else{
      int brk=c.cr>.5,cov=!brk&&c.th>.62;F a=SF.a,V=SF.V,want;
      // where the stick points. With it let go the board runs along the middle of the face
      if(P.press)want=sy*.5+clamp((.5-a)*1.4,-.5,.5);else if(ms<.3)want=clamp((.46-a)*1.6,-.6,.6);else{want=atan2(sy,sx);if(fabs(want)>2.6)want=a>.4?-2.6:2.6;if(fabs(want)<.3)want=clamp((.55-a)*1.5,-.45,.45);want=clamp(want,-2.6,2.6);if(fabs(want)<1.9)want=clamp(want,-1.12,1.2);
        // back at the white water, or already in the tube: no further back
        if(fabs(want)>1.3&&(D<4.5||cov))want=clamp((.45-a)*1.4,-.4,.4);}
      if(cov)want=clamp(want*.6,-.7,.8);if(a<.07&&want<0)want=0;if(a<.1&&SF.th<0)want=mx(want,.12);if(P.fall)want=0;SF.gt+=dt;
      F rate=(SP->turn+.22*UP_[2])*(brk?.7:1)*(1-.3*P.dk),om=clamp((want-SF.th)*8,-rate,rate);to_(&SF.om,om,13);F th=SF.th+=SF.om*dt;
      // the face pushes, most of all in the pocket just ahead of the break
      F pk=exp(-pow(mx(0,D-6)/19,2)),lift=ss(-.02,.22,a)*(1-.45*ss(.8,1,a)),pw_=brk?.86:(.30+.70*pk)*lift*(cov?1.12:1),dg=(.0405-.0011*UP_[0])*(sx>.5&&fabs(th)<.5&&!brk?.95:ms<.3?1.18:1)*(P.press>0?1.35:P.press<0?.95:1)*(SC.on?.86:1)*(1-.12*P.dk),dV=4.7*pw_+(bst>0?1.5:0)-dg*V*V;
      if(sx<-.6&&fabs(sy)<.4&&(D<9||cov))dV-=D<-5?0:6.5*mn(1,mx(0,V-6)/5);
      // a turn at the foot and a turn at the top give speed, the same turn in the wrong place takes some
      if(!brk)dV+=clamp(2.7*SF.om*(1-2*a),-2,11)*(.45+.55*pk);
      F al=mx(1.5,1.32*c.H),av=V*sin(th)*.60,da=av/al;F o0[2],o1[2];wat(&c,a,o0);
      if(brk){da=mn(da,2)*.6-(a>.6?.26:.12);if(sy>.3&&a>.5)da=mx(da,-.10);}
      a+=da*dt;dV-=9.8*.9*sin(th)*.60*c.H*(a>.05?.85/al*1.2:0);V=mx(4.5,V+dV*dt);SF.z+=V*(cos(th)+.5*sin(th)*sin(th))*dt;
      if(a<0){a=0;if(th<0)SF.th*=exp(-9*dt);}
      // the lip: with Jump it throws the board into the air, without it the board is turned back down
      if(rel){P.jb=.3;P.jc=P.ch;P.ch=0;}P.jb-=dt;int go=0;F vu=mx(0,V*sin(th)*.60);
      if(!P.fall&&(a>=1||(a>.86&&!brk&&!cov))&&th>.15&&(P.jb>0||(jp&&P.ch>.12&&a>=1))&&!cov){F ch=P.jb>0?P.jc:P.ch;go=1;SF.vy=3.6+vu*.62+ch*(2.5+.35*UP_[1])+(q[2]>.5&&!brk?.8:0)+(SC.on?.8:0);}
      else if(rel&&!cov&&!P.fall&&SF.gt>.5&&(!brk||a>.6)){go=2;SF.vy=2.6+P.jc*2.4;}
      if(go){F o[2],yl=0;a=mn(a,1);wat(&c,a,o);SF.X=o[0]+SF.ox;SF.y=o[1]+SF.oy+.05;F e=.42*c.H,Tf=(SF.vy+sqrt(SF.vy*SF.vy+2*G*mx(.2,SF.y-e)))/G;SF.vX=((go==1?.62:.5)*SE.H-SF.X)/Tf;if(SF.vX<0)SF.vX=0;SF.vz=V*(go==1?1.08:.98);if(!P.kept&&!P.press)link_();
        ev(E_JUMP,P.jc,0,0,0);P.fl=go==2;P.ch0=P.jc;P.held=in.t;pressOff();P.kept=0;P.ch=P.jb=0;P.air=.01;P.off=9;P.airB=CB.base;P.spin=P.flip=P.sv=P.fv=0;spr_(go==1?34:12,6,4,1.6);SF.gt=0;}
      else{
        if(a>=1){a=1;if(th>0){if(th>.4&&!brk&&!P.fall){spr_(30,6.5,6,1.8);if(th>.5)SF.top=mx(SF.top,th);}SF.th=th=mn(th,.25);SF.om=mn(SF.om,-rate);}}
        // what the turns are called
        if(a>.66&&th>.5)SF.top=mx(SF.top,th);if(SF.top>0&&th<.05&&!P.fall){if(a>.5&&V>8){F f=tr_(in.t?"Layback":brk||D<3?"Off the foam":SF.top>.95?V>14.5?"Off the lip":"Snap":"Top turn",in.t?220:brk||D<3?200:SF.top>.95?V>14.5?200:140:70);(void)f;spr_(22,5,5,1.6);}SF.top=0;}if(a<.4)SF.top=0;
        if(fabs(th)>2)SF.cb=mx(SF.cb,1);if(SF.cb&&D<6)SF.cb=2;if(SF.cb&&fabs(th)<.7){if(!P.fall)tr_(SF.cb>1?"Roundhouse":"Cutback",SF.cb>1?320:180);SF.cb=0;}
        if(fabs(SF.om)>2.2&&V>8&&rnd()<.5)spr_(1,2.5+V*.12,2,.6);
        // over the white water on top of it
        if(brk&&a>.45&&!P.fall){SF.fl+=dt;if(SF.fl>.22){if(!SF.flT)SF.flT=mx(.1,tr_("Floater",160));grow(dt*220*SF.flT);CB.gD+=V*dt;SC.gd=mx(SC.gd,CB.gD);link_();}}else{SF.fl=0;SF.flT=0;}
        // in the tube
        if(cov&&!P.fall){SF.tb+=dt;P.shk=mx(P.shk,.02);if(SF.tb>.4){if(!SF.cov){SF.cov=1;tr_("Tube",300);}grow(dt*(SF.tb<3?260+200*SF.tb:60));fuel(dt*.05);link_();}
          // too high and the roof takes the board, too far back and it is over
          if((D<-11.5&&SF.z-z0<SE.vb*dt)||(a>.97&&SF.tb>.8&&th>.3)){SF.tb=0;SF.cov=0;hurt("Closed out");}}
        else{if(SF.cov&&!P.fall&&!brk){tr_("Spat out",SF.tb>2.5?900:450);V+=3.2;P.shk=.2;FOR(i,40){F o[2];wat(&c,.5,o);puff(P.x+(rnd()-.5)*2,P.y+rnd()*2,P.s-1-rnd()*2,P.v[0]+(rnd()-.5)*4,rnd()*3,P.v[2]+4+rnd()*7);}}SF.cov=0;SF.tb=0;}
        if(P.fall)V=mn(V,8.5);SF.a=a;SF.V=V;F X,y,f[3],n[3],e=ez(18),k=exp(-7*dt);wcol(SF.z,&c);stand(&c,a,SF.th,&X,&y,f,n);
          // from the face onto the foam and back: the board glides over
          int b2=c.cr>.5;if(b2!=SF.brk){SF.ox=SF.X-X;SF.oy=SF.y-y;SF.brk=b2;}SF.ox=clamp(SF.ox*k,-7,7);SF.oy=clamp(SF.oy*k,-4,4);SF.X=X+SF.ox;SF.y=y+SF.oy;FOR(i,3){SF.fw[i]+=(f[i]-SF.fw[i])*e;SF.n[i]+=(n[i]-SF.n[i])*e;}
        if(brk&&rnd()<.4)spr_(1,3,1,1.6);P.gap=0;P.gy=P.y;P.ttg=0;P.off=0;}
    }
    // the break: its own speed by the stretch, but it never leaves anybody and nobody leaves it for long
    F dd=SF.z-SE.zb,vb=Vb*clamp(1+(dd-q[1])*.05,.66,1.5);if(P.fall)vb=mn(vb,SF.V*.9);if(P.air>0)vb=mn(vb,SF.vz+1);to_(&SE.vb,vb,4);SE.zb+=SE.vb*dt;SE.Sb+=SE.vb/CAL*dt;if(SE.st==1)SE.A=mn(1,SE.A+dt);
    P.x=xW(SF.z,SF.X);P.s=sW(SF.z,SF.X);P.y=SF.y;
    // the wave runs out: flat again, the old one fades and the next is on its way
    if(SE.st==1&&rGo()>SE.e-8&&!(rLen&&SE.k==NWV-1)){SE.st=2;if(CB.live)bankCombo();}
    if(SE.st==2){SE.A*=exp(-5*dt);if(SE.A<.04&&P.air<=0)newWave(SE.k+1,0);}
  }
  F k=ez(30);v[0]+=((P.x-x0)/dt-v[0])*k;v[1]+=((P.y-y0)/dt-v[1])*k;v[2]=(P.s-s0)/dt;P.a=atan2(SF.fw[0],SF.fw[2]);FOR(i,3)P.n[i]=SF.n[i];}

// ---- the others: on the same wave, pumping up and down its face, over the lip now and then. How far along the beach they are is all that counts
static void surfRivals(F dt){DT_=dt;lapSync();F me=rGo();FOR(i,NRV){Riv*r=rv+i;__typeof__(RS_[0])*w=RS_+i;F d=r->q-me,s=20+r->q-P.lap*LOOP,q[4];secs(r->q,q);w->ph+=dt*(2.9+.25*i);
    F vt=SE.st&&t>2?rSkill*lerp(1,q[0],.6)+r->bias*.5+.9*sin(t*.43+i*2.1)-1.3*cos(w->ph)+clamp(-d*.045,-2.6,3.4):mn(SF.V,9.4)+(i-2)*.25;to_(&r->v,vt,2);if(!gate_)r->q+=r->v*dt;
    Wc c;F z=zOf(s,w->X-SE.off);wcol(z,&c);F X,y,f[3],n[3];w->flat=!SE.st||c.H<.42*SE.H;F a0=.5+.36*sin(w->ph);if(fabs(d)<4&&!w->flat)a0=SF.a>.5?.14:.82;if(c.cr>.5)a0=.6;to_(&w->a,a0,5);
    if(w->flat){X=wX0()*(1+.5*(i%3))-SE.off;if(c.H<.42*SE.H)X=mx(X,.3*SE.H);y=wTop(&c,X);X+=SE.off;F N[]={.1,1,0},g[]={-.2,0,1};norm(N);norm(g);memcpy(n,N,sizeof n);memcpy(f,g,sizeof f);w->jy=0;w->jt=mx(w->jt,2);}
    else{w->th=.75*cos(w->ph);stand(&c,w->a,w->th,&X,&y,f,n);if((w->jt-=dt)<0&&w->a>.8&&c.cr<.5&&c.th<.5){w->jt=7+rnd()*9;w->jy=.01;r->hv=8.2;r->air=.01;r->spin=0;r->sv=(rnd()<.5?-1:1)*TAU/1.15;}}
    if(r->air>0){r->air+=dt;r->hv-=G*dt;w->jy+=r->hv*dt;r->spin+=r->sv*dt;if(w->jy<=0){w->jy=0;r->air=0;r->spin=r->sv=0;}}
    F k=ez(9);if(!dt)k=1;w->X+=(X-w->X)*k;F yy=y+w->jy;r->h=dt?lerp(r->h,yy,ez(14)):yy;r->x=xW(z,w->X-SE.off);r->a=atan2(f[0],f[2]);r->vx=f[0]*r->v;r->lean=.5*sin(w->ph);r->fall=0;FOR(j,3){w->fw[j]+=(f[j]-w->fw[j])*k;w->n[j]+=(n[j]-w->n[j])*k;}
    if(!w->flat&&fabs(d)<60&&rnd()<.12)puff(r->x,y+.1,s-.4,-1,1+rnd()*2,r->v*.6);}}
// ---- the camera is behind the rider, a little to the shore, and looks along the wave: the wall to come runs off ahead on the left, the break rolls up beside it. In the tube it is right behind him and looks out of it
static struct{F y,tb,x,s,yaw,up;}VW;
static void surfView(F dt,F sx){DT_=dt;F snap=0;if(gate_&&!run){FOR(i,NRV)rv[i].q=2.5+i*2.6;surfRivals(0);SE.ck+=dt;SE.off=-SWG*.85+3*sin(SE.ck*.25);P.y=0;}if(t<.02)snap=1;F K=snap?1:ez(3.2),tb=SF.cov||(SF.tb>.15)?1:0;if(!tb&&VW.tb>.4&&SE.st==1&&P.air<=0){Wc c;wcol(SF.z-1.5,&c);tb=c.th>.3||c.cr>.3;}VW.tb+=(tb-VW.tb)*(snap?1:1-exp(-(tb?6:7)*dt));F T=ss(0,1,VW.tb),pd=SE.st?0:1;VW.yaw+=((pd?.12:tall?.22:.34)-VW.yaw)*(snap?1:ez(1.8));VW.up+=((P.air>0)-VW.up)*(snap?1:ez(3));VW.y+=(P.y-VW.y)*(snap?1:ez(5));
  F b=lerp(VW.yaw,.13,T),D=(tall?8.4:7.6)+(P.air>0?mx(0,P.y-VW.y)*.8:0)+(big_()?1.2:0),ya=-(.42+b);F x=P.x-sin(ya)*D,s=P.s-cos(ya)*D,y=2.7+(.55+.2*VW.up)*VW.y;
  // where the lip is thrown it goes round it, so that the rider is never behind the water
  if(SE.st==1){Wc c;F u=0,z=SF.z-D;FOR(i,4){wcol(z+i*1.7,&c);u=mx(u,mx(c.th*(1-c.cr),c.cr*.9));}F X=lerp(0,1.62*SE.H,ss(.05,.5,u)),X0=(s-SE.Sb)*SAL+x*CAL;if(X>X0){x+=(X-X0)*CAL;s+=(X-X0)*SAL;}}
  if(T>0){F X=.50*SE.H,z=SF.z-4.4;x=lerp(x,xW(z,X),T);s=lerp(s,sW(z,X),T);y=lerp(y,.36*SE.H,T);y=lerp(y,.55,mn(1,5*T*(1-T)));}
  F ex=ez(9);if(snap)ex=1;VW.x+=(x-P.x-VW.x)*ex;VW.s+=(s-P.s-VW.s)*ex;cam[0]=P.x+VW.x;cam[2]=P.s+VW.s;camA=lerp(atan2(-VW.x,-VW.s),ya,T);cam[1]+=(y-cam[1])*(snap?1:1-exp(-(T>0?20:8)*dt));
  if(SE.st&&T<=0){Wc c;F X=0;F z=SE.zb+(cam[2]-SE.Sb)*CAL-cam[0]*SAL;X=(cam[2]-SE.Sb)*SAL+cam[0]*CAL;wcol(z,&c);cam[1]=mx(cam[1],wTop(&c,X)+.7);}
  F ty=lerp(.30*SE.H*SE.A*(1-.6*VW.up)+(.52+.24*VW.up)*VW.y+(pd?.9:.35),P.y+.75,T);P.look=ty-P.y+(tall?.8+1.7*clamp((780-vh)/140,0,1):0);P.roll+=((T>0?0:-SF.om*.006)-P.roll)*K;P.fov+=((SC.on?.06:0)+T*.12-P.fov)*K;P.shk*=exp(-9*dt);}
// ---- spray off the lip and where it lands; the letters and hoops float on the wave
static void surfAfter(F dt){Wc c;F o[2];if(SE.A>.5)FOR(i,2){F z=SE.zb+(i?-rnd()*22:4-rnd()*9);if(rnd()<.55)continue;wcol(z,&c);if(c.th<.4)continue;wpt(&c,i?7.1:6.6,o);if(i&&c.cr>.9&&rnd()<.5)continue;F r=rnd(),x=xW(z,o[0]),s=sW(z,o[0]);if(i)puff(x,mx(.1,o[1]),s,2+r*5,2+rnd()*(3+c.hol*3),2+rnd()*4);else puff(x,o[1],s,-2-r*3,1.5+rnd()*3,2+rnd()*2);}
  P.lean=clamp(-SF.om*.22,-1,1);
  FOR(i,3){if(LT3[i].got)continue;F d=wr(LT3[i].s-P.s);if(d<-20||d>200)continue;F z=zOf(P.s+d,.3*SE.H);wcol(z,&c);LT3[i].x=xW(z,.3*SE.H);LT3[i].h=mx(1.4,c.H*(d>70?.9:1))+1.1;}
  FOR(i,nHO){Hoop*h=HO+i;F d=wr(h->s-P.s);if(d<-20||d>200)continue;F z=zOf(P.s+d,.45*SE.H);wcol(z,&c);h->x=xW(z,.45*SE.H);F y0=mx(2,c.H)+2.6;if(!h->y0||d>60)h->y=y0;h->y0=y0;}}
// ---- the course: a flat sea, a beach on the right with palms, and what the recipe says about the wave
static void surfWorld(void){sd=11+crI*37;nRamp=nTree=nWall=nNDL=nBend=NPF=0;memset(RQ,90,sizeof RQ);sections();FOR(i,R+1)HE[i]=0;FOR(i,4096)perm[i]=gen();
  FOR(j,R)FOR(i,W){F x=i*C_-HW,s=j*C_,e=x-46-3*vn(3,s,140,6);B[j*W+i]=x<41?0:e<0?-.7+.5*ss(-6,0,e):mn(2.2,e*.11)+ss(12,24,e)*(3.4+2.2*vn(x,s,22,1))+.12*vn(x,s,5,2);}}
static void surfPark(void){nRL=rlN=rpN=nGap=0;FOR(i,3){LT3[i].s=250+i*620;LT3[i].x=0;LT3[i].h=5;}}
static void surfHoops(void){nHO=0;for(int i=0;i<nSec;i++)if(SC2[i].k=='R'&&nHO<4&&i%4){HO[nHO++]=(Hoop){0,SC2[i].s+20+SC2[i].l*.55,6,0,3.4,-.44,0,0};i+=3;}}
static void palm(F x,F z,F h,F ln,F tw){static const F w[]={.42,.30,.18},g[]={.14,.42,.16},g2[]={.24,.54,.18};F px=x,pz=z;FOR(i,5){F u=(i+1)/5.,qx=x+ln*u*u,qz=z+ln*.3*u,y0=h*i/5,y1=h*(i+1)/5;FOR(k,4){F a=k*TAU/4,b=a+TAU/4,r=.24-.03*i,A[]={px+cos(a)*r,y0,pz+sin(a)*r},Bb[]={px+cos(b)*r,y0,pz+sin(b)*r},C[]={qx+cos(b)*r*.85,y1,qz+sin(b)*r*.85},Dd[]={qx+cos(a)*r*.85,y1,qz+sin(a)*r*.85};tri(Bb,A,Dd,w);tri(Bb,Dd,C,w);}px=qx;pz=qz;}
  FOR(k,9){F a=k*TAU/9+tw,c=cos(a),s=sin(a),L=2.5+.6*(k%3),d=.3+.5*(k%2);const F*col=k%2?g:g2;F A[]={px-s*.12,h,pz+c*.12},Bb[]={px+s*.12,h,pz-c*.12},C[]={px+c*L*.55+s*.42,h+.75-d*.2,pz+s*L*.55-c*.42},Dd[]={px+c*L*.55-s*.42,h+.75-d*.2,pz+s*L*.55+c*.42},E[]={px+c*L,h-.4-d,pz+s*L};tri(A,Dd,C,col);tri(A,C,Bb,col);tri(Dd,E,C,col);tri(A,C,Dd,col);tri(A,Bb,C,col);tri(Dd,C,E,col);}}
static int mi_;static void sfPut(F x,F s,F y,F k){f32*m=MI[mi_++];m[0]=x;m[1]=md(s,LOOP);m[2]=y;m[3]=k;}
static void sortMI(void){for(int i=1;i<mi_;i++){f32 v[4];memcpy(v,MI[i],16);int j=i;while(j&&MI[j-1][1]>v[1]){memcpy(MI[j],MI[j-1],16);j--;}memcpy(MI[j],v,16);}}
// a rock: rings that wander in and out
static void rock(F x,F z,F w,F h,const F*k,const F*k2){F p[8][3],q[8][3];FOR(j,5){F u=j/4.,r=w*(1-u*u*.75)*(j==4?.25:1);FOR(i,8){F a=i*TAU/8,m=r*(.75+.5*vn(i*7+x,j*9+z,5,3)*.8+.2);q[i][0]=x+cos(a)*m;q[i][1]=h*u-(j?0:1.5);q[i][2]=z+sin(a)*m*1.3;}if(j)FOR(i,8){int n=(i+1)%8;const F*c=j>3?k2:k;tri(p[n],p[i],q[i],c);tri(p[n],q[i],q[n],c);}FOR(i,8)FOR(e,3)p[i][e]=q[i][e];}FOR(i,6)tri(q[0],q[i+2],q[i+1],k2);}
static void surfThings(void){static const F rk[]={.30,.27,.27},gr[]={.20,.38,.18},rk2[]={.40,.35,.33};
  // palms on the beach
  sN=0;palm(0,0,7.5,1.8,0);palm(1.6,2.4,6,-1.5,.4);mi_=0;for(F s=6;s<LOOP-4;s+=15+gen()*16){F x=62+gen()*15;sfPut(x,s,bil(B,x,s)-.2,.8+gen()*.45);}sortMI();many(&TR_,V_TR,B_TR,B_TRI,-1,mi_);
  // islands far out; their middle is 90 m behind the point that says whether they are near, so they leave the picture before they go
  sN=0;F Z=90;rock(0,Z,26,22,rk,gr);rock(-20,Z+34,17,12,rk2,gr);rock(14,Z-30,11,7,rk,rk2);FOR(i,4)palm(-8+i*6,Z-6+i*5,20-(i%2)*2+7,2,i);mi_=0;FOR(i,7)sfPut(-150-gen()*140,i*LOOP/7+gen()*120,0,.8+gen()*.7);sortMI();many(&BG_,V_BG,B_BG,B_BGI,-1,mi_);
  // sailing boats
  {static const F h[]={.95,.95,.97},s1[]={1,.97,.9},s2[]={1,.27,.07},m[]={.3,.2,.14};sN=0;Z=40;cube(0,.5,Z,2.2,1.3,7,h);cube(0,-.1,Z,2.3,.5,7.2,s2);cube(0,6,Z,.16,11,.16,m);F A[]={0,1.6,Z+.3},D[]={0,1.6,Z+4.6},E[]={0,11.3,Z+.3},A2[]={0,1.6,Z-.3},D2[]={0,1.6,Z-3.6},E2[]={0,9.4,Z-.3};tri(A,D,E,s1);tri(A,E,D,s1);tri(A2,D2,E2,s2);tri(A2,E2,D2,s2);mi_=0;FOR(i,16){sfPut(-60-gen()*120,i*LOOP/16+gen()*80,0,.8+gen()*.5);}sortMI();many(&LF_,OWN(3),OWN(2),OWN(3),-1,mi_);}
  // the pier at the end of every lap: the wave rolls through under it
  {static const F w[]={.42,.31,.22},w2[]={.55,.43,.31},l[]={1.7,1.4,.8};sN=0;static const f32 PX[]={78,63,48,33,18,-10,-21,-32,-43,-54};FOR(i,10){F x=PX[i];FOR(e,2)cube(x,4,e*5-2.5,.5,14,.5,w);cube(x,9.6,0,.5,.5,6.4,w);cube(x,11.7,-3.1,.12,2,.12,w);cube(x,11.7,3.1,.12,2,.12,w);cube(x,12.9,3.1,.4,.4,.4,l);}cube(12,10.3,0,134,.5,6.8,w2);FOR(e,2)cube(12,11.4,e*6.2-3.1,134,.12,.12,w);static const F rf[]={.95,.27,.10},wl[]={.96,.94,.88};cube(-48,12.6,0,9,4.4,6,wl);cube(-48,15.2,0,10.4,.8,7.2,rf);mi_=0;FOR(i,3)sfPut(0,20+i*CR->lap,0,1);sortMI();many(&FL_,V_FL,B_FL,B_FLI,-1,mi_);}
  surfMesh();}
// ---- the picture: beach, sea and wave; then the trails on the face
static void surfGround(int r0){lapSync();if(mode==2){SE.off+=(-24-SE.off)*.03;SE.st=1;SE.A=1;SE.k=NWV-2;SE.e=1e9;SE.ck+=1/60.;SE.zb+=.13;SE.Sb+=.13/CAL;if(SE.Sb>P.s+16){SE.Sb-=40;}SF.y=0;}
  SE.fz=mode==2?zOf(P.s,0):SF.z;
  FOR(l,3){int a=LN[l][0],n=LN[l][1];F y=LT3[l].h+1;FOR(j,n){BP_[a+j][0]=LT3[l].x;BP_[a+j][2]=y;}gsub(B_BP,a*16,BP_+a,n*16);}
  gprog(G_WORLD+THM);ui(U_ROW0+THM*4,r0);Grid*G_[]={&G1_,&G2_};FOR(e,2){vao(G_[e]->v);FOR(i,G_[e]->nk){Blk*k=G_[e]->k+i;if(k->q>5&&seen(k,r0))de(k->n,k->o*2);}}surfSea();}
static void surfDraw(void){if(mode!=1)return;F T=SE.ck;static F last_;int add=fabs(T-last_)>.06;if(T<last_||T-last_>1){memset(WK_.tr,0,sizeof WK_.tr);}
  if(add){last_=T;memmove(WK_.tr[0]+1,WK_.tr[0],sizeof(f32)*3*(6*20-1));}static f32 V[6*40][4];
  FOR(i,6){f32(*q)[3]=WK_.tr[i];int on=i?SE.st&&!RS_[i-1].flat&&!(rv[i-1].air>0)&&rLen&&fabs(rv[i-1].q-rGo())<90:SE.st&&P.air<=0;F s=i?20+rv[i?i-1:0].q-P.lap*LOOP:P.s,z=i?zOf(s,RS_[i-1].X):SF.z;q[0][0]=z-SE.zb;
    {q[0][0]=md(z,8192);q[0][1]=i?RS_[i-1].a:SF.a;q[0][2]=on;}
    F zb=md(SE.zb,8192);FOR(j,20){f32*k=q[j],*o=V[i*40+j*2],*o2=o+4;F al=j?k[2]*(1-(j)/19.):0,z=SE.zb+(k[0]-zb);if(z-SE.zb>4096)z-=8192;if(z-SE.zb<-4096)z+=8192;if(j&&k[2]==0)al=0;if(al<=0||SE.off<0){memset(o,0,32);if(j==0&&k[2]>0)al=.6;else{if(j){memcpy(o,V[i*40+j*2-2],32);o[3]=o2[3]=0;}continue;}}
      Wc c;F p[2],a=mn(.98,k[1]+j*.018),w=.02+j*.006,e[2];wcol(z,&c);wat(&c,mx(0,a-w),p);wat(&c,mn(1,a+w),e);FOR(m,2){F*r=m?e:p;f32*g=m?o2:o;g[0]=xW(z,r[0]+.07)-eye[0];g[1]=r[1]+.06-eye[1];g[2]=-sW(z,r[0]+.07)-eye[2];g[3]=al;}}}
  cap(CULL,0);cap(BLEND,1);dmask(0);gprog(OWN(2));gsub(OWN(1),0,V,sizeof V);vao(OWN(2));FOR(i,6){u1(OWN(12),!i&&(SC.on||bst>0));da(STRIP,i*40,40);}dmask(1);cap(BLEND,0);cap(CULL,1);}
// ---- the body
static int rix(const Player*p){if(p==&P)return-1;FOR(i,NRV)if(rv[i].x==p->x)return i;return 0;}
static void seaBody(const Player*p,F*M){int i=rix(p);F f[3],n[3],r[3];FOR(k,3){f[k]=i<0?SF.fw[k]:RS_[i].fw[k];n[k]=i<0?SF.n[k]:RS_[i].n[k];}f[2]=-f[2];n[2]=-n[2];/* the board on its edge in the wall, the body half way to upright */norm(n);n[1]+=.8;if(mode==2){f[0]=0;f[1]=0;f[2]=-1;n[0]=n[2]=0;n[1]=1;}norm(n);F k=dot(f,n);FOR(j,3)f[j]-=k*n[j];norm(f);crs(f,n,r);FOR(j,3){M[j]=r[j];M[4+j]=n[j];M[8+j]=-f[j];M[12+j]+=n[j]*.07;}}
static void seaUnder(const Player*p,F*y,F*sn){int i=rix(p);if(i<0?P.air<=0||mode==2:rv[i].air<=0){*y=p->y;F*n=i<0?SF.n:RS_[i].n;FOR(k,3)sn[k]=k==2?-n[k]:n[k];}else{Wc c;F z=i<0?SF.z:zOf(p->s,RS_[i].X-SE.off),X=i<0?SF.X:RS_[i].X-SE.off;wcol(z,&c);*y=wTop(&c,X);sn[0]=.5;sn[1]=.8;sn[2]=0;norm(sn);}}
static void surfPose(const void*me,F now){const Player*p=me;int i=rix(p),lie=mode==1&&(i<0?!SE.st:RS_[i].flat);
  if(lie){F h=now*5.5+i*1.7,c=cos(h),s=sin(h);if(!run){c*=.25;s=-.6;}F L[]={-.20,.17,0,1.28,0,0,.46+.30*c,.16+.22*s,-.40,.46-.30*c,.16-.22*s,.40,0,0,-PI/2,0};pose(1,L);T_[RW]=PI/2;T_[FZ]=1;T_[LEAN]=0;return;}
  if(p->air>.12||p->fall>0||p->press||!run)return;F a=i<0?SF.om*.22:RS_[i].th*.6;static const F SF_[]={-.12,.60,.04,.55,.10,.35,.46,.92,-.62,-.30,1.12,.62,0,0,0,0};pose(.7,SF_);T_[HY]-=.10*fabs(a);T_[AY]+=a*.35;T_[BY]-=a*.30;T_[TY]+=a*.5;if(p->ch||p->dk>.05)pose(mx(p->ch,p->dk)*.8,CH);
  if(i<0&&VW.tb>.05){static const F TU[]={-.20,.40,.06,.95,.25,.20,.62,.62,-.55,-.10,.95,.60,0,0,0,0};pose(VW.tb,TU);}}
// the coach: up and down until it has been done a few times, then the jump off the lip
static int seaHint(void){static int up;if(SF.a<.3)up=1;if(up&&SF.a>.72){up=0;pump_++;}return SE.st==1&&pump_<3;}
static F seaRamp(void){F v=SF.V*sin(SF.th)*.6;return SE.st==1&&pump_>2&&SF.th>.35&&SF.a>.3&&!SF.cov&&!SF.brk?(1-SF.a)*1.32*SE.H/mx(1,v):9;}
static const Game GM_SURF_={.sp={4.6,3.6,5.2,13,32,.0060,8.4,8.0,1.5,6.5,TAU,0,{"Indy","Mute","Nose grab","Stalefish","Method"},{"Floater","Board slide","Nose slide","Tail slide","Layback"},{"Tail stall","Hang ten"}},.world=surfWorld,.park=surfPark,.hoop=surfHoops,.mesh=surfThings,.start=surfStart,.move=surfMove,.after=surfAfter,.view=surfView,.rivals=surfRivals,.ground=surfGround,.draw=surfDraw,.pose=surfPose};
// for the bots in tools/test: place on the face, heading, metres ahead of the break, speed, in the tube, on foam, riding, height of the wave here, seconds to landing, stretch of the wave
EX(sea)F*seaAt(void){static F o[10];Wc c;wcol(SF.z,&c);o[0]=SF.a;o[1]=SF.th;o[2]=c.d;o[3]=SF.V;o[4]=SF.cov;o[5]=c.cr>.5;o[6]=SE.st;o[7]=c.H;o[8]=P.ttg;F g=md(rGo(),LOOP);int i=nSec-1;while(i&&SC2[i].s>g)i--;o[9]=SC2[i].k;return o;}
#undef clamp
#undef lerp
#undef ss
#undef mx
#undef mn
#undef rnd
