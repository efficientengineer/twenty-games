// specials thrown with the dart rifle, what they do where they stick, mine strips, and the guns on roofs
#include "game.h"
static const u8 SPC[C_N]={[C_strike]=1,[C_emp]=2,[C_mines]=3,[C_grav]=5,[C_meteor]=6,[C_nova]=7};
static const float SPT[7]={45,28,22,0,26,40,34};
#define BAND .6f
#define REARM 25.f
int spItem(const Match*m,int i){return SPC[spOf(m,i)]-1;}
SF_(int) up_(const Strike*s){return s->p.y>map.SKY-5;}
SF_(float) flat_(float x,float z){return mx(hfast(x,z),0);}
SF_(int) same(Tgt a,Tgt b){return a.k==b.k&&a.i==b.i;}
SF_(int) footOn(const Match*m,int i){const Player*p=&m->p[i];return p->alive&&!p->out&&p->veh<0;}
// is it mine to move here: a guessing machine moves only its own player
SF_(int) moves(const Match*m,const Veh*v){return v->ob.on&&(!m->pred||m->p[m->me].veh==v-m->v);}
SF_(void) loose(Match*m,Veh*v,float t,float vmax){float a=m->t+t;if(v->softT<a-.05f||v->softT>a||v->softV!=vmax){v->softT=a;v->softV=vmax;}}
// ---- the dart rifle. The picture bends down past 190 m, so sight lines bend with it. Close to the crosshair is close enough, more so far away
SF_(float) bend(float D){return D>190?(D-190)*(D-190)*.0003f:0;}
static float sight(V3 o,V3 d,float max){float h=sq(d.x*d.x+d.z*d.z);for(float t=2;t<max;t+=t<40?1:2)if(o.y+d.y*t+bend(t*h)<hfast(o.x+d.x*t,o.z+d.z*t))return t;return max;}
// the train as it is seen: far away it hangs lower
static float trainB(Match*m,V3 o,V3 d,float max,Tgt*t){float b=1e9f;for(int i=0;i<4;i++){Car c=carNow(m,i);b=mn(b,dxz(c.x,c.z,o.x,o.z));}t->k=0;if(b>max+9)return 1e9f;o.y+=bend(b);float x=train_ray(m,o,d,max,t);if(x>=max){t->k=0;return 1e9f;}return x;}
static float wall(Match*m,V3 o,V3 d,float max){float l=mn(max,190),w=ray(m,o,d,l,R_SOLID,0,0);Tgt t;if(w>=l)w=1e9f;return mn(w,trainB(m,o,d,max,&t));}
typedef struct{float q;Tgt t;V3 p,X;}Cand;
int tagAim(Match*m,int i,V3 o,V3 d,float max,int all,Tag*T){T->nv=0;float gone=0;float hk=R(m,i,C_cable);int me=m->p[i].veh;
  for(int hop=0;hop<5;hop++,T->nv=hop*2){Tgt L[MAXU+NV+NP+NP];Cand C[32];int nc=0,n=foes(m,all?-1:i,o.x,o.z,max,F_ALL|1<<T_CORE,L,MAXU+NV+NP+NP);
    int nb=all==1?NBM:0;for(int j=0;j<n+nb;j++){Tgt t=j<n?L[j]:(Tgt){T_BARREL,0,j-n};V3 p;float rr,hh,sr;int air=0;
      if(t.k==T_UNIT){const Unit*e=&m->u[t.i];const UnitT*E=&UD[e->type];air=E->air>0;p=V(ux(m,e),e->y+(air?0:E->h/2),uz(m,e));rr=E->r*1.15f;hh=air?E->r:E->h/2;}
      else if(t.k==T_VEH){if(t.i==me)continue;const Veh*v=&m->v[t.i];p=v->p;p.y+=.2f;rr=VD[v->type].half[2]*.75f;hh=VD[v->type].half[1]+.5f;air=VD[v->type].heli&&v->alt>3;}
      else if(t.k==T_FOOT){if(t.i==i)continue;p=m->p[t.i].p;p.y+=.95f;rr=.55f;hh=1;}
      else if(t.k==T_CORE){p=map.core[t.i];p.y+=2.4f;rr=2.1f;hh=3;}
      else{if(!spot(m,t,&p,&sr))continue;rr=1.1f;hh=.9f;}
      float X=wr(p.x-o.x),Z=wr(p.z-o.z),l=X*d.x+Z*d.z+(p.y-o.y)*d.y;if(l<1||l>max+9)continue;float Y=p.y-bend(sq(X*X+Z*Z))-o.y;l=X*d.x+Y*d.y+Z*d.z;if(l<2||l>max)continue;
      float a=l*(all==2?(t.k==T_VEH?air?.05f:.028f:t.k==T_UNIT&&air?.04f:.018f)+.01f*hk:.013f),x=X-d.x*l,z=Z-d.z*l,q=mx(sq(x*x+z*z)/(rr+a),fab(Y-d.y*l)/(hh+a));if(q>=1)continue;
      if(nc==32){if(q>=C[31].q)continue;nc--;}int k=nc++;for(;k&&C[k-1].q>q;k--)C[k]=C[k-1];C[k]=(Cand){q,t,p,V(X,Y,Z)};}
    for(int k=0;k<nc;k++){float l=len(C[k].X),pt;V3 D=mul(C[k].X,1/l);if(all!=2&&portRay(m,o,D,l,&pt)>=0)continue;if(sight(o,D,l-3)<l-3||wall(m,o,D,l)<l-3.5f)continue;T->o=o;T->p=C[k].p;T->D=l+gone;T->t=C[k].t;T->sky=0;return 1;}
    float t=mn(sight(o,d,max),wall(m,o,d,max)),pt;int w=all!=2&&hop<4?portRay(m,o,d,mn(t+1,max),&pt):-1;
    if(w>=0){T->via[hop*2]=wrap(add(o,mul(d,pt)));portGo(m,w,&o,&d);T->via[hop*2+1]=wrap(o);max-=pt;gone+=pt;continue;}
    if(t>=max)return 0;V3 p=add(o,mul(d,t));p.y+=bend(t);T->o=o;T->D=t+gone;T->t=(Tgt){0,0,0};T->sky=0;Tgt h;
    if(trainB(m,o,d,t+.5f,&h)<1e8f)T->t=h;else for(int j=0;j<4;j++){Car c=carNow(m,j);if(dxz(c.x,c.z,p.x,p.z)<c.L/2+1&&p.y>c.y-1)T->t=(Tgt){T_TRAIN,0,j};}
    if(!T->t.k&&p.y>map.SKY-9&&onSky(p.x,p.z))T->sky=1;T->p=p;return 1;}
  return 0;}
