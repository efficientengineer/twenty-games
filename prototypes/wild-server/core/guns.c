#include "game.h"
#define FLA .3f
SF_(Veh*) rideP(Match*m,int i){int k=m->p[i].veh;return k>=0?m->v+k:0;}
SF_(int) same(Tgt a,Tgt b){return a.k==b.k&&a.i==b.i&&a.g==b.g;}
SF_(float) macos(float x){return PI/2-masin(x);}
SF_(float) hz(V3 a){return sq(a.x*a.x+a.z*a.z);}
SF_(V3) gfwd(V3 d){float l=hz(d);return l>.05f?V(d.x/l,0,d.z/l):V(0,0,0);}
SF_(int) evp(Tgt t){return t.k==T_UNIT||t.k==T_VEH||t.k==T_FOOT;}
SF_(float) vf(Tgt t){return t.k==T_UNIT?1:.75f;}
SF_(float) ease(const Match*m,int i){return m->p[i].in.pad&1?1.8f:1;} // fingers aim less well than a mouse
SF_(int) rdy(const Match*m,int i,int w){return m->t>=m->p[i].g.ready[w]+.001f;}
SF_(GunS) bare(void){GunS s={0};s.k=-1;return s;} // for blasts a card makes: only combinations add to them
static void sides(V3 d,V3*R,V3*U){float l=hz(d);l=l>0?1/l:1;*R=V(-d.z*l,0,d.x*l);*U=cross(*R,d);}
static float sizeOf(Match*m,Tgt t){return t.k==T_UNIT?UD[m->u[t.i].type].r:t.k==T_VEH?VD[m->v[t.i].type].half[2]*.8f:.5f;}
static V3 velOf(Match*m,Tgt t){return t.k==T_UNIT?V(m->u[t.i].vx,0,m->u[t.i].vz):t.k==T_VEH?m->v[t.i].v:t.k==T_FOOT?m->p[t.i].v:V(0,0,0);}
// where a target was when the shooter saw it, less where it is now
static V3 back_(const Match*m,Tgt t,int lag){if(!lag)return V(0,0,0);if(t.k==T_UNIT){const Unit*e=m->u+t.i;float s=-DT*lag;return V(e->vx*s,0,e->vz*s);}
  if(t.k==T_VEH){const Veh*v=m->v+t.i;V3 d=wv(v->past[(m->n-lag)&15],v->p);return dot(d,d)<200?d:V(0,0,0);}return V(0,0,0);}
SF_(int) lagOf(const Match*m,int i){int l=m->pred?0:m->p[i].in.lag;return l>12?12:l;}
static int spotL(const Match*m,Tgt t,int lag,V3*p,float*r){if(!spot(m,t,p,r))return 0;*p=add(*p,back_(m,t,lag));return 1;}
// a shove, sideways and for vehicles a little up
static void shv(Match*m,Tgt t,float x,float z){if(t.k==T_UNIT)shoveUnit(m,t.i,x,z);else if(t.k==T_VEH)jolt(m,t.i,x,z);}
// ---- what burns. What someone set alight twice burns with the stronger fire and to the later end
Burn*burning(Match*m,int i,Tgt t){for(int j=0;j<m->g.nburn;j++){Burn*b=m->g.burn+j;if(b->i==i&&b->till>m->t&&same(b->t,t))return b;}return 0;}
void burnAdd(Match*m,int i,Tgt t,float d,float time,int w){if(m->pred||i<0||i>=NP)return;w&=63;Burn*b=burning(m,i,t);if(b){b->d=mx(b->d,d);b->till=mx(b->till,m->t+time);b->w=w;return;}
  int j=0;while(j<m->g.nburn&&m->g.burn[j].till>m->t)j++;if(j>=NBURN)return;if(j>=m->g.nburn)m->g.nburn=j+1;m->g.burn[j]=(Burn){.t=t,.i=i,.w=w,.d=d,.till=m->t+time};}
void fireAt(Match*m,int i,V3 p,float d,float time,int w){if(m->pred)return;Fire*f=m->g.f+m->g.fn;m->g.fn=(m->g.fn+1)%NFIRE;if(m->g.nf<NFIRE)m->g.nf++;u16 v=f->ob.ver;*f=(Fire){.ob={v,1,i},.p=wrap(p),.t=m->t+time,.d=d,.w=w&63};touch(f);}
SF_(int) why(int w){return w<W_N?w|BLAST:w;}
static void burnStep(Match*m){int k=m->n%24;if(k%3==0){int i=k/3;Tgt S[96],L[64];int ns=0;for(int j=0;j<m->g.nf;j++){Fire*f=m->g.f+j;if(!f->ob.on||f->ob.o!=i)continue;if(m->t>f->t){f->ob.on=0;continue;}
      int n=foes(m,i,f->p.x,f->p.z,3,F_ALL,L,64);for(int a=0;a<n;a++){V3 p;float r;if(isAir(m,L[a])||!spot(m,L[a],&p,&r))continue;r=sizeOf(m,L[a])+2;if(fab(wr(f->p.x-p.x))>=r||fab(wr(f->p.z-p.z))>=r||fab(f->p.y-p.y)>=3.5f)continue;
        int q=0;while(q<ns&&!same(S[q],L[a]))q++;if(q<ns||ns>=96)continue;S[ns++]=L[a];deal(m,i,L[a],f->d*(L[a].k==T_FOOT?.6f:1),why(f->w));}}}
  if(k==12)for(int j=0;j<m->g.nburn;j++){Burn*b=m->g.burn+j;V3 p;float r;if(b->till<=0)continue;if(b->till<=m->t||!spot(m,b->t,&p,&r)){b->till=0;while(m->g.nburn&&m->g.burn[m->g.nburn-1].till<=0)m->g.nburn--;continue;}deal(m,b->i,b->t,b->d*.4f*(b->t.k==T_FOOT?.6f:1),why(b->w));EV(m,E_burn,b->i,.p=p);}}
// ---- what a weapon is now
int airOf(Match*m,int i){Veh*v=rideP(m,i);return v?!VD[v->type].heli&&!v->ground&&v->air>.15f&&!v->mv.ic:!m->p[i].ground;}
// what a weapon augment and nothing else makes of the shape of a shot: also for things that already fly
static void shape(GunS*s){switch(s->a){case C_direct:s->v0=125;s->lift=0;s->g=0;break;case C_fball:s->v0=70;s->lift=1;s->g=5;s->lob=1;break;case C_prox:s->prox=5;break;}}
static GunS made(int w,int a,float dmg,float r,float rate,float pw){GunS s={0};const WpT*W=WD+w;s.k=w;s.a=a;s.n=1;s.W=W;s.dmg=dmg;s.rad=r;s.rate=rate;s.pw=pw;s.pel=s.shots=1;s.armor=.55f;s.range=W->range;s.v0=44;s.lift=4;s.g=13;s.thin=1;s.spd=W->spd;s.life=W->life;s.turn=W->turn;s.see=W->see;s.fuse=W->fuse;s.arm=W->arm;shape(&s);return s;}
GunS gunStats(Match*m,int i,int w){GunS s;zero(&s,sizeof s-sizeof s.kt);const WpT*W=WD+w;int n=R(m,i,WC[w]);n=n?n:1;s.k=w;s.a=waOf(m,i,w);s.n=n;s.W=W;s.ev=n>3&&w==W_launcher;
  s.dmg=W->dmg*(1+.22f*(n-1))*atkOf(m,i);s.rate=W->rate*(1+.07f*(n-1))*(w==W_rifle&&n>3?1.6f:1);float lf=w==W_flame&&n>3?1.6f:1;s.range=W->range*lf+(w==W_sniper?50*R(m,i,C_scope):0);s.bot=W->bot*lf;
  s.sp=W->sp;s.sv=W->sv;s.rad=W->rad;s.pel=W->pel?(int)W->pel:1;s.armor=.55f;s.shots=1;s.v0=44;s.lift=4;s.g=13;s.thin=1;s.est=W->est?W->est:1;s.vs[0]=W->vs[0];s.vs[1]=W->vs[1];
  s.lock=W->lock;s.cone=W->cone;s.spd=W->spd;s.life=W->life;s.turn=W->turn;s.see=W->see;s.fuse=W->fuse;s.arm=W->arm;s.re=W->re;s.vent=W->vent;s.tubes=(int)W->tubes;s.clip=(int)W->clip;s.max=(int)W->max;
  if(s.a){shape(&s);if(AUG_G[s.a].stat)AUG_G[s.a].stat(m,i,&s,R(m,i,s.a));}
  // a weapon augment's stat is the weapon's shape and multiplies; what it only does now and then goes into up (1: +100% damage) and fast. What vehicle augments and combinations do adds up by itself: +60% damage and 60% faster make +120%. What goes over +100% counts half
  const Player*P=m->p+i;for(int j=0;j<P->nhook;j++){int c=P->hook[j];const Aug*a=augOf(c,HK_(stat));if(!a->stat||CD[c].t==CT_wa||(CD[c].t==CT_va&&CD[c].q!=rideType(m,i)))continue;float d=s.dmg,r=s.rate;a->stat(m,i,&s,P->ca[c]);float x=s.dmg/d,y=s.rate/r;s.fast+=y-1;s.up+=x*y-y;s.dmg=d;s.rate=r;}
  float b=s.up+s.fast,B=b>1?1.5f+b/2:1+b,F=1+s.fast*(b>1?(B-1)/b:1);s.pw=B;s.rate*=F;s.dmg*=B/F;return s;}
// ---- hits
SF_(void) bounce(Match*m,int i,Tgt o,V3 p,float d){int pin=R(m,i,C_pinball);Tgt S[6]={o},L[128];int ns=1;for(int n=pin?5:2;n--;){float D=42,r;Tgt q={0};V3 Q={0},c;int k=foes(m,i,p.x,p.z,D,1<<T_UNIT|1<<T_VEH,L,128);
    for(int a=0;a<k;a++){int e=0;while(e<ns&&!same(S[e],L[a]))e++;if(e<ns||!spot(m,L[a],&c,&r))continue;float l=dxz(c.x,c.z,p.x,p.z);if(l<D&&open_(m,V(p.x,p.y+.8f,p.z),c,1)){D=l;q=L[a];Q=c;}}
    if(!q.k)return;S[ns++]=q;EV(m,E_zap,i,.b=W_sniper,.p=p,.q=Q);d*=pin?1.1f:.7f;deal(m,i,q,d*vf(q),W_sniper);if(q.k!=T_UNIT||spot(m,q,&c,&r))return;p=Q;}}
// what cards do with a hit
static void waHit(Match*m,int i,GunS*s,Tgt t,V3 p,float D,V3 d){V3 c;float r;if(!evp(t))return;if(s->a==C_rico&&t.k==T_UNIT&&!spot(m,t,&c,&r))bounce(m,i,t,p,D);
  if(s->a==C_breach&&t.k!=T_FOOT){int j=0;while(j<s->kn&&!same(s->kt[j].t,t))j++;if(j<12){if(j==s->kn){s->kn++;s->kt[j].t=t;s->kt[j].n=0;s->kt[j].d=d;}s->kt[j].n++;}}EACHG(m,i,s,hit,t,p,D,d);}
static void shove(Match*m,GunS*s){for(int j=0;j<s->kn;j++){float f=s->kt[j].n/(float)s->pel*17+3;shv(m,s->kt[j].t,s->kt[j].d.x*f,s->kt[j].d.z*f);}s->kn=0;}
// tells the shooter, once for all pellets
static void tell(Match*m,int i,GunS*s,Tgt t,V3 p,int head){V3 c;float r;if(s->pel>1&&same(s->said,t))return;s->said=t;EV(m,E_hit,i,.b=head|(t.k==T_UNIT&&!spot(m,t,&c,&r)?2:0),.c=t.k,.v=t.i,.p=p);}
float land1(Match*m,int i,GunS*s,Tgt t,V3 p,float D,V3 d,int burn){if(m->pred||t.k==T_CORE)return 0;D*=crit(m,i)*vf(t);deal(m,i,t,D,s->k);waHit(m,i,s,t,p,D,d);proc(m,i,t,p,D,burn||s->a==C_dragon);tell(m,i,s,t,p,0);return D;}
// units about a line, by the squares it runs through. w: how far beside it
static int lineU(Match*m,V3 o,V3 d,float L,float w,u16*Q,int cap){int n=0;float x1=o.x+d.x*L,z1=o.z+d.z*L,W=w+21.3f;int a=ifl((mn(o.x,x1)-w+HALF)/GC),b=ifl((mx(o.x,x1)+w+HALF)/GC),c=ifl((mn(o.z,z1)-w+HALF)/GC),e=ifl((mx(o.z,z1)+w+HALF)/GC);float h=d.x*d.x+d.z*d.z;
  for(int i=a;i<=b;i++)for(int k=c;k<=e;k++){float X=(i+.5f)*GC-HALF-o.x,Z=(k+.5f)*GC-HALF-o.z,t=h>1e-6f?cl((X*d.x+Z*d.z)/h,0,L):0;X-=d.x*t;Z-=d.z*t;if(X*X+Z*Z>W*W)continue;for(int q=m->gr[(i+GN*4)%GN*GN+(k+GN*4)%GN];q>=0;q=m->nx[q]){const Unit*u=m->u+q;float x=wr(ux(m,u)-o.x),z=wr(uz(m,u)-o.z),s=h>1e-6f?cl((x*d.x+z*d.z)/h,0,L):0;x-=d.x*s;z-=d.z*s;float y=UD[u->type].r+w;if(x*x+z*z<y*y&&n<cap)Q[n++]=q;}}return n;}
