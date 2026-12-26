#include "core.h"
Map map;
// ---- maths of our own: the same bits on every machine, which is what makes a prediction come true, and no library in the wasm build
#define PI 3.14159265f
#define DEG (PI/180)
#define S(x) static inline x
S(float) sq(float x){return __builtin_sqrtf(x);}
S(float) fab(float x){return __builtin_fabsf(x);}
S(float) mn(float a,float b){return a<b?a:b;}
S(float) mx(float a,float b){return a>b?a:b;}
S(float) cl(float x,float a,float b){return x<a?a:x>b?b:x;}
S(float) lerp(float a,float b,float t){return a+(b-a)*t;}
S(float) sgn(float x){return x>0?1:x<0?-1:0;}
S(float) appr(float a,float b,float d){return a<b?mn(b,a+d):mx(b,a-d);}
S(int) ifl(float x){int i=(int)x;return i-(x<i);}
S(float) wr(float d){return d<HALF&&d>=-HALF?d:d-SIZE*ifl(d/SIZE+.5f);}
static float msin(float x){x-=2*PI*ifl(x/(2*PI)+.5f);if(x>PI/2)x=PI-x;else if(x<-PI/2)x=-PI-x;float s=x*x;return x*(1+s*(-1.6666654e-1f+s*(8.3321608e-3f+s*-1.9515295e-4f)));}
S(float) mcos(float x){return msin(x+PI/2);}
static float mtan(float x){return msin(x)/mcos(x);}
static float matan(float z){float a=fab(z),b=a>1?1/a:a,s=b*b,r=b*(.99997726f+s*(-.33262347f+s*(.19354346f+s*(-.11643287f+s*(.05265332f+s*-.01172120f)))));if(a>1)r=PI/2-r;return z<0?-r:r;}
static float matan2(float y,float x){return x>0?matan(y/x):x<0?matan(y/x)+(y<0?-PI:PI):y>0?PI/2:y<0?-PI/2:0;}
static float mexp(float x){if(x<-20)return 0;float r=1+x/256;for(int i=0;i<8;i++)r*=r;return r;}
S(float) ang(float a){return a-2*PI*ifl(a/(2*PI)+.5f);}
S(V3) V(float x,float y,float z){return(V3){x,y,z};}
S(V3) add(V3 a,V3 b){return V(a.x+b.x,a.y+b.y,a.z+b.z);}
S(V3) sub(V3 a,V3 b){return V(a.x-b.x,a.y-b.y,a.z-b.z);}
S(V3) mul(V3 a,float s){return V(a.x*s,a.y*s,a.z*s);}
S(float) dot(V3 a,V3 b){return a.x*b.x+a.y*b.y+a.z*b.z;}
S(V3) cross(V3 a,V3 b){return V(a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x);}
S(float) len(V3 a){return sq(dot(a,a));}
S(V3) norm(V3 a){float l=len(a);return mul(a,l>0?1/l:1);}
S(V3) qrot(Q4 q,V3 v){V3 t=mul(cross(V(q.x,q.y,q.z),v),2);return add(add(v,mul(t,q.w)),cross(V(q.x,q.y,q.z),t));}
S(Q4) qinv(Q4 q){return(Q4){-q.x,-q.y,-q.z,q.w};}
static Q4 qturn(Q4 q,V3 w,float h){Q4 r={q.x+.5f*h*(w.x*q.w+w.y*q.z-w.z*q.y),q.y+.5f*h*(w.y*q.w+w.z*q.x-w.x*q.z),q.z+.5f*h*(w.z*q.w+w.x*q.y-w.y*q.x),q.w-.5f*h*(w.x*q.x+w.y*q.y+w.z*q.z)};float l=1/sq(r.x*r.x+r.y*r.y+r.z*r.z+r.w*r.w);return(Q4){r.x*l,r.y*l,r.z*l,r.w*l};}
S(Q4) qyaw(float a){return(Q4){0,msin(a/2),0,mcos(a/2)};}
S(float) dxz(float ax,float az,float bx,float bz){float x=wr(ax-bx),z=wr(az-bz);return sq(x*x+z*z);}
static float rnd(Match*m){u32 s=m->rs+=0x6D2B79F5,t=(s^s>>15)*(1|s);t=(t+(t^t>>7)*(61|t))^t;return((t^t>>14)>>8)/16777216.f;}
static void zero(void*p,u32 n){u8*b=p;while(n--)*b++=0;}
// ---- the map, shared by every match
#define SGN 144
u32 map_scratch(void){return(SGN*SGN+8192)*2;}
void map_init(const void*f,void*scr){const i32*h=f;map.N=h[1];map.nc=h[2];map.nr=h[3];map.npk=h[4];const float*p=(const float*)(h+5);for(int i=0;i<NP;i++,p+=3)map.core[i]=V(p[0],p[1],p[2]);
  const i32*l=(const i32*)p;for(int i=0;i<NP*NP;i++,l+=2){map.lane[i][0]=l[0];map.lane[i][1]=l[1];}p=(const float*)l;map.road=p;p+=map.nr*2;map.pk=p;p+=map.npk*2;map.st=p;p+=map.nc*7;map.H=p;p+=map.N*map.N;map.sf=(const u8*)p;
  // still things by 7.5 m squares, each in every square it can touch
  map.sg=scr;map.sn=map.sg+SGN*SGN;for(int i=0;i<SGN*SGN;i++)map.sg[i]=-1;int n=0;for(int i=0;i<map.nc;i++){const float*c=map.st+i*7;float R=mx(c[4],c[6])+2;int x0=ifl((c[0]-R+HALF)/7.5f),x1=ifl((c[0]+R+HALF)/7.5f),z0=ifl((c[2]-R+HALF)/7.5f),z1=ifl((c[2]+R+HALF)/7.5f);
    for(int x=x0;x<=x1;x++)for(int z=z0;z<=z1&&n<4095;z++){int k=(x+SGN)%SGN*SGN+(z+SGN)%SGN;map.sn[n*2]=i;map.sn[n*2+1]=map.sg[k];map.sg[k]=n++;}}}
S(float) hat(int i,int j){int N=map.N;return map.H[(j+N)%N*N+(i+N)%N];}
static float hfast(float x,float z){float fx=(x+HALF)/2.5f,fz=(z+HALF)/2.5f;int i=ifl(fx),j=ifl(fz);float u=fx-i,v=fz-j;return lerp(lerp(hat(i,j),hat(i+1,j),u),lerp(hat(i,j+1),hat(i+1,j+1),u),v);}
S(float) crom(float a,float b,float c,float d,float t){return b+.5f*t*(c-a+t*(2*a-5*b+4*c-d+t*(3*(b-c)+d-a)));}
S(float) crd(float a,float b,float c,float d,float t){return .5f*(c-a+t*(2*(2*a-5*b+4*c-d)+t*3*(3*(b-c)+d-a)));}
// height of the smooth ground and, out of the same 16 points, which way it faces
static float ground(float x,float z,V3*n){float fx=(x+HALF)/2.5f,fz=(z+HALF)/2.5f;int i=ifl(fx),j=ifl(fz),N=map.N;float u=fx-i,v=fz-j,r[4],d[4];int I[4];for(int k=0;k<4;k++)I[k]=(i-1+k+N)%N;
  for(int k=0;k<4;k++){const float*H=map.H+(j-1+k+N)%N*N;r[k]=crom(H[I[0]],H[I[1]],H[I[2]],H[I[3]],u);if(n)d[k]=crd(H[I[0]],H[I[1]],H[I[2]],H[I[3]],u);}
  if(n)*n=norm(V(-crom(d[0],d[1],d[2],d[3],v)/2.5f,1,-crd(r[0],r[1],r[2],r[3],v)/2.5f));return crom(r[0],r[1],r[2],r[3],v);}
