// bots: they decide as in the JS, and then press the same buttons as people
#include "game.h"
static const float AX[3]={1.8f,1,.22f},FD[11]={8,13,18,26,36,48,62,80,100,125,150},WT[U_N]={[U_runner]=1,[U_flyer]=1.2f,[U_hunter]=2,[U_brute]=3,[U_boss]=3};
#define C(c) R(m,i,c)
#define DEG_(x) ((x)*DEG)
SF_(float) yawTo(V3 a,float x,float z){return matan2(-wr(x-a.x),-wr(z-a.z));}
SF_(int) same(Tgt a,Tgt b){return a.k==b.k&&a.i==b.i&&a.g==b.g;}
SF_(int) irnd(Match*m,int n){int k=(int)(rnd(m)*n);return k<n?k:n-1;}
SF_(float) D2(V3 a,P2 b){return dxz(a.x,a.z,b.x,b.z);}
SF_(int) unitOk(const Unit*e){return e->used&&e->hp>0;}
SF_(int) tough(const Unit*e){return !UD[e->type].spd;}
// ---- what a weapon does a second, about, at a distance to something r wide: how bots choose their weapon, their range and their fights. ax: how far off their aim is
static float dps(const BotG*g,float ax,float D,float r,int k){if(D>g->range+1)return 0;float vs=g->vs[k!=T_UNIT],q=g->q*(vs>0?vs:1);if(g->k>=W_arc)return q*(D<=g->bot?1:cl(2-D/g->bot,0,1));if(g->k==W_flame)return D>g->range*.92f?0:q*1.3f;float e=(.6f+.017f*D)*ax-g->fat*.5f;
  if(g->rad>0){float R_=g->rad+r,w=g->k==W_launcher?(.8f+D*3.3f/(g->v0>0?g->v0:44))*mx(.6f,ax):e;return q*.8f*(1-mexp(-R_*R_/(2*w*w)));}if(g->sv>0)return q*mn(1,r/(g->sp*D+.3f))*mn(1,1.3f/(g->sv*D+.1f));e=mx(.1f,e);return q*(g->far?cl(.75f+D/110,.75f,2.2f):1)*(1-mexp(-(r+g->fat)*(r+g->fat)/(2*e*e)));}
static float best(const BotG*g,int n,float ax,float D,float r,int k){float b=0;for(int j=0;j<n;j++)b=mx(b,dps(g+j,ax,D,r,k));return b;}
static int arms(Match*m,int i,BotG*G){int L[2],n=gunsOf(m,i,L);if(!n){L[0]=gunOf(m,i);n=1;}for(int j=0;j<n;j++){GunS s=gunStats(m,i,L[j]);G[j]=(BotG){s.dmg*(s.pel>0?s.pel:1)*s.rate*(s.est>0?s.est:1)*(1+.6f*(s.shots-1)),s.rate,s.range,s.bot,s.fat,s.rad,s.v0,s.sp,s.sv,{s.vs[0],s.vs[1]},s.lift,s.g,s.k,s.a==C_far,(u8)s.lob};}return n;}
typedef struct{V3 p,u;float r,hp;}Seen;
static Seen seen(Match*m,Tgt t){if(t.k==T_VEH){const Veh*v=&m->v[t.i];return(Seen){v->p,v->v,VD[v->type].half[2]*.75f,v->hp};}if(t.k==T_UNIT){const Unit*e=&m->u[t.i];return(Seen){V(ux(m,e),e->y,uz(m,e)),V(e->vx,0,e->vz),UD[e->type].r*1.15f,e->hp};}return(Seen){m->p[t.i].p,V(0,0,0),.6f,60};}
static int gone_(Match*m,Tgt t){V3 p;float r;if(t.k==T_VEH)return !m->v[t.i].ob.on||m->v[t.i].gen!=t.g||guarded(m,&m->v[t.i]);return !spot(m,t,&p,&r);}
// what comes back at that distance
static float risk(Match*m,BotP*b,Tgt T,float D,const Veh*v){int heli=VD[v->type].heli>0;if(T.k==T_FOOT)return 15;if(T.k==T_VEH){const Veh*q=&m->v[T.i];return q->driver?best(b->e,b->ne,1,D,VD[v->type].half[2]*.75f,T_VEH)+(VD[q->type].rmD>3&&D<16&&!heli?40:0):5;}
  static const float SQ[4]={32,1.6f,30,1.4f};int ty=m->u[T.i].type;const UnitT*E=&UD[ty];return D<(SQUAD_(ty)?SQ[ty]:E->reach)+5&&(!(heli&&v->alt>5)||E->hitsAir)?E->dmg/E->every*(b->Tn?b->Tn:1):4;}
// ---- the target: near, weak and already on it comes first
static void lookFor(Match*m,int i,Veh*v,V3 o){BotP*b=&m->p[i].b;float a=rnd(m);b->aqT=m->t+.35f+a*.15f;b->ng=arms(m,i,b->g);float ax=AX[b->skill];if(b->skill>1)for(int j=0;j<b->ng;j++)b->g[j].q*=b->g[j].k==W_disc?1.7f:b->g[j].k==W_arc||b->g[j].k==W_sticky?1.3f:b->g[j].k==W_swarm?1.15f:1;if(b->rest)for(int j=0;j<b->ng;j++)if(b->g[j].k==W_arc)b->g[j].bot=1;
  Tgt L[320],W[9],was=b->T;float S[9],DD[9];int n=foes(m,i,o.x,o.z,150,F_ALL,L,320),c=0;
  for(int j=0;j<n;j++){Tgt t=L[j];float x,z,y,hp;if(t.k==T_UNIT){const Unit*e=&m->u[t.i];x=ux(m,e);z=uz(m,e);y=e->y;hp=e->hp;if(tough(e)&&fab(y-o.y)>13)continue;}else if(t.k==T_VEH){V3 p=m->v[t.i].p;x=p.x;z=p.z;y=p.y;hp=m->v[t.i].hp;}else{V3 p=m->p[t.i].p;x=p.x;z=p.z;y=p.y;hp=60;if(y<-5)continue;}
    float D=dxz(x,z,o.x,o.z);if(D>=150)continue;float s=D*(t.k==T_VEH?.45f:1)*(t.k==T_UNIT?1:.5f+.5f*mn(1,hp/200))*(same(t,was)?.7f:1);if(c==9&&s>=S[8])continue;if(best(b->g,b->ng,ax,D,2,t.k)<14)s*=2;if(c==9){if(s>=S[8])continue;c--;}int k=c++;for(;k&&S[k-1]>s;k--){S[k]=S[k-1];W[k]=W[k-1];DD[k]=DD[k-1];}S[k]=s;W[k]=t;DD[k]=D;}
  b->T.k=0;for(int j=0;j<c;j++){Tgt t=W[j];V3 s;float r;if(DD[j]>65&&best(b->g,b->ng,ax,DD[j],seen(m,t).r,t.k)<14)continue;if(spot(m,t,&s,&r)&&open_(m,o,s,1)){b->T=t;break;}}
  if(!b->T.k)return;b->TT=m->t;Tgt T=b->T;b->Tn=0;b->ne=0;if(T.k==T_UNIT){float x=ux(m,&m->u[T.i]),z=uz(m,&m->u[T.i]);NEARU(m,x,z,14,k){const Unit*e=&m->u[k];if(b->Tn<8&&e->o!=i&&unitOk(e)&&dxz(ux(m,e),uz(m,e),x,z)<14)b->Tn++;}}else if(T.k==T_VEH&&m->v[T.i].driver)b->ne=arms(m,m->v[T.i].o,b->e);
  float r=seen(m,T).r,w=-1;if(v)for(int j=0;j<11;j++){float x=best(b->g,b->ng,ax,FD[j],r,T.k);if(x<14)continue;float y=x/(30+risk(m,b,T,FD[j],v));if(y>w){w=y;b->fd=FD[j];}}}
// ---- the crosshair hangs behind and over the ride: which way to look so that the line from there goes through P
static void face(In*in,float yaw,float pit){in->yaw=(u16)(int)rnd_(ang(yaw)*(65536/(2*PI)));in->pit=(i16)rnd_(cl(pit,-1.5f,1.5f)*(65535/PI));}
static void aimTo(Match*m,int i,In*in,V3 P){Player*p=&m->p[i];Veh*v=rideOf(m,i);V3 o=v?v->p:add(p->p,V(0,1.65f,0));if(v)o.y+=2.5f;for(int k=0;k<3;k++){V3 d=wv(P,o);face(in,matan2(-d.x,-d.z),matan2(d.y,sq(d.x*d.x+d.z*d.z)));if(!v||k==2)return;setAim(m,i,*in);o=p->aim.o;}}
// buttons for a way over the ground when the keys go as one looks. In between the eight ways they take turns, and half speed is every other step
static int keysTo(BotP*b,float yaw,float x,float z,float l){static const u16 K[8]={K_F,K_F|K_L,K_L,K_B|K_L,K_B,K_B|K_R,K_R,K_F|K_R};if(l<.05f)return 0;if(l<.97f){b->dz+=l;if(b->dz<1)return 0;b->dz-=1;}float s=ang(matan2(-x,-z)-yaw)/(PI/4);int k=ifl(s);b->ds+=s-k;if(b->ds>=1){b->ds-=1;k++;}return K[k&7];}
// ---- the way
static const i16 SKYT[5]={-30,-15,0,150,330},CRT[9]={-110,-68,-48,-28,-10,5,35,75,95};
enum{TL_NO,TL_ONE,TL_SKY,TL_CRATE,TL_LINE,TL_FP};
SF_(int) wayN(const BotP*b){return b->way?b->wn+b->tc:0;}
static int wayPt(const BotP*b,int k,P2*q){if(!b->way||k<0||k>=b->wn+b->tc)return 0;if(k<b->wn){if(pathAt(&b->w,k,&q->x,&q->z))return 1;*q=b->wb;return 1;}k-=b->wn;const Super*s=&map.sup[b->sj];float d;
  switch(b->tl){case TL_LINE:{float f=(k+1.f)/b->tc;*q=(P2){wr(b->wa.x+wr(b->wb.x-b->wa.x)*f),wr(b->wa.z+wr(b->wb.z-b->wa.z)*f)};return 1;}case TL_SKY:if(k>4)break;d=SKYT[k];*q=(P2){wr(s->x+s->ux*d),wr(s->z+s->uz*d)};return 1;case TL_CRATE:d=k?CRT[k-1]:38-s->du;*q=(P2){wr(s->x+s->ux*d),wr(s->z+s->uz*d)};return 1;}*q=b->wb;return 1;}