typedef struct{float t;Tgt k;u8 head;}Hit;
static int put1(Hit*H,int n,int cap,Hit h){int j=n<cap?n:cap-1;if(n>=cap&&H[j].t<=h.t)return n;while(j>0&&H[j-1].t>h.t){H[j]=H[j-1];j--;}H[j]=h;return n<cap?n+1:n;}
// a bullet, on through portals. seg: the pieces it flew, two points each, 6 at most. Returns how many it hit
static int fire_(Match*m,int i,GunS*s,V3 o,V3 d,float max,float dmg,int pierce,V3*seg,int*nseg){int sum=0,lag=lagOf(m,i);float ft=s->fat;*nseg=0;for(int leg=0;leg<6;leg++){Tgt W;Hit H[12];int nh=0,n=1+pierce;if(n>12)n=12;float lim=ray(m,o,d,max,R_GROUND|R_SOLID|R_TRAIN,0,&W),pt=0;int po=leg<5?portRay(m,o,d,lim,&pt):-1;if(po>=0)lim=pt;float lx=po>=0?lim:lim+2.5f;
    if(!m->pred){
#define ADD1(T_,X,Y,Z,RR,HH,HD) {float cx=wr((X)-o.x),cy=(Y)-o.y,cz=wr((Z)-o.z),t=cx*d.x+cy*d.y+cz*d.z;if(t>=0&&t<=lx){float a=cx-d.x*t,py=cy-d.y*t,c=cz-d.z*t,q=(RR)+ft;if(a*a+c*c<q*q&&fab(py)<(HH)+ft)nh=put1(H,nh,n,(Hit){t,T_,HD});}}
      u16 Q[256];int nq=lineU(m,o,d,lx,ft+2+lag*.25f,Q,256);for(int j=0;j<nq;j++){const Unit*e=m->u+Q[j];if(e->o==i||e->hp<=0)continue;const UnitT*E=UD+e->type;float k=-DT*lag;ADD1(((Tgt){T_UNIT,e->gen,Q[j]}),ux(m,e)+e->vx*k,e->y+(E->air?0:E->h/2),uz(m,e)+e->vz*k,E->r*1.15f,E->air?E->r:E->h/2+.15f,!E->air&&py>E->h*.28f);}
      for(int j=0;j<NV;j++){const Veh*v=m->v+j;if(!v->ob.on||v->o==i||!alive(m,v->o)||guarded(m,v))continue;const VehT*D=VD+v->type;Tgt T={T_VEH,v->gen,j};V3 p=add(v->p,back_(m,T,lag));ADD1(T,p.x,p.y+.2f,p.z,D->half[2]*.75f,D->half[1]+.7f,0);}
      for(int j=0;j<NP;j++){const Player*p=m->p+j;if(j!=i&&p->alive&&!p->out&&p->veh<0&&m->t>=p->safe)ADD1(((Tgt){T_FOOT,0,j}),p->p.x,p->p.y+.95f,p->p.z,.55f,1,0);if(j!=i&&alive(m,j)){V3 c=map.core[j];ADD1(((Tgt){T_CORE,0,j}),c.x,c.y+2.4f,c.z,2.1f,3,0);}}
      for(int j=0;j<map.nboom+16;j++){V3 p;float r;if(j<map.nboom){V3 b=wv(map.boom[j],o);float t=dot(b,d);if(t<-2||t>lx+2||dot(b,b)-t*t>(4+ft)*(4+ft))continue;}if(spot(m,(Tgt){T_BARREL,0,j},&p,&r))ADD1(((Tgt){T_BARREL,0,j}),p.x,p.y,p.z,1.05f,.85f,0);}
      if(m->d.nm)for(int j=0;j<NMINE;j++){const Mine*M=m->d.mi+j;if(!M->ob.on||M->ob.o==i)continue;float X=wr(M->x-o.x),Z=wr(M->z-o.z),t=cl(X*d.x+Z*d.z,0,lx);X-=d.x*t;Z-=d.z*t;if(X*X+Z*Z>200)continue;for(int k=0;k<5;k++){V3 p;if(mineSpot(m,j*5+k,&p))ADD1(((Tgt){T_MINE,0,j*5+k}),p.x,p.y+.3f,p.z,1,.7f,0);}}
      if(W.k==T_ICE&&po<0)nh=put1(H,nh,n,(Hit){lim,W,0});
    }
    float end=lim;for(int j=0;j<nh;j++){Tgt t=H[j].k;V3 p=add(o,mul(d,H[j].t));if(t.k==T_CORE){if(!m->p[i].g.told){m->p[i].g.told=1;EV(m,E_deny,i,.b=1);}EV(m,E_puff,i,.p=p);end=H[j].t;break;}
      float c=crit(m,i),D=dmg*(H[j].head?1.6f:1)*(j?.7f:1)*c*((m->p[i].in.k&K_ZOOM)&&s->k==W_sniper&&s->a!=C_saw&&m->p[i].veh>=0?1+.15f*R(m,i,C_scope):1)*(leg?1+.6f*R(m,i,C_pboost):1)*(s->a==C_far?cl(.75f+(s->range-max+H[j].t)/110,.75f,2.2f):1)*(t.k==T_FOOT||t.k==T_VEH?.75f:1);
      if(evp(t)){deal(m,i,t,D,s->k);waHit(m,i,s,t,p,D,d);proc(m,i,t,p,D,s->a==C_dragon);tell(m,i,s,t,p,H[j].head||c>1);sum++;}else{hurt(m,t,D,i,s->k);sum++;if(t.k==T_ICE)EV(m,E_puff,i,.p=p);else tell(m,i,s,t,p,0);}if(j==n-1)end=H[j].t;}
    seg[*nseg*2]=o;seg[*nseg*2+1]=add(o,mul(d,end));++*nseg;if(po<0||nh>=n){if(!nh&&lim<max)EV(m,E_puff,i,.p=add(o,mul(d,lim)));break;}
    portGo(m,po,&o,&d);max-=pt;pierce=n-1-nh;}return sum;}
int fireRay(Match*m,int i,GunS*s,V3 o,V3 d,float max,float dmg,int pierce,V3*end){V3 S[12];int n,h=fire_(m,i,s,o,d,max,dmg,pierce,S,&n);if(end)*end=S[n*2-1];return h;}
static void flame(Match*m,int i,V3 o,V3 d,GunS*s,float q){int lag=lagOf(m,i);Tgt L[256];int n=foes(m,i,o.x,o.z,s->range+3,F_ALL,L,256);for(int j=0;j<n;j++){V3 p;float r;if(!spotL(m,L[j],lag,&p,&r))continue;r=sizeOf(m,L[j]);V3 c=wv(p,o);float l=len(c);if(l<=0)l=1;if(l-r>s->range||dot(c,d)/l<mcos(mn(1.2f,FLA*s->thin+r/l))||!open_(m,o,p,1))continue;
    float D=s->dmg*q*crit(m,i)*vf(L[j]);deal(m,i,L[j],D,s->k);waHit(m,i,s,L[j],p,D,d);proc(m,i,L[j],p,D,1);}iceBlast(m,add(o,mul(d,s->range*.6f)),4,i);}
// ---- grenades and fireballs
static Shot*newShot(Match*m,int i){int j=0;while(j<m->g.ns&&m->g.s[j].ob.on)j++;if(j>=NSHOT)return 0;if(j==m->g.ns)m->g.ns++;Shot*x=m->g.s+j;u16 v=x->ob.ver;*x=(Shot){.ob={v,1,i},.t=m->t,.x=-1};touch(x);return x;}
static void lob(Shot*x,V3 o,V3 D,const GunS*s,const Veh*v){x->p=add(o,D);x->v=add(mul(D,s->v0),V(0,s->lift,0));if(v)x->v=add(x->v,mul(v->v,.6f));}
static void nade(Match*m,int i,V3 o,V3 D,GunS*s,float q,Veh*v){Shot*x=m->pred?0:newShot(m,i);if(!x)return;lob(x,o,D,s,v);x->w=s->k;x->a=s->a;x->bn=s->bn;x->c=s->ev&&!s->lob;x->dmg=s->dmg*q;x->r=s->rad;x->rate=s->rate;x->pw=s->pw;}
// a line against vehicles, as boxes. no: the one it leaves out
static float vehRay(Match*m,V3 o,V3 d,float L,int no,int*hit,V3*N){*hit=-1;for(int j=0;j<NV;j++){const Veh*v=m->v+j;if(!v->ob.on||j==no)continue;const VehT*D=VD+v->type;V3 c=wv(o,v->p);float R_=D->half[0]+D->half[1]+D->half[2]+L;if(dot(c,c)>R_*R_)continue;
    if(v->type==V_ball){float a=D->half[0],b=dot(c,d),e=dot(c,c)-a*a,q=b*b-e;if(q<0)continue;float t=mx(0,-b-sq(q));if(t<L&&-b+sq(q)>0){L=t;*hit=j;*N=norm(add(c,mul(d,t)));}continue;}
    Q4 q=qinv(v->q);V3 p=qrot(q,c),u=qrot(q,d);const float*P=&p.x,*U=&u.x;float a=0,b=L;int ax=-1,ok=1;for(int k=0;k<3&&ok;k++){float h=D->half[k];if(fab(U[k])<1e-9f){ok=fab(P[k])<=h;continue;}float s=(-h-P[k])/U[k],e=(h-P[k])/U[k];if(s>e){float w=s;s=e;e=w;}if(s>a){a=s;ax=k;}if(e<b)b=e;ok=a<=b;}
    if(!ok||a>=L)continue;L=a;*hit=j;*N=ax<0?mul(d,-1):qrot(v->q,V(ax==0?-sgn(U[0]):0,ax==1?-sgn(U[1]):0,ax==2?-sgn(U[2]):0));}return L;}
// one step. 1: it goes off here. T: how long it has flown
static int nadeStep(Match*m,Shot*x,float T){int o=x->ob.o;GunS s=made(x->w,x->a,0,x->r,1,1);V3 n;Tgt L[64],h;float r;V3 c;x->v.y-=s.g*DT;if(s.prox&&T>.15f){float q=s.prox;int k=foes(m,o,x->p.x,x->p.z,q,F_ALL,L,64);for(int j=0;j<k;j++)if(spot(m,L[j],&c,&r))q=mn(q,len(wv(c,x->p))-sizeOf(m,L[j]));if(q<s.prox?q<.4f||q>(x->x>=0?x->x:s.prox):x->x>=0)return 1;x->x=q<s.prox?q:-1;}
  V3 a=x->p,b=add(a,mul(x->v,DT)),v=x->v;T+=DT;if(portCross(m,a,&b,&v)){x->p=b;x->v=v;return 0;}float l=len(v)*DT;if(l<1e-6f)l=1e-6f;V3 d=mul(v,DT/l);int hv;float w=ray(m,a,d,l,R_SOLID|R_TRAIN,0,&h),q=vehRay(m,a,d,w,m->p[o].veh,&hv,&n);
  if(h.k||hv>=0){x->p=add(a,mul(d,mx(0,q-.3f)));return 1;}x->p=b;if(b.y<hfast(b.x,b.z)||T>5)return 1;if(T>5.3f/s.v0){int k=foes(m,o,b.x,b.z,1,1<<T_UNIT,L,64);for(int j=0;j<k;j++){const Unit*e=m->u+L[j].i;const UnitT*E=UD+e->type;V3 y=V(wr(ux(m,e)-b.x),e->y+E->h/2-b.y,wr(uz(m,e)-b.z));if(dot(y,y)<(E->r+.8f)*(E->r+.8f))return 1;}}return 0;}
static void nadeEnd(Match*m,Shot*x){int i=x->ob.o;GunS s=made(x->w,x->a,x->dmg,x->r,x->rate,x->pw);float C=crit(m,i),r;V3 p=x->p,d=norm(x->v),c;EV(m,E_boom,i,.b=x->w,.v=(u16)(x->r*100),.p=p);barrelBlast(m,p,x->r+1,i);iceBlast(m,p,x->r+1,i);mineBlast(m,p,x->r+1,i);
  Tgt L[128];int n=foes(m,i,p.x,p.z,x->r,F_ALL,L,128);for(int j=0;j<n;j++){if(!spot(m,L[j],&c,&r))continue;V3 w=wv(c,p);int u=L[j].k==T_UNIT;if(!u)w.y=0;float D=len(w)-sizeOf(m,L[j]);if(D>=x->r)continue;float q=C*x->dmg*(u?cl(1.25f-D/x->r,.3f,1):(L[j].k==T_FOOT?.5f:.8f)*(1.1f-D/(x->r+3)));deal(m,i,L[j],q,s.k|BLAST);waHit(m,i,&s,L[j],c,q,d);proc(m,i,L[j],c,q,0);}
  EACHG(m,i,&s,burst,p,x->r,x->dmg);if(x->c)for(int j=0;j<5;j++){float a=j*1.257f+rnd(m);Shot*y=newShot(m,i);if(!y)break;y->p=add(p,V(0,1,0));y->v=V(mcos(a)*9,8,msin(a)*9);y->dmg=x->dmg*.45f;y->r=x->r*.75f;y->w=x->w;y->a=x->a;y->rate=x->rate;y->pw=x->pw;}}
static void rebound(Match*m,Shot*x){x->bn--;V3 f=x->v,p=x->p,c,Q={0};float l=hz(f),M=26,r;if(l<=0)l=1;x->v=V(f.x*.75f,11,f.z*.75f);Tgt L[128];int n=foes(m,x->ob.o,p.x,p.z,M,F_ALL,L,128),k=0;for(int j=0;j<n;j++){if(isAir(m,L[j])||!spot(m,L[j],&c,&r))continue;float D=dxz(c.x,c.z,p.x,p.z);if(D>x->r*.8f&&D<M){M=D;Q=c;k=1;}}
  if(k){float t=2*11/made(x->w,x->a,0,0,1,1).g;x->v=V(wr(Q.x-p.x)/t,11,wr(Q.z-p.z)/t);}x->p=add(p,V(-f.x/l*.4f,.7f,-f.z/l*.4f));x->t=m->t;touch(x);}
static void shotStep(Match*m){for(int j=0;j<m->g.ns;j++){Shot*x=m->g.s+j;if(!x->ob.on)continue;Shot was=*x;if(!nadeStep(m,x,m->t-x->t)){x->p=wrap(x->p);continue;}
    if(m->pred){if(x->bn)rebound(m,x);else*x=was;continue;} // it waits there until the server says what came of it
    nadeEnd(m,x);if(x->bn)rebound(m,x);else{x->ob.on=0;touch(x);}}while(m->g.ns&&!m->g.s[m->g.ns-1].ob.on)m->g.ns--;}