int tagSpot(const Match*m,Tgt t,V3*p){float r;if(t.k==T_TRAIN){Car c=carNow((Match*)m,t.i&3);*p=V(c.x,c.y+ROOF,c.z);return 1;}if(t.k==T_FOOT){if(!footOn(m,t.i))return 0;*p=m->p[t.i].p;p->y+=1.4f;return 1;}
  if(t.k==T_VEH){const Veh*v=&m->v[t.i];if(!v->ob.on||v->gen!=t.g)return 0;*p=v->p;p->y+=.8f;return 1;}
  if(t.k!=T_UNIT&&t.k!=T_CORE)return 0;if(!spot(m,t,p,&r))return 0;p->y+=t.k==T_UNIT?UD[m->u[t.i].type].h*.6f:1.5f;return 1;}
// the straight pieces of a dart's way, portals in between
static float legs(const Strike*s,V3 a,V3 b,int k,V3*A,V3*B){float n=0;for(int j=0;j<=s->nv/2;j++){V3 p=j?s->via[j*2-1]:a,q=j<s->nv/2?s->via[j*2]:b;float l=dxz(p.x,p.z,q.x,q.z);if(j==k){*A=p;*B=q;return l;}n+=l;}return n;}
int dartAt(const Match*m,const Strike*s,V3*o){float left=s->at-m->t;if(left<=0)return 0;V3 a=s->a,b=s->t.k?s->m:add(s->p,V(0,.3f,0)),A=a,B=b;a.y+=1.4f;float g=cl(1-left/(s->at-s->t0),0,1)*legs(s,a,b,-1,&A,&B),l;int n=0;
  for(;(l=legs(s,a,b,n,&A,&B))<g&&n<s->nv/2;n++)g-=l;float k=cl(g/(l>0?l:1),0,1);o->x=wr(A.x+wr(B.x-A.x)*k);o->z=wr(A.z+wr(B.z-A.z)*k);o->y=mx(lerp(A.y,B.y,k)+msin(PI*k)*mn(12,s->nv?0:l*.07f),hfast(o->x,o->z)+.4f);return 1;}
// shock marker: a field that follows the marker. Rival units and engines inside stop, and take half as much damage again
int inField(Match*m,V3 p,int o){if(!m->d.ne)return 0;for(int k=0;k<NSTRIKE;k++){const Strike*s=&m->d.s[k];if(s->ob.on&&s->k==I_EMP&&s->ob.o!=o&&m->t>s->at+1&&up_(s)==higher(p.y)&&dxz(p.x,p.z,s->p.x,s->p.z)<SAREA[1])return 1;}return 0;}
// ---- mine strip: five mines side by side, set off by any rival on the ground. It stays for good: each mine arms itself again some seconds after it went off
V3 mineAt(const Mine*M,int j){float x=wr(M->x+mcos(M->a)*(j-2)*4.5f),z=wr(M->z-msin(M->a)*(j-2)*4.5f);return V(x,flat_(x,z),z);}
int mineSpot(const Match*m,int k,V3*p){const Mine*M=&m->d.mi[k/5];if(k>=NMINE*5||!M->ob.on||M->d>>k%5&1)return 0;*p=mineAt(M,k%5);return 1;}
int mineAim(Match*m,int i,float turn,Mine*M){Player*p=&m->p[i];Veh*v=rideOf(m,i);if(!p->alive||p->out||(higher(p->p.y)&&!(v&&VD[v->type].heli)))return 0;V3 f,at=v?v->p:p->p;float d;
  if(v){f=fwd_(v->q);d=VD[v->type].heli?0:-VD[v->type].half[2]-3.5f;}else{f=look(p->yaw,p->pitch);d=cl(groundRay(add(at,V(0,1.65f,0)),f,60,1.5f)*sq(f.x*f.x+f.z*f.z),3,22);}
  float l=sq(f.x*f.x+f.z*f.z);if(l<1e-4f)l=1;M->x=wr(at.x+f.x/l*d);M->z=wr(at.z+f.z/l*d);M->a=matan2(-f.x,-f.z)+turn;return 1;}