S(int) surf(float x,float z){int N=map.N*2,i=ifl((x+HALF)/1.25f),j=ifl((z+HALF)/1.25f);return map.sf[(j+N)%N*N+(i+N)%N];}
// ---- vehicles. The same drive as the game's, wheel by wheel
typedef struct{float mass,half[3],hub,com,r,rest,track;int na;float ax[3],drv[3],force,power,grip,steer,hz,top,hp,surf[4],drag[4];}VT;
static const VT VD[2]={{1200,{.95,.34,2.1},-.05,-.32,.36,.36,.86,2,{-1.35,1.3},{.25,.75},11500,330000,1,38,1,42,400,{1,.92,.9,.86},{0,.008,.012,.025}},
  {5200,{1.35,.75,3.1},-.3,-.85,.62,.55,1.2,3,{-2.1,.6,2.1},{.34,.33,.33},29000,560000,.78,38,.85,24,540,{.95,.93,.9,.88},{0,.003,.005,.01}}};
#define GR 13.f
typedef struct{V3 com,Ii;float im;Q4 q,qi;}Rb;
S(V3) invI(const Rb*r,V3 t){V3 l=qrot(r->qi,t);return qrot(r->q,V(l.x*r->Ii.x,l.y*r->Ii.y,l.z*r->Ii.z));}
S(void) impAt(Body*b,const Rb*r,V3 j,V3 at){b->v=add(b->v,mul(j,r->im));b->w=add(b->w,invI(r,cross(sub(at,r->com),j)));}
// stops a hull point that moves into something, with friction
static void bump(Body*b,const Rb*r,V3 at,V3 n,float depth,float fr){V3 rc=sub(at,r->com),pv=add(b->v,cross(b->w,rc));float vn=dot(pv,n);b->p=add(b->p,mul(n,mx(depth-.02f,0)*.35f));if(vn>=0)return;
  float k=r->im+dot(cross(invI(r,cross(rc,n)),rc),n),j=-vn*1.12f/k;V3 t=sub(pv,mul(n,vn));float tl=len(t);V3 J=mul(n,j);if(tl>.01f){t=mul(t,1/tl);float kt=r->im+dot(cross(invI(r,cross(rc,t)),rc),t);J=sub(J,mul(t,mn(fr*j,tl/kt)));}impAt(b,r,J,at);}
static void drive(Body*b,In in){const VT*d=&VD[b->type];const float h=DT/SUB,g=GR;V3 p=b->p,vel=b->v,w=b->w;Q4 q=b->q;int big=d->mass>3000;
  float a2=d->half[0]*d->half[0],b2=d->half[1]*d->half[1],c2=d->half[2]*d->half[2],I0=d->mass/3*1.15f;Rb R={.com=add(p,qrot(q,V(0,d->com,0))),.im=1/d->mass,.q=q,.qi=qinv(q)};R.Ii=V(1/(I0*(b2*1.6f+c2)),1/(I0*(a2+c2)),1/(I0*(a2*1.25f+b2*1.6f)));
  V3 fwd=qrot(q,V(0,0,-1)),right=qrot(q,V(1,0,0)),up=qrot(q,V(0,1,0));float vf=dot(vel,fwd),vr=dot(vel,right),spd=len(vel);
  int N=d->na*2,wet=p.y-.2f<0,deep=p.y<-.7f,kf=!!(in.k&K_F),kb=!!(in.k&K_B),st=!!(in.k&K_L)-!!(in.k&K_R),hb=!!(in.k&K_JUMP);float om=2*PI*1.75f*d->hz,k=d->mass*om*om/N,c=2*.62f*om*d->mass/N;
  float thr=kf-kb,brake=0;if(thr<0&&vf>1.5f){brake=-thr;thr=0;}else if(thr>0&&vf<-1.5f){brake=thr;thr=0;}
  int sh=in.k&K_BOOST&&b->boost>.02f,jet=sh&&!b->ground&&b->air>.15f&&!deep,bo=jet||(sh&&thr>0&&!deep);if(hb&&b->ground)thr=0;
  b->v.y-=g*h;if(jet&&vel.x*vel.x+vel.z*vel.z<42*42)b->v=add(b->v,mul(fwd,(big?9:13)*h));
  b->boost=cl(b->boost+(bo?-h/2.6f:h/11+(b->air>.4f?h/3:0)),0,1);float top=d->top*(bo?1.25f:1);
  float F=mn(d->force,d->power/mx(1,fab(vf)))*(bo?1.6f:1)*thr;
  if(thr>0)F*=cl((top-vf)/(top*.12f),0,1)*(1+cl(fwd.y*2.6f-.35f,0,1)*cl(1.6f-vf/9,0,1)*(big?.9f:.2f));else if(thr<0)F*=.55f*cl((9+vf)/3,0,1)*(1+cl(-fwd.y*4,0,1)*(big?1:.3f))*(big?1+cl(1+vf/6,0,1)*1.1f:1);if(deep)F*=.12f;
  float mu0=1.9f*d->grip,L=d->ax[d->na-1]-d->ax[0],muS=mu0*d->surf[surf(p.x,p.z)],lim=mn(d->steer*DEG,matan(L*muS*g/mx(25,vf*vf))+8*DEG*.7f);
  b->steer=appr(b->steer,st,(!st||sgn(st)!=sgn(b->steer)?9:big?4:7)*h);float beta=spd>4&&vf>1?matan2(-vr,vf):0,sl=mx(0,fab(beta)-6*DEG)*sgn(beta),del=cl(b->steer*lim+sl*.5f,-38*DEG,38*DEG);if(vf<-1)del=b->steer*d->steer*DEG*.8f;
  int slid=b->grip<.9f;b->grip=hb?appr(b->grip,.4f,h*7):appr(b->grip,1,h*2.6f);
  struct{V3 cp,pv,n;float F,len,z,drv,steer;int ai,sf;}C[6];int nc=0;V3 nA=V(0,0,0);float mt=d->rest+d->r;
  for(int ai=0;ai<d->na;ai++)for(int s=-1;s<2;s+=2){V3 hp=add(p,qrot(q,V(s*d->track,d->hub,d->ax[ai]))),n;if(up.y<=.15f)continue;float t0=hp.y-ground(hp.x,hp.z,&n),t=t0*n.y/dot(up,n);if(t>=mt||t<=-1.2f)continue;t=mx(t,0);
    V3 cp=sub(hp,mul(up,t)),pv=add(vel,cross(w,sub(cp,R.com)));float comp=d->rest-(t-d->r),Fn=k*comp-c*dot(pv,n);if(comp>d->rest*.7f)Fn+=k*3*(comp-d->rest*.7f)+mx(0,-dot(pv,n))*c*1.5f;
    C[nc].cp=cp;C[nc].pv=pv;C[nc].n=n;C[nc].F=cl(Fn,0,d->mass*g*14/N);C[nc].len=t-d->r;C[nc].z=d->ax[ai];C[nc].ai=ai;C[nc].drv=d->drv[ai]/2;C[nc].sf=surf(hp.x,hp.z);C[nc].steer=del*(!ai?1:d->na==3&&ai==2?-.4f*cl(1.6f-fab(vf)/11,0,1):0);nA=add(nA,n);nc++;}
  b->ground=nc;for(int i=0;i+1<nc;i++)if(C[i].ai==C[i+1].ai){float t=(C[i+1].len-C[i].len)*k*.55f,A=mx(C[i].F+t,0)-C[i].F;C[i].F+=A;C[i+1].F=mx(0,C[i+1].F-A);}
  for(int i=0;i<nc;i++){V3 n=C[i].n,cp=C[i].cp,pv=C[i].pv;float Fn=C[i].F;impAt(b,&R,mul(n,Fn*h),cp);V3 f0=qrot(q,V(-msin(C[i].steer),0,-mcos(C[i].steer))),f=norm(sub(f0,mul(n,dot(f0,n)))),s=cross(f,n);
    float vl=dot(pv,f),vs=dot(pv,s),mu=mu0*d->surf[C[i].sf]*(cp.y<0?.75f:1),u=matan2(fab(vs),mx(fab(vl),2.5f))/(8*DEG*(C[i].sf?1.5f:1)),cu=u<1?u*(2-u):.92f+.08f*mexp(-(u-1)*.9f),rear=C[i].z>0?(d->na==3?(C[i].ai==1?lerp(1,b->grip,.5f):b->grip)*1.12f:b->grip):1;
    float Fs=mn(mu*cu*rear*Fn,d->mass/N*fab(vs)/h*.45f)*-sgn(vs),stop=d->mass/N*fab(vl)/h*.45f,Fl=F*C[i].drv;if(brake)Fl-=mn(mu*Fn*.95f*brake,stop)*sgn(vl);if(hb)Fl-=mn(mu*Fn*(!C[i].ai?.3f:.85f),stop)*sgn(vl);
    if(!thr&&!brake&&!hb)Fl-=mn(d->mass/N*(fab(vf)<2.5f?9:.55f),stop)*sgn(vl);Fl-=mn(d->mass/N*(d->drag[C[i].sf]*mx(0,fab(vl)-6)),stop)*sgn(vl);
    float cap=mu*Fn*1.05f,tot=sq(Fs*Fs+Fl*Fl*.64f);if(tot>cap){float lat=mn(fab(Fs),cap*.93f),r=sq(mx(cap*cap-lat*lat,0))/.8f;Fs=sgn(Fs)*lat;Fl=cl(Fl,-r,r);}
    impAt(b,&R,mul(add(mul(f,Fl),mul(s,Fs)),h),add(cp,mul(up,big?.75f:.22f)));}
  float m=d->mass,Iy=m/3*(a2+c2)*1.15f,Ix=m/3*(b2+c2)*1.15f,Iz=m/3*(a2*1.25f+b2*1.6f)*1.15f,wy=dot(w,up),wx=dot(w,right),wz=dot(w,fwd);V3 T=V(0,0,0);
#define TQ(ax,t) T=add(T,mul(ax,(t)*h))
  if(nc){V3 n=norm(nA);b->air=0;b->v=add(b->v,mul(n,-g*.00022f*spd*spd*h*nc/N));if(slid&&fab(beta)>10*DEG&&thr>0&&spd>6)b->v=add(b->v,mul(vel,fab(F)*.32f*cl((top*.8f-spd)/6,0,1)*h/m/spd));
    if(fab(beta)>(hb?62:46)*DEG&&spd>5&&sgn(wy)==-sgn(beta))TQ(up,-wy*Iy*5);
    if(fab(vf)>2){float wm=.92f*muS*g/fab(vf),wW=cl(vf*mtan(b->steer*lim)/L,-wm,wm),kk=hb?.25f:slid?.5f:1;TQ(up,Iy*((wW-wy)*7*kk+(vf>3?beta*(hb?0:slid?6:16):0)));}
    TQ(up,-wy*Iy*(fab(b->steer)<.1f&&fab(beta)<8*DEG?2.2f:.5f));}
  else{b->air+=h;float iy=st*cl((b->air-.2f)/.2f,0,1),ip=cl(kb-kf,-1,1),A=big?9:15;if(hb){float kk=1-mexp(-1.7f*h);b->v.x-=vel.x*kk;b->v.z-=vel.z*kk;}
    TQ(right,Ix*(ip*A-wx*(ip?2.6f:3)));TQ(up,Iy*(iy*9-wy*(iy?2.2f:2.4f)));TQ(fwd,-wz*Iz*3);V3 lev=cross(up,V(0,1,0));if(up.y>-.3f){if(!ip)TQ(right,dot(lev,right)*Ix*9);TQ(fwd,dot(lev,fwd)*Iz*9);}}
  b->w=add(b->w,invI(&R,T));b->v=add(b->v,mul(vel,-(.0009f*spd+(wet?.35f:0)+(deep?2.2f:0))*h));if(deep)b->v.y+=g*.55f*h;
  // the hull: eight corners against the ground, three balls along it against what stands about
  float hx=d->half[0],hy=d->half[1],hz=d->half[2];float gy=hfast(p.x,p.z);if(p.y-gy<hz+3)for(int i=0;i<8;i++){V3 at=add(p,qrot(q,V(i&1?hx:-hx,.1f+(i&2?hy:-hy),i&4?hz:-hz))),n;float e=hfast(at.x,at.z)-at.y;if(e>-.3f){e=ground(at.x,at.z,&n)-at.y;if(e>0)bump(b,&R,at,n,e*n.y,.32f);}}
  for(int i=map.sg[ifl((wr(p.x)+HALF)/7.5f)%SGN*SGN+ifl((wr(p.z)+HALF)/7.5f)%SGN];i>=0;i=map.sn[i*2+1]){const float*o=map.st+map.sn[i*2]*7;float X=wr(p.x-o[0]),Z=wr(p.z-o[2]),r=mx(o[4],o[6])+hz+hx;if(X*X+Z*Z>r*r||p.y>o[1]+o[5]+1||p.y<o[1]-2)continue;
    for(int s=-1;s<2;s++){V3 at=add(p,qrot(q,V(0,.1f,s*(hz-hx)))),n;X=wr(at.x-o[0]);Z=wr(at.z-o[2]);float D,cx=0,cz=0;if(o[6]>0){float c=mcos(o[3]),S_=msin(o[3]),A=X*c-Z*S_,B=X*S_+Z*c,ca=cl(A,-o[4],o[4]),cb=cl(B,-o[6],o[6]);cx=ca*c+cb*S_;cz=-ca*S_+cb*c;D=0;}else D=o[4];
      float ex=X-cx,ez=Z-cz,l=sq(ex*ex+ez*ez);if(l-D<hx&&l>.001f){n=V(ex/l,0,ez/l);bump(b,&R,sub(at,mul(n,hx)),n,hx-(l-D),.3f);}}}
  float wl=len(b->w);if(wl>12)b->w=mul(b->w,12/wl);
  // turn about the centre of mass
  V3 com=add(add(b->p,qrot(q,V(0,d->com,0))),mul(b->v,h));b->q=qturn(q,b->w,h);b->p=sub(com,qrot(b->q,V(0,d->com,0)));
  if(!(b->p.y>-60&&b->p.y<900)){b->p=V(p.x,hfast(p.x,p.z)+2,p.z);b->v=b->w=V(0,0,0);b->q=qyaw(0);}}