SF_(int) crSup(int c){for(int k=0;k<map.nsup;k++)if(map.sup[k].ab0>=0&&!map.sup[k].rev&&!c--)return k;return -1;}
static int prey(Match*m,Tgt h,V3*p){float r;if(h.k==T_UNIT)return spot(m,h,p,&r);if(h.k==T_TRAIN){if(!m->w.dr.u.k||!spot(m,m->w.dr.u,p,&r))return 0;return 1;}if(h.k!=T_FOOT||!alive(m,h.i)||!m->p[h.i].alive||m->p[h.i].out)return 0;*p=m->p[h.i].p;return 1;}
static void road(Match*m,int i,V3 p,int to){BotP*b=&m->p[i].b;P2 q;pathTo(m,p.x,p.z,to,i,&b->w);int n=0;while(n<600&&pathAt(&b->w,n,&q.x,&q.z))n++;b->wn=n;}
static void wayTo(Match*m,int i,Veh*v,int g){BotP*b=&m->p[i].b;V3 h,p=v->p;b->way=1;b->k=0;b->wn=b->tc=0;b->tl=0;b->ay=0;if(g==500){b->tl=TL_FP;b->tc=1;b->wb=b->fp;return;}
  if(VD[v->type].heli){P2 q;if(g>=200&&g<400){V3 c=crAt(g-200,0);q=(P2){c.x,c.z};b->ay=c.y;}else if(g==400){if(!prey(m,b->hu,&h)){b->way=0;return;}q=(P2){h.x,h.z};}else if(g<100)q=(P2){map.core[g].x,map.core[g].z};else{q=(P2){map.site[g-100].x,map.site[g-100].z};if(map.site[g-100].k==4)b->ay=map.SKY+8;}b->tl=TL_LINE;b->wa=(P2){p.x,p.z};b->wb=q;int n=-ifl(-D2(p,q)/60);b->tc=n<1?1:n;return;}
  if(g==400){if(!prey(m,b->hu,&h)){b->way=0;return;}b->tl=TL_ONE;b->tc=1;b->wb=(P2){h.x,h.z};if(D2(p,b->wb)<100)return;int n=0;float w=1e9f;for(int k=0;k<map.nnode;k++){float D=D2(h,map.node[k]);if(D<w){w=D;n=k;}}road(m,i,p,n);return;}
  if(g<100){road(m,i,p,g);return;}int s0=map.s0;
  if(g<200){if(map.site[g-100].k!=4){road(m,i,p,s0+g-100);return;}int s=0;float w=1e9f;for(int k=0;k<map.nsup;k++)if(map.sup[k].sky){float D=dxz(map.sup[k].x,map.sup[k].z,p.x,p.z);if(D<w){w=D;s=k;}}int f=0;for(int k=0;k<map.nsite;k++)if(!map.site[k].k){f=k;break;}road(m,i,p,s0+f);b->tl=TL_SKY;b->sj=s;b->tc=6;b->wb=(P2){map.site[g-100].x,map.site[g-100].z};return;}
  // the jump on the side of the nearer base
  int j=crSup(g-200);if(j<0){b->way=0;return;}const Super*J=&map.sup[j];if(D2(p,(P2){map.core[(int)J->ab0].x,map.core[(int)J->ab0].z})>=D2(p,(P2){map.core[(int)J->ab1].x,map.core[(int)J->ab1].z})){float w=1e9f;for(int k=0;k<map.nsup;k++){const Super*q=&map.sup[k];if(!q->rev||q->o!=J->ab1||q->ux*J->ux+q->uz*J->uz>-.99f)continue;float D=dxz(q->x,q->z,J->x,J->z);if(D<w){w=D;j=k;}}}
  road(m,i,p,(int)map.sup[j].o);if(b->wn)b->wn--;b->tl=TL_CRATE;b->sj=j;b->tc=10;}
// through a gap in the wall around a base, not into the wall: first onto the line of the gate, then along it
static P2 gate(V3 p,P2 q){for(int c=0;c<NP;c++){V3 K=map.core[c];float d=dxz(K.x,K.z,p.x,p.z);if(d>70)continue;float D=D2(K,q),R_=map.ringR;if((d<R_+1)==(D<R_+1)&&!(d<R_+4&&d>R_-4))continue;int out=D>=R_+1;P2 w=out?q:(P2){p.x,p.z};float A=matan2(wr(w.z-K.z),wr(w.x-K.x)),g=0,bd=9;for(int j=0;j<6;j++){float a=map.gate[c*6+j],e=fab(ang(a-A));if(e<bd){bd=e;g=a;}}
    float x=mcos(g),z=msin(g),X=wr(p.x-K.x),Z=wr(p.z-K.z),t=X*x+Z*z,off=fab(X*z-Z*x);if(out&&t>R_+5&&off<9)continue;float k=out?off>5&&t>R_-14?R_-15:t<R_-14?R_-8:R_+12:off>5&&t<R_+12?R_+15:t>R_+14?R_+8:R_-12;return(P2){wr(K.x+x*k),wr(K.z+z*k)};}return q;}
// how much a squad outguns a bot at a spot, counted in runners: rival units there, less its own units and what its ride can take for 4 s
static float danger(Match*m,int i,Veh*v,float x,float z,float r){float n=0,H=.35f*heatOf(m);NEARU(m,x,z,r,k){const Unit*e=&m->u[k];if(WT[e->type]>0&&unitOk(e)&&dxz(ux(m,e),uz(m,e),x,z)<r)n+=(e->o==i?-1:e->o==NEU?H:1)*WT[e->type];}return n-1-v->hp/55;}
static void noWay(Match*m,BotP*b){b->way=0;b->ktT=m->t;}
// outgunned, it backs off to where the fewest are and shoots from there, out of their reach
static int wary(Match*m,int i,Veh*v){BotP*b=&m->p[i].b;V3 p=v->p;if(m->t<b->dkT)return b->dg;b->dkT=m->t+.4f;int heli=VD[v->type].heli>0;if(heli)return b->dg=0;
  for(int k=0;k<NTL;k++){const Tele*z=&m->w.tl[k];if(!z->ob.on||!z->k||dxz(z->p.x,z->p.z,p.x,p.z)>=z->r+2||(z->at*7+i*3)%10>6)continue;float X=wr(p.x-z->p.x),Z=wr(p.z-z->p.z),l=sq(X*X+Z*Z);if(l<=0)l=1;b->fp=(P2){wr(z->p.x+X/l*(z->r+9)),wr(z->p.z+Z/l*(z->r+9))};noWay(m,b);return b->dg=1;}
  int was=b->dg;if(!(danger(m,i,v,p.x,p.z,was?52:44)>0))return b->dg=0;b->hu.k=0;float w=1e9f;V3 f=fwd_(v->q);for(int k=0;k<10;k++){float t=k*PI/5,c=mcos(t),s=msin(t),x=wr(p.x+c*34),z=wr(p.z+s*34),y=hfast(x,z);if(y<.3f)continue;float q=danger(m,i,v,x,z,46)+fab(y-p.y)*.4f-(c*f.x+s*f.z)*1.5f;if(q<w){w=q;b->fp=(P2){x,z};}}
  noWay(m,b);return b->dg=w<1e9f;}
// what a bot hunts: its nemesis, the runaway crate, or rivals near its base
static void hunt(Match*m,int i,Veh*v){BotP*b=&m->p[i].b;float t=m->t;V3 p=v->p,q,c=map.core[i];if(t<b->hkT)return;b->hkT=t+2;int heli=VD[v->type].heli>0;if(b->hu.k){if(!prey(m,b->hu,&q)||t-b->hcT>30||dxz(q.x,q.z,p.x,p.z)>300){b->hu.k=0;b->hnT=t+10;}else b->way=0;b->ktT=t;}if(b->hu.k)return;
  if(t>b->dfT&&dxz(c.x,c.z,p.x,p.z)<240){float w=1e9f;Tgt h={0,0,0};NEARU(m,c.x,c.z,75,k){const Unit*e=&m->u[k];if(e->o==i||e->o==NEU||!unitOk(e)||(UD[e->type].air&&heli))continue;float x=ux(m,e),z=uz(m,e),D;if(dxz(x,z,c.x,c.z)<75&&(D=dxz(x,z,p.x,p.z))<w){w=D;h=(Tgt){T_UNIT,e->gen,(u16)k};}}if(h.k){b->dfT=t+(rnd(m)<.6f?0:20);b->hu=h;b->hcT=t;b->way=0;return;}}
  if(t<b->hnT)return;Tgt L[2];int n=0;if(!heli){int e=m->p[i].wp.nem-1;if(e>=0&&e<NP&&e!=i&&prey(m,(Tgt){T_FOOT,0,(u16)e},&q)&&dxz(q.x,q.z,p.x,p.z)<120&&q.y<map.SKY-9)L[n++]=(Tgt){T_FOOT,0,(u16)e};if(prey(m,(Tgt){T_TRAIN,0,0},&q)&&dxz(q.x,q.z,p.x,p.z)<220&&q.y<map.SKY-9)L[n++]=(Tgt){T_TRAIN,0,0};}
  if(n&&rnd(m)<.7f){b->hu=L[irnd(m,n)];b->hcT=t;b->way=0;return;}
  // a pack near by, to grow on
  float w=150;Tgt h={0,0,0};if(b->og<100){u8 did[NPK+1]={0};NEARU(m,p.x,p.z,250,k){const Unit*e=&m->u[k];int g=e->w.pack;if(!g||e->o!=NEU||!unitOk(e)||g>NPK||did[g])continue;did[g]=1;float D=dxz(ux(m,e),uz(m,e),p.x,p.z)*(.6f+rnd(m));if(D<w){w=D;h=(Tgt){T_UNIT,e->gen,(u16)k};}}}if(h.k){b->hu=h;b->hcT=t;b->way=0;}else b->hnT=t+4;}
SF_(int) dry(const Veh*v,P2 c){float y=hfast(c.x,c.z);return y>.4f&&(VD[v->type].heli||fab(y-v->p.y)<7);}
SF_(int) onIce(const Veh*v){return v->mv.ic&3;}
// how a bot moves in a fight: around the target at the distance where its own weapons do most for what comes back, turning about now and then; through it when its ride hits hard enough; away when it is losing. 1: b->ft is a point to steer for
static int fight(Match*m,int i,Veh*v,int only){BotP*b=&m->p[i].b;Tgt T=b->T;float t=m->t;const VehT*d=&VD[v->type];b->hs=0;if(!T.k||t-b->TT>2||onIce(v)||gone_(m,T))return 0;Seen q=seen(m,T);float X=wr(v->p.x-q.p.x),Z=wr(v->p.z-q.p.z),D=sq(X*X+Z*Z),th=matan2(Z,X);if(D<=0)D=1;Veh*tv=T.k==T_VEH?&m->v[T.i]:0;int rv=tv&&tv->driver;
#define AT_(a,r) (P2){wr(q.p.x+mcos(a)*(r)),wr(q.p.z+msin(a)*(r))}
  if(!rv&&v->hp<v->maxHp*.35f&&t-b->dmT<2)b->flT=t+5;if(!only&&t>b->flT&&!rv&&b->hu.k!=T_UNIT&&b->og>=100){if(D>50)return 0;if(t>b->fnT){b->feT=t+14;b->fnT=t+22;}if(t>b->feT)return 0;} // raiders near the way: a short stop
  if(rv){float x=best(b->g,b->ng,AX[b->skill],D,q.r,T.k)+5,y=risk(m,b,T,D,v)+5,k=v->hp*x/(q.hp*y);if(k<.4f&&v->hp<v->maxHp*.55f)b->flT=t+4;if(k>1.2f)b->flT=0;}
  if(t<b->flT){if(t<b->fcT&&D2(v->p,b->fc)>6){b->sh=1;b->ft=b->fc;return 1;}static const float O[7]={0,.4f,-.4f,.8f,-.8f,1.2f,-1.2f};int c=0;P2 g={0,0};for(int k=0;k<7;k++){P2 w=AT_(th+O[k],D+(c?28:40));if(!dry(v,w))continue;if(!c){c=1;g=w;}if(!open_(m,V(q.p.x,q.p.y+1.5f,q.p.z),V(w.x,hfast(w.x,w.z)+1,w.z),1)){g=w;break;}}if(c){b->fc=b->ft=g;b->fcT=t+2;b->sh=1;return 1;}}
  if(only)return 0;const UnitT*E=T.k==T_UNIT?&UD[m->u[T.i].type]:0;V3 f=fwd_(v->q);float ah=-(f.x*X+f.z*Z)/D;
  if(!d->heli&&D<34&&ah>.45f&&(E?!E->air&&E->mass<=1&&q.hp<=20*d->ramD*atkOf(m,i)&&20*d->unitD[1]<v->hp*.05f:tv&&VD[tv->type].mass<=d->mass*1.3f&&!isAir(m,T)&&d->rmD>3&&v->hp>90)){float k=mn(1,D/30);b->sh=b->rm=1;b->ft=(P2){wr(q.p.x+q.u.x*k),wr(q.p.z+q.u.z*k)};return 1;}
  if(t>b->odT){float a=rnd(m),c=rnd(m);b->odT=t+2+a*3.5f;b->od=c<.5f?1:-1;}float R_=b->fd>0?b->fd:30;if(d->heli){b->ft=(P2){q.p.x,q.p.z};b->hs=1;return 1;}
  for(int k=0;k<2;k++){int o=k?-b->od:b->od;P2 c=AT_(th+o*(D>R_*1.6f?.25f:.6f),cl(R_,D-14,D+14));if(dry(v,c)){if(k){b->od=o;b->odT=t+3;}b->ft=c;return 1;}}return 0;}