// each mine takes 40 damage from a rival's gun or blast and is then gone for good
void mineHurt(Match*m,int k,float d,int by){V3 p;if(m->pred||!mineSpot(m,k,&p))return;Mine*M=&m->d.mi[k/5];int j=k%5;if(M->ob.o==by)return;if((M->hp[j]-=d)<=0){M->d|=1<<j;M->m&=~(1<<j);if(M->d==31)M->t0=m->t;EV(m,E_mine,M->ob.o,.b=1,.p=p);}touch(M);}
void mineBlast(Match*m,V3 p,float r,int by){if(m->pred||!m->d.nm)return;for(int k=0;k<NMINE;k++){Mine*M=&m->d.mi[k];if(!M->ob.on||M->ob.o==by||dxz(M->x,M->z,p.x,p.z)>=r+10)continue;for(int j=0;j<5;j++)if(!(M->d>>j&1)){V3 q=mineAt(M,j);if(dxz(q.x,q.z,p.x,p.z)<r)mineHurt(m,k*5+j,200,by);}}}
SF_(float) size(const Match*m,Tgt t){return t.k==T_UNIT?UD[m->u[t.i].type].r:t.k==T_VEH?VD[m->v[t.i].type].half[2]*.8f:t.k==T_FOOT?.5f:2;}
SF_(V3) feet(const Match*m,Tgt t){if(t.k==T_UNIT){const Unit*e=&m->u[t.i];return V(ux(m,e),e->y,uz(m,e));}return t.k==T_VEH?m->v[t.i].p:t.k==T_FOOT?m->p[t.i].p:map.core[t.i];}
SF_(int) stays(const Match*m,Tgt t){return t.k==T_UNIT&&!UD[m->u[t.i].type].spd;}
static void mineBang(Match*m,int k,int j){Mine*M=&m->d.mi[k];int o=M->ob.o;V3 q=mineAt(M,j);M->m&=~(1<<j);M->r[j]=m->t+REARM;touch(M);EV(m,E_mine,o,.p=q);
  for(int n=0;n<NV;n++){Veh*v=&m->v[n];if(v->ob.on&&v->o!=o&&dxz(v->p.x,v->p.z,q.x,q.z)<6&&fab(v->p.y-q.y)<4)v->v.y+=7;}
  Tgt L[64];int n=foes(m,o,q.x,q.z,6,F_ALL,L,64);for(int a=0;a<n;a++){Tgt t=L[a];if(isAir(m,t)||stays(m,t))continue;V3 p=feet(m,t);float D=dxz(p.x,p.z,q.x,q.z)-size(m,t);if(D>6)continue;hurt(m,t,(t.k==T_UNIT?m->u[t.i].type==U_boss?1100:450:t.k==T_FOOT?110:280)*cl(1.3f-D/6,.3f,1),o,SR_DART);}}
static void mines(Match*m){int nm=0;if(m->d.nm)for(int k=0;k<NMINE;k++){Mine*M=&m->d.mi[k];if(!M->ob.on)continue;for(int j=0;j<5;j++)if(!((M->m|M->d)>>j&1)&&m->t>M->r[j])M->m|=1<<j;if(m->pred){nm++;continue;}
    if(!alive(m,M->ob.o)||(M->d==31&&m->t>M->t0+2)){M->ob.on=0;touch(M);continue;}nm++;
    if(!M->m||m->t<M->t0+1||(m->n+k)%6)continue;Tgt L[96];int n=foes(m,M->ob.o,M->x,M->z,16,F_ALL,L,96);u8 hit=0;
    for(int a=0;a<n;a++){Tgt t=L[a];if(isAir(m,t)||stays(m,t))continue;V3 p=feet(m,t);if(dxz(p.x,p.z,M->x,M->z)>16)continue;float r=size(m,t)+1.7f;for(int j=0;j<5;j++)if((M->m&~hit)>>j&1){V3 q=mineAt(M,j);if(dxz(p.x,p.z,q.x,q.z)<r&&fab(p.y-q.y)<3)hit|=1<<j;}}
    for(int j=0;j<5;j++)if(hit>>j&1)mineBang(m,k,j);}
  if(m->d.nm!=nm)m->d.nm=nm;}