void veh_step(Body*b,In in,u32 n){(void)n;for(int i=0;i<SUB;i++)drive(b,in);b->p.x=wr(b->p.x);b->p.z=wr(b->p.z);}
// ---- units
typedef struct{float hp,foe,spd,r,h,dmg,every,reach,aggro,siege,see,hit;u8 xp,air,hitsAir;}UT_;
static const UT_ UT[NTYPE]={{94,1.7,7.2,.6,1.9,6.6,.8,8,15,40,38,32,22,0,1},{620,1.3,4.6,1.3,3.4,45,1.4,1.4,11,240,24,1.6,75,0,0},{136,1.3,10,.9,1,14.5,.9,13,20,50,40,30,35,1,1},{300,1.2,13,.95,1.4,26,.8,1.2,30,170,45,1.4,45,0,0},{2200,1,0,2.6,5.5,7,.75,13,18,1,18,13,250,0,1}};
S(int) gc(float x){int i=ifl((x+HALF)/GC);return i<0?0:i>=GN?GN-1:i;}
static void ev(Match*m,u8 t,u8 a,u8 b,u16 v){m->ev[m->nev++&255]=(Ev){t,a,b,0,v};}
static int spawn(Match*m,int type,int o,float x,float z){if(m->nfree<=0)return -1;int i=m->fr[--m->nfree];Unit*e=&m->u[i];u8 g=e->gen+1;zero(e,sizeof*e);e->gen=g;e->used=1;e->type=type;e->o=o;e->x=wr(x);e->z=wr(z);e->hp=UT[type].hp;e->sln=m->n;e->look=rnd(m)*.3f;e->y=hfast(e->x,e->z)+(UT[type].air?11:0);m->nu++;return i;}
static void gain(Match*m,int p,int xp){Player*q=&m->p[p];q->xp+=xp;while(q->lvl<30&&q->xp>=(u32)(65+50*q->lvl)){q->xp-=65+50*q->lvl;q->lvl++;ev(m,E_LEVEL,p,0,q->lvl);}}
static void drop(Match*m,int i){Unit*e=&m->u[i];if(!e->used)return;e->used=0;m->nu--;m->fr[m->nfree++]=i;}
static void coreHit(Match*m,int i,float d,int by){Core*c=&m->c[i];if(!c->alive)return;c->hp-=d;if(c->hp<=0){c->alive=0;c->by=by;ev(m,E_BASE,by,i,0);for(int j=0;j<MAXU;j++)if(m->u[j].used&&m->u[j].o==i)drop(m,j);int n=0,l=0;for(int j=0;j<NP;j++)if(m->c[j].alive)n++,l=j;if(n==1&&!m->phase){m->phase=1;m->winner=l;ev(m,E_END,l,0,0);}}}
static void hurtU(Match*m,int i,float d,int by){Unit*e=&m->u[i];if(!e->used)return;e->hp-=d;if(e->hp<=0){if(by<NP)gain(m,by,UT[e->type].xp);drop(m,i);}}
static void hurtV(Match*m,int i,float d,int by){Veh*v=&m->v[i];if(v->dead>0||v->safe>m->t)return;v->hp-=d;if(v->hp<=0){v->dead=7;if(by<NP){m->p[by].kills++;gain(m,by,90+25*m->p[i].lvl);}ev(m,E_KILL,by,i,0);}}
S(float) ux(Match*m,Unit*e){return e->x+e->vx*DT*(m->n-e->sln);}
S(float) uz(Match*m,Unit*e){return e->z+e->vz*DT*(m->n-e->sln);}
static int spot(Match*m,int k,int i,int gen,V3*p,float*r){if(k==T_UNIT){Unit*o=&m->u[i];if(!o->used||o->gen!=(u8)gen)return 0;*p=V(ux(m,o),o->y+(UT[o->type].air?0:1),uz(m,o));*r=UT[o->type].r;return 1;}
  if(k==T_VEH){Veh*v=&m->v[i];if(v->dead>0||v->safe>m->t)return 0;*p=v->b.p;*r=VD[v->b.type].half[2]*.7f;return 1;}if(k==T_CORE){*p=V(m->c[i].x,m->c[i].y+2.5f,m->c[i].z);*r=2;return m->c[i].alive;}return 0;}
