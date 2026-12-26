// The rules: floating stage, damage that makes you fly further, three ways to go out (pit, side, sky), traps. Driving, collisions and the rope come from ../wild-server
#include "game.h"
#define TOP 30.f
#define LOW 4.f
#define ROOF_ 84.f
#define NT 40
#define NEVS 128
enum{SPINNER,FLIPPER,WEDGE,HAMMER};enum{SAW,PAD,PRESS};enum{X_HIT=1,X_KO,X_SWING,X_SLAM,X_FLIP,X_SAW,X_PAD,X_PRESS,X_JUMP,X_SPAWN,X_CRUMBLE,X_WIN,X_DASH};
typedef struct{float x,z,y,yaw,k,ph,up,t;}Trap;typedef struct{float k,a,b,v,x,y,z,n;}Xev;
typedef struct{int n,alive,win;u32 nx;float R,shr,next,rn;u32 ver;float pct[NP],spin[NP],cd[NP],back[NP],stun[NP],safe[NP],hitT[NP],jT[NP],last[NP][NP],press[NP],dash[NP];u8 zip[NP],by[NP],w[NP],ty[NP],lives[NP],jumps[NP],hum[NP],fire[NP];u16 kos[NP];float seen[NP];
  struct{float yaw,flip;u8 tgt;u16 k;float pit;}b[NP];Trap tr[NT];int nt;Xev x[NEVS];In hin;float cam[3];}Sm;
Sm S;static float H_[NW*NW];static u8 sf_[NW*NW*4];static u16 sg_[SGN*SGN+1],sn_[4],pg_[36*36+1],pn_[4];static V3 core_[NP];static float d0_[NW*NW*4]; // d0_: how far from the middle, for the crumbling
static const float WT[]={.8f,1,1.45f,1,1,1,1};
static int st_[8];void w_stat(int*o){for(int i=0;i<8;i++)o[i]=st_[i],st_[i]=0;}int al_(void){return S.alive;}int win_(void){return S.win;}
static void xev(int k,int a,int b,float v,V3 p){S.x[S.nx%NEVS]=(Xev){k,a,b,v,p.x,p.y,p.z,S.nx+1};S.nx++;}
static float seg(float x,float z,float ax,float az,float bx,float bz,float*u){float X=bx-ax,Z=bz-az,t=cl(((x-ax)*X+(z-az)*Z)/(X*X+Z*Z),0,1);*u=t;X=x-ax-X*t;Z=z-az-Z*t;return sq(X*X+Z*Z);}
// ---- the stage grows with the number of players: a big island with pits, small islands round it on bridges, jumps out to the rest
#define NI 14
static float R0,ix[NI],iz[NI],ir[NI],px[8],pz[8],pr[8],hx[8],hz[8],hr[8];static int ni,np_,nh_;
static int solid(float x,float z){float D=sq(x*x+z*z),a=matan2(z,x),u;int ok=D<R0*(1+.05f*msin(a*5+1)+.03f*msin(a*9));for(int i=0;i<np_&&ok;i++){float X=x-px[i],Z=z-pz[i];if(X*X+Z*Z<pr[i]*pr[i])ok=0;}
  for(int i=0;i<ni&&!ok;i++){float X=x-ix[i],Z=z-iz[i];ok=X*X+Z*Z<ir[i]*ir[i];if(!ok&&!(i&1)){float c=.8f*R0/sq(ix[i]*ix[i]+iz[i]*iz[i]);ok=seg(x,z,ix[i]*c,iz[i]*c,ix[i],iz[i],&u)<6;}}
  if(!ok&&pr[0]>0)ok=D<pr[0]+3&&(fab(x)<3.6f);return ok;}
static float high(float x,float z){float h=TOP,u;for(int i=0;i<nh_;i++){float X=x-hx[i],Z=z-hz[i],d=sq(X*X+Z*Z)/hr[i];h+=9*sstep(1,.38f,d);}
  for(int i=1;i<ni;i+=2){float D=sq(ix[i]*ix[i]+iz[i]*iz[i]),a=(R0*.93f-20)/D,b=R0*.93f/D,d=seg(x,z,ix[i]*a,iz[i]*a,ix[i]*b,iz[i]*b,&u);if(d<6&&u<1)h+=5.5f*u*u*sstep(6,4.4f,d);}return h;}