// ---- one shot of a plain gun. sp: how far bullets stray
static void muzzle(Match*m,int i,const GunS*s,V3*o,V3*d){Veh*v=rideP(m,i);*o=m->p[i].aim.o;*d=m->p[i].aim.d;if(v&&(s->k==W_flame||s->k==W_launcher)){V3 q=add(v->p,V(0,VD[v->type].half[1]+.6f,0)),t=add(*o,mul(*d,groundRay(*o,*d,90,1.5f)));*d=norm(wv(t,q));*o=add(q,mul(*d,VD[v->type].half[2]*.8f));}}
static void shoot(Match*m,int i,GunS*s,V3 o,V3 d,float sp,Veh*v){V3 R1=V(-d.z,0,d.x);if(m->pred)return;for(int n=0;n<s->shots;n++){float k=n?(n%2?1:-1)*((n+1)/2)*.045f*(s->bw?s->bw:s->k==W_flame?4:1):0,q=n&&!s->bw?.6f:1;V3 D=norm(add(d,mul(R1,k)));
    if(s->k==W_launcher){nade(m,i,o,D,s,q,v);if(!n)EV(m,E_thump,i,.b=s->a,.p=o);continue;}
    if(s->k==W_flame){flame(m,i,o,D,s,q);EV(m,E_flame,i,.v=(u16)(s->range*10),.p=o,.q=D);continue;}
    V3 RX,UX;sides(D,&RX,&UX);for(int j=0;j<s->pel;j++){float a=rnd(m),b=rnd(m);V3 e,S[12];int ns;if(s->sv){a=(j+a)/s->pel*2-1;e=add(mul(RX,a*s->sp),mul(UX,(b*2-1)*s->sv*sq(1-a*a*.8f)));}else{float c=rnd(m);e=mul(V(a-.5f,b-.5f,c-.5f),sp*2);}
      fire_(m,i,s,o,norm(add(D,e)),s->range,s->dmg*q*(s->rad?.9f:1),s->pierce,S,&ns);V3 E=S[ns*2-1];if(s->a==C_flak){EV(m,E_boom,i,.b=s->k,.v=500,.p=E);area(m,i,E,s->rad,s->dmg,s,s->k|BLAST);}
      float gy;if(s->a==C_dragon&&j==5&&E.y<(gy=hfast(E.x,E.z))+3)fireAt(m,i,V(E.x,gy+.3f,E.z),7*atkOf(m,i),2.5f,W_scatter);
      if(j==s->pel/2)for(int g=0;g<ns;g++)EV(m,E_shot,i,.b=s->a==C_slug?W_sniper:s->a==C_semi?W_rifle:s->k,.c=s->pel|(g?128:0)|(n?64:0),.p=S[g*2],.q=S[g*2+1]);}}
  shove(m,s);}
// ---- arc gun: a beam that takes hold of what you point at. Held on one target it steps up twice, the closer your aim the sooner. Runs hot
SF_(int) stg(float r){return r>=3?3:(int)r;}
SF_(int) still(Match*m,int i){Veh*v=rideP(m,i);return v?v->speed<5:hz(m->p[i].v)<2;}
SF_(V3) top_(Match*m,int i,float a,float b){Veh*v=rideP(m,i);return v?V(v->p.x,v->p.y+VD[v->type].half[1]+a,v->p.z):V(m->p[i].p.x,m->p[i].p.y+b,m->p[i].p.z);}
SF_(V3) tall(const Match*m,Tgt t,V3 p){if(t.k==T_UNIT){const UnitT*E=UD+m->u[t.i].type;if(!E->air)p.y+=E->h*.5f-1;}return p;}
float arcHeat(const Match*m,int i){const GunP*g=&m->p[i].g;float t=m->t-g->arOn-.2f;if(t<=0||g->arH<=0)return g->arH;float k=(1+.2f*R(m,i,C_cd))/(WD[W_arc].vent*(R(m,i,C_melt)?.6f:1));return mx(0,g->arH-k*(g->arOh?t:mn(t,.3f)*.4f+mx(0,t-.3f)*1.25f));}
float arcR(const Match*m,int i){const GunP*g=&m->p[i].g;return mx(0,g->arR-1.1f*mx(0,m->t-g->arHit-.45f));}
typedef struct{Tgt t;V3 p;float off,far,D;int no;}Hold;
// what the aim would take hold of. a: where the beam starts
static int arcFind(Match*m,int i,const GunS*s,V3 o,V3 d,V3 a,Hold*q){const GunP*g=&m->p[i].g;int lag=lagOf(m,i),got=0;float B=9,e=ease(m,i),nb=s->lock*1.5f,keep=WD[W_arc].keep,hold=WD[W_arc].hold,rg=s->range*1.6f;Hold nr={0};Tgt L[200];int n=foes(m,i,a.x,a.z,rg,F_ALL,L,200);
  for(int j=0;j<n;j++){V3 p;float r;if(!spotL(m,L[j],lag,&p,&r))continue;r=sizeOf(m,L[j]);int held=same(g->arT,L[j])&&m->t-g->arHit<.6f;V3 c=tall(m,L[j],p),w=wv(c,o);float l=dot(w,d);if(l<1)continue;w=sub(w,mul(d,l));float hh=(L[j].k==T_UNIT?UD[m->u[L[j].i].type].h*.5f:.6f)+.7f,u=mx(0,hz(w)-r),h=mx(0,fab(w.y)-hh),off=sq(u*u+h*h)/l;if(off>(held?keep:s->lock)*e)continue;
    float far=(len(wv(c,a))-r)/s->range;if(far>(held?hold:1)){if(off<nb&&!held&&open_(m,a,c,1)){nb=off;nr=(Hold){L[j],c,0,0,far*s->range,1};}continue;}
    float sc=off-(held?s->lock*e:0)+far*.02f;if(sc<B&&open_(m,a,c,1)){B=sc;got=1;*q=(Hold){L[j],c,off/(keep*e),held?mx(0,(far-1)/(hold-1)):0,far*s->range,0};}}
  if(!got&&nr.no){*q=nr;return 2;}return got;}
int arcAim(Match*m,int i,Tgt*t,V3*p,float*D){GunS s=gunStats(m,i,W_arc);Hold q;int k=arcFind(m,i,&s,m->p[i].aim.o,m->p[i].aim.d,top_(m,i,.5f,1.3f),&q);if(k){*t=q.t;*p=q.p;*D=q.D;}return k;}
// one beat of the beam on q. gain: how well it is held
static void arcBurn(Match*m,int i,GunS*s,const Hold*q,V3 d,float gain){GunP*g=&m->p[i].g;V3 c;float r,R_=arcR(m,i);if(!same(g->arT,q->t)){if(g->arT.k&&spot(m,g->arT,&c,&r))R_=mx(0,R_-1);g->arT=q->t;}
  int was=stg(R_),w=s->white&&still(m,i);float top=w?3.6f:2.6f;R_=mn(top,mn(top,R_)+gain/s->rate/WD[W_arc].step*(w?1.8f:1));g->arR=R_;g->arHit=m->t;int st=stg(R_);if(st>was)EV(m,E_arcup,i,.b=st,.p=q->p);float D=s->dmg*WD[W_arc].mul[st]*(s->lockd&&st?1.35f:1);land1(m,i,s,q->t,q->p,D,d,st>2);g->arF[0]=g->arF[1]=(Tgt){0};
  if(s->fork){Tgt L[64];Hit H[8];int nh=0,nf=0,n=foes(m,i,q->p.x,q->p.z,s->fork,F_ALL,L,64);for(int j=0;j<n;j++)if(!same(L[j],q->t)&&spot(m,L[j],&c,&r)){float l=dxz(c.x,c.z,q->p.x,q->p.z)-sizeOf(m,L[j]);if(l<s->fork&&fab(c.y-q->p.y)<=s->fork)nh=put1(H,nh,8,(Hit){l,L[j],0});}
    for(int j=0;j<nh&&nf<2;j++)if(spot(m,H[j].k,&c,&r)&&open_(m,V(q->p.x,q->p.y+.8f,q->p.z),c,1)){g->arF[nf++]=H[j].k;land1(m,i,s,H[j].k,c,D*.8f,d,0);}}
  if(s->siph){g->arSi=mn(1,g->arSi+gain/s->rate/3);g->arSiT=m->t+8;}}
static void arcFire(Match*m,int i,GunS*s,V3 o,V3 d,Veh*v){GunP*g=&m->p[i].g;V3 a=top_(m,i,.5f,1.3f),e;Hold q;float h=arcHeat(m,i),n;int hit=arcFind(m,i,s,o,d,a,&q)==1;if(hit){arcBurn(m,i,s,&q,d,q.off<.12f?1.5f:1-.5f*q.off);n=1/s->rate;}
  else{fireRay(m,i,s,o,d,s->range+mx(0,dot(wv(a,o),d)),s->dmg,0,&e);g->arR=arcR(m,i);if(g->arR>0&&m->t-g->arHit>.45f)g->arHit=m->t-.45f;g->arT=(Tgt){0};g->arE=e;n=.5f/s->rate;}
  if(s->cold)n*=airOf(m,i)?.15f:1-.8f*cl(((v?v->speed:0)-6)/18,0,1);g->arH=h+n/WD[W_arc].heat;g->arOn=m->t;if(g->arH>=1){g->arH=1;g->arOh=1;g->arR=0;if(s->melt&&hit){EV(m,E_boom,i,.b=W_arc,.v=800,.p=q.p);area(m,i,q.p,10,s->dmg*52,s,W_arc|BLAST);}EV(m,E_arcout,i,.p=a);}}
static void stun(Match*m,int q,float till){Unit*e=m->u+q;offRail(m,q);e->w.shock=mx(e->w.shock,till);e->x=wr(ux(m,e));e->z=wr(uz(m,e));e->sln=m->n;e->vx=e->vz=0;}
static void arcTick(Match*m,int i){GunP*g=&m->p[i].g;if(!g->arH&&!g->arT.k&&!g->arSi)return;int a=waOf(m,i,W_arc);if(g->arT.k&&m->t-g->arHit>.45f&&arcR(m,i)<=0){g->arT=g->arF[0]=g->arF[1]=(Tgt){0};g->arR=0;}
  if(a==C_lockdn&&!m->pred&&g->arT.k&&m->t-g->arOn<.3f&&arcR(m,i)>=1){V3 p;float r;if(g->arT.k==T_VEH&&spot(m,g->arT,&p,&r)){Veh*v=m->v+g->arT.i;if(!guarded(m,v)&&m->t>v->gv.lkT){v->gv.lkT=m->t+7;v->empT=m->t+2;EV(m,E_arclock,i,.p=v->p);}}else if(g->arT.k==T_UNIT&&spot(m,g->arT,&p,&r)&&UD[m->u[g->arT.i].type].spd)stun(m,g->arT.i,m->t+.3f);}
  if(g->arSi&&m->t>g->arSiT)g->arSi=0;float h=arcHeat(m,i);if(h<=0&&g->arH>0){g->arH=0;if(g->arOh){g->arOh=0;EV(m,E_arcok,i,.p=m->p[i].p);}}
  // a hot arc gun is no use to a bot: it takes its other weapon until this one has cooled
  if(m->p[i].bot){int L[2],full=a==C_siphon&&g->arSi>=1&&gunsOf(m,i,L)>1;if(h>.9f&&!g->arOh&&a!=C_melt)g->arRest=1;else if(full)g->arRest=1;else if(h<.3f)g->arRest=0;}}
// ---- saw disc. Let go and it runs along the ground, cuts through what it meets, bounces off walls, and flies home to wherever you are by then. A press while it is out calls it back. Let go just as it lands in your hand and the next throw is hot
#define DH .65f
static int home(Match*m,int i,V3*h){Player*P=m->p+i;Veh*v=rideP(m,i);if(!P->alive||P->out)return 0;*h=v?V(v->p.x,v->p.y+VD[v->type].half[1]*.6f,v->p.z):V(P->p.x,P->p.y+1.1f,P->p.z);return 1;}
static int saw(Match*m,Disc*q,V3 n){V3 f=gfwd(n);if(q->sk&&(f.x||f.z))n=f;float k=dot(q->d,n);if(k<0)q->d=norm(sub(q->d,mul(n,2*k)));q->n++;return 1;}
// one step of the way out, also for the preview. 1: bounced, 2: came down on the ground, 3: went through a portal
static int discFly(Match*m,Disc*q,float dt){float left=q->max-q->path,L=q->sp*cl(left/14,.3f,1)*dt;V3 a=q->p,d=q->d,n={0};q->path+=L;Tgt h,T;float w=ray(m,a,d,L+.6f,R_SOLID,&n,&h),tr=train_ray(m,a,d,L+.6f,&T);
  if(tr<w){float y=carNow(m,T.i).yaw;V3 s=V(mcos(y),0,-msin(y));float k=dot(d,s);q->p=add(a,mul(d,mx(0,tr-.6f)));return saw(m,q,fab(k)>.12f?mul(s,-sgn(k)):mul(d,-1));}
  if(h.k&&n.y<.6f){q->p=add(a,mul(d,mx(0,w-.6f)));return saw(m,q,n);}
  V3 p=add(a,mul(d,L)),v=d;if(portCross(m,a,&p,&v)){q->p=p;q->d=norm(v);q->sk=0;q->vy=0;return 3;}
  float g=(a.y>map.SKY-1&&onSky(p.x,p.z)?map.SKY:mx(groundAt(m,p.x,p.z,a.y+.9f),0))+DH;
  if(q->sk){float up=g-a.y;if(up>L*1.3f+.1f){ground(p.x,p.z,&n);n=gfwd(n);return saw(m,q,n.x||n.z?n:mul(d,-1));}if(up>-L*.8f-.1f){p.y=g;q->vy=0;}else{q->vy-=20*dt;p.y=mx(g,a.y+q->vy*dt);if(p.y==g)q->vy=0;}}
  else if(p.y>=g){if(q->a!=C_guided)q->d=norm(V(d.x,d.y-.16f*dt,d.z));}else{p.y=g;q->sk=1;q->vy=0;n=gfwd(d);q->d=n.x||n.z?n:q->hd;q->p=p;return 2;}
  q->p=p;return 0;}