static int open_(V3 a,V3 b){float dx=wr(b.x-a.x),dz=wr(b.z-a.z),dy=b.y-a.y;int n=(int)(sq(dx*dx+dz*dz)/2.5f)+1;for(int i=1;i<n;i++){float t=(float)i/n;if(hfast(a.x+dx*t,a.z+dz*t)>a.y+dy*t+.05f)return 0;}return 1;}
static void grid(Match*m){for(int i=0;i<GN*GN;i++)m->g[i]=-1;for(int i=MAXU-1;i>=0;i--)if(m->u[i].used){int k=gc(m->u[i].x)*GN+gc(m->u[i].z);m->nx[i]=m->g[k];m->g[k]=i;}}
#define NEARU(X,Z,R,q) for(int _a=ifl(((X)-(R)+HALF)/GC)+GN,_b=ifl(((X)+(R)+HALF)/GC)+GN,_c=ifl(((Z)-(R)+HALF)/GC)+GN,_d=ifl(((Z)+(R)+HALF)/GC)+GN,_i=_a;_i<=_b;_i++)for(int _j=_c;_j<=_d;_j++)for(int q=m->g[_i%GN*GN+_j%GN];q>=0;q=m->nx[q])
static void unitThink(Match*m,int i,int lazy){Unit*e=&m->u[i];const UT_*E=&UT[e->type];float dt=DT*mn(m->n-e->sln,8);e->sln=m->n;if(dt<=0)return;
  e->x=wr(e->x+e->vx*dt);e->z=wr(e->z+e->vz*dt);e->look-=dt;
  if(e->look<=0){e->look=.3f;float b=1e9f,R=mx(E->aggro,E->see);e->tk=T_NO;int base=!e->home&&dxz(e->x,e->z,m->c[e->to].x,m->c[e->to].z)<E->aggro+8;
    NEARU(e->x,e->z,E->aggro+3,q){Unit*o=&m->u[q];if(o->o==e->o||(UT[o->type].air&&!E->hitsAir))continue;float x=wr(o->x-e->x),z=wr(o->z-e->z),r=E->aggro+UT[o->type].r,D=x*x+z*z;if(D>r*r)continue;D=sq(D)-UT[o->type].r+100;if(D<b){b=D;e->tk=T_UNIT;e->ti=q;e->tgen=o->gen;}}
    for(int k=0;k<NP;k++){Veh*v=&m->v[k];if(k==e->o||v->dead>0||v->safe>m->t||v->b.p.y>e->y+55)continue;float D=dxz(v->b.p.x,v->b.p.z,e->x,e->z)-VD[v->b.type].half[2]*.8f;int help=m->t<e->helpT&&k==e->helpO;if(D>(base&&!help?E->hit:R))continue;D+=help?0:300;if(D<b){b=D;e->tk=T_VEH;e->ti=k;}}
    if(!e->home&&m->c[e->to].alive){float D=dxz(m->c[e->to].x,m->c[e->to].z,e->x,e->z)-2;if(D<E->aggro&&D+500<b){e->tk=T_CORE;e->ti=e->to;}}
    if(e->home&&e->tk&&dxz(e->x,e->z,e->hx,e->hz)>75){e->tk=T_NO;e->look=1.5f;}}
  V3 T;float tr=0,tx,tz;int stop=0,has=e->tk&&spot(m,e->tk,e->ti,e->tgen,&T,&tr);e->held=0;
  if(has){tx=T.x;tz=T.z;float D=dxz(tx,tz,e->x,e->z)-tr-E->r,re=e->tk==T_VEH?E->hit:E->reach;
    if(e->tk==T_CORE&&D<2){coreHit(m,e->ti,E->siege,e->o);drop(m,i);return;}
    e->held=e->tk!=T_CORE&&D<re;if(e->held&&re>5){if((e->losT-=dt)<=0){e->losT=.2f;e->los=open_(V(e->x,e->y+(E->air?0:mx(1.2f,E->h*.7f)),e->z),T);}e->held=e->los;}
    if(e->held){stop=1;if((e->atk-=dt)<=0){e->atk=E->every;float mi=m->t/60,d=E->dmg*(e->o==NEU&&E->spd>0?mi<6?.5f+.35f*cl((mi-1.5f)/4.5f,0,1):.85f+.03f*mn(mi-6,10):1);
      if(e->tk==T_UNIT)hurtU(m,e->ti,d*2,e->o);else if(!(re>5&&rnd(m)<cl(len(m->v[e->ti].b.v)*.018f,0,.55f)))hurtV(m,e->ti,d*E->foe,e->o);}}}
  else if(!E->spd){tx=e->x;tz=e->z;}
  else if(e->home){tx=e->hx;tz=e->hz;if(dxz(tx,tz,e->x,e->z)<2){stop=1;e->vx*=.5f;e->vz*=.5f;if(e->vx*e->vx+e->vz*e->vz<.1f){e->vx=e->vz=0;return;}}}
  else{if(!m->c[e->to].alive){int f=e->to,b=-1;float bd=1e9f;for(int k=0;k<NP;k++)if(k!=e->o&&m->c[k].alive){float D=dxz(m->c[k].x,m->c[k].z,m->c[f].x,m->c[f].z);if(D<bd){bd=D;b=k;}}if(b>=0){e->from=f;e->to=b;e->wp=0;}else stop=1;}
    const i32*L=map.lane[e->from*NP+e->to];if(e->wp>=L[1]-1){tx=m->c[e->to].x;tz=m->c[e->to].z;}else{const float*w=map.road+(L[0]+e->wp)*2;float X=wr(w[2]-w[0]),Z=wr(w[3]-w[1]),l=sq(X*X+Z*Z)+.001f;tx=w[0]-Z/l*e->off;tz=w[1]+X/l*e->off;if(dxz(tx,tz,e->x,e->z)<6)e->wp++;}}
  float dx=wr(tx-e->x),dz=wr(tz-e->z),l=sq(dx*dx+dz*dz)+.001f,sp=stop?0:E->spd*(has&&e->tk==T_VEH?1.45f:1),sx=0,sz=0;
  if(!lazy){NEARU(e->x,e->z,3.2f,q){Unit*o=&m->u[q];if(q==i||UT[o->type].air!=E->air)continue;float ax=wr(e->x-o->x),az=wr(e->z-o->z),r=E->r+UT[o->type].r+.2f,D=ax*ax+az*az;if(D<r*r&&D>1e-6f){D=sq(D);D=(r-D)/D*.6f;sx+=ax*D;sz+=az*D;}}
    if(!E->air)for(int k=0;k<NP;k++){Veh*v=&m->v[k];float X=wr(e->x-v->b.p.x),Z=wr(e->z-v->b.p.z);if(v->dead>0||X*X+Z*Z>36||fab(v->b.p.y-e->y)>3)continue;V3 f=qrot(v->b.q,V(0,0,-1)),r=qrot(v->b.q,V(1,0,0));float A=X*f.x+Z*f.z,B=X*r.x+Z*r.z,ha=VD[v->b.type].half[2]+E->r,hb=VD[v->b.type].half[0]+E->r;
      if(fab(A)<ha&&fab(B)<hb){float s=(hb-fab(B))*(B<0?-1:1),vv=len(v->b.v);if(vv>6&&k!=e->o){hurtU(m,i,vv*(v->b.type?26:9),k);if(!e->used)return;v->b.v=mul(v->b.v,1-mn(.12f,E->hp/4000));}e->x=wr(e->x+r.x*s*.6f);e->z=wr(e->z+r.z*s*.6f);}}}
  if(!E->spd){e->vx=e->vz=0;return;}
  float kk=mn(1,dt*7);e->vx=lerp(e->vx,dx/l*sp+cl(sx*6,-4,4),kk);e->vz=lerp(e->vz,dz/l*sp+cl(sz*6,-4,4),kk);float y=hfast(e->x,e->z);e->y=E->air?lerp(e->y,mx(y,0)+11,mn(1,dt*2)):mx(y,-1);
  e->yaw=stop?matan2(-dx,-dz):e->vx*e->vx+e->vz*e->vz>.16f?matan2(-e->vx,-e->vz):e->yaw;}
