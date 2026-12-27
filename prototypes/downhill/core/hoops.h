// ---- hoops: one target high over a jump. And the needles: the slot between the walls throws every rider over the chasm behind it, nobody falls in
// x, s: middle; y: middle in map height; r: radius; yaw: metres to the side per metre downhill
typedef struct{F x,s,y,y0,r,yaw,d,got;}Hoop;static Hoop HO[14],*hpNx;static int nHO;static F hpT;
static int addTrick(int name,F pts,int mult,int sp,int fresh);static F lastF;
// u: seconds after the lip, V: the speed it is meant for, o2: metres beside the straight flight. It glides up or down to where the rider really flies
static void hoop(F x,F s,F h0,F sh,F vy,F V,F u,F o2,F r){HO[nHO++]=(Hoop){x+sh*V*u+o2,md(s+V*u,LOOP),h0+vy*u-.5*G*u*u+SL*V*u+.9,0,r,sh,0,0};HO[nHO-1].y0=HO[nHO-1].y;}
static void hoopAir(F s,F o,F V,F u,F o2){Ramp*q=ramps;FOR(i,nRamp)if(fabs(ramps[i].s-s)+fabs(ramps[i].x-at(s,o))<fabs(q->s-s)+fabs(q->x-at(s,o)))q=ramps+i;F h0=bil(B,q->x,q->s),up=(h0-bil(B,q->x-q->sh*1.3,q->s-1.3))/1.3-SL;hoop(q->x,q->s,h0,q->sh,up*V+7.2,V,u,o2,3.6);}
#define NVY 12.
static void hoops(void){nHO=0;FOR(i,nSec)if(SC2[i].k=='J'&&SC2[i].b&2)hoopAir(SC2[i].s+LIP,0,34+SC2[i].a,.8+.1*SC2[i].a,i&1?2:-2);FOR(i,nNDL){F s=NDL[i];hoop(0,s,bil(B,0,s),0,NVY,40,1.15,i&1?3:-3,4.2);}}
static void hoopReset(void){SC.slo=hpT=0;hpNx=0;FOR(i,nHO){HO[i].d=HO[i].got=0;HO[i].y=HO[i].y0;}}
static F hpK(void){return mx(.72,1-.1*P.lap);}
static void hoopStep(F dt){hpT+=dt;F*v=P.v,V=mx(12,v[2]),Y=P.y+SL*P.s+.9,k=hpK(),nd=1e9;Hoop*nx=0;
  FOR(i,nHO){Hoop*h=HO+i;F d=wr(h->s-P.s);
    if(d>0){if(d<130){if(P.air>.12&&!P.fall&&fabs(h->x-P.x)<16){F T=d/V,y=clamp(Y+(v[1]+SL*v[2])*T-.5*G*T*T,mx(h->y0-5,bil(B,h->x,h->s)+2.3),h->y0+6);h->y+=(y-h->y)*(1-exp(-5*dt));}if(d<nd&&!h->got){nd=d;nx=h;}}if(d>200&&h->got){h->got=0;h->y=h->y0;}}
    else if(h->d>0&&h->d<6){F f=h->d/(h->d-d),x=P.x-v[0]*dt*(1-f)-h->x,y=Y-v[1]*dt*(1-f)-h->y,r=h->r*k+.7;if(!P.fall&&x*x+y*y<r*r){h->got=hpT;SC.hoops++;addTrick(nm("Hoop"),500,2,0,1);ev(E_HOOP,SC.hoops,1,0,0);FOR(i,24){F a=i/24.*TAU,c=cos(a),s=sin(a);puff(h->x+c*h->r*k,h->y-SL*P.s+s*h->r*k,P.s,c*5,s*5+2,v[2]*.8);}}}
    h->d=d;}
  // a little help towards the hoop
  hpNx=nx;if(nx&&P.air>.15&&!P.fall){F T=nd/V,m=nx->x-P.x-v[0]*T;if(T<1.6&&fabs(m)<nx->r+2)v[0]+=clamp(2*m/(T*T+.05),-7,7)*dt;}}
// the canyon: its walls close in over 150 m, and the nearer the lip the more the snow carries the rider to the middle, never faster than a hard carve. The lip throws him over whatever he does; in the air he drifts to where he can land
static void needle(F dt){FOR(i,nNDL){F d=wr(P.s-NDL[i]);if(d<-150||d>CHL)continue;F p=pinch(P.s),w=half(P.s),o=P.x,*v=P.v;
    if(d<0){if(v[2]<39&&d>-70)v[2]+=17*p*dt;F q=fabs(o)-w*.5;if(q>0&&p>.05){F W_=-sgn(o)*mn(8,q*.8),k=1-exp(-3.2*p*dt),c=clamp((W_-v[0])*k,-24*dt,24*dt);if((W_-v[0])*o<0){v[0]+=c;P.a+=clamp(atan2(v[0],v[2])-P.a,-1.2*dt,1.2*dt);}}P.nd=1;}
    else{if(P.nd){P.nd=0;P.y=mx(P.y,gh(P.x,NDL[i])+.1);v[2]=clamp(v[2],38,48);v[1]=NVY+3*P.ch;P.ch=P.jb=0;if(P.air<.12){P.held=P.tp;P.airB=CB.base;P.air=.01;P.fl=0;}P.off=9;P.stuck=0;SC.thread++;SC.slo=.3;
      addTrick(nm("Thread the needle"),1000,2,1,1);P.shk=.3;ev(E_THREAD,0,0,0,0);FOR(z,40){F a=(rnd()-.5)*8,b=rnd()*6,c=(rnd()-.5)*10;puff(P.x+a,P.y+.2,P.s,c,b,v[2]*.6);}}
      F T=(CHL+14-d)/v[2],L=9,x=P.x+v[0]*T;if(fabs(x)>L)v[0]+=clamp((sgn(x)*L-x)/T*3,-14,14)*dt;}}}