SF_(int) seen(const Match*m,int i,Tgt t){for(int j=0;j<m->g.nsee[i];j++)if(same(m->g.see[i][j],t))return 1;return 0;}
// the way home. Nothing stops it, and it takes at most about a second and a half. It bends a little towards what it hasn't cut yet
static int discBack(Match*m,Disc*q,V3 h){int i=q->ob.o;V3 to=wv(h,q->p),c;float l=len(to),rt=m->t-q->rt+DT,r;q->sp=mx(mn(q->sp+150*DT,105),rt>.9f?l/mx(.12f,1.5f-rt):0);float L=q->sp*DT;if(l<L+2.4f)return 1;V3 e=mul(to,1/l);
  if(!m->pred&&(m->n+i)%5==0){Tgt K[200],k={0};int n=foes(m,i,q->p.x,q->p.z,60,F_ALL,K,200);float b=1e9f;for(int j=0;j<n;j++){if(seen(m,i,K[j])||!spot(m,K[j],&c,&r))continue;float X=wr(c.x-q->p.x),Z=wr(c.z-q->p.z),f=X*e.x+Z*e.z;if(f<3||f>l-4||f>b||fab(X*e.z-Z*e.x)>mn(WD[W_disc].pull,f*.5f))continue;b=f;k=K[j];}if(!same(k,q->mk)){q->mk=k;touch(q);}}
  if(q->mk.k&&!seen(m,i,q->mk)&&spot(m,q->mk,&c,&r)){c=wv(c,q->p);if(dot(c,e)>1.5f)e=norm(c);}
  q->d=e;V3 p=add(q->p,mul(e,L));p.y=mx(p.y,mx(hfast(p.x,p.z),0)+DH);q->p=p;return 0;}
SF_(GunS) discS(const Disc*q){return made(W_disc,q->a,q->dmg,0,q->rate,q->pw);}
SF_(float) dhot(const Disc*q){return q->hot?WD[W_disc].hot:1;}
static void discBurst(Match*m,Disc*q){if(q->a!=C_tnt||m->pred)return;GunS s=discS(q);EV(m,E_boom,q->ob.o,.b=W_disc,.v=700,.p=q->p);area(m,q->ob.o,q->p,7,q->dmg*.7f*dhot(q),&s,W_disc|BLAST);}
static void steer(Match*m,Disc*q){V3 o=m->p[q->ob.o].aim.o,d=m->p[q->ob.o].aim.d,e=norm(wv(add(o,mul(d,len(wv(q->p,o))+16)),q->p));float a=macos(dot(e,q->d)),t=mn(1,3.2f*DT/(a>0?a:1));q->d=norm(add(mul(q->d,1-t),mul(e,t)));if(q->sk){if(q->d.y>.04f)q->sk=0;else{e=gfwd(q->d);if(e.x||e.z)q->d=e;}}}
// hanging in the air (Blender) or stuck in something (Chainsaw). 1 while it lasts
static int discHold(Match*m,Disc*q){int i=q->ob.o;V3 c;float r;if(m->t>q->hu||q->rc>1)return 0;if(q->st.k){if(!spot(m,q->st,&c,&r)){if(q->ret||q->rc)return 0;q->st=(Tgt){0};q->md=0;q->hu=0;touch(q);return 1;}q->p=V(c.x,c.y+.3f,c.z);}
  if(m->t<q->ht)return 1;q->ht=m->t+.2f;if(m->pred)return 1;GunS s=discS(q);float D=q->dmg*dhot(q);if(q->st.k)land1(m,i,&s,q->st,q->p,D*.7f,q->d,0);
  else{Tgt L[128];int k=foes(m,i,q->p.x,q->p.z,14,F_ALL,L,128),n=0;for(int j=0;j<k;j++){if(!spot(m,L[j],&c,&r))continue;float X=wr(q->p.x-c.x),Z=wr(q->p.z-c.z),l=sq(X*X+Z*Z);if(l<5.2f+sizeOf(m,L[j])&&fab(c.y-q->p.y)<3.5f)land1(m,i,&s,L[j],c,D*.55f,q->d,0);else if(L[j].k==T_UNIT&&n<6&&!(q->tk&1)){n++;if(l<=0)l=1;shv(m,L[j],X/l*6,Z/l*6);}}q->tk++;}
  EV(m,E_dgrind,i,.p=q->p);return 1;}
static void circle(Match*m,Disc*q,V3 h){int i=q->ob.o;Veh*v=rideP(m,i);float a=ang(m->t*5.5f+i),R_=(v?VD[v->type].half[2]:1)+3.4f,c=mcos(a),s=msin(a),r;q->p=V(h.x+c*R_,h.y,h.z+s*R_);q->p.y=mx(h.y,hfast(q->p.x,q->p.z)+DH);q->d=V(-s,0,c);q->sp=0;if(m->pred||m->t<q->ht)return;q->ht=m->t+.35f;
  Tgt L[64];int k=foes(m,i,h.x,h.z,R_+1.4f,F_ALL,L,64),n=0;GunS S=discS(q);for(int j=0;j<k;j++){V3 p;if(!spot(m,L[j],&p,&r)||dxz(p.x,p.z,h.x,h.z)>=R_+1.4f+sizeOf(m,L[j])||fab(p.y-h.y)>=3.5f)continue;n=1;land1(m,i,&S,L[j],p,q->dmg*.45f,q->d,0);}if(n)EV(m,E_dgrind,i,.p=q->p);}
static void discTurn(Match*m,Disc*q){touch(q);if(q->ret){q->md=0;q->st.k=0;return;}if(q->a==C_halt&&!q->hu){q->hu=m->t+2.5f;q->ht=0;q->md=1;q->rc=q->rc?1:0;return;}q->md=0;q->st.k=0;discBurst(m,q);q->ret=1;q->rt=m->t;q->sp=22;q->k=q->rc?cl(.5f+(q->path-WD[W_disc].min)/50,.5f,1):1; // called back early it is still slow: half the damage at 20 m, all of it from 45 m
  m->g.nsee[q->ob.o]=0;EV(m,E_dturn,q->ob.o,.p=q->p);}
// everyone the blade touched between a and b
typedef struct{Tgt t;V3 p;}Cut;
static int discTouch(Match*m,int i,V3 a,V3 b,Cut*C,int cap){V3 d=wv(b,a),c;float L2=dot(d,d),r;int n=0;if(L2<=0)L2=1;Tgt L[96];int k=foes(m,i,b.x,b.z,8,F_ALL,L,96);for(int j=0;j<k&&n<cap;j++){if(!spot(m,L[j],&c,&r))continue;float h=1;r=.5f;if(L[j].k==T_UNIT){const UnitT*E=UD+m->u[L[j].i].type;r=E->r;if(E->air)h=r;else{h=E->h/2+.2f;c.y=m->u[L[j].i].y+E->h/2;}}else if(L[j].k==T_VEH){const VehT*D=VD+m->v[L[j].i].type;c.y+=.2f;h=D->half[1]+.6f;r=D->half[2]*.75f;}
    V3 w=wv(c,a);float t=cl(dot(w,d)/L2,0,1),x=w.x-d.x*t,z=w.z-d.z*t,q=r+WD[W_disc].fatW;if(x*x+z*z<q*q&&fab(w.y-d.y*t)<h+.35f)C[n++]=(Cut){L[j],V(a.x+w.x,c.y,a.z+w.z)};}return n;}
static void discCut(Match*m,Disc*q,V3 a){int i=q->ob.o;Cut C[48];int n=discTouch(m,i,a,q->p,C,48);GunS s=discS(q);for(int j=0;j<n;j++){Tgt t=C[j].t;V3 p=C[j].p,c;float r;if(seen(m,i,t)||(q->ret&&!open_(m,V(a.x,a.y+.4f,a.z),p,1)))continue;m->g.see[i][m->g.nsee[i]<32?m->g.nsee[i]++:(int)(rnd(m)*32)]=t;p.y=q->p.y;land1(m,i,&s,t,p,q->dmg*q->k*dhot(q),q->d,0);q->k=mx(.4f,q->k*WD[W_disc].keep);EV(m,E_dcut,i,.b=q->hot,.c=t.k,.p=p);
    if(q->a==C_bite&&!q->hu&&!q->ret&&spot(m,t,&c,&r)){q->st=t;q->hu=m->t+1.6f;q->ht=m->t+.2f;q->md=1;touch(q);}}
  for(int j=0;j<map.nboom+16;j++){V3 p;float r;if(j<map.nboom&&(fab(wr(map.boom[j].x-q->p.x))>4||fab(wr(map.boom[j].z-q->p.z))>4))continue;if(spot(m,(Tgt){T_BARREL,0,j},&p,&r)&&fab(wr(p.x-q->p.x))<2&&fab(wr(p.z-q->p.z))<2&&fab(p.y-q->p.y)<1.8f)hurt(m,(Tgt){T_BARREL,0,j},1,i,W_disc);}
  if(m->d.nm&&q->p.y<hfast(q->p.x,q->p.z)+2.5f)mineBlast(m,q->p,1.8f,i);}
// from the roof to the spot under the crosshair
static void aimed(Match*m,int i,const GunS*s,V3 o,V3 d,V3*a,V3*e){*a=top_(m,i,.5f,1.3f);float t=ray(m,o,d,s->range,R_GROUND|R_SOLID,0,0),r;V3 c;u16 Q[128];int n=lineU(m,o,d,t,1,Q,128);Tgt L[128+NV+NP];for(int j=0;j<n;j++)L[j]=(Tgt){T_UNIT,m->u[Q[j]].gen,Q[j]};for(int j=0;j<NV;j++)if(m->v[j].ob.on)L[n++]=(Tgt){T_VEH,m->v[j].gen,j};for(int j=0;j<NP;j++)L[n++]=(Tgt){T_FOOT,0,j};
  for(int j=0;j<n;j++){if(owner(m,L[j])==i||!spot(m,L[j],&c,&r))continue;c=wv(c,o);float l=dot(c,d);if(l<=4||l>=t)continue;c=sub(c,mul(d,l));r=sizeOf(m,L[j])+.5f;if(dot(c,c)<r*r)t=l;}V3 q=wv(add(o,mul(d,t)),*a);*e=len(q)>2?norm(q):d;}
static void discMake(Match*m,int i,Disc*q,const GunS*s,V3 o,V3 d,const Veh*v,int hot){u16 k=q->ob.ver;V3 h=gfwd(d);if(!h.x&&!h.z&&v)h=gfwd(fwd_(v->q));if(!h.x&&!h.z)h=V(1,0,0);*q=(Disc){.ob={k,1,i},.p=o,.d=d,.hd=h,.sp=mx(40,s->spd*(s->rate/WD[W_disc].rate)*(hot?1.2f:1)+mx(0,v?dot(v->v,d):0)*.8f),.max=s->range,.k=1,.dmg=s->dmg,.rate=s->rate,.pw=s->pw,.hot=hot,.a=s->a};}
static void discFire(Match*m,int i,GunS*s,V3 o,V3 d,Veh*v){GunP*g=&m->p[i].g;V3 a,e;g->ready[W_disc]=0;if(s->a==C_juggle)g->jug=g->dcHot?g->jug<5?g->jug+1:5:0;if(m->pred)return;aimed(m,i,s,o,d,&a,&e);Disc*q=m->g.d+i;discMake(m,i,q,s,a,e,v,g->dcHot);touch(q);m->g.nsee[i]=0;EV(m,E_dthrow,i,.b=g->dcHot,.p=a);}
SF_(int) discGo(GunP*g,int hot){g->dcHot=hot;g->dcWait=0;g->dcQ=g->dcHotT=0;g->ready[W_disc]=0;return 1;}
static int discTrig(Match*m,int i,int held,int was,int fresh){GunP*g=&m->p[i].g;Disc*q=m->g.d+i;float T=m->t;int dn=held&&(fresh||!was),up=!fresh&&was&&!held;if(dn){g->dcDn=T;g->dcTap=0;}
  if(q->ob.on&&q->md!=2){V3 h;if(dn&&!q->ret){q->rc=q->hu?2:1;touch(q);g->dcTap=1;}if(up&&!(g->dcTap&&T-g->dcDn<.22f)){float l=home(m,i,&h)?len(wv(h,q->p)):99;if(q->ret&&l<.13f*q->sp)g->dcQ=T+.4f;else g->dcWait=1;}return 0;}
  if(g->dcQ>T)return discGo(g,1);g->dcQ=0;if(up){if(T<g->dcHotT)return discGo(g,1);g->dcWait=1;}return g->dcWait&&T>=g->dcCd&&rdy(m,i,W_disc)?discGo(g,0):0;}
static void discStep(Match*m){const WpT*W=WD+W_disc;for(int i=0;i<NP;i++){Disc*q=m->g.d+i;if(!q->ob.on)continue;GunP*g=&m->p[i].g;V3 h,a=q->p;if(!home(m,i,&h)){q->ob.on=0;touch(q);EV(m,E_dlost,i,.p=q->p);g->dcCd=m->t+1;continue;}
    if(q->md==2){if(waOf(m,i,W_disc)!=C_orbit){q->ob.on=0;touch(q);}else circle(m,q,h);continue;}if(q->md==1){if(!discHold(m,q))discTurn(m,q);continue;}
    if(q->ret){if(discBack(m,q,h)){if(q->a==C_orbit){q->md=2;q->ht=0;q->hot=0;}else q->ob.on=0;touch(q);g->dcCd=m->t+W->re/(q->rate/W->rate);g->dcHotT=m->t+W->hotT;if(gunOf(m,i)==W_disc&&g->dcQ>m->t)g->dcCd=0;EV(m,E_dcatch,i,.p=q->p);continue;}}
    else{if(q->a==C_guided)steer(m,q);int r=discFly(m,q,DT);if(r==1){touch(q);m->g.nsee[i]=0;discBurst(m,q);EV(m,E_dbounce,i,.b=q->n,.p=q->p);}else if(r==2)EV(m,E_dskim,i,.p=q->p);if(q->n>W->bn||q->path>=q->max-.5f||(q->rc&&q->path>=W->min))discTurn(m,q);}
    q->p=wrap(q->p);if(!m->pred)discCut(m,q,add(q->p,wv(a,q->p)));}}