static void remask(void){for(int j=0;j<NW*2;j++)for(int i=0;i<NW*2;i++){int k=j*NW*2+i;if(sf_[k]!=SF_VOID&&d0_[k]>S.R)sf_[k]=SF_VOID;}S.ver++;}
static void stage(Match*m){zero(&map,sizeof map);map.H=H_;map.sf=sf_;map.core=core_;map.sg=sg_;map.sn=sn_;map.pg=pg_;map.pn=pn_;map.SKY=1e5f;map.SKR=1;for(int i=0;i<NP;i++)core_[i]=V(530,0,530);
  R0=40+13*sq(S.n);S.R=1e9f;S.shr=R0*1.8f;ni=S.n<12?4:S.n<24?6:S.n<40?8:10;np_=S.n<12?4:S.n<40?6:8;nh_=np_-1;float a0=rnd(m)*6.28f;pr[0]=R0*.15f;px[0]=pz[0]=0;
  for(int i=1;i<np_;i++){float a=a0+(i-1)*2*PI/(np_-1),r=R0*(.55f+.1f*rnd(m));px[i]=mcos(a)*r;pz[i]=msin(a)*r;pr[i]=R0*(.09f+.05f*rnd(m));}
  for(int i=0;i<nh_;i++){float a=a0+(i+.5f)*2*PI/(np_-1),r=R0*.5f;hx[i]=mcos(a)*r;hz[i]=msin(a)*r;hr[i]=R0*.2f;}
  for(int i=0;i<ni;i++){float a=a0+.4f+i*2*PI/ni,r=R0*(1.38f+.08f*rnd(m));ix[i]=mcos(a)*r;iz[i]=msin(a)*r;ir[i]=R0*(.17f+.05f*rnd(m));}
  for(int j=0;j<NW;j++)for(int i=0;i<NW;i++)H_[j*NW+i]=high(i*2.5f-HALF,j*2.5f-HALF);
  for(int j=0;j<NW*2;j++)for(int i=0;i<NW*2;i++){float x=(i+.5f)*1.25f-HALF,z=(j+.5f)*1.25f-HALF,D=sq(x*x+z*z);int k=j*NW*2+i;d0_[k]=D+4*msin(matan2(z,x)*7);sf_[k]=D<R0*1.8f&&solid(x,z)?SF_asphalt:SF_VOID;}
  S.nt=0;int want=6+S.n/3;if(want>NT)want=NT;for(int i=0;i<want*20&&S.nt<want;i++){float a=rnd(m)*6.28f,r=R0*(.24f+.7f*rnd(m)),x=mcos(a)*r,z=msin(a)*r;int ok=1;for(int q=0;q<8;q++)ok&=surf(x+mcos(q*.785f)*7,z+msin(q*.785f)*7)!=SF_VOID;for(int q=0;q<S.nt;q++)ok&=dxz(x,z,S.tr[q].x,S.tr[q].z)>16;if(ok){int k=S.nt%3;S.tr[S.nt++]=(Trap){x,z,ground(x,z,0),rnd(m)*3.14f,k,rnd(m)*7,0,0};}}S.ver++;}
// ---- what the core asks the rules
int mvOf(const Match*m,int i){return C_grapple;}int alive(const Match*m,int i){return m->p[i].alive;}int guarded(const Match*m,const Veh*v){return 1;}
int owner(const Match*m,Tgt t){return t.k==T_VEH?m->v[t.i].o:t.i;}
int spot(const Match*m,Tgt t,V3*p,float*r){if(t.k!=T_VEH||!m->v[t.i].ob.on)return 0;*p=m->v[t.i].p;*r=VD[m->v[t.i].type].half[2];return 1;}
int tagSpot(const Match*m,Tgt t,V3*p){float r;return spot(m,t,p,&r);}
// the rope's aim: a rival near the crosshair, else the ground there, else the nearest edge that way, so you can save yourself
int tagAim(Match*m,int i,V3 o,V3 d,float max,int all,Tag*T){T->nv=T->sky=0;float M=1;int f=0;for(int k=0;k<NV;k++){Veh*v=m->v+k;if(!v->ob.on||v->o==i)continue;V3 e=wv(v->p,o);float l=len(e),c=dot(e,d);if(c<4||l>max)continue;float w=sq(mx(0,l*l-c*c)),q=w/(2.4f+c*.045f);if(q<M&&open_(m,o,add(v->p,V(0,1,0)),0)){M=q;f=1;T->t=(Tgt){T_VEH,v->gen,k};T->p=v->p;T->D=l;}}if(f)return 1;
  T->t=(Tgt){T_GROUND,0,0};float t=groundRay(o,d,max,1.5f);if(t<max){T->p=add(o,mul(d,t));T->D=t;return 1;}V3 p=rideOf(m,i)?rideOf(m,i)->p:o;float yw=matan2(d.x,d.z),B=70;for(int a=-4;a<5;a++)for(float r=4;r<B;r+=2){float x=p.x+msin(yw+a*.13f)*r,z=p.z+mcos(yw+a*.13f)*r;if(surf(x,z)!=SF_VOID){float y=ground(x,z,0);if(y<p.y+45){B=r+fab(a)*2;T->p=V(x+msin(yw+a*.13f)*2,y+.3f,z+mcos(yw+a*.13f)*2);T->D=len(wv(T->p,o));f=1;}break;}}return f;}