// ---- throwing. arg for a strip: how far it is turned, in steps of .2, signed
void dartOrder(Match*m,int i,int act,int arg){Player*p=&m->p[i];if(m->pred||(act!=A_DART&&act!=A_MINES)||!alive(m,i)||!p->alive||p->out)return;int k=spItem(m,i);
  if(k==I_MINES){Mine M={0};if(!p->inv[k]||!mineAim(m,i,(i8)arg*.2f,&M))return;int a=-1,b=-1,n=0;for(int j=0;j<NMINE;j++){Mine*q=&m->d.mi[j];if(!q->ob.on){if(a<0)a=j;continue;}if(q->ob.o!=i)continue;n++;if(b<0||q->t0<m->d.mi[b].t0)b=j;}if(n>2)a=b;if(a<0)return; // three strips each, the oldest goes
    p->inv[k]--;p->safe=0;M.ob=(Obj){m->d.mi[a].ob.ver+1,1,i};M.m=31;M.t0=m->t;for(int j=0;j<5;j++)M.hp[j]=40;m->d.mi[a]=M;m->d.nm++;EV(m,E_plop,i,.b=I_MINES,.p=V(M.x,flat_(M.x,M.z),M.z));return;}
  Tag T;if(act!=A_DART||k<0||!p->inv[k]||!tagAim(m,i,p->aim.o,p->aim.d,DARTR,0,&T))return;Strike*s=0;for(int j=0;j<NSTRIKE;j++){Strike*q=&m->d.s[j];if(!q->ob.on){s=q;break;}if(!s||q->at<s->at)s=q;}
  p->inv[k]--;p->safe=0;Veh*v=rideOf(m,i);Strike q={0};q.ob=(Obj){s->ob.ver+1,1,i};q.k=k;q.t=T.t;q.a=v?v->p:p->p;q.nv=T.nv;q.drv=255;for(int j=0;j<T.nv;j++)q.via[j]=T.via[j];q.p=V(wr(T.p.x),T.sky?map.SKY:flat_(T.p.x,T.p.z),wr(T.p.z));if(!tagSpot(m,q.t,&q.m)){q.t.k=0;q.m=q.p;}else q.p=q.m;V3 A,B;
  q.t0=m->t;q.at=m->t+cl(1.5f+legs(&q,q.a,q.p,-1,&A,&B)/140,1.5f,4.5f);*s=q;m->d.ns++;}
// specials come back by themselves
static void specials(Match*m){for(int i=0;i<NP;i++){Player*p=&m->p[i];int c=spOf(m,i),j=SPC[c]-1;if(j<0){if(p->spT)p->spT=0;continue;}if(p->inv[j]){if(p->spT)p->spT=0;continue;}if(p->spT&&m->t<p->spT&&(m->n+i)&15)continue;
    float k=cdOf(m,i)/((1+R(m,i,C_over))*(1+.3f*(R(m,i,c)-1)));if(!p->spT){p->dp.k=k;p->spT=m->t+SPT[j]*k;continue;}if(k!=p->dp.k){p->spT=m->t+(p->spT-m->t)*k/p->dp.k;p->dp.k=k;}if(m->t>=p->spT){p->spT=0;p->inv[j]=1;}}}