// ---- sticky bombs. Hold to lay them, let go and they stay, press again and all of them go off. Your own blast throws you but never hurts you
#define ST_ .9f
#define SPAN 15.f
SF_(float) armOf(int a){return a==C_hair?.05f:a==C_batter?.3f:WD[W_sticky].arm;}
SF_(int) armed(const Match*m,const Bomb*b,float e){return m->t>=b->t+armOf(b->a)-e;}
SF_(GunS) bombS(const Bomb*b){return made(W_sticky,b->a,b->dmg,b->r,b->rate,b->pw);}
// a player's bombs, the oldest first. all 0: only those that can go off
static int bombs(Match*m,int i,Bomb**L,int all,float e){int n=0;for(int j=0;j<NBOMB;j++){Bomb*b=m->g.b[i]+j;if(!b->ob.on||b->x>0||(!all&&!armed(m,b,e)))continue;int k=n++;while(k&&(L[k-1]->t>b->t||(L[k-1]->t==b->t&&(i8)(L[k-1]->n-b->n)>0))){L[k]=L[k-1];k--;}L[k]=b;}return n;}
int bombReady(const Match*m,int i){for(int j=0;j<NBOMB;j++){const Bomb*b=m->g.b[i]+j;if(b->ob.on&&b->x<=0&&armed(m,b,.12f))return 1;}return 0;}
float clipOf(const Match*m,int i,const GunS*s){const GunP*g=&m->p[i].g;return mn(s->clip,g->clip+(m->t-g->clipT)/s->re*s->rate/WD[W_sticky].rate);}
// low arc from a through q at speed c
static V3 arc(V3 a,V3 q,float c){V3 w=wv(q,a);float g=13,D=hz(w);if(D<=0)D=.01f;float k=c*c*c*c-g*(g*D*D+2*w.y*c*c),t=k>0?(c*c-sq(k))/(g*D):1,h=c/sq(1+t*t);return V(w.x/D*h,h*t,w.z/D*h);}
// where you look is where it lands
static void bombAim(Match*m,int i,const GunS*s,float j,V3*p,V3*u){Veh*v=rideP(m,i);V3 o=m->p[i].aim.o,d=m->p[i].aim.d,a=v?top_(m,i,.6f,0):add(o,mul(d,.5f)),n,c;float L=s->range+(v?len(wv(o,a)):0),t=ray(m,o,d,L,R_GROUND|R_SOLID|R_TRAIN,0,0),r;int h;t=vehRay(m,o,d,t,v?m->p[i].veh:-1,&h,&n);
  u16 Q[128];int k=lineU(m,o,d,t,0,Q,128);for(int e=0;e<k+NV+NP;e++){Tgt T=e<k?(Tgt){T_UNIT,m->u[Q[e]].gen,Q[e]}:e<k+NV?(Tgt){T_VEH,m->v[e-k].gen,e-k}:(Tgt){T_FOOT,0,e-k-NV};if((T.k==T_VEH&&!m->v[T.i].ob.on)||owner(m,T)==i||!spot(m,T,&c,&r))continue;r=sizeOf(m,T);c=wv(c,o);float l=dot(c,d);if(l>2&&l<t+r&&len(sub(c,mul(d,l)))<r*ease(m,i))t=mn(t,l);}
  V3 q=add(o,mul(d,t));if(j>0){float x=rnd(m),z=rnd(m);q.x+=(x-.5f)*j;q.z+=(z-.5f)*j;}*p=a;*u=arc(a,q,s->sp+mx(0,v?dot(v->v,d):0));}
// one step of flight. 1: it stuck to something
static int bombFly(Match*m,Bomb*b,float h){V3 a=b->p,mv=V(b->v.x*h,(b->v.y-13*h/2)*h,b->v.z*h),q=add(a,mv),n={0};int o=b->ob.o;b->v.y-=13*h;if(portCross(m,a,&q,&b->v)){b->p=q;return 0;}float L=len(mv);if(L<1e-6f)L=1e-6f;V3 d=mul(mv,1/L),vn;Tgt K[32],H,T;
  int k=foes(m,o,q.x,q.z,.5f,1<<T_UNIT,K,32);for(int j=0;j<k;j++){const Unit*e=m->u+K[j].i;const UnitT*E=UD+e->type;float x=wr(q.x-ux(m,e)),z=wr(q.z-uz(m,e)),r=E->r+.35f;if(x*x+z*z<r*r&&q.y>e->y-(E->air?E->r:.3f)&&q.y<e->y+(E->air?E->r:E->h)+.3f){b->p=q;b->on=K[j];b->off=V(x,q.y-e->y,z);return 1;}}
  for(int j=0;j<NP;j++){const Player*p=m->p+j;if(j==o||!p->alive||p->out||p->veh>=0||m->t<p->safe)continue;V3 w=wv(q,p->p);if(w.x*w.x+(w.y-.9f)*(w.y-.9f)+w.z*w.z<1.21f){b->p=q;b->on=(Tgt){T_FOOT,0,j};b->off=w;return 1;}}
  float w=ray(m,a,d,L,R_SOLID,&n,&H),tr=train_ray(m,a,d,L,&T);int hv;float r=vehRay(m,a,d,w,m->p[o].veh,&hv,&vn);
  if(tr<r){Car c=carNow(m,T.i);float C=mcos(c.yaw),N=msin(c.yaw);b->p=add(a,mul(d,tr));float x=wr(b->p.x-c.x),z=wr(b->p.z-c.z);b->on=(Tgt){T_TRAIN,0,T.i};b->off=V(x*C-z*N,b->p.y-c.y,x*N+z*C);return 1;}
  if(hv>=0){const Veh*v=m->v+hv;b->p=add(add(a,mul(d,r)),mul(vn,.14f));b->on=(Tgt){T_VEH,v->gen,hv};b->off=qrot(qinv(v->q),wv(b->p,v->p));return 1;}
  if(H.k){b->p=add(add(a,mul(d,w)),mul(n,.14f));b->on=(Tgt){T_GROUND,0,0};b->off=n;return 1;}
  b->p=q;float y=hfast(q.x,q.z);if(q.y<y+.12f){b->p.y=y+.12f;b->on=(Tgt){T_GROUND,0,0};b->off=V(0,0,0);return 1;}return 0;}
// where a stuck bomb is now. 0: what held it is gone
static int bombAt(Match*m,Bomb*b){V3 f=b->off,p;float r;int i=b->on.i;switch(b->on.k){case T_VEH:{const Veh*v=m->v+i;if(!v->ob.on||v->gen!=b->on.g)return 0;b->p=add(v->p,qrot(v->q,f));return 1;}case T_UNIT:{if(!spot(m,b->on,&p,&r))return 0;const Unit*e=m->u+i;b->p=V(ux(m,e)+f.x,e->y+f.y,uz(m,e)+f.z);return 1;}
    case T_FOOT:{const Player*q=m->p+i;if(!q->alive||q->out||q->veh>=0)return 0;b->p=add(q->p,f);return 1;}case T_TRAIN:{Car c=carNow(m,i);float C=mcos(c.yaw),N=msin(c.yaw);b->p=V(c.x+f.x*C+f.z*N,c.y+f.y,c.z-f.x*N+f.z*C);return 1;}}return 1;}
static void bombDrop(Match*m,Bomb*b,int fizz){b->ob.on=0;b->x=0;touch(b);if(fizz)EV(m,E_fizz,b->ob.o,.p=b->p);}
typedef struct{Tgt t;V3 c;float d;int n;Bomb*b;}Reach;
// what bombs L of player i would do to everyone in reach: how much, how many of them reach it and the nearest
static int reach(Match*m,int i,Bomb**L,int nb,Reach*O,int cap){V3 a=L[0]->p,c;float R_=0,r;int no=0;for(int j=0;j<nb;j++)R_=mx(R_,dxz(L[j]->p.x,L[j]->p.z,a.x,a.z)+L[j]->r+3);Tgt K[256];int k=foes(m,i,a.x,a.z,R_,F_ALL,K,256);for(int q=0;q<k&&no<cap;q++){if(!spot(m,K[q],&c,&r))continue;r=sizeOf(m,K[q]);float D[NBOMB],mi=1e9f;int n=0;Bomb*N=0;
    for(int j=0;j<nb;j++){Bomb*b=L[j];const Veh*h=b->hull&&b->on.k==T_VEH?m->v+b->on.i:0;V3 w=wv(c,h?h->p:b->p);if(fab(w.x)+fab(w.z)>b->r*3+r)continue;float d=same(b->on,K[q])?0:mx(0,len(w)-r-(h?VD[h->type].half[2]*.9f:0));if(d<b->r){float x=b->dmg*(1-.6f*d/b->r);int e=n++;while(e&&D[e-1]<x){D[e]=D[e-1];e--;}D[e]=x;if(d<mi){mi=d;N=b;}}}
    if(!n)continue;float s=0,f=1;for(int j=0;j<n;j++,f*=ST_)s+=D[j]*f;O[no++]=(Reach){K[q],c,s,n,N};}return no;}
static int boom(Match*m,int i,Bomb**L,int n,float fly1){if(!n)return 0;Bomb B[NBOMB],*Q[NBOMB];for(int j=0;j<n;j++){B[j]=*L[j];Q[j]=B+j;bombDrop(m,L[j],0);}GunS s=bombS(B);Veh*v=rideP(m,i);Player*P=m->p+i;V3 at=v?v->p:P->p;
  if(!m->pred){Reach O[128];int k=reach(m,i,Q,n,O,128),left=5;for(int j=0;j<k;j++){V3 w=wv(O[j].c,O[j].b->p);float l=hz(w);if(l<=0)l=1;land1(m,i,&s,O[j].t,O[j].c,O[j].d,V(w.x/l,.3f,w.z/l),0);}
    for(int g=0;g<2;g++)for(int j=0;j<k&&left;j++)if(O[j].t.k==(g?T_UNIT:T_VEH)){V3 w=wv(O[j].c,O[j].b->p),c;float l=hz(w),f=(5+3*O[j].n)*(s.a==C_domino?.5f:1),r;if(l<=0)l=1;left--;if(spot(m,O[j].t,&c,&r))shv(m,O[j].t,w.x/l*f,w.z/l*f);}}
  // your own ride: away from the blast and up
  if(v||P->alive){V3 u={0};int c=0;for(int j=0;j<n;j++){V3 d=wv(at,B[j].p);float D=len(d);if(D>B[j].r+1)continue;V3 e=norm(V(d.x,fab(d.y)*.5f+.1f,d.z));u=add(u,mul(norm(V(e.x*.8f,.85f,e.z*.8f)),1-.5f*D/(B[j].r+1)));c++;}
    if(c){float f=(B[0].hull?.6f:1)*fly1*mn(16,9+2.2f*c)*(v?sq(sq(VD[v->type].shove))*(VD[v->type].heli?.7f:1):.8f);u=mul(norm(u),f*mn(1,len(u)));if(v){V3 q=V(v->v.x+u.x,mx(v->v.y,0)+u.y,v->v.z+u.z);float l=len(q);v->fl=0;v->v=l>55?mul(q,55/l):q;v->lastV=v->v;v->softT=m->t+5;v->softV=6;v->punT=m->t+1.2f;}else{P->v=add(P->v,u);P->v.y=mx(P->v.y,u.y);P->ground=0;P->glide=m->t+4;}EV(m,E_hopp,i,.b=c,.p=at);}}
  if(m->pred)return n;for(int j=0;j<n;j++){V3 p=B[j].p;float r=B[j].r;barrelBlast(m,p,r,i);iceBlast(m,p,r,i);mineBlast(m,p,r,i);for(int o=0;o<NP;o++)if(o!=i)for(int k=0;k<NBOMB;k++){Bomb*b=m->g.b[o]+k;if(b->ob.on&&b->x<=0&&len(wv(b->p,p))<r*.8f)bombDrop(m,b,1);}EACHG(m,i,&s,burst,p,r,B[j].dmg);EV(m,E_bang,i,.b=j,.c=n,.v=(u16)(r*100),.p=p);}return n;}
static int blow(Match*m,int i,Bomb**L,int n){if(!n)return 0;int a=L[0]->a;
  if(a==C_field&&n>1){V3 o=m->p[i].aim.o,d=m->p[i].aim.d;float k=-2;Bomb*q=L[0];int c=0;for(int j=0;j<n;j++){V3 w=wv(L[j]->p,o);float l=len(w),x=dot(w,d)/(l>0?l:1);if(x>k){k=x;q=L[j];}}V3 p=q->p;for(int j=0;j<n;j++)if(len(wv(L[j]->p,p))<9)L[c++]=L[j];n=c;} // Minefield: the bomb nearest to the crosshair and what lies around it
  if(a==C_domino&&n>1){for(int j=0;j<n;j++){Bomb*b=L[j];b->x=mx(.001f,m->t+.1f*j);b->dn=j;b->on=(Tgt){T_GROUND,0,0};b->off=V(0,0,0);b->fl=0;touch(b);}return n;}return boom(m,i,L,n,1);}
static int bombTrig(Match*m,int i,const GunS*s,int held,int was){GunP*g=&m->p[i].g;Bomb*L[NBOMB];if(held&&!was&&bombReady(m,i)){int n=bombs(m,i,L,0,.12f);blow(m,i,L,n);g->hold=m->t+.35f;return 0;}return held&&m->t>=g->hold&&clipOf(m,i,s)>=1&&!(s->a==C_batter&&bombs(m,i,L,1,0)>=s->max);}
static void bombFire(Match*m,int i,GunS*s,V3 o,V3 d,Veh*v){GunP*g=&m->p[i].g;g->clip=clipOf(m,i,s)-1;g->clipT=m->t;if(m->pred)return;Bomb*L[NBOMB];int n=bombs(m,i,L,1,0);V3 p,u;bombAim(m,i,s,1.3f,&p,&u);if(n>=s->max)blow(m,i,L,1);Bomb*b=0;for(int j=0;j<NBOMB&&!b;j++)if(!m->g.b[i][j].ob.on)b=m->g.b[i]+j;if(!b)return;
  u16 k=b->ob.ver;*b=(Bomb){.ob={k,1,i},.p=p,.v=u,.t=m->t,.dmg=s->dmg,.r=s->rad,.rate=s->rate,.pw=s->pw,.fl=1,.n=++g->bombN,.a=s->a};if(s->a==C_batter&&v){float a=n%6*1.047f+.3f;const float*h=VD[v->type].half;b->fl=0;b->hull=1;b->on=(Tgt){T_VEH,v->gen,m->p[i].veh};b->off=V(msin(a)*(h[0]+.1f),h[1]*.6f,-mcos(a)*h[2]*.8f);}touch(b);EV(m,E_plop,i,.p=p);}