void setAim(Match*m,int i,In in){Player*P=m->p+i;P->in=in;P->yaw=in.yaw*(2*PI/65536);P->pitch=cl(in.pit*(PI/65535),-1.5f,1.5f);V3 d=look(P->yaw,P->pitch);Veh*v=rideOf(m,i);P->aim.d=d;if(!v){P->aim.o=P->p;return;}const VehT*T=VD+v->type;float pi=cl(.22f-P->pitch,-.1f,1.3f),D=T->cam[0]*1.25f+v->speed*.05f,hd=D*mcos(pi);V3 c=V(v->p.x+msin(P->yaw)*hd,v->p.y+T->cam[1]*.5f+.5f+msin(pi)*D*.85f,v->p.z+mcos(P->yaw)*hd);float g=hfast(c.x,c.z)+.7f;if(c.y<g&&c.y>g-9)c.y=g;if(i==0){S.cam[0]=c.x;S.cam[1]=c.y;S.cam[2]=c.z;}P->aim.o=add(c,mul(d,hd+.6f));}
// ---- hits. The more damage you carry the further you fly; heavy ones less
static void fling(Match*m,int a,int b,float dmg,V3 dir,float base){Veh*v=rideOf(m,b);if(!v||m->t<S.safe[b])return;S.pct[b]=mn(999,S.pct[b]+dmg*1.35f);float k=mn(base*(.55f+S.pct[b]/65)/WT[v->type],95);v->v=add(mul(norm(dir),k),mul(v->v,.25f));v->p.y+=.12f;v->ground=0;V3 s=cross(V(0,1,0),dir);v->w=add(mul(s,cl(k*.14f,0,7)),V(0,(rnd(m)-.5f)*k*.12f,0));S.stun[b]=m->t+mn(.12f+k/85,1);S.jumps[b]=S.jumps[b]<1?1:S.jumps[b];if(a<NP&&a!=b){S.by[b]=a;S.hitT[b]=m->t;}st_[5]++;st_[6]+=k;xev(X_HIT,a,b,k,v->p);}
static float reach(const Veh*v,V3 n){const VehT*d=VD+v->type;V3 f=fwd_(v->q);float c=fab(f.x*n.x+f.z*n.z);return d->half[2]*c+mx(d->half[0],.55f)*sq(mx(0,1-c*c));}
static void strike(Match*m,Veh*A,Veh*B,V3 n,float in,float clo){int a=A->o,b=B->o;if(in<6||in<clo*.35f||m->t<S.last[a][b])return;V3 fa=fwd_(A->q),fb=fwd_(B->q);int front=dot(fa,n)>.6f,wa=S.w[a],shield=S.w[b]==WEDGE&&dot(fb,n)<-.65f&&B->upY>.5f;float dmg=(2+in*.42f)*(1+.2f*(WT[A->type]-1)),ba=5+in*.3f,up=.42f;
  if(wa==SPINNER){float s=S.spin[a];dmg+=15*s;ba+=9*s;S.spin[a]=.05f;A->v=sub(A->v,mul(n,7*s));}if(wa==WEDGE&&front){ba*=1.3f;dmg+=3;up=.6f;}if(S.dash[a]>m->t&&front){dmg+=4;ba+=4;}
  S.last[a][b]=m->t+.45f;V3 d=norm(add(mul(n,.8f),mul(norm(A->v),.5f)));d.y=0;d=norm(d);if(shield){dmg*=.3f;ba*=.3f;fling(m,b,a,4,add(mul(n,-.4f),V(0,1,0)),9);}d.y=up;fling(m,a,b,dmg,d,ba);}