// ---- meteor and vortex bomb: both drag in everything around, hard, then the first drops a meteor on it and the second throws it all out again; what was thrown is hurt when it lands
typedef struct{float x,z,D;}Rel;
SF_(Rel) rel(V3 C,float px,float pz){float x=wr(C.x-px),z=wr(C.z-pz),D=sq(x*x+z*z),l=D>0?D:1;return(Rel){x/l,z/l,D};}
SF_(int) footIn(const Match*m,const Strike*s,int i){const Player*p=&m->p[i];return footOn(m,i)&&m->t>p->safe&&!(s->t.k==T_FOOT&&s->t.i==i)&&!(s->spare>>i&1)&&(!m->pred||m->me==i);}
SF_(int) wide(const Veh*v){return VD[v->type].mass>3000;}
SF_(void) unpark(Veh*v){if(v->parked){v->parked=0;v->still=0;}}
static void moveU(Unit*e,float x,float z){e->x=wr(e->x+x);e->z=wr(e->z+z);}
static void vortex(Match*m,Strike*s){int me=s->k==I_METEOR;float end=me?4.2f:3.4f,Xr=me?24:38,T=m->t-s->at,Q=SAREA[s->k];V3 C=s->p;
#define TIED(K,I) (s->t.k==K&&s->t.i==(I))
  if(T<end){for(int n=0;n<NV;n++){Veh*v=&m->v[n];if(!moves(m,v)||TIED(T_VEH,n)||fab(v->p.y-C.y)>=45||guarded(m,v))continue;Rel q=rel(C,v->p.x,v->p.z);if(q.D>Q)continue;unpark(v);float w=mn(lerp(26,15,q.D/Q)*(wide(v)?.75f:1)*DT,mx(0,q.D-3)),t=q.D>4?6*DT:0,a=v->p.x+q.x*w-q.z*t,b=v->p.z+q.z*w+q.x*t,dg=hfast(a,b)-hfast(v->p.x,v->p.z);
      v->p=V(wr(a),v->p.y+(VD[v->type].heli?cl(C.y+5-v->p.y,-14,14)*DT:mx(0,dg)),wr(b));loose(m,v,2,6);v->fl=0;}
    for(int i=0;i<NP;i++)if(footIn(m,s,i)){Player*p=&m->p[i];if(fab(p->p.y-C.y)>=30)continue;Rel q=rel(C,p->p.x,p->p.z);if(q.D<Q){float k=mn(q.D*3,lerp(16,6.5f,q.D/Q));p->pull=V(q.x*k-q.z*3,0,q.z*k+q.x*3);}}
    if(m->pred)return;NEARU(m,C.x,C.z,Q,j){Unit*e=&m->u[j];if(!UD[e->type].spd||TIED(T_UNIT,j)||fab(e->y-C.y)>35)continue;Rel q=rel(C,ux(m,e),uz(m,e));if(q.D>Q||q.D<2.5f)continue;float w=(e->type==U_boss?4:e->type==U_brute?11:18)*DT;moveU(e,q.x*w-q.z*w*.3f,q.z*w+q.x*w*.3f);}
    if(!me&&m->t>=s->c){s->c=m->t+.5f;Tgt L[256];int n=foes(m,s->ob.o,C.x,C.z,Q,F_ALL,L,256);for(int a=0;a<n;a++){V3 p=feet(m,L[a]);if(dxz(p.x,p.z,C.x,C.z)<Q&&fab(p.y-C.y)<35)hurt(m,L[a],L[a].k==T_FOOT?4:L[a].k==T_VEH?8:40,s->ob.o,SR_DART);}}
    return;}
  if(s->c<0)return;s->c=-1;int o=s->ob.o;EV(m,E_puff,o,.b=me?I_METEOR:I_NOVA,.c=up_(s),.p=C);float reach=me?Xr+8:Q;
  for(int n=0;n<NV;n++){Veh*v=&m->v[n];if(!moves(m,v)||fab(v->p.y-C.y)>=45||guarded(m,v))continue;Rel q=rel(C,v->p.x,v->p.z);if(q.D>reach)continue;unpark(v);float a=n*2.4f,x=q.D<2?mcos(a):-q.x,z=q.D<2?msin(a):-q.z,k=me?lerp(1,.4f,q.D/reach):lerp(1,.75f,q.D/Q),l=me?20:36;
    v->v=V(x*l*k,(me?11:19)*k,z*l*k);v->w=V(z*3*k,1.5f,-x*3*k);loose(m,v,7,7);v->latJ=1;v->fl=0;v->tw[0]=v->tw[1]=0;if(v->driver)EV(m,E_fling,v->o,.p=v->p);}
  for(int i=0;i<NP;i++)if(footOn(m,i)&&m->t>m->p[i].safe&&(!m->pred||m->me==i)){Player*p=&m->p[i];if(fab(p->p.y-C.y)>=30)continue;Rel q=rel(C,p->p.x,p->p.z);if(q.D>=reach)continue;float l=me?15:24;p->v=V((q.D<.5f?1:-q.x)*l,me?10:17,-q.z*l);p->pull=V(0,0,0);p->ground=0;p->fl=0;p->glide=m->t+7;EV(m,E_fling,i,.p=p->p);}
  if(m->pred)return;float br=me?Xr:14;for(int j=0;j<NBM;j++){V3 p;float r;if(m->w.bm[j].ob.on&&spot(m,(Tgt){T_BARREL,0,j},&p,&r)&&dxz(p.x,p.z,C.x,C.z)<br)lightBarrel(m,j,o,.1f);}if(!up_(s))mineBlast(m,C,me?Xr:12,o);
  Tgt L[384];int n=foes(m,o,C.x,C.z,mx(Q,Xr),F_ALL|1<<T_CORE,L,384);for(int a=0;a<n;a++){Tgt t=L[a];V3 p=feet(m,t);float D=dxz(p.x,p.z,C.x,C.z);if(D>(me?Xr:Q)||fab(p.y-C.y)>(t.k==T_CORE?60:30))continue;
    if(me)hurt(m,t,(t.k==T_CORE?1500:t.k==T_FOOT?400:t.k==T_VEH?950:1900)*(1.1f-.7f*D/Xr),o,SR_DART);else if(t.k!=T_CORE&&m->d.nf<NFLUNG)m->d.f[m->d.nf++]=(Flung){t,o,m->t,D<2?mcos(D*9):wr(p.x-C.x)/D,D<2?msin(D*9):wr(p.z-C.z)/D};}}