#define NEAR2(L,n) for(int _j=1;_j<(n);_j++){Bomb*a=(L)[_j-1],*b=(L)[_j];if(a->fl||b->fl)continue;V3 D=wv(b->p,a->p);if(dot(D,D)>=SPAN*SPAN)continue;
// lightning from each bomb to the next one laid
static void wire(Match*m,int i,Bomb**L,int n){Tgt S[96],K[64];int ns=0;NEAR2(L,n)float l=D.x*D.x+D.z*D.z;if(l<=0)l=1;GunS s=bombS(a);int k=foes(m,i,a->p.x+D.x/2,a->p.z+D.z/2,SPAN/2+2,F_ALL,K,64);for(int j=0;j<k;j++){int e=0;V3 c;float r;while(e<ns&&!same(S[e],K[j]))e++;if(e<ns||ns>=96||!spot(m,K[j],&c,&r))continue;V3 w=wv(c,a->p);float t=cl((w.x*D.x+w.z*D.z)/l,0,1),x=w.x-D.x*t,z=w.z-D.z*t;if(sq(x*x+z*z)>sizeOf(m,K[j])+.9f||fab(w.y-D.y*t)>3.4f)continue;S[ns++]=K[j];land1(m,i,&s,K[j],c,a->dmg*.2f,V(0,0,0),0);}}if(ns)EV(m,E_wire,i,.p=L[0]->p);}
float bombVal(Match*m,int i,int*hot,int*kill,int*all){Bomb*L[NBOMB];int n=bombs(m,i,L,0,0);*hot=*kill=*all=0;if(!n)return 0;Reach O[128];int k=reach(m,i,L,n,O,128);float v=0;for(int j=0;j<k;j++){Tgt t=O[j].t;int u=t.k==T_UNIT;float e=O[j].d*vf(t),h=u?m->u[t.i].hp:t.k==T_VEH?m->v[t.i].hp:100;++*hot;v+=mn(e,h)*(u?.6f:1);if(!u&&e>=h)*kill=1;if(O[j].n>*all)*all=O[j].n;}return v;}
// rivals can shoot them: they only fizzle
static void bombShot(Match*m){for(int i=0;i<NP;i++){const Player*P=m->p+i;if(!P->g.held||!P->alive||P->out||!alive(m,i))continue;int w=gunOf(m,i),got=0;if(w==W_sticky||w==W_launcher)continue;GunS s;V3 o=P->aim.o,d=P->aim.d;for(int j=0;j<NP*NBOMB;j++){Bomb*b=m->g.b[0]+j;if(!b->ob.on||b->ob.o==i||b->fl||b->hull||b->x>0)continue;V3 x=wv(b->p,o);float l=dot(x,d);if(l<=0||l>300)continue;if(!got){got=1;s=gunStats(m,i,w);}
      if(l<s.range+8&&len(sub(x,mul(d,l)))<.6f+l*.012f+(w==W_flame||s.pel>1?l*.12f:0)&&open_(m,o,add(b->p,V(0,.3f,0)),1)){bombDrop(m,b,1);EV(m,E_hit,i,.c=T_MINE,.p=b->p);break;}}}}
static void bombStep(Match*m){int slow[NV]={0},any=0;for(int k=0;k<NP*NBOMB;k++){Bomb*b=m->g.b[0]+k;if(!b->ob.on)continue;any=1;int o=b->ob.o,mag=b->a==C_weight;
    if(b->x>0){if(!alive(m,o)){bombDrop(m,b,1);continue;}if(m->t<b->x)continue;b->dmg*=1.1f*(1+.24f*b->dn);b->r*=.95f+.07f*b->dn;boom(m,o,&b,1,b->dn?.55f:1);continue;}
    if(!m->pred&&(!alive(m,o)||!m->p[o].alive||m->t-b->t>(b->on.k==T_GROUND||!b->on.k||b->hull?b->a==C_field?90:b->a==C_fence?45:b->a==C_batter?60:30:mag?16:10))){bombDrop(m,b,1);continue;}
    if(b->fl){if(mag)for(int j=0;j<NV;j++){const Veh*v=m->v+j;if(!v->ob.on||v->o==o||!alive(m,v->o))continue;V3 w=wv(add(v->p,V(0,.3f,0)),b->p);float l=len(w);if(l<13&&dot(w,b->v)>-l*9){float c=mx(24,len(v->v)+16)/(l>0?l:1),h=9*DT;b->v=V(lerp(b->v.x,w.x*c,h),lerp(b->v.y,w.y*c+1,h),lerp(b->v.z,w.z*c,h));break;}}
      if(bombFly(m,b,DT)){b->fl=0;touch(b);EV(m,E_stuck,o,.b=b->on.k,.v=b->on.i,.p=b->p);}else if(b->p.y<-20||m->t-b->t>6)bombDrop(m,b,0);b->p=wrap(b->p);continue;}
    if(!bombAt(m,b)){b->on=(Tgt){0};b->off=V(0,0,0);b->hull=0;b->fl=1;b->v=V(0,2,0);touch(b);continue;}b->p=wrap(b->p);if(mag&&b->on.k==T_VEH)slow[b->on.i]++;
    if(b->on.k==T_GROUND&&(b->off.x||b->off.y||b->off.z)&&(m->n+k)%40==0){V3 n=b->off;if(ray(m,add(b->p,mul(n,.2f)),mul(n,-1),.9f,R_SOLID,0,0)>=.9f&&b->p.y>hfast(b->p.x,b->p.z)+.3f){b->off=V(0,0,0);b->on=(Tgt){0};b->fl=1;b->v=V(0,0,0);touch(b);}}}
  if(!any)return;for(int j=0;j<NV;j++)if(slow[j]&&!m->v[j].parked){Veh*v=m->v+j;float k=mexp(-DT*mn(.6f,.16f*slow[j]));v->v.x*=k;v->v.z*=k;v->lastV=v->v;}
  if(m->pred)return;for(int i=0;i<NP;i++)if(waOf(m,i,W_sticky)==C_fence&&(m->n+i)%15==0){Bomb*L[NBOMB];int n=bombs(m,i,L,0,0);if(n>1)wire(m,i,L,n);}if(m->n%6==0)bombShot(m);}
// ---- missile pod
SF_(GunS) misS(const Miss*x){GunS s=made(W_swarm,x->a,x->dmg,0,x->rate,x->pw);if(x->mini){s.mini=1;s.life=2.6f;s.spd=44;s.turn=70;s.see=180;s.arm=0;}else{s.jav=x->a==C_javelin;s.wolf=x->a==C_wolf;s.sleep=x->a==C_sleeper;s.laser=x->a==C_laser;if(s.jav){s.spd=88;s.life=3.2f;s.turn=34;s.fuse=1.8f;}}return s;}
static Miss*newMiss(Match*m,int i){int j=0;while(j<m->g.nm&&m->g.m[j].ob.on)j++;if(j>=NMISS)return 0;if(j==m->g.nm)m->g.nm++;Miss*x=m->g.m+j;u16 v=x->ob.ver;*x=(Miss){.ob={v,1,i}};touch(x);return x;}
// the next target to lock: near the crosshair, and rather a new one than the same again. Units never get more than it takes to kill them
static int pick(Match*m,int i,const GunS*s,V3 o,V3 d,float cone,Tgt*T){const GunP*g=&m->p[i].g;Hit H[4];int nh=0,lag=lagOf(m,i);float cc=mcos(mn(3,cone+.1f));for(int pass=0;pass<2;pass++){
#define TRY(T_,P_,R_) {V3 q=wv(P_,o);float l=len(q),k=dot(q,d);if(l>0&&l<=s->range&&k>=cc*l){float a=mx(0,macos(k/l)-mn(.1f,(R_)/l));if(a<=cone){int n=0;for(int e=0;e<g->nlk;e++)n+=same(g->lk[e],T_);if(!((T_).k==T_UNIT&&n&&n*s->dmg*(UD[m->u[(T_).i].type].armor?.5f:1)>=m->u[(T_).i].hp))nh=put1(H,nh,4,(Hit){a/cone+n*.45f,T_,0});}}}
    if(!pass){NEARU(m,o.x+d.x*s->range/2,o.z+d.z*s->range/2,s->range/2+8,q){const Unit*e=m->u+q;if(e->o==i||e->hp<=0)continue;float X=wr(ux(m,e)-o.x),Z=wr(uz(m,e)-o.z);if(X*d.x+Z*d.z<-9||X*X+Z*Z>s->range*s->range)continue;Tgt t={T_UNIT,e->gen,q};V3 p=add(V(ux(m,e),e->y+(UD[e->type].air?0:1),uz(m,e)),back_(m,t,lag));TRY(t,p,UD[e->type].r)}}
    else{for(int j=0;j<NV;j++){const Veh*v=m->v+j;if(!v->ob.on||v->o==i||!alive(m,v->o)||guarded(m,v))continue;Tgt t={T_VEH,v->gen,j};V3 p=add(v->p,back_(m,t,lag));TRY(t,p,VD[v->type].half[2]*.8f)}for(int j=0;j<NP;j++){const Player*p=m->p+j;if(j==i||!p->alive||p->out||p->veh>=0||m->t<p->safe)continue;Tgt t={T_FOOT,0,j};V3 c=V(p->p.x,p->p.y+1.1f,p->p.z);TRY(t,c,.5f)}}}
  for(int j=0;j<nh;j++){V3 p;float r;if(spotL(m,H[j].k,lag,&p,&r)&&open_(m,o,p,1)){*T=H[j].k;return 1;}}*T=(Tgt){0};return 0;}
static int misSleep(Match*m,Miss*x){float y=hfast(x->p.x,x->p.z);if(x->a!=C_sleeper||x->wk||x->mini||y<.3f)return 0;x->p.y=y+.25f;x->st=2;x->z=m->t+14;x->zt=m->t+.6f;x->tg=(Tgt){0};touch(x);int n=0;Miss*o=0;for(int j=0;j<m->g.nm;j++){Miss*q=m->g.m+j;if(q->ob.on&&q->st==2&&q->ob.o==x->ob.o){n++;if(!o||q->z<o->z)o=q;}}if(n>10)o->z=m->t+.01f;return 1;}
// e: where the crosshair ends, for missiles without a target
static void launch(Match*m,int i,GunS*s,V3 e){if(m->pred)return;GunP*g=&m->p[i].g;int n=g->nlk,c=n>2?n:2;float dmg=s->dmg;Tgt L[NLOCK];cpy(L,g->lk,sizeof L);Veh*v=rideP(m,i);if(s->jav){dmg*=mx(2,n*.85f)*(1+mn(.45f,(v?v->speed:0)/80));int b=0,bk=0;for(int j=0;j<n;j++){int k=0;for(int q=0;q<n;q++)k+=same(L[j],L[q]);if(k>bk){bk=k;b=j;}}if(n)L[0]=L[b];n=n?1:0;c=1;}
  u16 id=++m->g.vn;for(int j=0;j<c+(s->sleep?2:0);j++){Miss*x=newMiss(m,i);if(!x)return;x->e=e;x->j=j;x->n=id;x->a=s->a;x->dmg=dmg;x->rate=s->rate;x->pw=s->pw;x->t=m->t+j*.065f;if(j<c){if(j<n)x->tg=L[j];continue;}
    V3 p=top_(m,i,.7f,1.7f),u=v?V(v->v.x,0,v->v.z):V(0,0,0);u=norm(u);float w=j>c?2:-2;x->j=j-c;x->p=wrap(V(p.x-u.x*3+w*(u.z?u.z:1),0,p.z-u.z*3-w*u.x));x->d=V(0,1,0);x->v=20;if(!misSleep(m,x))x->ob.on=0;}}
static void misStart(Match*m,Miss*x){int i=x->ob.o,j=x->j;Veh*v=rideP(m,i);V3 f=top_(m,i,.7f,1.7f),q,R_,U;float r;V3 E=wv(x->tg.k&&spot(m,x->tg,&q,&r)?q:x->e,f),D=norm(E);float u=cl(24+(v?dot(v->v,D):0),24,44),F=cl(len(E)/45,.12f,1)*24/u,sd=j%2?1:-1;sides(D,&R_,&U);x->p=add(f,mul(R_,sd*.55f));x->d=x->tg.k?norm(add(D,add(mul(R_,sd*(.14f+.1f*(j>>1))*F),V(0,(.3f+.06f*(j%3))*F,0)))):norm(wv(x->e,x->p));x->v=u;x->st=1;x->t=m->t;touch(x);EV(m,E_swgo,i,.b=j,.p=x->p,.q=x->d);}
static void misLose(Match*m,Miss*x){if(x->tg.k==T_VEH||x->tg.k==T_FOOT)EV(m,E_swmiss,x->ob.o,.b=x->tg.k,.v=x->tg.i,.p=x->p);x->tg=(Tgt){0};x->lost=1;touch(x);}
static void misPack(Match*m,Miss*x,Tgt o){Tgt L[128];Hit H[3];int nh=0,k=foes(m,x->ob.o,x->p.x,x->p.z,26,F_ALL,L,128);V3 c;float r;for(int j=0;j<k;j++)if(spot(m,L[j],&c,&r)){float l=dxz(c.x,c.z,x->p.x,x->p.z);if(l<26)nh=put1(H,nh,3,(Hit){l+(same(L[j],o)?30:0),L[j],0});}if(!nh)return;
  for(int j=0;j<3;j++){Miss*y=newMiss(m,x->ob.o);if(!y)return;float a=j*2.1f+x->j;y->st=1;y->mini=1;y->e=x->p;y->j=j;y->tg=H[j%nh].k;y->t=m->t-.15f;y->p=add(x->p,V(0,.6f,0));y->d=norm(V(mcos(a),1.1f,msin(a)));y->v=20;y->n=x->n;y->a=x->a;y->dmg=x->dmg*.24f;y->rate=x->rate;y->pw=x->pw;}}
static int misHit(Match*m,Miss*x,GunS*s,Tgt t,V3 q,float r,float T){V3 a=wv(q,x->p);float k=cl(dot(a,x->d),0,x->v*DT);V3 e=sub(a,mul(x->d,k));r+=s->fuse;if(dot(e,e)>r*r)return 0;if(m->pred)return 1;int i=x->ob.o;x->p=add(x->p,mul(x->d,k));land1(m,i,s,t,x->p,x->dmg*(T<s->arm?.35f:1),x->d,0);
  if(s->jav){EV(m,E_boom,i,.b=W_swarm,.v=400,.p=x->p);area(m,i,x->p,6,x->dmg*.25f,s,W_swarm|BLAST);}else if(s->wolf||x->wk)EACHG(m,i,s,burst,x->p,4,x->dmg);if(s->wolf)misPack(m,x,t);EV(m,E_swhit,i,.b=t.k,.v=t.i,.p=x->p);return 1;}