static int strikeOn(Match*m,int i){BotP*b=&m->p[i].b;int n=m->w.nrv[i],ok=0;for(int j=0;j<n;j++)ok|=m->w.rv[i][j]==b->sb;if(b->sb<0||!alive(m,b->sb)||!ok)b->sb=n?m->w.rv[i][irnd(m,n)]:-1;return b->sb;}
static int roam(Match*m,V3 p){int L[8],n=0;for(int k=0;k<map.nsite&&n<8;k++)if(map.site[k].k!=4&&dxz(map.site[k].x,map.site[k].z,p.x,p.z)>60)L[n++]=k;return 100+(n?L[irnd(m,n)]:0);}
SF_(int) mine_(int c,int i){int s=crSup(c);return s>=0&&(map.sup[s].ab0==i||map.sup[s].ab1==i);}
static int crates_(Match*m,int i){int L[NCR],n=0;for(int c=0;c<m->w.ncr&&c<NCR;c++)if(m->w.cr[c].ob.on&&mine_(c,i))L[n++]=c;return n?L[irnd(m,n)]:-1;}
SF_(int) gunners(Match*m){V3 p;float r;return(m->w.tr.g[0].k&&spot(m,m->w.tr.g[0],&p,&r))+(m->w.tr.g[1].k&&spot(m,m->w.tr.g[1],&p,&r));}
static const Live*liveAt(const Match*m,int s){for(int k=0;k<NLV;k++)if(m->w.lv[k].ob.on&&m->w.lv[k].s==s)return &m->w.lv[k];return 0;}
// ---- the head, 15 times a second: where to go, whom to hunt, when to run. It leaves a point to steer for in b->q and how in b->mv
static void brain(Match*m,int i,Veh*v){Player*P=&m->p[i];BotP*b=&P->b;float t=m->t;const VehT*d=&VD[v->type];int heli=d->heli>0;V3 p=v->p;float u;
  if(t>=b->otT&&!heli){if(b->og>=300){Car c=carAt(t,2);if(!m->w.tr.ob.on||t-b->ctT>55||dxz(c.x,c.z,p.x,p.z)>280){b->og=-1;b->way=0;}else b->otT=t+3;}else if(t>b->tnT&&rnd(m)<.5f&&m->w.tr.ob.on){Car c=carAt(t,2);if(dxz(c.x,c.z,p.x,p.z)<170){b->og=300;b->ctT=t;b->tnT=t+80;b->otT=t+3;}}}
  if((m->n>>2)%4==0){int c=crates_(m,i);if(c>=0&&b->cw!=m->w.cr[c].n+1){b->cw=m->w.cr[c].n+1;if(b->og<300&&rnd(m)<.65f&&!(b->og>=100&&b->og<200&&D2(p,(P2){map.site[b->og-100].x,map.site[b->og-100].z})<70)){b->og=200+c;b->ctT=t;b->cnT=t+60;b->otT=t+3;b->way=0;}}}
  if(t>=b->otT){b->otT=t+3;if(b->og>=300)b->og=-1;int Zo=m->w.zone[i],L[NLV],n=0,at=0,c=crates_(m,i);for(int k=0;k<NLV;k++)if(m->w.lv[k].ob.on&&((int)map.site[m->w.lv[k].s].e&Zo)){L[n++]=m->w.lv[k].s;at|=m->w.lv[k].s==b->og-100;}
    if(!(b->og>=200?m->w.cr[b->og-200].ob.on&&t-b->ctT<60:b->og>=100&&at)){int M[NLV],k=0,l=-1;for(int j=0;j<n;j++)if(map.site[L[j]].k!=4||rnd(m)<.35f)M[k++]=L[j];if(k)l=M[irnd(m,k)];int nr=m->w.nrv[i];
      if(c>=0&&t>b->cnT&&rnd(m)<.4f){b->og=200+c;b->ctT=t;b->cnT=t+60;}else if(t>420&&(P->inv[I_STRIKE]||P->inv[I_METEOR])&&(u=rnd(m),u<(P->inv[I_STRIKE]?.95f:.6f))&&nr)b->og=P->inv[I_STRIKE]?strikeOn(m,i):m->w.rv[i][irnd(m,nr)];else if(l>=0&&rnd(m)<.9f)b->og=100+l;else b->og=roam(m,p);}}
  if(P->inv[I_STRIKE]&&t>420&&!b->sg&&b->og<200){b->sg=1;int g=strikeOn(m,i);if(g>=0){b->og=g;b->hu.k=0;b->hnT=t+20;b->way=0;b->otT=t+30;}}else if(!P->inv[I_STRIKE])b->sg=0;
  int run=wary(m,i,v);if(!run)hunt(m,i,v);if(b->og<0)b->og=roam(m,p);int g=run?500:b->hu.k?400:b->og;if(g<100&&(!alive(m,g)||g==i))g=b->og=roam(m,p);b->sh=b->rm=b->isF=b->qo=b->hs=0;b->cap=99;b->mv=MV_NO;
  // ride beside the vault: wide while its guns live, close once they are gone
  if(g>=300&&g<400){Car c=carAt(t,2);float X=wr(p.x-c.x),Z=wr(p.z-c.z),s=msin(c.yaw),w=mcos(c.yaw),A=-X*s-Z*w,B=X*w-Z*s;int far=fab(B)>35;V3 q=carSpot(2,far?t+fab(B)/18:t,far?0:A+12,(B<0?-1:1)*(gunners(m)?14:6));b->q=(P2){wr(q.x),wr(q.z)};b->cap=far?22:cl(TSP-A*.6f,4,24);b->mv=MV_CHASE;b->goal=-1;noWay(m,b);return;}
  const Site*st=g>=100&&g<200?&map.site[g-100]:0;const Live*l=st?liveAt(m,g-100):0;V3 sp,q3;if(g==500)sp=V(b->fp.x,p.y,b->fp.z);else if(g==400){if(prey(m,b->hu,&q3))sp=q3;else sp=p;}else if(g>=200){const Super*s=&map.sup[crSup(g-200)];sp=V(s->x,p.y,s->z);}else sp=st?V(st->x,st->y,st->z):map.core[g];
  float near=g==500?5:g==400?b->hu.k==T_TRAIN?9:b->hu.k==T_UNIT?mn(24,b->g[P->g.gs&&b->ng>1].bot*.7f):15:!st?46:l&&!l->u.k?7:!st->k?20:34;
  if(g<200&&t>=b->gkT){b->gkT=t+1;if(danger(m,i,v,sp.x,sp.z,46)>0){b->og=roam(m,p);b->otT=t+4;return;}}
  if(b->goal!=g||!b->way){wayTo(m,i,v,g);b->goal=g;}
  if(onIce(v)){b->ktT=b->stT=t;b->mv=MV_ON;return;}int n=wayN(b);P2 q0;float kt=t-b->ktT;while(b->k<n-1&&wayPt(b,b->k,&q0)&&D2(p,q0)<9+v->speed*.4f+cl(kt-5,0,7)*(st&&!st->k?1:4)){b->k++;b->ktT=t;kt=0;}if(!n||!wayPt(b,b->k,&q0))return;float gd=dxz(sp.x,sp.z,p.x,p.z);
  if(!wayPt(b,n-1,&b->en))b->en=q0;int kz=st?(int)st->k:-1,ft=g==500||kz==0||kz==4?0:fight(m,i,v,(g>=300&&g<400)||(g>=200&&g<300&&b->k>n-(heli?2:12)));float hr=st?l&&!l->u.k?holdR(kz)*.65f:near*.55f:0;P2 q=ft?b->ft:q0;if(!heli)q=gate(p,q);b->isF=ft;b->qo=ft&&b->hs;b->qr=0;
  if(ft){b->ktT=t;if(st&&gd<near+6&&!b->rm&&t>b->flT){float X=wr(b->ft.x-sp.x),Z=wr(b->ft.z-sp.z),L=sq(X*X+Z*Z);if(L>hr)q=(P2){wr(sp.x+X/L*hr),wr(sp.z+Z/L*hr)};}}
  if(g>=200&&g<400){if(b->k>=n-1&&D2(p,q)<(heli?4:25)){b->og=-1;b->otT=0;b->way=0;return;}}
  else if(kz==4&&b->k>n-5&&kt>10&&p.y<map.SKY-3){b->og=-1;b->otT=0;noWay(m,b);return;}
  else if(!ft&&st&&hr>6&&!d->look&&kz!=0&&kz!=4&&gd<mx(near,hr+3)){b->ktT=t;if(!b->od)b->od=1;float a=matan2(wr(p.z-sp.z),wr(p.x-sp.x))+b->od*.8f;if(heli){q=(P2){sp.x,sp.z};b->qo=1;b->qr=hr;}else{q=(P2){wr(sp.x+mcos(a)*hr),wr(sp.z+msin(a)*hr)};if(hfast(q.x,q.z)<.4f){b->od=-b->od;b->mv=MV_BRAKE;return;}}}
  else if(!ft&&gd<near&&(kz!=4||p.y>map.SKY-2)&&(kz!=0||fab(p.y-hfast(st->x,st->z))<6)){b->ktT=t;b->q=q;b->sf=st&&l&&l->u.k&&gd<near-9;b->mv=MV_STOP;b->nx=(P2){sp.x,sp.z};return;}
  if(st&&(kz!=4||p.y>map.SKY-2))b->cap=(ft?16:9)+mx(0,gd-near)*.4f;b->q=q;b->nxOn=!ft&&wayPt(b,b->k+1,&b->nx);b->mv=MV_GO;b->sk=0;for(int k=0;k<map.nspike;k++){const Spike*s=&map.spike[k];if(fab(wr(s->x-p.x))<16&&fab(wr(s->z-p.z))<16&&fab(s->y-p.y)<4)b->sk=k+1;}
  if(b->ay&&!b->qo&&heli){P2 e;wayPt(b,n-1,&e);b->hi=D2(p,e)<90?gd<14?2:1:0;}else b->hi=0;b->lo=heli&&b->T.k==T_UNIT&&tough(&m->u[b->T.i])&&!UD[m->u[b->T.i].type].air?1:b->qr?2:0;if(b->lo)b->loY=b->lo==1?m->u[b->T.i].y:hfast(sp.x,sp.z);}