static void hits(Match*m){for(int i=0;i<NV;i++)for(int j=i+1;j<NV;j++){Veh*A=m->v+i,*B=m->v+j;if(!A->ob.on||!B->ob.on)continue;V3 r=wv(B->p,A->p);float l=sq(r.x*r.x+r.z*r.z);if(l>9||l<.01f||fab(r.y)>2)continue;V3 n=V(r.x/l,0,r.z/l);if(l>reach(A,n)+reach(B,n)+.35f)continue;V3 va=A->v,vb=B->v;float ca=dot(va,n),cb=-dot(vb,n),c=ca+cb;if(c<6)continue;strike(m,A,B,n,ca,c);B->v=S.last[A->o][B->o]>m->t+.44f?B->v:vb;strike(m,B,A,mul(n,-1),cb,c);}}
// the button of a weapon: everyone lunges, a flipper throws what is on its nose, a hammer comes down
static void use(Match*m,int i,Veh*v){int w=S.w[i];if(m->t<S.cd[i])return;V3 f=fwd_(v->q),a=V(m->p[i].aim.d.x,0,m->p[i].aim.d.z);a=norm(a);S.safe[i]=mn(S.safe[i],m->t);S.press[i]=m->t;
  if(w==FLIPPER||w==HAMMER){S.cd[i]=m->t+(w==FLIPPER?1.6f:2.2f);xev(w==FLIPPER?X_FLIP:X_SLAM,i,0,0,add(v->p,mul(f,3)));float R_=w==FLIPPER?5.2f:6.5f;for(int k=0;k<NV;k++){Veh*q=m->v+k;if(!q->ob.on||q==v)continue;V3 e=wv(q->p,v->p);float l=len(e);if(l>R_+VD[v->type].half[2]*.5f||fab(e.y)>3.5f||(e.x*f.x+e.z*f.z)/mx(l,.1f)<(w==FLIPPER?.45f:.2f))continue;V3 d=norm(V(e.x,0,e.z));if(w==FLIPPER)d.y=1.7f;else d.y=.35f;fling(m,i,q->o,w==FLIPPER?11:20,d,w==FLIPPER?20:17);}}
  else{S.cd[i]=m->t+2.4f;S.dash[i]=m->t+.6f;v->v=add(v->v,mul(f,17));if(w==SPINNER)S.spin[i]=mn(1,S.spin[i]+.35f);xev(X_DASH,i,0,0,v->p);}(void)a;}