// ---- guns. A shot is checked against where the others were on the shooter's screen, at most 12 steps back
static void shoot(Match*m,int p,int lag){Veh*v=&m->v[p];float cp=mcos(v->ap);V3 d=V(-msin(v->ay)*cp,msin(v->ap),-mcos(v->ay)*cp),o=add(v->b.p,V(0,1.1f,0));float best=170,back=mn(lag,12)*DT;int hk=0,hi=0;
  for(float t=2;t<best;t+=t<40?1.5f:2.5f)if(hfast(o.x+d.x*t,o.z+d.z*t)>o.y+d.y*t){best=t;break;}
  // the squares the line goes through and those beside them
  float dl=sq(d.x*d.x+d.z*d.z)+1e-6f;int la=-1,lb=-1;for(float t=0;t<best+GC;t+=GC*.7f/dl){int a=ifl((o.x+d.x*t+HALF)/GC)+GN,b=ifl((o.z+d.z*t+HALF)/GC)+GN;if(a==la&&b==lb)continue;for(int i=a-1;i<=a+1;i++)for(int j=b-1;j<=b+1;j++){if(la>=0&&i>=la-1&&i<=la+1&&j>=lb-1&&j<=lb+1)continue;
      for(int q=m->g[(i+GN)%GN*GN+(j+GN)%GN];q>=0;q=m->nx[q]){Unit*e=&m->u[q];if(e->o==p||!e->used)continue;const UT_*E=&UT[e->type];float s=DT*(m->n-e->sln)-back,X=wr(e->x+e->vx*s-o.x),Z=wr(e->z+e->vz*s-o.z),tt=(X*d.x+Z*d.z)/(dl*dl);if(tt<0||tt>best)continue;float cx=d.x*tt-X,cz=d.z*tt-Z,y=o.y+d.y*tt-e->y,r=E->r+.15f;if(cx*cx+cz*cz<r*r&&y>-(E->air?1.f:.2f)&&y<E->h){best=tt;hk=T_UNIT;hi=q;}}}la=a;lb=b;}
  for(int k=0;k<NP;k++)if(k!=p&&m->v[k].dead<=0){V3 c=m->v[k].hp3[(m->n-(int)mn(lag,12))&15],r=V(wr(c.x-o.x),c.y+.3f-o.y,wr(c.z-o.z));float t=dot(r,d),R=VD[m->v[k].b.type].half[2]*.75f;if(t<0||t>best)continue;if(dot(r,r)-t*t<R*R){best=t;hk=T_VEH;hi=k;}}
  float dm=11.5f*(1+.06f*m->p[p].lvl);if(hk==T_UNIT)hurtU(m,hi,dm*2,p);
  if(hk==T_VEH){hurtV(m,hi,dm,p);NEARU(m->v[hi].b.p.x,m->v[hi].b.p.z,60,q)if(m->u[q].o==hi){m->u[q].helpT=m->t+4;m->u[q].helpO=p;}}}
static void respawn(Match*m,int p){Veh*v=&m->v[p];Core*c=&m->c[p];float a=rnd(m)*2*PI,x=wr(c->x+mcos(a)*14),z=wr(c->z+msin(a)*14);u8 ty=v->b.type;zero(&v->b,sizeof v->b);v->b.type=ty;v->b.p=V(x,hfast(x,z)+1.6f,z);v->b.q=qyaw(a);v->b.boost=v->b.grip=1;v->hp=VD[ty].hp*(1+.04f*m->p[p].lvl);v->dead=0;v->safe=m->t+3;v->bk=0;v->bfrom=p;v->tk=0;
  int b=-1;float bd=1e9f;for(int k=0;k<NP;k++)if(k!=p&&m->c[k].alive){float D=dxz(m->c[k].x,m->c[k].z,c->x,c->z)*(.6f+rnd(m));if(D<bd){bd=D;b=k;}}v->bto=b<0?p:b;for(int i=0;i<16;i++)v->hp3[i]=v->b.p;}
static In bot(Match*m,int p){Veh*v=&m->v[p];In r={0};if(v->dead>0)return r;V3 P=v->b.p;if((v->look-=DT)<=0){v->look=.35f;float b=1e9f;v->tk=0;V3 o=add(P,V(0,1.1f,0)),T;float rr;
    for(int k=0;k<NP;k++)if(k!=p&&m->v[k].dead<=0){float D=dxz(m->v[k].b.p.x,m->v[k].b.p.z,P.x,P.z)-20;if(D<70&&D<b){b=D;v->tk=T_VEH;v->ti=k;}}
    NEARU(P.x,P.z,48,q)if(m->u[q].o!=p){float x=wr(m->u[q].x-P.x),z=wr(m->u[q].z-P.z),D=sq(x*x+z*z);if(D<48&&D<b){b=D;v->tk=T_UNIT;v->ti=q;v->tgen=m->u[q].gen;}}
    if(v->tk&&(!spot(m,v->tk,v->ti,v->tgen,&T,&rr)||!open_(o,T)))v->tk=0;}
  V3 T;float rr;if(v->tk&&spot(m,v->tk,v->ti,v->tgen,&T,&rr)){float X=wr(T.x-P.x),Z=wr(T.z-P.z),Y=T.y-P.y-1.1f;r.yaw=(u16)(i32)(matan2(-X,-Z)/(2*PI)*65536);r.pit=(i16)(matan(Y/(sq(X*X+Z*Z)+.1f))/PI*65535);r.k|=K_FIRE;}
  const i32*L=map.lane[v->bfrom*NP+v->bto];if(v->bfrom==v->bto)return r;while(v->bk<L[1]-1&&dxz(map.road[(L[0]+v->bk)*2],map.road[(L[0]+v->bk)*2+1],P.x,P.z)<9+len(v->b.v)*.4f)v->bk++;
  if(v->bk>=L[1]-1){int f=v->bto,b=-1;float bd=1e9f;for(int k=0;k<NP;k++)if(k!=f&&(m->c[k].alive||rnd(m)<.1f)){float D=dxz(m->c[k].x,m->c[k].z,P.x,P.z)*(.4f+rnd(m));if(D<bd){bd=D;b=k;}}v->bfrom=f;v->bto=b;v->bk=0;return r;}
  const float*w=map.road+(L[0]+v->bk)*2;V3 f=qrot(v->b.q,V(0,0,-1));float e=ang(matan2(-wr(w[0]-P.x),-wr(w[1]-P.z))-matan2(-f.x,-f.z)),vf=dot(v->b.v,f),want=fab(e)>.8f?8:fab(e)>.35f?13:fab(e)>.15f?22:v->tk?18:34,s=e-v->b.w.y*.13f;
  if(v->rev>0){v->rev-=DT;r.k|=K_B|(s>0?K_R:K_L);return r;}if(vf<want)r.k|=K_F;else if(vf>want+5)r.k|=K_B;if(s>.05f)r.k|=K_L;if(s<-.05f)r.k|=K_R;v->stuck=len(v->b.v)<1?v->stuck+DT:mx(0,v->stuck-DT);if(v->stuck>2){v->stuck=0;v->rev=1.4f;if(rnd(m)<.4f){V3 q=V(w[0],hfast(w[0],w[1])+1.6f,w[1]);v->b.p=q;v->b.q=qyaw(matan2(-wr(w[2]-w[0]),-wr(w[3]-w[1])));v->b.v=v->b.w=V(0,0,0);}}
  return r;}