// stuck twice in ten seconds, or for long on its way to one point: on to the next one, with a new ride if there is one to be had. The JS put it there
static void unstick(Match*m,int i,Veh*v){BotP*b=&m->p[i].b;float t=m->t;if(!(v->speed<1))b->stT=t;if(t<b->revT)b->stT=t;float kt=t-b->ktT;int s=t-b->stT>2;if(!s&&kt<=14)return;b->stT=b->ktT=t;if(b->goal>=400){b->hu.k=0;b->hnT=t+15;b->way=0;b->revT=t+1.4f;return;}if(b->mv==MV_CHASE){b->revT=t+1.4f;b->og=-1;return;}
  if(b->isF)b->T.k=0;if(kt<=14&&t-b->stuT>9)b->revT=t+1.4f;else{if(b->k<wayN(b)-1)b->k++;if(t>m->p[i].bikeAt)b->ride=1;else b->revT=t+1.4f;}b->stuT=t;}
// ---- wheels: the four keys, the brake and boost
static int steer(Match*m,int i,Veh*v){BotP*b=&m->p[i].b;float t=m->t;V3 p=v->p;int k=0;b->spw=0;if(b->mv==MV_NO)return 0;if(b->mv==MV_ON)return K_F;if(b->mv==MV_BRAKE)return K_JUMP;if(b->mv==MV_STOP)return v->fwd>1||b->sf?K_B:K_JUMP;
  V3 f=fwd_(v->q);float y=matan2(-f.x,-f.z),e=ang(yawTo(p,b->q.x,b->q.z)-y),a=fab(e),s=e-v->w.y*.13f;
  if(b->mv==MV_CHASE){if(v->fwd<(a>.8f?8:b->cap))k=K_F;else if(v->fwd>b->cap+2)k=K_B;}
  else{float qd=D2(p,b->q),bd=b->nxOn?fab(ang(matan2(-wr(b->nx.x-b->q.x),-wr(b->nx.z-b->q.z))-(e+y))):1,vq=bd>.8f?9:bd>.35f?16:bd>.15f?24:40,want=mn(a>.8f?8:a>.35f?13:a>.15f?22:b->rm?60:mx(22,mn(45,sq(vq*vq+12*qd))),b->cap);
    if(b->sk){const Spike*z=&map.spike[b->sk-1];float X=wr(z->x-p.x),Z=wr(z->z-p.z),D=sq(X*X+Z*Z);if(D>=4&&D<=13&&X*f.x+Z*f.z>=D*.6f){float T=t+z->ph,go=D/mx(v->fwd,5);T-=4.2f*ifl(T/4.2f);if(T+go+.5f>2.6f&&T+go<4.3f){b->ktT=b->stT=t;b->spw=1;return v->fwd>.5f?K_B:0;}}}
    if(v->fwd<want)k=K_F;else if(v->fwd>want+5)k=K_B;if(a<.3f&&(b->sh||(!b->isF&&want>30&&v->boost>(b->bs?.05f:.6f)))){k|=K_BOOST;b->bs=1;}else b->bs=0;}
  if(s>.05f)k|=K_L;if(s<-.05f)k|=K_R;if(t<b->revT){k=(k&~(K_F|K_L|K_R))|K_B|(k&K_L?K_R:0)|(k&K_R?K_L:0);}return k;}
// in the air: after a super jump a flip or a spin, and it stops turning in time to land
static int trick(Match*m,int i,Veh*v){BotP*b=&m->p[i].b;const VehT*d=&VD[v->type];if(v->plan&1){v->plan&=~1;float a=rnd(m),c=rnd(m),e=rnd(m),g=rnd(m);b->trI=a<.25f?2:1;b->trD=c<.5f?1:-1;b->trTo=(d->mass<3000&&b->trI==1&&e<.45f?2:1)*2*PI-(b->trI==2?.4f:1.2f)+(g<.1f?1.8f:0);}
  if(!b->trI||v->air<=.15f)return 0;if(fab(v->tw[b->trI-1])>=b->trTo){b->trI=0;return 0;}return b->trI==1?b->trD>0?K_B:K_F:b->trD>0?K_L:K_R;}
// ---- in the air it goes as one looks: up or down with the nose. While it aims at someone it circles, and now and then looks up or down for a moment to get to its height
static int heli(Match*m,int i,Veh*v,In*in,int*aimed){BotP*b=&m->p[i].b;V3 p=v->p;if(b->mv==MV_NO)return 0;if(b->mv==MV_BRAKE||b->mv==MV_STOP)return v->fwd>1||b->sf?0:K_JUMP;float w=b->qr?14:b->qo?cl((b->fd>0?b->fd:30)*.4f,7,26):24,D=D2(p,b->q),x=wr(b->q.x-p.x)/mx(D,.1f),z=wr(b->q.z-p.z)/mx(D,.1f),go=1,yaw=matan2(-x,-z);int up=v->alt<w,dn=v->alt>w+(b->qo?3:12);
  if(b->qo&&b->lo){float y=p.y-b->loY;up=y<7||v->alt<4;dn=y>10&&v->alt>6;}if(b->hi){up=p.y<b->ay-1;dn=p.y>b->ay+1;if(b->hi==2&&fab(p.y-b->ay)>5)go=0;}
  if(b->qo){float R_=(b->qr?b->qr:b->fd>0?b->fd:30)*.85f,k=D>R_+3?1:D<R_-3?-1:0,s=b->od<0?-1:1,X=x*k+z*s,Z=z*k-x*s;x=X;z=Z;if(!*aimed)yaw=matan2(-wr(b->q.x-p.x),-wr(b->q.z-p.z));}
  float ay=in->yaw*(2*PI/65536),ap=in->pit*(PI/65535),back=-(x*-msin(ay)+z*-mcos(ay));int c=(m->n+i*5)%40,slice=(up||dn)&&c<(v->alt<4?26:14);if(!b->qo&&go&&back>-.4f&&c<(b->isF?14:26))slice=1; // on its way it shoots backwards only now and then: that is slow
  if(*aimed&&!slice){int k=keysTo(b,ay,x,z,go);if(fab(ap)>.2f){int f=ap>0?K_F:K_B,g=K_F+K_B-f;k&=~(up?g:dn?f:0);if(!up&&!dn)k&=~(ap>0?0:K_B);}return k;}
  float pit=go?up?.6f:dn?-.55f:0:up?1.3f:dn?-1.2f:0;if(!go&&!up&&!dn)return K_JUMP;if(*aimed)*aimed=2;face(in,yaw,pit);if(b->qo&&!up&&!dn)return keysTo(b,yaw,x,z,1);
  int k=K_F;if(b->sh||(!b->isF&&!b->qo&&D>45&&v->boost>(b->bs?.05f:.6f))){k|=K_BOOST;b->bs=1;}else b->bs=0;return k;}
SF_(int) near_(Match*m,int i,V3 at,float r,int land){Tgt L[48];int n=foes(m,i,at.x,at.z,r,F_ALL,L,48),c=0;for(int k=0;k<n;k++)c+=!(land&&isAir(m,L[k]));return c;}
// ---- the ball goes for what stands in the open ahead: a rival, or the thick of a pack. It rolls through, turns wide and comes again
static void ballPrey(Match*m,int i,Veh*v){BotP*b=&m->p[i].b;b->goT=0;if(b->dg||onIce(v)||!v->ground||v->hp<v->maxHp*.3f||(b->goal>=200&&b->goal<400))return;V3 p=v->p,f=norm(V(v->v.x,0,v->v.z));float s=len(v->v),w=0;Tgt L[96];int n=foes(m,i,p.x,p.z,60,1<<T_VEH,L,24);n+=foes(m,i,p.x,p.z,40,1<<T_UNIT,L+n,96-n);
  for(int k=0;k<n;k++){Tgt t=L[k];Seen q=seen(m,t);float W,R_;if(t.k==T_VEH){const Veh*o=&m->v[t.i];if(!o->driver||(VD[o->type].heli&&o->alt>2))continue;W=3;R_=60;}else{const UnitT*E=&UD[m->u[t.i].type];if(E->air||E->mass>=50)continue;W=m->u[t.i].type==U_brute?1:1.6f;R_=40;}
    float X=wr(q.p.x-p.x),Z=wr(q.p.z-p.z),D=sq(X*X+Z*Z);if(D>R_||D<1||fab(q.p.y-p.y)>5)continue;float c=W*(1.3f-D/R_)*(s>6?.75f+.5f*(X*f.x+Z*f.z)/D:1);if(c<=w||!open_(m,V(p.x,p.y+.6f,p.z),V(q.p.x,q.p.y+.8f,q.p.z),1))continue;float T=D/mx(s,14);w=c;b->go=norm(V(X+q.u.x*T,0,Z+q.u.z*T));b->goT=m->t+.3f;}}
static int ball(Match*m,int i,Veh*v,In*in,int*aimed){BotP*b=&m->p[i].b;float t=m->t,yaw=in->yaw*(2*PI/65536);if(t>=b->pyT){b->pyT=t+.15f;ballPrey(m,i,v);}int k=steer(m,i,v),o=k&(K_BOOST|K_JUMP);V3 f=fwd_(v->q);float x,z,l=1;
  if(t<b->goT){x=b->go.x;z=b->go.z;}else{float F=((k&K_F)!=0)-((k&K_B)!=0),S=((k&K_R)!=0)-((k&K_L)!=0);x=f.x*F-f.z*S;z=f.z*F+f.x*S;l=sq(x*x+z*z);if(l>1)l=1;}if(l>0&&!*aimed){yaw=matan2(-x,-z);face(in,yaw,-.05f);}
  if(C(C_spind)&&v->ground){if(b->spin){if(v->r.rev<.9f&&t<b->hopT)return K_JUMP;b->spin=0;b->spiT=t+3;if(t<b->goT)yaw=matan2(-b->go.x,-b->go.z);face(in,yaw,-.05f);*aimed=2;return 0;}if(t>b->spiT&&t<b->goT&&len(v->v)<12){if(len(v->v)<7){b->spin=1;b->hopT=t+1.6f;}return K_JUMP;}} // revs up on the spot, then off at it
  if(C(C_piled)){if(v->ground){if(t>b->pilT&&near_(m,i,v->p,10,1)){b->pilT=t+1.5f;return K_JUMP|keysTo(b,yaw,x,z,l);}o&=~K_JUMP;}else if(v->air>.25f&&v->v.y<2&&!v->fl&&!v->r.pil&&(m->n&1)&&near_(m,i,v->p,9,1))return K_JUMP;}
  return keysTo(b,yaw,x,z,l)|o;}