// out of the vortex and down again: only landing hurts
static void flungStep(Match*m){for(int i=m->d.nf;i--;){Flung*f=&m->d.f[i];float t=m->t-f->t0,r;V3 s;int hit=t>4.5f,go=f->t.k==T_FOOT?!footOn(m,f->t.i):f->t.k==T_VEH?!m->v[f->t.i].ob.on||m->v[f->t.i].gen!=f->t.g:!spot(m,f->t,&s,&r);if(go){*f=m->d.f[--m->d.nf];continue;}
    int ty=f->t.k==T_UNIT?m->u[f->t.i].type:0;if(f->t.k==T_UNIT){if(UD[ty].spd&&ty!=U_boss&&t<1.2f){float w=(ty==U_brute?16:27)*DT;moveU(&m->u[f->t.i],f->x*w,f->z*w);}else hit=1;}
    else if(t>.4f){V3 q=feet(m,f->t);if(q.y-(q.y>map.SKY-6&&onSky(q.x,q.z)?map.SKY:flat_(q.x,q.z))<(f->t.k==T_FOOT?.5f:1.6f))hit=1;}
    if(hit){Flung g=*f;*f=m->d.f[--m->d.nf];V3 q=feet(m,g.t);hurt(m,g.t,g.t.k==T_FOOT?40:g.t.k==T_VEH?110:ty==U_boss?500:650,g.by,SR_DART);EV(m,E_thud,g.by,.p=q);}}}
// ---- gravity dart: ten seconds of pull toward the marker for everyone, you too. In the outer band (the last 40%) it is weak and speeds you up along the edge instead; leave the band fast and it throws you
typedef struct{V3 n,e;float D,k;int fling,on,no;}Ride;
static Ride ride(Match*m,Band*b,V3 C,V3 p,V3 u,float c0,float c1){float Q=SAREA[I_GRAV],X=wr(C.x-p.x),Z=wr(C.z-p.z),D=sq(X*X+Z*Z);if(D<.1f)D=.1f;Ride r={0};r.n=V(X/D,0,Z/D);V3 e=V(-r.n.z,0,r.n.x);float vt=u.x*e.x+u.z*e.z,sp=sq(u.x*u.x+u.z*u.z);
  if(D>Q){r.no=1;if(b->t){r.fling=b->t>.35f&&m->t-b->l<.2f&&fab(vt)>sp*.35f&&sp>c0;b->t=0;}return r;}if(fab(p.y-C.y)>16){r.no=1;return r;}
  r.D=D;r.k=D/Q;b->l=m->t;b->t=r.k>BAND?b->t+DT:0;r.e=mul(e,vt<0?-1:1);r.on=r.k>BAND&&fab(vt)>c1;return r;}
// it lifts red barrels off their place and drags them in, and where they meet they blow
static void barrelPull(Match*m,Strike*s,V3 C,float Q){Boom*B=m->w.bm;if(!s->c){s->c=1;for(int j=0;j<map.nboom;j++){Boom*b=B+j;if(!b->ob.on||b->fuse||dxz(b->p.x,b->p.z,C.x,C.z)>Q)continue;for(int k=map.nboom;k<map.nboom+KBM&&k<NBM;k++){Boom*q=B+k;int busy=q->ob.on;for(int a=0;a<NTL;a++)if(m->w.tl[a].ob.on&&!m->w.tl[a].k&&(m->w.tl[a].i==k||m->w.tl[a].i==k-map.nboom))busy=1;if(busy)continue;
    b->ob.on=0;b->at=m->t+45;q->p=b->p;q->v=V(0,0,0);q->ob.on=1;q->fuse=0;q->by=255;q->kb=1;q->at=m->t+14;touch(b);touch(q);break;}}}
  int last=m->t>s->at+SLIFE[I_GRAV]-.1f;for(int k=map.nboom;k<map.nboom+KBM&&k<NBM;k++){Boom*b=B+k;if(!b->ob.on)continue;float x=wr(C.x-b->p.x),z=wr(C.z-b->p.z),D=sq(x*x+z*z);if(D>=Q)continue;if(D>1.5f){x=wr(b->p.x+x/D*9*DT);z=wr(b->p.z+z/D*9*DT);b->p=V(x,mx(b->p.y,hfast(x,z)),z);}if(last&&D<5)lightBarrel(m,k,s->ob.o,.02f);}}