// 1: it is gone
static int misFly(Match*m,Miss*x){GunS s=misS(x);int i=x->ob.o;V3 q,p0=x->p;float r;Tgt L[64];
  if(x->st==2){if(m->t>=x->z){EV(m,E_swout,i,.p=x->p);return 1;}if(m->t<x->zt||m->pred)return 0;x->zt=m->t+.12f;Tgt b={0};float D=9;int k=foes(m,i,p0.x,p0.z,9,F_ALL,L,64);for(int j=0;j<k;j++)if(spot(m,L[j],&q,&r)){float l=len(wv(q,p0));if(l<D){D=l;b=L[j];}}
    if(b.k&&spot(m,b,&q,&r)){x->st=1;x->wk=1;x->tg=b;x->t=m->t-.2f;x->v=22;x->lost=x->hid=0;x->d=norm(add(wv(q,p0),V(0,5,0)));x->p.y+=.6f;touch(x);EV(m,E_swgo,i,.b=5,.p=x->p,.q=x->d);}return 0;}
  float T=m->t-x->t+DT;x->v=mn(s.spd,x->v+42*DT);int on=x->tg.k&&spot(m,x->tg,&q,&r);if(x->tg.k&&!on)misLose(m,x);
  if(on&&T>.14f){V3 w=wv(q,p0);float l=len(w);if(l<=0)l=1;V3 u=mul(w,1/l);float c=dot(u,x->d);if(T>.6f&&c<mcos(s.see*DEG)){misLose(m,x);on=0;}else{if(m->t>=x->see){x->see=m->t+.15f;x->hid=open_(m,p0,q,1)?0:x->hid+1;int h=s.laser&&dot(norm(wv(q,m->p[i].aim.o)),m->p[i].aim.d)>.985f;if(h!=x->hold){x->hold=h;touch(x);}if(x->hid>2){misLose(m,x);on=0;}}
      // proportional navigation: turn as fast as the line to the target turns. Nimble while still slow, stiff at speed: a late hard turn or a punch aside shakes it off
      if(on){V3 vr=sub(velOf(m,x->tg),mul(x->d,x->v)),om=mul(cross(w,vr),1/(l*l)),a=add(mul(cross(vr,om),3.5f),mul(sub(u,mul(x->d,c)),cl(1.3f-T,0,1)*160));a=sub(a,mul(x->d,dot(a,x->d)));float A=len(a),M=s.turn*(1+2.2f*cl(1.2f-T,0,1))*(x->hold?2.2f:1);if(A>M)a=mul(a,M/A);x->d=norm(add(x->d,mul(a,DT/x->v)));}}}
  float st=x->v*DT;V3 p=add(p0,mul(x->d,st)),v=x->d;if(portCross(m,p0,&p,&v)){x->p=p;x->d=norm(v);return 0;}
  if(on){if(!(x->tg.k==T_VEH&&guarded(m,m->v+x->tg.i))&&misHit(m,x,&s,x->tg,q,r,T))return 1;}else{int k=foes(m,i,p0.x,p0.z,3,F_ALL,L,64);for(int j=0;j<k;j++)if(spot(m,L[j],&q,&r)&&misHit(m,x,&s,L[j],q,r,T))return 1;}
  Tgt h;ray(m,p0,x->d,st+.1f,R_SOLID|R_TRAIN,0,&h);if(h.k||p.y<hfast(p.x,p.z)+.1f||p.y<0){if(m->pred)return 1;if(misSleep(m,x))return 0;EV(m,E_swhit,i,.b=0,.p=p0);return 1;}
  x->p=wrap(p);if(T>s.life){if(m->pred)return 1;if(misSleep(m,x))return 0;EV(m,E_swout,i,.p=p);return 1;}return 0;}
static void misStep(Match*m){for(int j=0;j<m->g.nm;j++){Miss*x=m->g.m+j;if(!x->ob.on)continue;if(!x->st){if(m->t<x->t)continue;misStart(m,x);}Miss was=*x;if(misFly(m,x)){if(m->pred)*x=was;else{x->ob.on=0;touch(x);}}}while(m->g.nm&&!m->g.m[m->g.nm-1].ob.on)m->g.nm--;}
// what flies at a vehicle or player, soonest first
int inbound(Match*m,Tgt t,float*time){int b=0;float B=1e9f,r;V3 q;if(!m->g.nm||!spot(m,t,&q,&r))return 0;for(int j=0;j<m->g.nm;j++){const Miss*x=m->g.m+j;if(!x->ob.on||x->st!=1||!same(x->tg,t))continue;V3 w=wv(q,x->p);float l=len(w);if(l<=0)l=1;float T=l/mx(6,dot(sub(mul(x->d,x->v),velOf(m,t)),w)/l);if(T<B){B=T;b=j+1;}}if(b&&time)*time=B;return b;}
static int misTrig(Match*m,int i,GunS*s,int held,V3 o,V3 d){GunP*g=&m->p[i].g;if(!held){if(!g->nade)return 0;g->nade=0;return 1;}if(!rdy(m,i,W_swarm))return 0;if(!g->nade){g->nade=1;g->nlk=0;g->lkC=(Tgt){0};g->lkT=g->lkF=0;}int lag=lagOf(m,i);float cone=s->cone*ease(m,i);
  for(int k=g->nlk;k--;){V3 p;float r;int on=spotL(m,g->lk[k],lag,&p,&r),in=0;if(on){V3 w=wv(p,o);float l=len(w);if(l<=0)l=1;int near=dot(w,d)/l>mcos(mn(3,cone*1.8f+.05f));if(near){g->lkN[k]=g->lkN[k]>=9?1:g->lkN[k]+1;in=g->lkN[k]<9;}if(!in&&g->lkN[k]){if(near||(m->n+k)%5==0)in=open_(m,o,p,1);else in=g->lkOut[k]<=0;}}
    if(in)g->lkOut[k]=0;else if(g->lkOut[k]<=0)g->lkOut[k]=m->t;if(!on||(g->lkOut[k]>0&&m->t-g->lkOut[k]>.5f)){for(int e=k;e+1<g->nlk;e++){g->lk[e]=g->lk[e+1];g->lkOut[e]=g->lkOut[e+1];g->lkN[e]=g->lkN[e+1];}g->nlk--;}}
  int tubes=s->tubes<NLOCK?s->tubes:NLOCK;if(g->nlk>=tubes){g->lkC=(Tgt){0};g->lkT=0;return 0;}
  if(m->t>=g->lkF){g->lkF=m->t+.05f;Tgt c;pick(m,i,s,o,d,cone,&c);if(g->lkC.k&&!same(c,g->lkC)&&(!c.k||!g->nlk))g->lkT=0;g->lkC=c;}
  if(!g->lkC.k){g->lkT=0;return 0;}if(g->lkT<=0)g->lkT=m->t;if(m->t-g->lkT+DT>=s->lock*(g->nlk?1:1.8f)){int k=g->nlk++;g->lk[k]=g->lkC;g->lkOut[k]=0;g->lkN[k]=0;g->lkT=0;g->lkF=0;g->lkC=(Tgt){0};EV(m,E_swlock,i,.b=k+1,.c=k+1>=tubes);}return 0;}
static void misFire(Match*m,int i,GunS*s,V3 o,V3 d){GunP*g=&m->p[i].g;float t=ray(m,o,d,s->range,R_GROUND|R_SOLID,0,0);int n=g->nlk>2?g->nlk:2;launch(m,i,s,add(o,mul(d,t)));g->ready[W_swarm]=m->t+(.6f+.3f*n)*WD[W_swarm].rate/s->rate;g->nlk=0;g->lkC=(Tgt){0};g->lkT=0;}
// ---- the trigger
void load(Match*m,int i){GunP*g=&m->p[i].g;int w=gunOf(m,i);g->ready[w]=0;if(w==W_arc){g->arH=0;g->arOh=g->arRest=0;}else if(w==W_sticky){g->clip=gunStats(m,i,w).clip;g->clipT=m->t;}
  else if(w==W_disc){Disc*q=m->g.d+i;if(q->ob.on&&q->md!=2){q->ob.on=0;touch(q);EV(m,E_dcatch,i,.p=q->p);}g->dcCd=0;g->dcHotT=m->t+WD[W_disc].hotT;}}
// the other weapon. Each keeps its own reload
void swapGun(Match*m,int i){GunP*g=&m->p[i].g;int L[4];if(gunsOf(m,i,L)<2||!m->p[i].alive)return;g->gs=!g->gs;g->swT=m->t;g->swU=0;g->nade=0;int w=gunOf(m,i);g->ready[w]=mx(g->ready[w],m->t+.25f);}
void gunStep(Match*m,int i,const In*in){Player*P=m->p+i;GunP*g=&P->g;int k=gunOf(m,i),fire=in->k&K_FIRE&&!punchHolds(m,i,in),was=g->held;g->held=fire;arcTick(m,i);
  if(P->ca[C_sticky]&&m->t-g->clipT>.25f){int full=waOf(m,i,W_sticky)==C_hair?4:6;if(g->clip!=full){GunS s=gunStats(m,i,W_sticky);g->clip=clipOf(m,i,&s);g->clipT=m->t;}} // written down now and then, as how fast it goes changes
  int fresh=g->on!=k+1;if(fresh){g->on=k+1;g->dcWait=0;g->dcQ=0;g->nade=0;g->nlk=0;g->lkC=(Tgt){0};g->lkT=0;}
  if(!fire&&!was&&!g->nade&&!(k==W_disc&&(g->dcWait||g->dcQ>0)))return; // most of the time
  GunS s=gunStats(m,i,k);Veh*v=rideP(m,i);V3 o,d;muzzle(m,i,&s,&o,&d);
  if(k==W_disc){if(!discTrig(m,i,fire,was,fresh))return;}else if(k==W_swarm){if(!misTrig(m,i,&s,fire,o,d)||!rdy(m,i,k))return;}
  else if(k==W_sticky){if(!bombTrig(m,i,&s,fire,was)||!rdy(m,i,k))return;}else if(k==W_launcher){if(fire){g->nade=1;return;}if(!g->nade||!rdy(m,i,k))return;g->nade=0;} // grenades: held shows where it lands, let go throws
  else if(!fire||!rdy(m,i,k)||(k==W_arc&&g->arOh))return;
  P->safe=0;g->ready[k]=m->t+1/s.rate;g->shotT=m->t;float sp=v?s.sp*(1+v->speed*.02f):s.sp*(in->k&K_ZOOM?.3f:1)+hz(P->v)*.001f;
  switch(k){case W_arc:arcFire(m,i,&s,o,d,v);break;case W_disc:discFire(m,i,&s,o,d,v);break;case W_sticky:bombFire(m,i,&s,o,d,v);break;case W_swarm:misFire(m,i,&s,o,d);break;
    default:if(s.lob){nade(m,i,o,d,&s,1,v);EV(m,E_thump,i,.b=s.a,.p=o);}else{shoot(m,i,&s,o,d,sp,v);if(s.a==C_recoil)kick(m,i,d);}}
  EACHG(m,i,&s,shot,o,d,v);}
void gunWorld(Match*m){for(int i=0;i<NP;i++){Player*P=m->p+i;if((!P->alive||P->out)&&P->g.on)P->g.on=P->g.nade=P->g.held=P->g.nlk=0;}shotStep(m);discStep(m);bombStep(m);misStep(m);if(!m->pred)burnStep(m);}
// the way it would fly now, to draw it. Returns how many points
int nadePath(Match*m,int i,V3*L,int cap){Player*P=m->p+i;GunP*g=&P->g;int k=gunOf(m,i),n=0;if(!P->alive||P->out||!g->held||cap<2)return 0;Veh*v=rideP(m,i);GunS s=gunStats(m,i,k);V3 o,d;muzzle(m,i,&s,&o,&d);
  if(k==W_launcher){Shot x={.ob={0,1,i},.w=k,.a=s.a,.r=s.rad,.x=-1};lob(&x,o,d,&s,v);L[n++]=x.p;float T=0;int hit=0;for(int j=1;!hit&&T<5&&n<cap;j++,T+=DT){hit=nadeStep(m,&x,T);if(hit||j%3==0||n==cap-1)L[n++]=x.p;}}
  else if(k==W_sticky){if((s.a==C_batter&&v)||m->t<g->hold)return 0;Bomb b={.ob={0,1,i},.fl=1};bombAim(m,i,&s,0,&b.p,&b.v);L[n++]=b.p;for(int j=0;j<71&&n<cap;j++){int h=bombFly(m,&b,DT*3);L[n++]=b.p;if(h)break;}}
  else if(k==W_disc){Disc q=m->g.d[i];if(q.ob.on&&q.md!=2)return 0;V3 a,e;aimed(m,i,&s,o,d,&a,&e);discMake(m,i,&q,&s,a,e,v,0);L[n++]=a;while(q.path<q.max-1&&q.n<=WD[W_disc].bn&&n<cap&&n<90){int r=discFly(m,&q,2*DT);L[n++]=q.p;if(r==3)break;}}return n;}