// ---- the hovercraft slides along its way, round what it fights or holds, nose on its target
static int hover(Match*m,int i,Veh*v,In*in,int*aimed){BotP*b=&m->p[i].b;float t=m->t;V3 p=v->p,u=v->v,s;float r,sp=sq(u.x*u.x+u.z*u.z),yaw=in->yaw*(2*PI/65536),wx,wz;if(!b->hd)b->hd=rnd(m)<.5f?1:-1;if(t>b->hbT){b->hbT=t+.3f;if(rnd(m)<.05f)b->hd=-b->hd;}int bits=steer(m,i,v),J=b->goal>=200&&b->goal<400,f=b->T.k&&!J&&spot(m,b->T,&s,&r),jump=0,shift=0;if(b->mv==MV_NO)return 0;
#define TO_(X,Z,a_,b_,l_) float a_=wr((X)-p.x),b_=wr((Z)-p.z),l_=sq(a_*a_+b_*b_);if(l_<=0)l_=1;a_/=l_;b_/=l_;
  P2 e=b->mv==MV_STOP&&!b->isF?b->nx:b->en;TO_(e.x,e.z,Ex,Ez,El)int slow=(bits&K_JUMP)||((bits&K_B)&&!(bits&K_F));
  if(b->spw&&t>=b->revT)return K_JUMP;if(!v->ground&&(b->trI||v->plan&1)&&(v->p.y-mx(0,hfast(v->p.x,v->p.z))>3.8f)){int k=trick(m,i,v);if(k)return k;}
  if(!J&&slow&&El<42&&t>=b->revT){if(!b->hon){b->hon=1;b->ex2=cl(El-3,3,18);}float R_=b->ex2,k=cl((El-R_)/(R_*.4f),-1,1),c=cl(R_/18,.17f,.55f);wx=Ez*b->hd+Ex*k;wz=-Ex*b->hd+Ez*k;float l=sq(wx*wx+wz*wz);if(l<=0)l=1;wx*=c/l;wz*=c/l;jump=sp>4;if(sp>36*c)wx=wz=0;}
  else{b->hon=0;TO_(b->q.x,b->q.z,gx,gz,gl)float al=sp>3?(u.x*gx+u.z*gz)/sp:1,bd=1;if(b->nxOn&&!J){TO_(b->nx.x,b->nx.z,nx,nz,nl)(void)nl;bd=gx*nx+gz*nz;}float k=sp>18&&bd<.6f&&gl<sp*1.1f?.45f:1;wx=gx*k;wz=gz*k;jump=(sp>8&&al<.85f)||(k<1&&sp>16);shift=(!J&&al>.97f&&gl>45&&v->boost>.5f)||(v->boosting&&al>.9f&&v->boost>.1f);
    if((k<1&&sp>16)||(!J&&!b->isF&&b->k>=wayN(b)-1&&sp>13&&gl<12+sp*sp/46)){wx=wz=0;jump=1;shift=0;}if(f&&!jump&&gl>18){float a=msin(t*2.2f+i)*.55f,X=wx+gz*a;wz-=gx*a;wx=X;}}
  if(t<b->revT){float a=.8f*b->hd,X=-wx,Z=-wz;wx=X+Z*a;wz=Z-X*a;jump=shift=0;}float fl=0,fx=0,fz=0;if(f){TO_(s.x,s.z,x,z,l)fx=x;fz=z;fl=l;}
  if(f&&v->boost>.35f&&v->ground&&!v->r.shL&&t>b->dgT&&(t-b->dmT<.2f||(C(C_layer)&&El<30)||(C(C_hang)&&fl<45))){b->dgT=t+(C(C_ghosts)||C(C_layer)||C(C_hang)?2.2f:6);wx=-fz*b->hd;wz=fx*b->hd;shift=1;jump=0;b->hd=-b->hd;}
  if(f&&C(C_press)&&t>=b->revT){float n=m->r.p[i].s[S_press].n;if(fl<13&&n<2.5f&&t>b->prT){wx=wz=0;jump=1;shift=0;}else if(n>=2.5f)b->prT=t+4;}
  if(C(C_hang)&&!v->ground&&f&&!v->fl&&v->v.y<2)jump=1;float l=sq(wx*wx+wz*wz);if(!*aimed){yaw=f?matan2(-fx,-fz):l>.1f?matan2(-wx,-wz):yaw;face(in,yaw,-.05f);}return keysTo(b,yaw,wx,wz,mn(l,1))|(jump?K_JUMP:0)|(shift?K_BOOST:0);}
// ---- the mech leaps: onto a rival or a pack, away when outgunned, to a hill with a view of the target, else along the road over what is in between
static int leapOn(Match*m,int i,Veh*v,V3 T,Tgt k){BotP*b=&m->p[i].b;float y,q,c,tm;if(!mechPlan(m,v,T,&y,&q,&c,&tm))return 0;b->lp=T;b->lk=k;b->lpY=y;b->lpP=q;b->lpC=c;b->lpS=1;b->lpD=0;b->arT=m->t+2;float a=rnd(m);b->lpT=m->t+(C(C_kanga)?.2f:1.8f+a*1.6f);return 1;}
static void leaps(Match*m,int i,Veh*v){BotP*b=&m->p[i].b;float t=m->t;V3 p=v->p;const VehT*d=&VD[v->type];if(!v->ground||b->lpS||t<b->lpT||onIce(v))return;float a=rnd(m);b->lpT=t+.35f+a*.3f;static const Tgt NO={0,0,0};if(b->goal>=200&&b->goal<400)return;
  if(b->dg){TO_(b->fp.x,b->fp.z,x,z,l)float X=wr(p.x+x*42),Z=wr(p.z+z*42),y=hfast(X,Z);if(y>=.4f&&leapOn(m,i,v,V(X,y,Z),NO))return;}
  Tgt L[96],B=NO;float w=0;int n=foes(m,i,p.x,p.z,56,1<<T_UNIT|1<<T_VEH,L,96);for(int k=0;k<n;k++){Tgt o=L[k];if(isAir(m,o)||(o.k==T_UNIT&&tough(&m->u[o.i])))continue;Seen q=seen(m,o);float R_=dxz(q.p.x,q.p.z,p.x,p.z),s=0;if(R_<13||R_>56)continue;if(o.k==T_VEH)s=q.hp<140?5:3.4f;else for(int j=0;j<n;j++)if(L[j].k==T_UNIT&&!isAir(m,L[j])){const Unit*e=&m->u[L[j].i];if(dxz(ux(m,e),uz(m,e),q.p.x,q.p.z)<6)s+=UD[e->type].hp>400?1.2f:.8f;}s*=1.3f-R_/90;if(s>w){w=s;B=o;}}
  if(B.k&&w>2.2f&&rnd(m)<.75f){Seen q=seen(m,B);float k=(d->full*.7f+2.2f)*.8f,X=wr(q.p.x+q.u.x*k),Z=wr(q.p.z+q.u.z*k);if(leapOn(m,i,v,V(X,mx(0,hfast(X,Z)),Z),B)){v->safe=0;return;}}
  int o=-1;for(int k=0;k<NV&&o<0;k++){const Veh*q=&m->v[k];float D;if(q->ob.on&&q->o!=i&&q->driver&&(D=dxz(q->p.x,q->p.z,p.x,p.z))<70&&D>25)o=k;}if(o>=0&&rnd(m)<(C(C_highgr)?.85f:.35f)){float h=p.y-1.5f+5;int ok=0;V3 T={0,0,0};for(int k=0;k<12;k++){float g=k*PI/6+i,r=24+k%3*11,x=wr(p.x+mcos(g)*r),z=wr(p.z+msin(g)*r),y=hfast(x,z);if(y>h&&dxz(x,z,m->v[o].p.x,m->v[o].p.z)<62){h=y;T=V(x,y,z);ok=1;}}if(ok&&leapOn(m,i,v,T,NO))return;}
  if(!b->way||b->mv!=MV_GO||b->isF)return;float R_=D2(p,b->en);if(R_<38)return;P2 q,h={0,0};int ok=0;for(int k=b->k;k<b->k+6&&wayPt(b,k,&q);k++){float r=D2(p,q);if(r>28&&r<58){h=q;ok=1;}}if(!ok&&wayPt(b,b->k,&q)&&D2(p,q)>=58){TO_(q.x,q.z,x,z,l)h=(P2){wr(p.x+x*46),wr(p.z+z*46)};ok=1;}if(ok&&dxz(h.x,h.z,b->en.x,b->en.z)<R_-15){float y=hfast(h.x,h.z);if(y>=.4f)leapOn(m,i,v,V(h.x,y,h.z),NO);}}
static int mech(Match*m,int i,Veh*v,In*in,int*aimed){BotP*b=&m->p[i].b;float t=m->t,yaw=in->yaw*(2*PI/65536),r;V3 p=v->p,s;if(onIce(v))b->lpS=0;leaps(m,i,v);
  if(b->lpS==1){if(v->ground&&t<b->arT){int now=v->r.ch>=b->lpC;if(now)b->lpS=2;face(in,b->lpY,b->lpP);*aimed=2;return now?0:K_JUMP;}b->lpS=v->ground?0:2;}
  if(b->lpS==2){if(v->ground&&t>b->arT-1.2f&&v->air<=0){b->lpS=0;noWay(m,b);return 0;}if(t>b->arT+6)b->lpS=0;if(v->air>.1f&&!v->ground){
      if(C(C_sprung)&&!v->r.dj&&v->v.y<0){V3 T=b->lp;if(!b->lk.k&&b->way&&D2(p,b->en)>70){TO_(b->en.x,b->en.z,x,z,l)T=V(wr(p.x+x*50),0,wr(p.z+z*50));T.y=hfast(T.x,T.z);}float y,q,c,tm;if(dxz(T.x,T.z,p.x,p.z)>14&&T.y>.4f&&p.y>hfast(p.x,p.z)+3.2f&&mechPlan(m,v,T,&y,&q,&c,&tm)){b->lp=T;face(in,y,q);*aimed=2;return v->r.jp?0:K_JUMP;}}
      V3 T=b->lp;if(b->lk.k&&spot(m,b->lk,&s,&r))T=s;float X=wr(T.x-p.x),Z=wr(T.z-p.z),l=sq(X*X+Z*Z),k=l/mx(6,sq(v->v.x*v->v.x+v->v.z*v->v.z));(void)k;if((b->lk.k&&l<4.5f&&p.y-T.y>4)||(!b->lk.k&&l<3&&p.y-T.y>6))b->lpD=1;if(b->lpD)return K_JUMP;if(l<=3)return 0;X=cl(X/l-v->v.x/40,-1,1);Z=cl(Z/l-v->v.z/40,-1,1);l=sq(X*X+Z*Z);if(!*aimed){yaw=matan2(-X,-Z);face(in,yaw,-.05f);}return keysTo(b,yaw,X,Z,mn(l,1));}return 0;}
  int k=steer(m,i,v),g=k&K_F?1:k&K_B?-1:0;if(t>b->nfT){b->nfT=t+.4f;b->nf=near_(m,i,p,45,0)>0;}TO_(b->q.x,b->q.z,x,z,l)if(!*aimed&&g){yaw=matan2(-x*g,-z*g);face(in,yaw,-.05f);}if(!g){if(!v->ground||!b->nf)return 0;return(msin(t*2.1f+i)>0?K_R:K_L)|(C(C_brace)?K_JUMP:0);}if(t<b->revT)return keysTo(b,yaw,-x+z*.6f,-z-x*.6f,1);return keysTo(b,yaw,x*g,z*g,1)|(k&K_BOOST);}