static void grav(Match*m,Strike*s){float Q=SAREA[I_GRAV];V3 C=s->p;
  for(int n=0;n<NV;n++){Veh*v=&m->v[n];if(!moves(m,v)||(s->t.k==T_VEH&&s->t.i==n))continue;if(!m->d.g[n].t&&fab(wr(v->p.x-C.x))>Q)continue;if(guarded(m,v))continue;Ride q=ride(m,&m->d.g[n],C,v->p,v->v,17,5);
    if(q.fling){float l=sq(v->v.x*v->v.x+v->v.z*v->v.z),w=mx(l,40);if(l<=0)l=1;v->v=V(v->v.x/l*w,mx(v->v.y,0)+15,v->v.z/l*w);loose(m,v,7,6);v->latJ=1;EV(m,E_fling,v->o,.p=v->p);continue;}if(q.no)continue;
    unpark(v);if(q.on&&len(v->v)<46)v->v=add(v->v,mul(q.e,30*DT));float w=(q.k>BAND?2.5f:lerp(12,8,q.k/BAND))*(wide(v)?.7f:1)*DT,d=mn(w,mx(0,q.D-1.5f)),a=v->p.x+q.n.x*d,b=v->p.z+q.n.z*d;
    v->p=V(wr(a),mx(v->p.y+mx(0,hfast(a,b)-hfast(v->p.x,v->p.z)),0)+(VD[v->type].heli?cl(C.y+3-v->p.y,-6,6)*DT:0),wr(b));}
  for(int i=0;i<NP;i++)if(footIn(m,s,i)){Player*p=&m->p[i];DartP*g=&p->dp;if(!g->g.t&&fab(wr(p->p.x-C.x))>Q)continue;V3 tot=add(p->v,p->pull);Ride q=ride(m,&g->g,C,p->p,V(p->v.x+g->gp.x,0,p->v.z+g->gp.z),9,2.5f);g->gp=V(0,0,0);
    if(q.fling){float l=sq(tot.x*tot.x+tot.z*tot.z);if(l<=0)l=1;p->v=V(-q.n.x*8+tot.x/l*20,15,-q.n.z*8+tot.z/l*20);p->ground=0;p->glide=m->t+6;EV(m,E_fling,i,.p=p->p);}
    else if(!q.no){if(q.on)g->gp=mul(q.e,mn(12,q.k*4+g->g.t*14));p->pull=add(g->gp,mul(q.n,q.k>BAND?2.2f:mn(q.D*3,lerp(11,8.5f,q.k/BAND))));}}
  if(m->pred)return;NEARU(m,C.x,C.z,Q,j){Unit*e=&m->u[j];if(!UD[e->type].spd||(s->t.k==T_UNIT&&s->t.i==j)||fab(e->y-C.y)>18)continue;Rel q=rel(C,ux(m,e),uz(m,e));if(q.D>Q||q.D<1.5f)continue;float w=(e->type==U_boss?2:e->type==U_brute?6:10)*DT;moveU(e,q.x*w,q.z*w);}
  barrelPull(m,s,C,Q);}
// ---- air strike and shock marker: bombs follow it, a little behind, for ten seconds
static void bombs(Match*m,Strike*s){if(m->pred||m->t<s->at+2||m->t<s->c)return;s->c=m->t+.5f;int o=s->ob.o,u=up_(s);V3 C=s->p;for(int j=0;j<NBM;j++){const Boom*b=&m->w.bm[j];if(b->ob.on&&dxz(b->p.x,b->p.z,C.x,C.z)<17)lightBarrel(m,j,o,.1f);}
  if(!u)mineBlast(m,C,17,o);Tgt L[256];int n=foes(m,o,C.x,C.z,17,F_ALL|1<<T_CORE,L,256);for(int a=0;a<n;a++){V3 p=feet(m,L[a]);float D=dxz(p.x,p.z,C.x,C.z);if(D<17&&u==higher(p.y))hurt(m,L[a],(L[a].k==T_CORE?1400:L[a].k==T_FOOT?400:1800)*(1.1f-D/20)*.05f,o,SR_DART);}}
void dartWorld(Match*m){DartW*d=&m->d;if(!m->pred)specials(m);mines(m);
  if(d->ns){int ns=0,ne=0;float f=1-mexp(-DT/.35f);
    for(int k=0;k<NSTRIKE;k++){Strike*s=&d->s[k];if(!s->ob.on)continue;if(m->t>=s->at+SLIFE[s->k]){s->ob.on=0;touch(s);continue;}ns++;ne+=s->k==I_EMP;V3 q;
      if(s->t.k==T_VEH){int w=255;for(int i=0;i<NP;i++)if(m->p[i].veh==s->t.i)w=i;if(s->drv<NP&&w!=s->drv&&footOn(m,s->drv)){s->spare|=1<<s->drv;touch(s);}s->drv=w;} // who jumps out of it gets away
      if(s->t.k==T_FOOT&&m->p[s->t.i].alive&&m->p[s->t.i].veh>=0){int v=m->p[s->t.i].veh;s->t=(Tgt){T_VEH,m->v[v].gen,v};touch(s);}
      if(s->t.k){if(tagSpot(m,s->t,&q)){s->m=q;float x=m->t<s->at||s->t.k==T_TRAIN?1:f;s->p=V(wr(s->p.x+wr(q.x-s->p.x)*x),q.y,wr(s->p.z+wr(q.z-s->p.z)*x));}else{s->t.k=0;s->p.y=up_(s)?map.SKY:flat_(s->p.x,s->p.z);touch(s);}}}
    d->ns=ns;d->ne=ne;
    if(ne)for(int n=0;n<NV;n++){Veh*v=&m->v[n];if(moves(m,v)&&v->empT<m->t+2.4f&&inField(m,v->p,v->o))v->empT=m->t+2.5f;}
    for(int k=0;k<NSTRIKE;k++){Strike*s=&d->s[k];if(!s->ob.on||m->t<s->at)continue;if(s->k==I_STRIKE)bombs(m,s);else if(s->k==I_GRAV)grav(m,s);else if(s->k>I_GRAV)vortex(m,s);}}
  if(!m->pred&&d->nf)flungStep(m);}