static void hop(Match*m,int i,Veh*v){if(m->t<S.jT[i]||S.jumps[i]>1)return;S.jT[i]=m->t+.28f;int k=S.jumps[i]++;float y=k?12.5f:10.5f;v->v.y=mx(v->v.y,0)*.4f+y;if(k){V3 u=qrot(v->q,V(0,1,0));if(u.y<.4f)rightUp(m,v,0);int s=m->p[i].in.k;V3 f=look(m->p[i].yaw,0);float g=((s&K_F)>0)-((s&K_B)>0);v->v.x+=f.x*g*6;v->v.z+=f.z*g*6;}v->offT=m->t+.12f;xev(X_JUMP,i,k,0,v->p);}
// hooked to the edge from out over the pit: up along the wall and over it, once until the next landing
static void zip(Match*m,int i,Veh*v){Rope*r=m->mv.r+i;if(!r->ob.on||r->t.k==T_VEH)return;if(surf(v->p.x,v->p.z)!=SF_VOID&&!(S.zip[i]&1))return;if(S.zip[i]>1){r->ob.on=0;return;}S.zip[i]|=1;V3 e=wv(r->p,v->p);float h=sq(e.x*e.x+e.z*e.z);V3 n=V(e.x/mx(h,.1f),0,e.z/mx(h,.1f));if(e.y>-1.2f){float k=cl((h-6)*3,0,30);v->v=V(n.x*k,mx(26,e.y*2),n.z*k);}else{v->v=V(n.x*9,7,n.z*9);S.zip[i]=2;r->ob.on=0;}v->ground=0;v->w=mul(v->w,.9f);if(qrot(v->q,V(0,1,0)).y<.3f)rightUp(m,v,0);}
static void drop(Match*m,int i,int first){float x=0,z=0;for(int k=0;k<60;k++){float a=first?i*2.399f+k*.7f:rnd(m)*6.28f,r=mn(R0,S.R)*(first?.36f+.5f*sq((i+.5f)/S.n):.3f+.5f*rnd(m));x=mcos(a)*r;z=msin(a)*r;int ok=1;for(int q=0;q<6;q++)ok&=surf(x+mcos(q)*5,z+msin(q)*5)!=SF_VOID;for(int q=0;q<NV&&ok;q++)if(m->v[q].ob.on&&dxz(m->v[q].p.x,m->v[q].p.z,x,z)<9)ok=0;if(ok)break;}
  float yaw=matan2(x,z);int k=makeVeh(m,S.ty[i],x,ground(x,z,0)+(first?0:9),z,yaw,i);if(k<0)return;Player*P=m->p+i;P->veh=k;P->alive=1;m->v[k].driver=1;P->p=m->v[k].p;S.pct[i]=0;S.spin[i]=0;S.safe[i]=m->t+(first?0:2.5f);S.by[i]=255;S.stun[i]=0;S.jumps[i]=S.zip[i]=0;S.cd[i]=m->t+.5f;S.b[i].yaw=yaw;xev(X_SPAWN,i,0,0,P->p);}
static void out(Match*m,int i,int how){if(m->phase){S.lives[i]++;S.alive++;}Veh*v=rideOf(m,i);Player*P=m->p+i;int by=m->t-S.hitT[i]<9?S.by[i]:255;st_[how==0?0:how]++;st_[3]+=by<NP&&by!=i;st_[4]+=S.pct[i];st_[7]+=by>=NP&&m->t<50;xev(X_KO,by,i,how,v->p);if(by<NP&&by!=i)S.kos[by]++;v->ob.on=0;v->driver=0;P->veh=-1;P->alive=0;S.back[i]=m->t+2.2f;if(S.lives[i])S.lives[i]--;if(!S.lives[i])S.alive--;if(S.alive<=1&&!m->phase){m->phase=1;for(int k=0;k<S.n;k++)if(S.lives[k])S.win=k;xev(X_WIN,S.win,0,0,V(0,TOP,0));}}
static void traps(Match*m){for(int k=0;k<S.nt;k++){Trap*T=S.tr+k;float t=T->k==SAW?6:5,q=m->t+T->ph;q-=t*ifl(q/t);if(surf(T->x,T->z)==SF_VOID){T->up=-1;continue;}T->up=T->k==PAD?mx(0,T->up-DT*2):T->k==SAW?q<1?q*.15f:q<3.2f?1:0:q<1.2f?q/1.2f*.3f:q<1.35f?1:mx(0,1-(q-1.35f)*1.2f);int fire=T->k==PRESS?q>=1.2f&&q<1.2f+DT:0;if(fire)xev(X_PRESS,k,0,0,V(T->x,T->y,T->z));
    for(int i=0;i<NV;i++){Veh*v=m->v+i;if(!v->ob.on)continue;float X=v->p.x-T->x,Z=v->p.z-T->z,y=v->p.y-T->y;if(X*X+Z*Z>64||y<-2||y>(T->k==PRESS?6:2.4f))continue;int o=v->o,by=m->t-S.hitT[o]<5?S.by[o]:255;if(T->k==PAD){if(X*X+Z*Z<9&&m->t>T->t){T->t=m->t+1.2f;T->up=1;S.by[o]=by;V3 u=norm(V(v->v.x,0,v->v.z));v->v=add(mul(u,mn(v->speed,24)),V(0,26+S.pct[o]*.06f,0));v->offT=m->t+.15f;S.jumps[o]=0;xev(X_PAD,k,o,0,v->p);}}
      else if(T->k==SAW){float c=mcos(T->yaw),s=msin(T->yaw);if(T->up<1||fab(X*c+Z*s)>5.6f||fab(-X*s+Z*c)>2.2f||m->t<S.last[o][o])continue;S.last[o][o]=m->t+.7f;V3 u=norm(V(v->v.x,0,v->v.z));fling(m,by,o,13,V(u.x*.5f,1,u.z*.5f),13);xev(X_SAW,k,o,0,v->p);}
      else if(fire&&X*X+Z*Z<30)fling(m,by,o,24,V(X,2,Z),17);}}
  if(!S.next)S.next=50;if(m->t>S.next){S.R=S.shr=S.shr*.86f;S.next=S.shr<R0*.36f?1e9f:m->t+16;if(S.R<R0*1.75f){remask();xev(X_CRUMBLE,0,0,S.R,V(0,TOP,0));}}}