// ---- the hand: off by an error that wanders, is large on a new target and grows with how fast that crosses its view
static V3 off(Match*m,int i,BotP*b,V3 c,float D,V3 u){float ax=AX[b->skill];if((m->n+i)%6==0){float k=mexp(-.4f);b->ew*=mexp(-.25f);float s=sq(1-k*k),r[6];for(int j=0;j<6;j++)r[j]=rnd(m);b->ex=b->ex*k+s*(r[0]+r[1]+r[2]-1.5f)*2;b->ey=b->ey*k+s*(r[3]+r[4]+r[5]-1.5f)*2;}
  float w=len(cross(c,u))/D/D,e=(.009f+mn(.09f,.045f*w)+b->ew)*ax*D,l=sq(c.x*c.x+c.z*c.z);if(l<.01f)return V(0,0,0);V3 r=V(-c.z/l,0,c.x/l),q=cross(r,mul(c,1/D));return add(mul(r,b->ex*e),mul(q,b->ey*e*.6f));}
// bombs of its own: when to let them go up
static void bombs_(Match*m,int i,BotP*b){float t=m->t;if((m->n+i*3)%6||!C(C_sticky))return;int hot,kill,all,L[2],n=gunsOf(m,i,L),st=0;for(int j=0;j<n;j++)st|=L[j]==W_sticky;if(!st)return;if(b->dueT)return;float v=bombVal(m,i,&hot,&kill,&all);int a=waOf(m,i,W_sticky),c=0;float d0=0;for(int j=0;j<NBOMB;j++){const Bomb*q=&m->g.b[i][j];if(q->ob.on&&t>=q->t+.1f){if(!c)d0=q->dmg;c++;}}
  GunS s=gunStats(m,i,W_sticky);float r=rnd(m);if(a==C_hair){if(v>d0*.55f)b->dueT=t;}else if(v>30&&(kill||(a==C_field&&all>=2)||(a==C_batter&&(v>d0*mn(3,c*.8f)||c>4))||(a!=C_batter&&v<b->val*.85f)||(all>=mn(4,c)&&(c>2||clipOf(m,i,&s)<1))))b->dueT=t+(b->skill>1?.02f:.08f+r*.2f);b->val=v;}
// ---- the finger. Fights with the weapon that does most from here. 1: the crosshair is on someone
static int shoot(Match*m,int i,Veh*v,In*in,int was){Player*p=&m->p[i];BotP*b=&p->b;float t=m->t,r;V3 o=v?V(v->p.x,v->p.y+VD[v->type].half[1]+.6f,v->p.z):add(p->p,V(0,1.65f,0)),s,mv=v?v->v:p->v;GunP*g=&p->g;int wk=gunOf(m,i),z=v&&mvOf(m,i)==C_grapple?K_ZOOM:0;
  if(b->T.k&&gone_(m,b->T)){b->T.k=0;b->aqT=0;}if(t>=b->aqT){Tgt w=b->T;lookFor(m,i,v,o);if(b->T.k&&!same(w,b->T))b->ew=.07f;}
  bombs_(m,i,b);if(b->dueT&&t>=b->dueT){if(!bombReady(m,i)||b->dueT+1<t){b->dueT=0;b->val=0;}else if(wk!=W_sticky){if(t>b->gwT){b->swL=1;b->gwT=t+.3f;}}else if(!was){in->k|=K_FIRE|z;b->dueT=0;b->val=0;return 0;}else return 0;}
  if((p->safe>t||(v&&v->safe>t))&&b->dg)return 0;
  // the saw comes home: caught well, it goes out again at once
  int home=0;if(C(C_disc)){const Disc*q=&m->g.d[i];home=!q->ob.on||q->md==2;if(home&&b->dout){float a=rnd(m);int jug=waOf(m,i,W_disc)==C_juggle;b->dcT=a<(b->skill>1?.95f:b->skill?jug?.95f:.85f:jug?.45f:.25f)?0:t+WD[W_disc].hotT;}b->dout=!home;if(!home&&wk==W_disc&&!was&&!q->ret&&!q->rc&&q->path>b->dcD+(q->a==C_halt?-2:q->a==C_tnt?1:b->one?2:12))in->k|=K_FIRE|z;} // past its target it is called back
  // something that isn't a rival: a barrel beside the target, a mine or a bomb on the ground
  if(t<b->atT&&wk<=W_flame&&spot(m,b->at,&s,&r)){aimTo(m,i,in,s);in->k|=K_FIRE|z;return 1;}
  if(!b->T.k){if(t>b->mnT&&wk<=W_flame){b->mnT=t+.3f;Tgt L[40],B={0,0,0};float D=30;int n=foes(m,i,o.x,o.z,30,1<<T_MINE,L,40);for(int j=0;j<n;j++)if(spot(m,L[j],&s,&r)&&fab(s.y-o.y)<13){float l=dxz(s.x,s.z,o.x,o.z);if(l<D){D=l;B=L[j];}}if(B.k){b->at=B;b->atT=t+.25f;}}
    return 0;}
  if(!spot(m,b->T,&s,&r))return 0;Seen q=seen(m,b->T);V3 c=wv(s,o);float D=mx(len(c),.5f),ax=AX[b->skill];int cur=b->ng>1&&g->gs?1:0,k=b->T.k;
  if(b->ng>1&&t>b->gwT&&b->g[cur].k==wk){float S[2];for(int j=0;j<2;j++)S[j]=dps(b->g+j,ax,D,q.r,k)*(1-cl((g->ready[b->g[j].k]-t)/1.5f,0,.6f));if(S[1-cur]>S[cur]*1.25f){b->swL=1;b->gwT=t+1;b->shT=t+.3f;}}
  const BotG*W=b->g+cur;int go=W->k==wk&&dps(W,ax,D,q.r,k)>=8&&t>=b->shT;V3 e=off(m,i,b,c,D,sub(q.u,mv)),P=add(s,e),st=mul(sub(k==T_VEH?q.u:V(0,0,0),mv),DT);float rdy=g->ready[wk]-t;
  if(go&&rdy<=0&&t>=b->iT){b->iT=t+1/mn(W->rate,W->k==W_flame?5:6);float a=rnd(m);if(D>12&&a<.06f&&wk<=W_flame)for(int j=0;j<NBM;j++){const Boom*x=&m->w.bm[j];if(x->ob.on&&!(x->fuse>0)&&dxz(x->p.x,x->p.z,s.x,s.z)<6&&dxz(x->p.x,x->p.z,o.x,o.z)>11){b->at=(Tgt){T_BARREL,0,(u16)j};b->atT=t+.25f;break;}}
    if(a>.94f&&wk<=W_flame){for(int h=0;h<NP;h++)if(h!=i&&m->p[h].ca[C_sticky])for(int j=0;j<NBOMB;j++){const Bomb*x=&m->g.b[h][j];if(!x->ob.on||x->fl||x->hull||x->on.k!=T_GROUND||t<x->t+2||dxz(x->p.x,x->p.z,o.x,o.z)>24||!open_(m,o,add(x->p,V(0,.3f,0)),1))continue;aimTo(m,i,in,x->p);in->k|=K_FIRE|z;return 1;}}}
  if(v&&(wk==W_launcher||(W->lob&&wk==W_flame))){ // an arc: where it has to start so that it comes down there. The error is where it lands: one sees that spot
    float v0=W->v0>0?W->v0:44,lf=W->lift,gr=W->grav/2,lx=c.x/D,lz=c.z/D,ex=e.x+lx*e.y*1.7f,ez=e.z+lz*e.y*1.7f,T=D/v0;V3 d=c;for(int n=0;n<4;n++){V3 a=V(c.x+q.u.x*T+ex,c.y+(k==T_UNIT&&!UD[m->u[b->T.i].type].air?-.5f:0)+gr*T*T,c.z+q.u.z*T+ez),u=sub(mul(a,1/mx(T,.02f)),add(mul(mv,.6f),V(0,lf,0)));float l=len(u);d=mul(u,1/mx(l,.1f));T*=cl(l/v0,.5f,2);}
    P=add(o,mul(d,groundRay(o,d,84,1.5f)));aimTo(m,i,in,add(P,st));if(!go)return 1;if(wk==W_launcher){if(!was||rdy>0)in->k|=K_FIRE|z;}else in->k|=K_FIRE|z;return 1;}
  if(wk==W_disc){float T=D/WD[W_disc].spd,h=(b->skill>1?.008f:b->skill?.045f:.08f)*D;P=V(s.x+q.u.x*T+b->ex*h*.29f,s.y,s.z+q.u.z*T+b->ey*h*.29f);if(home){b->dcD=D;b->one=k!=T_UNIT||b->Tn<2;}aimTo(m,i,in,add(P,st));if(go&&home&&t>=b->dcT&&!was)in->k|=K_FIRE|z;return 1;}
  if(wk==W_sticky){int bat=waOf(m,i,W_sticky)==C_batter;float T=D/(W->sp+2),h=(.6f+D*.045f)*(b->skill>1?.2f:b->skill?1:1.7f);if(k==T_VEH&&!bat&&((m->n>>5)+i)&1&&waOf(m,i,W_sticky)!=C_hair&&waOf(m,i,W_sticky)!=C_weight)T+=.7f;P=V(s.x+q.u.x*T+b->ex*h*.6f,s.y,s.z+q.u.z*T+b->ey*h*.6f);if(T>D/(W->sp+2)+.1f&&!(k==T_VEH&&VD[m->v[b->T.i].type].heli))P.y=hfast(P.x,P.z);aimTo(m,i,in,add(P,st));
    if((go||bat)&&!b->dueT&&(was||!bombReady(m,i)||b->val<=30))in->k|=K_FIRE|z;return 1;}
  if(wk==W_swarm){aimTo(m,i,in,add(s,st));if(!go&&!was)return 1;if(!was){if(rdy>0)return 1;GunS S=gunStats(m,i,W_swarm);float a=rnd(m);b->dh=mx(1,b->skill>1?S.tubes:S.tubes-ifl(a*3));b->swB=t+S.lock*(b->dh+.8f)*1.3f+.5f;in->k|=K_FIRE|z;return 1;}if(g->nlk&&!g->lkC.k)b->swB=mn(b->swB,t+.25f);if(g->nlk<b->dh&&t<b->swB)in->k|=K_FIRE|z;return 1;}
  if(wk==W_arc){P=add(P,V(0,k==T_UNIT&&!UD[m->u[b->T.i].type].air?UD[m->u[b->T.i].type].h*.5f-1:0,0));P=add(P,mul(e,b->skill>1?0:.5f));if(g->arOh||g->arRest)go=0;}
  aimTo(m,i,in,add(P,st));if(go)in->k|=K_FIRE|z;return 1;}