// ---- guns on roofs. They pick what is near, see it, turn to it and shoot, whoever drives
typedef struct{float range,dmg,rate,low,splash;}TurT;static const TurT TU[3]={{0},{34,8,6,0,0},{50,24,2.6f,.6f,5}}; // repeater, flak. low: how much of its damage is left against the ground
void turretStep(Match*m,Veh*v){int k=v-m->v,o=v->o;Turret*t=&m->d.tu[k];int ty=o<NP?R(m,o,C_turret):0;if(ty>2)ty=2;if(t->ob.on!=ty||t->ob.o!=o){t->ob.on=ty;t->ob.o=o;t->t.k=0;t->scan=0;t->cool=0;t->yaw=0;touch(t);}if(!ty||m->pred)return;
  const TurT*T=&TU[ty];const VehT*d=&VD[v->type];int slot=v->type==V_bike?0:v->type==V_car||v->type==V_heli?1:v->type==V_truck?2:(int)d->slot;const float*mt=d->mount[slot%(d->nm?d->nm:1)];
  if(v->upY<=.3f||m->t<v->empT||guarded(m,v))return;V3 at=add(v->p,qrot(v->q,V(mt[0],mt[1],mt[2])));if(!v->driver){int on=0;for(int c=0;c<NP&&!on;c++)on=alive(m,c)&&dxz(map.core[c].x,map.core[c].z,v->p.x,v->p.z)<60;const Player*p=&m->p[o];if(!on&&!(p->alive&&!p->out&&dxz(p->p.x,p->p.z,v->p.x,v->p.z)<40))return;}
  V3 s;float r;if(m->t>=t->scan||(t->t.k&&!spot(m,t->t,&s,&r))){t->scan=m->t+.3f;Tgt was=t->t,L[160],B={0,0,0};float S[160];int n=foes(m,o,at.x,at.z,T->range,F_ALL,L,160),c=0;
    for(int j=0;j<n;j++){Tgt q=L[j];V3 p=feet(m,q);if(stays(m,q)&&fab(p.y-at.y)>13)continue;int air=isAir(m,q);float D=dxz(p.x,p.z,at.x,at.z);if(D>T->range*(air||!T->low?.95f:.76f))continue;int arm=q.k==T_UNIT?UD[m->u[q.i].type].armor>0:q.k==T_VEH;L[c]=q;S[c++]=D+(ty==1&&arm?40:0)-(T->low&&air?60:0);}
    while(c){int b=0;for(int j=1;j<c;j++)if(S[j]<S[b])b=j;if(spot(m,L[b],&s,&r)&&open_(m,V(at.x,at.y+.5f,at.z),s,1)){B=L[b];break;}c--;L[b]=L[c];S[b]=S[c];}
    t->t=B;if(!same(was,B)||was.g!=B.g)touch(t);}
  if(!t->t.k||!spot(m,t->t,&s,&r))return;float X=wr(s.x-at.x),Z=wr(s.z-at.z),aim=matan2(-X,-Z),dd=sq(X*X+Z*Z);t->yaw=ang(t->yaw+cl(ang(aim-t->yaw),-DT*9,DT*9));t->pitch=matan2(s.y-at.y-1.3f,dd);
  if(m->t<t->cool||fab(ang(aim-t->yaw))>=.25f)return;t->cool=m->t+1/T->rate;int air=isAir(m,t->t);float dmg=T->dmg*(T->low&&!air?T->low:1)*atkOf(m,o);int miss=rnd(m)<cl(len(v->v)*.022f,0,.6f)+dd/T->range*.1f;V3 e=s;if(miss){float a=rnd(m),b=rnd(m);e.x+=(a-.5f)*5;e.z+=(b-.5f)*5;}
  EV(m,E_tshot,o,.b=ty,.c=slot,.v=k,.p=V(at.x-msin(t->yaw)*1.2f,at.y+.5f,at.z-mcos(t->yaw)*1.2f),.q=e);if(T->splash)EV(m,E_pop,o,.b=air,.v=T->splash*10,.p=e);
  Tgt g=t->t;if(g.k!=T_UNIT){if(!miss)hurt(m,g,dmg*(g.k==T_FOOT?ty==1?1:.75f:ty==1?1.1f:.8f),o,SR_TURRET);return;}
  if(!T->splash){if(!miss){float a=UD[m->u[g.i].type].armor;hurt(m,g,a?dmg*a:dmg,o,SR_TURRET);}return;}
  Tgt L[96];int n=foes(m,o,e.x,e.z,T->splash,1<<T_UNIT,L,96);for(int j=0;j<n;j++){const Unit*u=&m->u[L[j].i];const UnitT*E=&UD[u->type];float a=wr(ux(m,u)-e.x),b=u->y+(E->air?0:E->h/2)-e.y,c=wr(uz(m,u)-e.z),D=sq(a*a+b*b+c*c)-E->r;if(D<T->splash)hurt(m,L[j],dmg*cl(1.25f-D/T->splash,.3f,1),o,SR_TURRET);}}