void m_input(Match*m,int p,u32 step,In in){Player*q=&m->p[p];if(step<=q->last||step>q->last+64)return;q->q[step&15]=in;q->qs[step&15]=step;}
// one input a step. None there: the last one again. Too many waiting: one is skipped
static In take(Match*m,int p){Player*q=&m->p[p];int have=0;u32 hi=q->last;for(int i=0;i<16;i++)if(q->qs[i]>q->last){have++;if(q->qs[i]>hi)hi=q->qs[i];}q->ready=have;if(have&&(q->last==0||have>8))q->last=hi-3;u32 n=q->last+1;if(q->qs[n&15]==n){q->in=q->q[n&15];q->last=n;q->miss=0;}else if(have){q->last=n;q->miss++;}else q->miss++;return q->in;}
static const struct{u8 n,t;}TR[4]={{4,30},{1,50},{3,36},{1,40}};
void m_init(Match*m,u32 seed){zero(m,sizeof*m);m->rs=seed*7919+1;m->n=1;for(int i=MAXU-1;i>=0;i--)m->fr[m->nfree++]=i;for(int i=0;i<NP;i++){Core*c=&m->c[i];c->x=map.core[i].x;c->y=map.core[i].y;c->z=map.core[i].z;c->hp=12000;c->alive=1;m->p[i].lvl=1;m->v[i].bot=1;m->v[i].b.type=(i+seed)%3==0;for(int k=0;k<4;k++)m->p[i].tt[k]=TR[k].t*rnd(m)*.5f;respawn(m,i);}for(int i=0;i<map.npk&&i<256;i++)m->pk[i]=2+rnd(m)*3;grid(m);}
static void economy(Match*m){int cnt[NP+1]={0},al=0;for(int i=0;i<MAXU;i++)if(m->u[i].used)cnt[m->u[i].o]++;for(int p=0;p<NP;p++)al+=m->c[p].alive;float cap=cl(290.f/mx(al,1),24,48);
  for(int p=0;p<NP;p++)if(m->c[p].alive)for(int k=0;k<4;k++){int r=mn(5,1+(int)(m->t/120));if((m->p[p].tt[k]-=.25f)>0)continue;m->p[p].tt[k]=TR[k].t*(r<3?1:.6f);for(int d=0;d<NP;d++){if(d==p||!m->c[d].alive)continue;float D=dxz(m->c[d].x,m->c[d].z,m->c[p].x,m->c[p].z);if(D>420)continue;for(int i=0;i<TR[k].n+(r>>1);i++){if(cnt[p]>=cap)break;const i32*L=map.lane[p*NP+d];const float*w=map.road+(L[0]+1)*2;int u=spawn(m,k,p,w[0]+rnd(m)*6-3,w[1]+rnd(m)*6-3);if(u<0)break;Unit*e=&m->u[u];e->to=d;e->from=p;e->wp=1;e->off=(i%4-1.5f)*1.5f;cnt[p]++;}}}
  // packs that belong to nobody
  for(int i=0;i<map.npk&&i<256;i++)if((m->pk[i]-=.25f)<=0){m->pk[i]=60;int here=0;const float*q=map.pk+i*2;NEARU(q[0],q[1],12,j)if(m->u[j].home)here++;if(here)continue;int n=2+(m->t>240);for(int j=0;j<n;j++){int u=spawn(m,j==2?BRUTE:i%5==0?FLYER:i%3==0?HUNTER:RUNNER,NEU,q[0]+mcos(j*2.4f)*(2+j),q[1]+msin(j*2.4f)*(2+j));if(u<0)break;Unit*e=&m->u[u];e->home=1;e->hx=e->x;e->hz=e->z;}}}
void m_step(Match*m){m->n++;m->t+=DT;if(m->n%15==0&&!m->phase)economy(m);if(m->n%4==0)grid(m);
  for(int p=0;p<NP;p++){Veh*v=&m->v[p];if(v->dead>0){v->fire=0;if((v->dead-=DT)<=0){if(m->c[p].alive)respawn(m,p);else v->dead=1;}if(m->p[p].human)take(m,p);continue;}In in=m->p[p].human?take(m,p):bot(m,p);veh_step(&v->b,in,m->n);
    if(v->b.p.y<-1.5f)hurtV(m,p,DT*60,NEU);v->hp=mn(v->hp+DT*4,VD[v->b.type].hp*(1+.04f*m->p[p].lvl));v->hp3[m->n&15]=v->b.p;v->yaw=in.yaw;v->pit=in.pit;v->ay=in.yaw/65536.f*2*PI;v->ap=in.pit/65535.f*PI;v->fire=!!(in.k&K_FIRE);v->cool-=DT;if(v->fire&&v->cool<=0&&v->safe<=m->t){v->cool=1/5.6f;shoot(m,p,m->p[p].human?in.lag:0);}}
  // vehicles against each other: balls along the hulls
  for(int a=0;a<NP;a++)for(int b=a+1;b<NP;b++){Veh*A=&m->v[a],*B=&m->v[b];if(A->dead>0||B->dead>0)continue;V3 r=V(wr(B->b.p.x-A->b.p.x),B->b.p.y-A->b.p.y,wr(B->b.p.z-A->b.p.z));if(dot(r,r)>64)continue;const VT*x=&VD[A->b.type],*y=&VD[B->b.type];
    for(int i=-1;i<2;i++)for(int j=-1;j<2;j++){V3 d=sub(add(r,qrot(B->b.q,V(0,.1f,j*(y->half[2]-y->half[0])))),qrot(A->b.q,V(0,.1f,i*(x->half[2]-x->half[0]))));float l=len(d),R=x->half[0]+y->half[0];if(l>=R||l<.01f)continue;V3 n=mul(d,1/l);float vn=dot(sub(B->b.v,A->b.v),n),ia=1/x->mass,ib=1/y->mass,s=ia+ib,o=(R-l)*.3f/s;A->b.p=sub(A->b.p,mul(n,o*ia));B->b.p=add(B->b.p,mul(n,o*ib));if(vn<0){float J=-1.2f*vn/s;A->b.v=sub(A->b.v,mul(n,J*ia));B->b.v=add(B->b.v,mul(n,J*ib));if(vn<-7){hurtV(m,b,-vn*x->mass/(x->mass+y->mass)*6,a);hurtV(m,a,-vn*y->mass/(x->mass+y->mass)*6,b);}}}}
  // each unit thinks 15 times a second, far from everyone half as often. Between two thoughts it goes straight on
  if(m->n%4==0){u8 NR[GN*GN];zero(NR,sizeof NR);for(int k=0;k<NP;k++)if(m->v[k].dead<=0){int i=gc(m->v[k].b.p.x),j=gc(m->v[k].b.p.z);for(int a=-4;a<=4;a++)for(int b=-4;b<=4;b++)NR[(i+a+GN)%GN*GN+(j+b+GN)%GN]=1;}
    for(int i=0;i<MAXU;i++)if(m->u[i].used){Unit*e=&m->u[i];int lazy=!NR[gc(e->x)*GN+gc(e->z)];if(lazy&&(m->n/4+i)&1)continue;unitThink(m,i,lazy);}}}