// ---- specials: what for, then the crosshair on it until the dart can go
static void items(Match*m,int i,Veh*v){Player*P=&m->p[i];BotP*b=&P->b;const u8*I=P->inv;float t=m->t;V3 p=v->p,c=map.core[i];int gra=mvOf(m,i)==C_grapple,any=0;for(int j=0;j<7;j++)any|=I[j];if(!any&&!gra)return;Tgt W={0,0,0},K=W,cr=W,q=W;int nc=0;
#define TK_(k_,g_,i_) (Tgt){k_,g_,(u16)(i_)}
  if(any){float cd=dxz(c.x,c.z,p.x,p.z);(void)cd;NEARU(m,c.x,c.z,110,k){const Unit*e=&m->u[k];if(e->o==i||e->o==NEU||!unitOk(e))continue;float D=dxz(ux(m,e),uz(m,e),c.x,c.z);if(D<60){nc++;cr=TK_(T_UNIT,e->gen,k);}if(e->type==U_boss&&e->to==i&&D<110)W=TK_(T_UNIT,e->gen,k);}
    NEARU(m,p.x,p.z,90,k){const Unit*e=&m->u[k];if(e->o==i||!unitOk(e))continue;float D=dxz(ux(m,e),uz(m,e),p.x,p.z);if(e->type==U_boss&&D<90)W=TK_(T_UNIT,e->gen,k);if(e->o==NEU&&e->type!=U_gunner&&UD[e->type].mass>50&&e->hp>700&&D<80)K=TK_(T_UNIT,e->gen,k);}}
#define DW_(T) ({V3 _q;float _r;spot(m,T,&_q,&_r)?dxz(_q.x,_q.z,p.x,p.z):999;})
#define CAR_(lo_,hi_,see_) q.k=0;for(int k=0;k<NV&&!q.k;k++){const Veh*o=&m->v[k];if(!o->ob.on||o->o==i||!o->driver||guarded(m,o))continue;float D=dxz(o->p.x,o->p.z,p.x,p.z);if(D<hi_&&D>lo_&&(!see_||open_(m,V(p.x,p.y+1.1f,p.z),o->p,1)))q=TK_(T_VEH,o->gen,k);}
#define THROW_(j,T) {b->dt=T;b->dk=(j)+1;b->dtT=t+4;return;}
  float cd=dxz(c.x,c.z,p.x,p.z);
  for(int j=I_METEOR;j<=I_NOVA;j++)if(I[j]){int r=-1;if(t>300)for(int k=0;k<m->w.nrv[i]&&r<0;k++){int o=m->w.rv[i][k];float D=dxz(map.core[o].x,map.core[o].z,p.x,p.z);if(alive(m,o)&&D<140&&D>60)r=o;}CAR_(52,130,0)if(W.k&&DW_(W)>50)THROW_(j,W)if(nc>4&&cd>50)THROW_(j,cr)if(q.k&&rnd(m)<.4f)THROW_(j,q)if(r>=0&&j==I_METEOR)THROW_(j,TK_(T_CORE,0,r))}
  if(I[I_GRAV]){CAR_(32,90,0)if(q.k&&rnd(m)<.5f)THROW_(I_GRAV,q)if(nc>4&&cd>30)THROW_(I_GRAV,cr)}
  if(gra&&t>b->grT&&!m->mv.r[i].ob.on){CAR_(14,85,1)if(q.k){b->grT=t+7;b->ropeT=t+1.5f;b->rope=1;b->dt=q;b->dk=0;return;}}
  if(I[I_EMP]&&(W.k||K.k)){Tgt T=W.k?W:K;V3 s;float r;if(spot(m,T,&s,&r)&&!inField(m,s,255))THROW_(I_EMP,T)}
  if(I[I_MINES]){V3 f=fwd_(v->q);int lay=0;if(W.k){V3 s;float r;const Unit*e=&m->u[W.i];if(spot(m,W,&s,&r)){V3 w=wv(p,s);float D=sq(w.x*w.x+w.z*w.z),u=sq(e->vx*e->vx+e->vz*e->vz);lay=D<60&&u>2&&w.x*e->vx+w.z*e->vz>D*u*.7f&&D>6;}} // the walker comes this way
    if(!lay&&v->speed>9)for(int k=0;k<NV&&!lay;k++){const Veh*o=&m->v[k];if(!o->ob.on||o->o==i||!o->driver)continue;lay=dxz(o->p.x,o->p.z,p.x,p.z)<26;}(void)f;if(lay){b->dk=I_MINES+1;b->dtT=t+1;return;}}
  if(I[I_STRIKE]){Car a=carAt(t,2);if(gunners(m)&&dxz(a.x,a.z,p.x,p.z)<90)THROW_(I_STRIKE,TK_(T_TRAIN,0,2))int s=t>420?strikeOn(m,i):-1;Tgt T=W.k?W:nc>5?cr:K.k?K:s>=0&&alive(m,s)&&dxz(map.core[s].x,map.core[s].z,p.x,p.z)<90?TK_(T_CORE,0,s):TK_(0,0,0);if(T.k){b->sb=-1;THROW_(I_STRIKE,T)}}}
// the crosshair is on it: does the dart find it. 1: it aims, 2: thrown
static int throw_(Match*m,int i,Veh*v,In*in){Player*P=&m->p[i];BotP*b=&P->b;int k=b->dk-1;float r;V3 s;if(k<0)return 0;if(m->t>b->dtT||!P->inv[k]){b->dk=0;return 0;}if(k==I_MINES){in->act=A_MINES;in->arg=0;b->dk=0;return 0;}
  if((m->n+i)%6>1)return 0;if(b->dt.k==T_TRAIN){if(!tagSpot(m,b->dt,&s)){b->dk=0;return 0;}s.y-=1;}else{if(!spot(m,b->dt,&s,&r)){b->dk=0;return 0;}if(b->dt.k==T_UNIT&&!UD[m->u[b->dt.i].type].air)s.y+=UD[m->u[b->dt.i].type].h/2-1;}
  float D=dxz(s.x,s.z,v->p.x,v->p.z);if(D>190)s.y-=(D-190)*(D-190)*.0003f;if((m->n+i)%6==0&&!open_(m,add(v->p,V(0,3.5f,0)),s,1))return 0;aimTo(m,i,in,sub(s,mul(v->v,DT)));if((m->n+i)%6==0)return 1;setAim(m,i,*in);Tag T;if(tagAim(m,i,P->aim.o,P->aim.d,DARTR,0,&T)&&T.t.k==b->dt.k&&(T.t.i==b->dt.i||T.t.k==T_TRAIN)){in->act=A_DART;b->dk=0;}return 1;}
// ---- the fist: at a rival or a big unit in front of it, or down a long straight road. And the rope: at whoever it wants closer
static int punch(Match*m,int i,Veh*v,In*in,int was){Player*P=&m->p[i];BotP*b=&P->b;float t=m->t,r;V3 p=v->p,s;if(mvOf(m,i)!=C_grapple||v->empT>t){b->pun=b->rope=0;return 0;}
  if(b->rope){int on=m->mv.r[i].ob.on;if(t>b->ropeT||!spot(m,b->dt,&s,&r)||(b->rope>1&&!on&&t>b->ropeT-1.2f)){b->rope=0;return 0;}V3 w=wv(s,p);if(len(w)<6+len(v->v)*.06f){b->rope=0;return 0;}aimTo(m,i,in,add(s,mul(sub(b->dt.k==T_VEH?m->v[b->dt.i].v:V(0,0,0),v->v),DT)));in->k|=K_ALT;b->rope=2;return 1;}
  if(b->pun==2){if(t>b->fiB+.35f)b->pun=0;else{face(in,b->lpY,b->lpP);return 1;}}V3 f=fwd_(v->q);
  if(!b->pun){if(t<b->fiT||P->mp.puT>t||b->lpS)return 0;b->fiT=t+.25f;Tgt T={0,0,0};float w=62;for(int k=0;k<NV;k++){const Veh*q=&m->v[k];if(!q->ob.on||q->o==i||!q->driver||guarded(m,q))continue;V3 d=wv(q->p,p);float l=len(d);if(l<w&&l>9&&dot(d,f)>l*.3f&&open_(m,V(p.x,p.y+1.1f,p.z),q->p,1)){w=l;T=TK_(T_VEH,q->gen,k);}}
    if(!T.k)NEARU(m,p.x,p.z,w,k){const Unit*e=&m->u[k];if(e->o==i||!unitOk(e)||!(WT[e->type]>0))continue;V3 q=V(ux(m,e),e->y+1,uz(m,e)),d=wv(q,p);float l=len(d);if(l<w&&l>9&&dot(d,f)>l*.3f&&open_(m,V(p.x,p.y+1.1f,p.z),q,1)){w=l;T=TK_(T_UNIT,e->gen,k);}}
    P2 q;if(!T.k&&v->ground&&!onIce(v)&&b->mv==MV_GO&&v->fwd>9&&b->og<200&&wayPt(b,b->k,&q)){float X=wr(q.x-p.x),Z=wr(q.z-p.z),l=sq(X*X+Z*Z);if(l>30&&X*f.x+Z*f.z>l*.96f){T.k=T_GROUND;b->iq=q;}}
    if(!T.k)return 0;float a=rnd(m);b->lk=T;b->fiC=t+(T.k==T_GROUND?.3f+a*.3f:.5f+a*.5f);b->fiB=t;b->pun=1;}
  V3 d,u=V(0,0,0);if(b->lk.k==T_GROUND){d=V(wr(b->iq.x-p.x),0,wr(b->iq.z-p.z));d.y=len(d)*.12f;}else{if(gone_(m,b->lk)||t>b->fiB+2.5f){b->pun=0;in->k|=was?K_ZOOM|K_FIRE:0;return was;}Seen q=seen(m,b->lk);u=q.u;d=wv(add(q.p,V(0,b->lk.k==T_UNIT?1:0,0)),p);d=add(d,mul(u,len(d)/55));}
  float l=len(d);b->lpY=matan2(-d.x,-d.z);b->lpP=matan2(d.y,sq(d.x*d.x+d.z*d.z));face(in,b->lpY,b->lpP);if(t>=b->fiC&&(b->lk.k==T_GROUND||l<56)&&was){b->pun=2;b->fiB=t;float a=rnd(m);b->fiT=t+1+a*3+1.5f;return 1;}in->k|=K_FIRE;return 1;}