// ---- bots: go for someone, keep off the edge, come back when thrown out
static int sure(const Veh*v,float yaw,float far){for(float r=4;r<far;r+=3)if(surf(v->p.x-msin(yaw)*r,v->p.z-mcos(yaw)*r)==SF_VOID)return 0;return 1;}
static In bot_(Match*m,int i,Veh*v){In in={0};V3 f=fwd_(v->q);float yaw=matan2(-f.x,-f.z);if((m->n+i*7)%10==0){int t=S.b[i].tgt;Veh*q=rideOf(m,t);float B=q&&t!=i?dxz(q->p.x,q->p.z,v->p.x,v->p.z)*.7f:1e9f;if((m->n+i*7)%60==0||B>1e8f)for(int k=0;k<S.n;k++){Veh*w=rideOf(m,k);if(!w||k==i||m->t<S.safe[k])continue;float D=dxz(w->p.x,w->p.z,v->p.x,v->p.z)*(1.4f-mn(S.pct[k],120)*.004f);if(D<B)B=D,t=k;}S.b[i].tgt=t;
    q=t!=i?rideOf(m,t):0;V3 g=q?add(q->p,mul(q->v,mn(.6f,B*.02f))):V(R0*.4f,TOP,0);float X=wr(g.x-v->p.x),Z=wr(g.z-v->p.z),want=matan2(-X,-Z),far=9+v->speed*1.05f,best=want,c=1e9f;int any=0;for(int a=-7;a<8;a++){float y=want+a*.42f,e=fab(ang(y-want))+.35f*fab(ang(y-yaw));if(e<c&&sure(v,y,far))c=e,best=y,any=1;}if(!any)best=matan2(v->p.x,v->p.z);
    float e=ang(best-yaw);int k=0,go=sure(v,yaw,6+v->speed*.95f);k|=e>.08f?K_L:e<-.08f?K_R:0;if(!any||(!go&&v->fwd>7))k|=K_B;else k|=K_F;if(fab(e)>1.3f&&v->speed>13)k|=K_JUMP;if(go&&fab(e)<.2f&&q&&B<45&&(i*13+m->n/90)%3)k|=K_BOOST;
    if(q&&len(wv(q->p,v->p))<(S.w[i]==FLIPPER||S.w[i]==HAMMER?6.5f:16)&&fab(ang(want-yaw))<.35f&&go&&rnd(m)<.45f)k|=K_FIRE;S.b[i].k=k;S.b[i].yaw=want;S.b[i].pit=0;
    if(!v->ground&&v->v.y<2){int over=surf(v->p.x,v->p.z)==SF_VOID;if(over||v->p.y<TOP-1){float bd=1e9f,bx=0,bz=0;for(int a=0;a<16;a++)for(float r=3;r<75;r+=4){float x=v->p.x+msin(a*.3927f)*r,z=v->p.z+mcos(a*.3927f)*r;if(surf(x,z)!=SF_VOID){if(r<bd)bd=r,bx=x,bz=z;break;}}S.b[i].yaw=matan2(v->p.x-bx,v->p.z-bz);S.b[i].pit=.25f;k=K_F|K_BOOST;if(v->p.y<TOP+9)k|=K_UP;if(v->p.y<TOP+3&&(m->mv.r[i].ob.on||rnd(m)<.12f))k|=K_ALT;S.b[i].k=k;}}
    }
  in.k=S.b[i].k;in.yaw=(int)(S.b[i].yaw*(65536/(2*PI)))&65535;in.pit=S.b[i].pit*20000;return in;}