// ===== packets
typedef struct{u8*b;int n,cap;}BW;typedef struct{const u8*b;int n,cap,bad;}BR;
static void wb(BW*w,u32 v,int k){while(k){int o=w->n&7,t=8-o<k?8-o:k;if(!o)w->b[w->n>>3]=0;w->b[w->n>>3]|=(v&((1u<<t)-1))<<o;v>>=t;k-=t;w->n+=t;}}
static u32 rb(BR*r,int k){if(r->n+k>r->cap){r->bad=1;return 0;}u32 v=0;int g=0;while(g<k){int o=r->n&7,t=8-o<k-g?8-o:k-g;v|=(u32)((r->b[r->n>>3]>>o)&((1u<<t)-1))<<g;g+=t;r->n+=t;}return v;}
S(int) rnd_(float x){return ifl(x+.5f);}
static void wf(BW*w,float x,float a,float b,int k){wb(w,rnd_(cl((x-a)/(b-a),0,1)*((1u<<k)-1)),k);}
static float rf(BR*r,float a,float b,int k){return a+(b-a)*rb(r,k)/(float)((1u<<k)-1);}
static void wF(BW*w,float x){union{float f;u32 u;}c={x};wb(w,c.u,32);}
static float rF(BR*r){union{u32 u;float f;}c={rb(r,32)};return c.f;}
// a turn as its three smallest parts
static void wq(BW*w,Q4 q,int k){float a[4]={q.x,q.y,q.z,q.w};int m=0;for(int i=1;i<4;i++)if(fab(a[i])>fab(a[m]))m=i;wb(w,m,2);for(int i=0;i<4;i++)if(i!=m)wf(w,a[m]<0?-a[i]:a[i],-.70711f,.70711f,k);}
static Q4 rq(BR*r,int k){int m=rb(r,2);float a[4],s=0;for(int i=0;i<4;i++)if(i!=m){a[i]=rf(r,-.70711f,.70711f,k);s+=a[i]*a[i];}a[m]=sq(mx(0,1-s));return(Q4){a[0],a[1],a[2],a[3]};}
S(u16) qp(float x){return(u16)(i32)rnd_(wr(x)*(65536/SIZE));}
S(float) up_(u16 v){return(i16)v*(SIZE/65536);}
S(int) newer(u16 a,u16 b){return(i16)(a-b)>0;}
static void got(u16*in,u32*bits,u8*any,u16 s){if(!*any){*any=1;*in=s;*bits=0;return;}int d=(i16)(s-*in);if(d>0){*bits=d>31?0:*bits<<d|(d<=32?1u<<(d-1):0);*in=s;}else if(d<0&&d>=-32)*bits|=1u<<(-d-1);}
static void body(BW*w,Body*b){wF(w,b->p.x);wF(w,b->p.y);wF(w,b->p.z);wq(w,b->q,15);float*f=&b->v.x;for(int i=0;i<3;i++)wf(w,f[i],-64,64,16);f=&b->w.x;for(int i=0;i<3;i++)wf(w,f[i],-13,13,16);wf(w,b->steer,-1,1,9);wf(w,b->boost,0,1,9);wf(w,b->grip,.4f,1,8);wf(w,mn(b->air,8),0,8,10);wb(w,b->ground,3);wb(w,b->type,1);}
static void rbody(BR*r,Body*b){b->p.x=rF(r);b->p.y=rF(r);b->p.z=rF(r);b->q=rq(r,15);float*f=&b->v.x;for(int i=0;i<3;i++)f[i]=rf(r,-64,64,16);f=&b->w.x;for(int i=0;i<3;i++)f[i]=rf(r,-13,13,16);b->steer=rf(r,-1,1,9);b->boost=rf(r,0,1,9);b->grip=rf(r,.4f,1,8);b->air=rf(r,0,8,10);b->ground=rb(r,3);b->type=rb(r,1);}
#define UB 63
// what the page draws for a unit, from what it was last told
S(float) kx(Known*k,u32 n,int z){return up_(z?k->z:k->x)+(z?k->vz:k->vx)*.125f*DT*mn(n-k->at,30);}
int l_write(Match*m,Link*l,int p,u8*buf,int cap){BW w={buf,0,cap*8};Player*P=&m->p[p];Veh*me=&m->v[p];u16 seq=++l->out;Sent*s=&l->r[seq%RING];
  if(s->used&&!s->ack){for(int i=0;i<s->n;i++){Known*k=&l->k[s->s[i]];if(k->seq==s->seq)k->known=2;}l->lost++;}s->seq=seq;s->used=1;s->ack=0;s->n=0;
  wb(&w,seq,16);wb(&w,l->in,16);wb(&w,l->inBits,32);wb(&w,m->n,24);wb(&w,P->last,24);wb(&w,mn(P->ready,15),4);wb(&w,me->dead>0,1);wf(&w,me->hp,0,1500,11);if(me->dead<=0)body(&w,&me->b);
  l->core=(l->core+1)&7;wb(&w,l->core,3);wf(&w,m->c[l->core].alive?m->c[l->core].hp:0,0,12000,9);
  // what happened: goes along until it's confirmed
  if(m->nev-l->evAck>200)l->evAck=m->nev-200;int ne=mn(m->nev-l->evAck,6);wb(&w,l->evAck,16);wb(&w,ne,3);for(int i=0;i<ne;i++){Ev e=m->ev[(l->evAck+i)&255];wb(&w,e.t,3);wb(&w,e.a,4);wb(&w,e.b,4);wb(&w,e.v,6);}s->ev=l->evAck+ne;
  // the other vehicles: near ones every time, far ones now and then
  for(int k=0;k<NP;k++)if(k!=p){Veh*v=&m->v[k];float D=dxz(v->b.p.x,v->b.p.z,me->b.p.x,me->b.p.z);int go=D<160||(seq+k)%(D<320?3:8)==0;wb(&w,go,1);if(!go)continue;wb(&w,v->dead>0,1);if(v->dead>0)continue;wb(&w,v->b.type,1);wb(&w,qp(v->b.p.x),16);wb(&w,qp(v->b.p.z),16);wf(&w,v->b.p.y,-10,246,13);wq(&w,v->b.q,9);for(int i=0;i<3;i++)wf(&w,(&v->b.v.x)[i],-64,64,10);wf(&w,v->b.w.y,-8,8,7);wf(&w,v->hp,0,1500,7);wb(&w,v->fire,1);if(v->fire){wb(&w,v->yaw>>8,8);wb(&w,(v->pit>>8)+128,8);}}
  // units: how far off is what that page draws? Only what you could notice gets in line, the worst first
  static _Thread_local struct{float s;u16 i;}Q[MAXU];int n=0;float px=me->b.p.x,pz=me->b.p.z;
  for(int i=0;i<MAXU;i++){Unit*e=&m->u[i];Known*k=&l->k[i];if(!e->used){if(k->known&&(k->meta||k->known==2)){l->pri[i]+=1;Q[n].s=l->pri[i]*2;Q[n++].i=i;}continue;}
    float ex=e->x,ez=e->z,X=wr(ex-px),Z=wr(ez-pz),D=X*X+Z*Z,x=ux(m,e),z=uz(m,e),a,near=D<40000?1:D<160000?3:10;u8 meta=1+(e->gen&7)+(e->type<<3);
    if(!k->known||k->meta!=meta)a=D<62500?6:.7f;else{float A=wr(kx(k,m->n,0)-x),B=wr(kx(k,m->n,1)-z),er=A*A+B*B,t=(.3f+D*1e-5f)*(D<40000?1:D<160000?2:4);a=er>t*t?1+mn(er/(t*t),16)*.25f:0;int h=mx(1,rnd_(e->hp/UT[e->type].hp*31));if(!a&&h!=k->hp&&D<40000)a=.5f;if(!a&&k->known==2)a=1;}
    if(a==0){l->pri[i]=0;continue;}l->pri[i]+=a/near;Q[n].s=l->pri[i];Q[n++].i=i;}
  int room=(w.cap-w.n-9)/(UB+10);if(room>PKU)room=PKU;if(room>n)room=n;if(room<0)room=0;
  // the best `room` of them, no need to sort the rest
  for(int lo=0,hi=n-1;lo<hi&&room<n;){float pv=Q[(lo+hi)/2].s;int i=lo,j=hi;while(i<=j){while(Q[i].s>pv)i++;while(Q[j].s<pv)j--;if(i<=j){__typeof__(Q[0])t=Q[i];Q[i]=Q[j];Q[j]=t;i++;j--;}}if(room-1<=j)hi=j;else if(room>=i)lo=i;else break;}
  wb(&w,room,8);for(int j=0;j<room;j++){int i=Q[j].i;Unit*e=&m->u[i];Known*k=&l->k[i];wb(&w,i,10);l->pri[i]=0;k->seq=seq;k->at=m->n;k->known=1;s->s[s->n++]=i;wb(&w,e->used,1);if(!e->used){k->meta=0;continue;}
    u8 meta=1+(e->gen&7)+(e->type<<3);k->meta=meta;k->x=qp(ux(m,e));k->z=qp(uz(m,e));k->vx=rnd_(cl(e->vx*8,-127,127));k->vz=rnd_(cl(e->vz*8,-127,127));k->hp=mx(1,rnd_(e->hp/UT[e->type].hp*31));wb(&w,k->x,16);wb(&w,k->z,16);int mv=k->vx||k->vz;wb(&w,mv,1);if(mv){wb(&w,(u8)k->vx,8);wb(&w,(u8)k->vz,8);}wb(&w,k->hp,5);wb(&w,e->type,3);wb(&w,e->o,4);wb(&w,e->held,1);}
  l->nunit+=room;l->sent++;int by=(w.n+7)/8;l->bytes+=by;return by;}