// ---- ice: laid straight at a far goal. Up, along about 11 m high, down onto dry land
static int iceWay(Match*m,int i,Veh*v,In*in){Player*P=&m->p[i];BotP*b=&P->b;float t=m->t;V3 p=v->p;P2 q;if(mvOf(m,i)!=C_ice||VD[v->type].heli)return 0;
  if(!b->lay){if(t<b->icT)return 0;b->icT=t+.5f;int n=wayN(b),g=b->goal;V3 f=fwd_(v->q);if(!n||!v->ground||onIce(v)||v->empT>t||b->mv!=MV_GO||v->fwd<10||(b->og>=200&&g>=200&&g<400)||(g>=100&&g<200&&map.site[g-100].k==4)||!wayPt(b,n-1,&q)||(P->in.k&K_B))return 0;float D=D2(p,q),X=wr(q.x-p.x),Z=wr(q.z-p.z);if(D<95||X*f.x+Z*f.z<D*.6f)return 0;float a=rnd(m);b->lay=1;b->icB=t;b->iq=q;b->ice0=p;b->icN=mn(D-55,90+a*110);}
  int s=P->mp.lay-1,on=s>=0&&m->mv.ice[s].ob.on&&m->mv.ice[s].np>0;float T=t-b->icB,yaw=0;V3 e=p;if(on){const Ice*I=&m->mv.ice[s];e=icePt(m,s,I->np-1);yaw=I->yaw;}
  if(P->mp.end||T>12||(T>.8f&&!onIce(v))||v->empT>t){float a=rnd(m);b->lay=0;b->icT=t+(5+a*7)*cdOf(m,i);noWay(m,b);return 0;}
  in->k|=K_ALT|K_F;V3 F=V(-msin(yaw),0,-mcos(yaw));float w=.32f;if(on){float a=ang(yawTo(e,b->iq.x,b->iq.z)-yaw)*3;b->dz+=mn(fab(a),1);if(b->dz>=1){b->dz-=1;in->k|=a>0?K_L:K_R;}
    float X=e.x+F.x*25,Z=e.z+F.z*25;int dn=(dxz(p.x,p.z,b->ice0.x,b->ice0.z)>b->icN||D2(e,b->iq)<50)&&hfast(X,Z)>.8f;w=cl(((dn?-6:11)-(e.y-mx(hfast(e.x,e.z),0)))/18,-.28f,.32f);if((m->n+i)%6==0)b->sho=ray(m,add(e,V(0,1.5f,0)),norm(add(F,V(0,mx(w,0),0))),26,R_STAT,0,0)<25.9f;if(b->sho)w=.55f;}
  face(in,on?yaw:matan2(-fwd_(v->q).x,-fwd_(v->q).z),(w-.1f)/1.3f);return 1;}
// ---- missiles on their way to it: about when they arrive it turns off, the better it is the more often
static int dodge(Match*m,int i,Veh*v,int k){BotP*b=&m->p[i].b;float t=m->t,T;if((m->n+i)%3==0){int q=inbound(m,(Tgt){T_VEH,v->gen,(u16)(v-m->v)},&T);if(q&&T<=1.25f){const Miss*x=&m->g.m[q-1];if(b->swk!=q){b->swk=q;float a=rnd(m),c=rnd(m),e=rnd(m);b->swdT=a<(b->skill>1?.95f:b->skill?.65f:.3f)?t+.15f+c*(b->skill>1?.08f:.3f):1e9f;V3 f=fwd_(v->q);b->sd=(f.x*x->d.z-f.z*x->d.x>0?1:-1)*(e<.3f?-1:1);}b->sj=1;}else{b->sj=0;b->swk=0;}}
  if(!b->sj||t<b->swdT)return k;if(v->type>=V_ball&&v->type!=V_mech)return b->sd<0?(k&~K_R)|K_L:(k&~K_L)|K_R;return(k&~(K_L|K_R|K_B))|K_F|(b->sd<0?K_L:K_R);}
// cards that want it to stand still: it does for a few seconds when it has a target and isn't under fire
static int still(Match*m,int i,Veh*v,int k){BotP*b=&m->p[i].b;float t=m->t,r;V3 s;static const u8 H[4]={C_fort,C_gship,C_siegem,C_battery};int c=0;if(!b->T.k||onIce(v))return k;for(int j=0;j<4;j++)if(C(H[j])&&(CD[H[j]].t!=CT_va||CD[H[j]].q==v->type)&&(CD[H[j]].t!=CT_wa||WC[gunOf(m,i)]==CD[H[j]].q||CD[H[j]].q==gunOf(m,i)))c=1;if(!c||!spot(m,b->T,&s,&r))return k;
  int at=m->p[i].g.gs&&b->ng>1,near=dxz(s.x,s.z,v->p.x,v->p.z)<b->g[at].bot,hot=t-b->dmT<.6f&&!C(C_fort)&&!C(C_gship);if(t>b->nsT&&near&&!hot&&(v->ground||VD[v->type].heli)){float a=rnd(m);b->nsT=t+7+a*3;b->stlT=t+4;}if(t<b->stlT&&near&&!hot){b->ktT=b->stT=t;return(k&~(K_F|K_L|K_R|K_B|K_BOOST|K_JUMP))|(!VD[v->type].heli&&v->fwd>1?K_B:0);}return k;}
void botInit(Match*m,int i){BotP*b=&m->p[i].b;zero(b,sizeof*b);b->skill=1;b->sb=-1;b->og=b->goal=-1;b->od=1;b->dmT=-9;b->TT=-9;b->fd=30;}
// a card from the hand: at random, but never one that does nothing here, and gladly one that makes a combination
void botPick(Match*m,int i){Player*p=&m->p[i];BotP*b=&p->b;float t=m->t;Tok T=tokOf(m,i);if(T.k==0xff){b->pkT=0;return;}if(b->pkT<=0){float a=rnd(m);b->pkT=t+1+a*2;}if(t<b->pkT||!p->offK)return;int n=p->offN,L[8],c=0;const u8*O=p->off;if(n>8)n=8;
  if(rerollOk(m,i)){int go=0;if(T.k==CT_kit){go=1;for(int j=0;j<n;j++)go&=CD[O[j]].t==CT_kit&&!CD[O[j]].q&&!C(O[j]);}else if(T.k==CT_wa||T.k==CT_va){int has=0;for(int j=0;j<n;j++)has|=cardMore(m,i,O[j])>0;if(!has)for(int k=1;k<C_N&&!go;k++)if(CD[k].t==T.k&&cardFits(m,i,k,T)&&cardMore(m,i,k)>0){go=1;for(int j=0;j<n;j++)go&=O[j]!=k;}}if(go){order(m,i,A_REROLL,0);return;}}
  b->pkT=0;for(int j=0;j<n;j++){int k=O[j];if(T.k==CT_mv&&k!=C_grapple&&k!=C_ice)continue;if(T.k==CT_wa&&n>1&&CD[k].nb)continue;if(T.k==CT_gun&&p->ln>0&&(WD[CW[k]].bot>40)==(WD[gunOf(m,i)].bot>40))continue;L[c++]=k;}
  if(T.k==CT_mv&&!c){float a=rnd(m);cardTake(m,i,a<.5f?C_grapple:C_ice);return;}int G=0;for(int j=0;j<c;j++)G+=cardMore(m,i,L[j])>0;if(G){int d=0;for(int j=0;j<c;j++)if(cardMore(m,i,L[j])>0)L[d++]=L[j];c=d;}
  if(!c){cardSkip(m,i);return;}int g=0;for(int j=c;j--;)if(CD[L[j]].t==CT_gun)g=L[j];float a=rnd(m);cardTake(m,i,T.k==CT_kit&&g&&a<.6f?g:L[irnd(m,c)]);}
// ==== one step: what it presses, where it looks and one order
In bot(Match*m,int i){Player*P=&m->p[i];BotP*b=&P->b;float t=m->t;Veh*v=rideOf(m,i);In in={0};in.yaw=P->in.yaw;in.pit=P->in.pit;int pk=P->in.k,was=!!(pk&K_FIRE);if(!P->alive||P->out)return in;
  if(!v||!v->driver){b->way=0;b->lpS=b->pun=b->rope=b->lay=b->trI=b->spin=0;b->dk=0;b->hp0=0;if(t>=P->bikeAt){in.act=A_RIDE;return in;} // on foot: home, and shoot on the way
    int a=shoot(m,i,0,&in,was);if(b->swL){b->swL=0;in.act=A_SWAP;}V3 c=map.core[i];float X=wr(c.x-P->p.x),Z=wr(c.z-P->p.z),l=sq(X*X+Z*Z);if(l<14)return in;float y=in.yaw*(2*PI/65536);if(!a){y=matan2(-X,-Z);face(&in,y,0);}in.k|=keysTo(b,y,X/l,Z/l,1)|K_BOOST;return in;}
  const VehT*d=&VD[v->type];if(v->hp<b->hp0-.01f)b->dmT=t;b->hp0=v->hp;
  if(((m->n+i)&3)==0)brain(m,i,v);if(t>=b->iqT){b->iqT=t+2;if(!b->dk)items(m,i,v);}
  int a=0,busy=0;if(b->lay||mvOf(m,i)==C_ice)busy=a=iceWay(m,i,v,&in);if(!a)busy=a=punch(m,i,v,&in,was);if(!busy){a=b->dk?throw_(m,i,v,&in):0;if(!a)a=shoot(m,i,v,&in,was);else if(was&&(gunOf(m,i)==W_launcher||gunOf(m,i)==W_swarm))in.k|=K_FIRE;}
  if(v->ground)b->trI=0;int k=0;if(b->lay){}else if(onIce(v))k=K_F;else if(v->mv.pw==2)k=v->ground?steer(m,i,v)&~K_JUMP:0;
  else if(d->heli)k=heli(m,i,v,&in,&a);else if(v->type==V_ball)k=ball(m,i,v,&in,&a);else if(v->type==V_hover)k=hover(m,i,v,&in,&a);else if(v->type==V_mech)k=mech(m,i,v,&in,&a);
  else{if(v->ground)k=steer(m,i,v);else{k=trick(m,i,v);if(C(C_rocketb)&&v->boost>.4f&&v->v.y<2)k|=K_BOOST;}if(v->type==V_car&&C(C_shockb)&&v->boost>.15f&&v->ground&&t>=m->r.p[i].s[S_shockb].t&&near_(m,i,v->p,12,1))k=(k&~K_B)|K_F|K_BOOST;if(!a&&!busy){V3 f=fwd_(v->q);face(&in,matan2(-f.x,-f.z),-.05f);}}
  if(!b->lay){if(v->type!=V_mech||!b->lpS)k=dodge(m,i,v,k);k=still(m,i,v,k);}in.k|=k;if(v->ground||d->heli||b->mv==MV_STOP)unstick(m,i,v);if(b->mv==MV_STOP||b->mv==MV_NO||b->qr>0)b->stT=t;
  if(a==2&&in.k&K_FIRE&&!busy){int w=gunOf(m,i);if(!was||(w!=W_launcher&&w!=W_swarm))in.k&=~K_FIRE;}else if(a==2&&was&&(gunOf(m,i)==W_launcher||gunOf(m,i)==W_swarm))in.k|=K_FIRE; // it looks elsewhere for a moment: nothing leaves the tube
  // a hurt ride out of the fight is swapped for a new one, as often as it can be had
  if(!in.act){if(b->swL){b->swL=0;in.act=A_SWAP;}else if(t>=P->bikeAt&&((v->hp<v->maxHp*.5f&&(v->ground||d->heli)&&t-b->dmT>4&&t>b->qT&&v->type==vehOf(m,i))||b->ride)){b->ride=0;b->qT=t+d->qt*cdOf(m,i)/(1+.3f*R(m,i,C_gears))+4;in.act=A_RIDE;b->way=0;}}
  b->ride=0;return in;}