void m_start(Match*m,u32 seed,int n,int ty,int w){zero(m,sizeof*m);zero(&S,sizeof S);m->rs=seed*7919+1;m->n=1;m->t=DT;m->me=255;S.n=S.alive=n;S.win=255;stage(m);for(int i=0;i<GN*GN;i++)m->gr[i]=-1;stage(m);for(int i=0;i<NP;i++){Player*P=m->p+i;P->veh=-1;P->max=P->hp=100;P->name=i;P->ca[C_grapple]=1;}
  for(int i=0;i<n;i++){S.w[i]=i?rnd(m)*4:w;S.ty[i]=i?rnd(m)*3:ty;S.lives[i]=3;S.hum[i]=!i;S.b[i].tgt=i;drop(m,i,1);}}
void m_tick(Match*m){m->n++;m->t=m->n*DT;traps(m);for(int i=0;i<S.n;i++){Player*P=m->p+i;if(!P->alive){if(S.lives[i]&&m->t>S.back[i]&&!m->phase)drop(m,i,0);else continue;}Veh*v=rideOf(m,i);v->hp=v->maxHp;v->safe=1e9f;P->safe=0;if(v->ground)S.jumps[i]=S.zip[i]=0;S.spin[i]=mn(1,S.spin[i]+DT/3.5f*(v->speed>4));
    In in=S.hum[i]?S.hin:bot_(m,i,v);if(m->t<S.stun[i])in.k=0;setAim(m,i,in);if(in.k&K_FIRE&&!S.fire[i])use(m,i,v);S.fire[i]=(in.k&K_FIRE)>0&&S.hum[i];if(in.k&K_UP)hop(m,i,v);P->in.k&=~K_FIRE;}
  for(int k=0;k<NV;k++){Veh*v=m->v+k;if(v->ob.on)vehStep(m,v,&m->p[v->o].in);}hits(m);vehPairs(m);
  for(int i=0;i<S.n;i++){Veh*v=rideOf(m,i);if(!v)continue;m->p[i].p=v->p;moveStep(m,i,&m->p[i].in);zip(m,i,v);m->p[i].p=v->p;float D=sq(v->p.x*v->p.x+v->p.z*v->p.z);if(v->p.y<LOW)out(m,i,0);else if(v->p.y>ROOF_)out(m,i,2);else if(D>R0*1.7f+25)out(m,i,1);}
  if((m->n&15)==0)moveWorld(m);}
// ---- what the page draws
#define VW 24
static float vw_[NP*VW+NT*6+16];
float*view(Match*m){float*o=vw_;*o++=S.n;*o++=S.alive;*o++=m->phase;*o++=S.win;*o++=m->t;*o++=S.nt;*o++=S.ver;*o++=S.next;*o++=S.shr*.86f;*o++=R0;*o++=S.nx;*o++=ROOF_;*o++=mn(S.R,1e5f);o=vw_+16;
  for(int i=0;i<S.n;i++,o+=VW){Veh*v=rideOf(m,i);zero(o,VW*4);o[0]=v!=0;o[1]=S.ty[i];o[2]=S.w[i];if(v){o[3]=v->p.x;o[4]=v->p.y;o[5]=v->p.z;o[6]=v->q.x;o[7]=v->q.y;o[8]=v->q.z;o[9]=v->q.w;V3 p;Rope*r=m->mv.r+i;if(r->ob.on&&(r->t.k!=T_VEH?(p=r->p,1):spot(m,r->t,&p,&o[23]))){o[16]=1;o[17]=p.x;o[18]=p.y;o[19]=p.z;}o[20]=v->speed;o[21]=v->ground+(v->boosting?16:0);o[22]=m->t<S.safe[i]&&m->t>3;}o[10]=S.pct[i];o[11]=S.spin[i];o[12]=S.lives[i];o[13]=m->t<S.stun[i];o[14]=mx(0,S.cd[i]-m->t);o[15]=m->t-S.press[i];o[23]=S.kos[i]+S.jumps[i]*.1f;}
  for(int i=0;i<S.nt;i++){Trap*T=S.tr+i;*o++=T->x;*o++=T->y;*o++=T->z;*o++=T->yaw;*o++=T->k;*o++=T->up;}return vw_;}
void m_in(int k,int yaw,int pit){S.hin.k=k;S.hin.yaw=yaw;S.hin.pit=pit;}void*xevs(void){return S.x;}void demo(int on){S.hum[0]=!on;}