static void acks(Link*l,u16 a,u32 bits){for(int d=0;d<=32;d++){u16 q=a-d;Sent*s=&l->r[q%RING];if(!s->used||s->seq!=q||s->ack)continue;int ok=!d||bits>>(d-1)&1;if(ok){s->ack=1;s->used=0;if((i32)(s->ev-l->evAck)>0)l->evAck=s->ev;}else if(d>=3){for(int i=0;i<s->n;i++){Known*k=&l->k[s->s[i]];if(k->seq==s->seq)k->known=2;}s->used=0;l->lost++;}}}
void l_read(Match*m,Link*l,int p,const u8*b,int len){BR r={b,0,len*8,0};u16 seq=rb(&r,16),a=rb(&r,16);u32 bits=rb(&r,32),st=rb(&r,24);int n=rb(&r,4),lag=rb(&r,4);if(r.bad)return;got(&l->in,&l->inBits,&l->any,seq);acks(l,a,bits);In in={0};for(int i=0;i<n;i++){if(!rb(&r,1)||!i){in.k=rb(&r,7);in.yaw=rb(&r,14)<<2;in.pit=(i16)(rb(&r,12)<<4);}if(r.bad)return;in.lag=lag;m_input(m,p,st-i,in);}}
// ===== the player's side: drives its own vehicle ahead and is put right by the host
void c_init(Client*c,int seat){zero(c,sizeof*c);c->seat=seat;for(int i=0;i<NP;i++)c->core[i]=12000;}
void c_step(Client*c,In in){c->step++;c->h[c->step&127]=in;c->tick++;if(c->hp[c->seat]>0){Body o=c->me;veh_step(&c->me,in,0);(void)o;}c->hb[c->step&127]=c->me;c->err=mul(c->err,len(c->err)>1?.85f:.95f);
  for(int k=0;k<NP;k++)if(c->seen[k]){Body*b=&c->o[k];b->p=add(b->p,mul(b->v,DT));b->q=qturn(b->q,V(0,c->ovy[k],0),DT);}}
int c_write(Client*c,u8*buf){BW w={buf,0,0};wb(&w,++c->out,16);wb(&w,c->in,16);wb(&w,c->inBits,32);wb(&w,c->step,24);int n=mn(c->step,8);wb(&w,n,4);wb(&w,6,4);for(int i=0;i<n;i++){In a=c->h[(c->step-i)&127],b=c->h[(c->step-i+1)&127];int same=i&&a.k==b.k&&a.yaw>>2==b.yaw>>2&&a.pit>>4==b.pit>>4;wb(&w,same,1);if(!same){wb(&w,a.k,7);wb(&w,a.yaw>>2,14);wb(&w,(u16)a.pit>>4,12);}}return(w.n+7)/8;}
void c_read(Client*c,const u8*b,int bl){BR r={b,0,bl*8,0};u16 seq=rb(&r,16);rb(&r,16);rb(&r,32);int old=c->any&&!newer(seq,c->in);got(&c->in,&c->inBits,&c->any,seq);u32 tick=rb(&r,24),last=rb(&r,24);int depth=rb(&r,4),dead=rb(&r,1);float hp=rf(&r,0,1500,11);Body s;if(!dead)rbody(&r,&s);if(r.bad)return;c->snaps++;
  if(!old){c->tick=tick;c->depth=depth;int was=c->hp[c->seat]>0;c->hp[c->seat]=dead?0:mx(hp,.1f);
    if(!dead){Body before=c->me;Body*g=&c->hb[last&127];if(!was)c->sync=c->step;int ok=was&&last>=c->sync&&c->step-last<120;if(ok){float e=len(V(wr(g->p.x-s.p.x),g->p.y-s.p.y,wr(g->p.z-s.p.z)));c->sumErr+=e;c->nErr++;if(e>c->maxErr)c->maxErr=e;}
      c->me=s;*g=s;if(last&&c->step-last<120)for(u32 i=last+1;i<=c->step;i++){veh_step(&c->me,c->h[i&127],0);c->hb[i&127]=c->me;}c->err=ok?add(c->err,V(wr(before.p.x-c->me.p.x),before.p.y-c->me.p.y,wr(before.p.z-c->me.p.z))):V(0,0,0);if(len(c->err)>12)c->err=V(0,0,0);}}
  int co=rb(&r,3);float ch=rf(&r,0,12000,9);if(!old)c->core[co]=ch;u16 e0=rb(&r,16);int ne=rb(&r,3);if(c->snaps==1)c->evAt=e0;for(int i=0;i<ne;i++){Ev e={rb(&r,3),rb(&r,4),rb(&r,4),0,rb(&r,6)};if((u16)(e0+i)==(u16)c->evAt){c->evAt++;c->lastEv[c->nEv++&7]=e;}}
  for(int k=0;k<NP;k++)if(k!=c->seat){if(!rb(&r,1))continue;int d=rb(&r,1);if(d){if(!old)c->seen[k]=0,c->hp[k]=0;continue;}Body v;zero(&v,sizeof v);v.type=rb(&r,1);v.p.x=up_(rb(&r,16));v.p.z=up_(rb(&r,16));v.p.y=rf(&r,-10,246,13);v.q=rq(&r,9);for(int i=0;i<3;i++)(&v.v.x)[i]=rf(&r,-64,64,10);float wy=rf(&r,-8,8,7),h=rf(&r,0,1500,7);int f=rb(&r,1);if(f)rb(&r,16);if(!old&&!r.bad){c->o[k]=v;c->ovy[k]=wy;c->hp[k]=h;c->fire[k]=f;c->seen[k]=1;}}
  int n=rb(&r,8);for(int j=0;j<n;j++){int i=rb(&r,10),on=rb(&r,1);CUnit u={0};if(on){u.x=up_(rb(&r,16));u.z=up_(rb(&r,16));if(rb(&r,1)){u.vx=(i8)rb(&r,8)*.125f;u.vz=(i8)rb(&r,8)*.125f;}u.hp=rb(&r,5);int t=rb(&r,3),o=rb(&r,4);u.meta=t|o<<3;u.on=1+rb(&r,1);}if(r.bad)return;u.at=tick;if((i32)(tick-c->u[i].at)>=0)c->u[i]=u;}}