// ---- weapon augments and combinations
#define ST(f) static void f##_s(Match*m,int i,GunS*s,int n)
#define HT(f) static void f##_h(Match*m,int i,GunS*s,Tgt t,V3 p,float D,V3 d,int n)
#define SH(f) static void f##_f(Match*m,int i,GunS*s,V3 o,V3 d,Veh*v,int n)
#define BU(f) static void f##_b(Match*m,int i,GunS*s,V3 p,float r,float d,int n)
#define TI(f) static void f##_t(Match*m,int i,Veh*v,V3 at,int n)
#define G GunP*g=&m->p[i].g
ST(saw){s->dmg*=1.25f;s->rate*=1.05f;s->range=45;s->bot=30;s->fat=.35f;}ST(far){s->range+=60;s->bot=110;}ST(semi){s->dmg*=.5f;s->rate*=3;}ST(trick){if(airOf(m,i))s->up+=.75f;}ST(rail){s->dmg*=1.15f;s->pierce=9;}
ST(slug){s->dmg*=4.6f;s->vs[0]=1.55f;s->vs[1]=1.05f;s->pel=1;s->sv=0;s->sp=.002f;s->range=170;s->bot=75;}ST(flak){s->dmg*=.9f;s->vs[0]=2.2f;s->vs[1]=1.5f;s->pel=1;s->sv=0;s->sp=.004f;s->range=110;s->bot=50;s->fat=2.5f;s->rad=5.5f;}ST(auto){s->dmg*=.45f;s->rate*=2.6f;}ST(recoil){s->dmg*=1.35f;}
HT(breach){area(m,i,p,3.5f,D*.4f,0,W_scatter|BLAST);}
SF_(float) spinN(const Match*m,const GunP*g){return cl(g->spN-mx(0,m->t-g->spT-.35f)*1.2f,0,1);}
ST(spin){s->rate*=.75f+1.15f*spinN(m,&m->p[i].g);}SH(spin){G;g->spN=spinN(m,g)+.42f/s->rate;g->spT=m->t;}
HT(tracer){G;if(!same(g->trO,t)||m->t-g->trT>2.5f){g->trO=t;g->trN=0;}g->trT=m->t;if(g->trN<20)g->trN++;if(g->trN>1)deal(m,i,t,D/s->pw*.05f*g->trN,s->k);}
ST(driveby){Veh*v=rideP(m,i);if(v)s->up+=.6f*cl((v->speed-6)/28,0,1);}HT(adren){Veh*v=rideP(m,i);heal(m,i,D*.12f);if(v)v->boost=mn(1,v->boost+.035f);}
HT(hard){Tgt S[6]={t},L[128];int ns=1;for(int k=R(m,i,C_pinball)?5:2;k--;){Tgt q={0};float M=26,r;V3 c,Q={0};int c0=foes(m,i,p.x,p.z,26,F_ALL,L,128);for(int j=0;j<c0;j++){int e=0;while(e<ns&&!same(S[e],L[j]))e++;if(e<ns||!spot(m,L[j],&c,&r))continue;float l=dxz(c.x,c.z,p.x,p.z);if(l<M&&open_(m,V(p.x,p.y+.6f,p.z),c,1)){M=l;q=L[j];Q=c;}}if(!q.k)return;S[ns++]=q;EV(m,E_zap,i,.b=W_rifle,.p=p,.q=Q);deal(m,i,q,D*.44f,s->k);p=Q;}}
ST(blastr){s->dmg*=.72f;}HT(blastr){EV(m,E_boom,i,.b=W_rifle,.v=160,.p=p);area(m,i,p,4.5f,D*.65f,s,s->k|BLAST);}
ST(fball){s->dmg*=3.3f;s->rate*=.16f;s->range=75;s->bot=48;s->vs[0]=.8f;s->vs[1]=.5f;s->rad=4;}HT(fball){if(burning(m,i,t))deal(m,i,t,D*.8f,s->k|BLAST);lit(m,i,t,9*atkOf(m,i),4,s->k);}
ST(blue){s->range*=2;s->bot*=2.1f;s->thin=.4f;s->dmg*=.6f;}ST(after){s->dmg*=1.3f;}SH(after){if(v)kick(m,i,mul(d,.16f));}
HT(backb){Veh*v=rideP(m,i);V3 a=v?v->p:m->p[i].p,f=t.k==T_VEH?fwd_(m->v[t.i].q):t.k==T_UNIT?V(m->u[t.i].vx,0,m->u[t.i].vz):V(0,0,0);float l=hz(f);if((t.k==T_VEH||(t.k==T_UNIT&&l>.5f))&&f.x*wr(p.x-a.x)+f.z*wr(p.z-a.z)>-.2f*l*dxz(p.x,p.z,a.x,a.z)){deal(m,i,t,D/s->pw,s->k|BLAST);EV(m,E_sgpop,i,.b=C_backb,.p=p);}}
SH(napalm){G;if(m->t<g->napT)return;g->napT=m->t+.16f;if(m->pred)return;float a=rnd(m),b=rnd(m),c=rnd(m),r=s->range*(.45f+a*.5f),x=wr(o.x+d.x*r+b*3-1.5f),z=wr(o.z+d.z*r+c*3-1.5f),y=hfast(x,z);if(o.y-y<14)fireAt(m,i,V(x,y+.3f,z),21*atkOf(m,i),5,W_flame);}
ST(pyre){int c=0;for(int j=0;j<m->g.nburn&&c<8;j++)c+=m->g.burn[j].i==i&&m->g.burn[j].till>m->t;s->up+=.12f*c;}
ST(direct){s->rad=3.2f;s->dmg*=1.35f;s->bot=70;s->range=200;}ST(airst){if(airOf(m,i))s->fast+=1;}ST(rjump){s->dmg*=1.25f;}
BU(rjump){Veh*v=rideP(m,i);if(!v)return;V3 w=wv(add(v->p,V(0,1,0)),p);float l=len(w);if(l<=0)l=1;if(l<r+3)kick(m,i,mul(V(w.x/l*.7f,mx(.8f,w.y/l),w.z/l*.7f),-1.7f*(1.2f-l/(r+3)*.6f)/VD[v->type].shove));}
ST(prox){s->dmg*=1.2f;}ST(bouncer){s->bn=2;s->vs[0]=2.2f;s->vs[1]=.75f;s->dmg*=.88f;}ST(barrage){s->shots=5;s->dmg*=.7f;s->rate*=.75f;s->bw=2.6f;}
ST(arc){G;if(s->k==W_arc){if(m->p[i].bot){if(g->arOh||g->arRest)s->bot=1;else if(s->siph&&g->arSi<1)s->est*=1.5f;}}else if(g->arSi>0&&m->t<g->arSiT)s->up+=.7f*g->arSi;}
ST(fork){s->fork=16;}ST(melt){s->melt=1;s->vent*=.6f;}ST(siphon){s->siph=1;}ST(lockdn){s->lockd=1;}ST(aircool){s->cold=1;}ST(whiteh){s->white=1;}
ST(guided){s->range=150;s->bot=70;}ST(juggle){float c=m->p[i].g.jug;s->up+=.09f*c;s->fast+=.04f*c;}
ST(hair){s->arm=.05f;s->clip=s->max=4;s->sp=62;s->range=100;s->bot=52;s->re*=.9f;}ST(field){s->max=12;s->re*=.72f;s->dmg*=1.12f;}ST(weight){s->dmg*=1.05f;}ST(batter){s->dmg*=1.6f;s->rad+=1.5f;s->bot=16;s->arm=.3f;}ST(fence){s->max=8;}
ST(laser){s->laser=1;}ST(wolf){s->wolf=1;}ST(javelin){s->jav=1;s->spd=88;s->life=3.2f;s->turn=34;s->fuse=1.8f;}ST(sleeper){s->sleep=1;s->dmg*=1.1f;}
TI(battery){G;int q=v?v->speed<5:hz(m->p[i].v)<1;if(!q){g->swS=0;return;}if(g->swS<=0)g->swS=m->t;if(m->t-g->swS>.5f&&g->swB<m->t+3.9f)g->swB=m->t+4;}ST(battery){if(m->t<m->p[i].g.swB){s->tubes=10;s->est*=1.5f;s->lock*=.5f;s->fast+=.4f;}}
TI(skyh){G;if(airOf(m,i)&&g->swA<m->t+2.4f)g->swA=m->t+2.5f;}ST(skyh){if(m->t<m->p[i].g.swA){s->lock*=.25f;s->fast+=.4f;}}
static float acrobat_u(Match*m,int i,Veh*v,float d,int why,int n){return!v->ground&&v->air>.2f&&why!=SR_CRASH?d*.5f:d;}static void acrobat_l(Match*m,int i,Veh*v,float air,float sp,int n){if(air<.7f)return;float r=8+mn(air,3)*2;EV(m,E_slam,i,.v=(u16)(r*10),.p=v->p);GunS s=bare();area(m,i,v->p,r,60*mn(air,2.5f)*atkOf(m,i),&s,SR_CARD);}
TI(ignite){G;if(!v||v->speed<17||m->t<g->ignT||m->pred)return;g->ignT=m->t+.4f;Tgt L[128];int k=foes(m,i,at.x,at.z,11,F_ALL,L,128);for(int j=0;j<k;j++){V3 p;float r;if(spot(m,L[j],&p,&r)&&len(wv(p,at))<11+sizeOf(m,L[j]))lit(m,i,L[j],22*atkOf(m,i),4,SR_CARD);}}
TI(broad){if(!R(m,i,C_gunner)&&AUG_R[C_gunner].tick)AUG_R[C_gunner].tick(m,i,v,at,n);}
BU(airraid){G;if(m->t<g->raiT)return;g->raiT=m->t+.5f;g->raiAt=m->t+.35f;g->raiP=p;g->raiR=r;g->raiD=d*.6f;}TI(airraid){G;if(g->raiAt<=0||m->t<=g->raiAt||m->pred)return;g->raiAt=0;EV(m,E_boom,i,.b=255,.v=(u16)(g->raiR*100),.p=g->raiP);area(m,i,g->raiP,g->raiR+1.5f,g->raiD,0,SR_CARD);}
TI(siegem){G;if(!v||v->speed>=4)g->siS=0;else if(g->siS<=0)g->siS=m->t;}SF_(int) dug(const Match*m,const GunP*g){return g->siS>0&&m->t-g->siS>1.5f;}ST(siegem){if(dug(m,&m->p[i].g))s->dmg*=1.5f;}
HT(siegem){G;Veh*v=rideP(m,i);if(!dug(m,g)||!v||s->pierce||m->t<g->siT)return;g->siT=m->t+.05f;V3 e=norm(wv(p,v->p));Tgt L[128];int k=foes(m,i,p.x+e.x*20,p.z+e.z*20,22,F_ALL,L,128);for(int j=0;j<k;j++){V3 c;float r;if(same(L[j],t)||!spot(m,L[j],&c,&r))continue;V3 w=wv(c,p);float l=dot(w,e);if(l>.5f&&l<40&&len(sub(w,mul(e,l)))<sizeOf(m,L[j])+1.2f&&open_(m,V(p.x,p.y+.4f,p.z),c,1))deal(m,i,L[j],D*.7f,s->k<0?SR_CARD:s->k);}}
TI(driveb){G;if(!v||v->speed<15||m->t<g->dvT)return;for(int j=0;j<NV;j++){const Veh*o=m->v+j;if(o->ob.on&&o->o!=i&&o->driver&&dxz(o->p.x,o->p.z,at.x,at.z)<13){g->dvT=m->t+5;g->dvOn=m->t+4;return;}}}
ST(driveb){if(m->p[i].g.dvOn>m->t)s->dmg*=s->rate>3?2:3;}SH(driveb){G;if(g->dvOn>m->t)g->dvOn=mn(g->dvOn,m->t+(s->rate>3?1:0));}
BU(thunder){G;if(m->t<g->thuT)return;g->thuT=m->t+.6f;for(int j=0;j<NV;j++){const Veh*o=m->v+j;if(!o->ob.on||o->o==i||!o->driver)continue;float X=wr(o->p.x-p.x),Z=wr(o->p.z-p.z),l=sq(X*X+Z*Z);if(l<r+5){if(l<=0)l=1;shv(m,(Tgt){T_VEH,o->gen,j},X/l*15,Z/l*15);}}}
HT(keg){G;Burn*b=burning(m,i,t);if(!b||b->w>=W_N||b->w==s->k||m->t<g->kegT)return;g->kegT=m->t+1;b->till=0;EV(m,E_boom,i,.b=255,.v=500,.p=p);GunS z=bare();area(m,i,p,7,70*atkOf(m,i),&z,SR_CARD);}
SF_(int) drawn(const Match*m,const GunP*g){return g->swT>0&&!g->swU;}ST(draw){G;if(drawn(m,g)&&m->t-g->swT<3)s->dmg*=s->rate>3?1.35f:1.5f;}SH(draw){G;if(drawn(m,g)&&(s->rate<=3||m->t-g->swT>1.5f))g->swU=1;}
HT(storm){G;g->stoN+=s->rate>5?.5f:1;if(g->stoN<10||m->t<g->stoT)return;g->stoN=0;g->stoT=m->t+.4f;EV(m,E_zap,i,.b=255,.c=1,.p=V(p.x+2,p.y+40,p.z),.q=p);EV(m,E_boom,i,.b=255,.v=400,.p=p);GunS z=bare();area(m,i,p,7,120*atkOf(m,i),&z,SR_CARD);}
ST(above){if(airOf(m,i))s->rate*=1.6f;}static void wrecker_r(Match*m,int i,Veh*v,Tgt t,float sp,int n){G;if(m->t<g->wreT)return;g->wreT=m->t+1.5f;heal(m,i,v->maxHp*.05f);load(m,i);}
static float ghostr_u(Match*m,int i,Veh*v,float d,int why,int n){m->p[i].g.ghoT=m->t;return d;}ST(ghostr){if(m->t-m->p[i].g.ghoT>4)s->dmg*=1.6f;}ST(army){s->rate*=1.25f;}HT(army){heal(m,i,D*.06f);}
#define S_(x) [C_##x]={.stat=x##_s}
#define H_(x) [C_##x]={.hit=x##_h}
const Aug AUG_G[C_N]={S_(saw),S_(far),S_(semi),S_(trick),S_(rail),S_(slug),S_(flak),S_(auto),S_(recoil),H_(breach),
  [C_spin]={.stat=spin_s,.shot=spin_f},H_(tracer),S_(driveby),H_(adren),H_(hard),[C_blastr]={.stat=blastr_s,.hit=blastr_h},[C_fball]={.stat=fball_s,.hit=fball_h},S_(blue),[C_after]={.stat=after_s,.shot=after_f},H_(backb),[C_napalm]={.shot=napalm_f},S_(pyre),
  S_(direct),S_(airst),[C_rjump]={.stat=rjump_s,.burst=rjump_b},S_(prox),S_(bouncer),S_(barrage),S_(arc),S_(fork),S_(melt),S_(siphon),S_(lockdn),S_(aircool),S_(whiteh),S_(guided),S_(juggle),S_(hair),S_(field),S_(weight),S_(batter),S_(fence),S_(laser),S_(wolf),S_(javelin),S_(sleeper),
  [C_battery]={.stat=battery_s,.tick=battery_t},[C_skyh]={.stat=skyh_s,.tick=skyh_t},[C_acrobat]={.hurt=acrobat_u,.land=acrobat_l},[C_ignite]={.tick=ignite_t},[C_broad]={.tick=broad_t},[C_airraid]={.burst=airraid_b,.tick=airraid_t},[C_siegem]={.tick=siegem_t,.stat=siegem_s,.hit=siegem_h},[C_driveb]={.tick=driveb_t,.stat=driveb_s,.shot=driveb_f},
  [C_thunder]={.burst=thunder_b},H_(keg),[C_draw]={.stat=draw_s,.shot=draw_f},H_(storm),S_(above),[C_wrecker]={.ram=wrecker_r},[C_ghostr]={.hurt=ghostr_u,.stat=ghostr_s},[C_army]={.stat=army_s,.hit=army_h}};
