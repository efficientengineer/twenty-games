#include "game.h"
#ifdef STAT
long net_st[32];
#define ST(i,n) net_st[i]+=n
#else
#define ST(i,n)
#endif
typedef struct{u8*b;int n,cap;}BW;typedef struct{const u8*b;int n,cap,bad;}BR;
static void wb(BW*w,u32 v,int k){while(k){int o=w->n&7,t=8-o<k?8-o:k;if(!o)w->b[w->n>>3]=0;w->b[w->n>>3]|=(v&((1u<<t)-1))<<o;v>>=t;k-=t;w->n+=t;}}
static u32 rb(BR*r,int k){if(r->n+k>r->cap){r->bad=1;return 0;}u32 v=0;int g=0;while(g<k){int o=r->n&7,t=8-o<k-g?8-o:k-g;v|=(u32)((r->b[r->n>>3]>>o)&((1u<<t)-1))<<g;g+=t;r->n+=t;}return v;}
static void back(BW*w,int n){w->n=n;if(n&7)w->b[n>>3]&=(1<<(n&7))-1;}
static void wf(BW*w,float x,float a,float b,int k){wb(w,rnd_(cl((x-a)/(b-a),0,1)*((1u<<k)-1)),k);}
static float rf(BR*r,float a,float b,int k){return a+(b-a)*rb(r,k)/(float)((1u<<k)-1);}
// a turn as its three smallest parts
static void wq(BW*w,Q4 q,int k){float a[4]={q.x,q.y,q.z,q.w};int m=0;for(int i=1;i<4;i++)if(fab(a[i])>fab(a[m]))m=i;wb(w,m,2);for(int i=0;i<4;i++)if(i!=m)wf(w,a[m]<0?-a[i]:a[i],-.70711f,.70711f,k);}
static Q4 rq(BR*r,int k){int m=rb(r,2);float a[4],s=0;for(int i=0;i<4;i++)if(i!=m){a[i]=rf(r,-.70711f,.70711f,k);s+=a[i]*a[i];}a[m]=sq(mx(0,1-s));return(Q4){a[0],a[1],a[2],a[3]};}
SF_(u16) qp(float x){return(u16)(i32)rnd_(wr(x)*(65536/SIZE));}
SF_(float) up_(u16 v){return(i16)v*(SIZE/65536);}
SF_(int) newer(u16 a,u16 b){return(i16)(a-b)>0;}
static void w3(BW*w,V3 p){wb(w,qp(p.x),16);wb(w,qp(p.z),16);wb(w,qp(p.y),16);}static V3 r3(BR*r){V3 p;p.x=up_(rb(r,16));p.z=up_(rb(r,16));p.y=up_(rb(r,16));return p;}
static void got(u16*in,u32*bits,u8*any,u16 s){if(!*any){*any=1;*in=s;*bits=0;return;}int d=(i16)(s-*in);if(d>0){*bits=(d>31?0:*bits<<d)|(d<=32?1u<<(d-1):0);*in=s;}else if(d<0&&d>=-32)*bits|=1u<<(-d-1);}
// a word: most are a small number, or a float the server has rounded
static void ww(BW*w,u32 v){int c=v<256?0:!(v&0xffff)?1:!(v&0x3ff)?2:3;wb(w,c,2);wb(w,c==1?v>>16:c==2?v>>10:v,c==0?8:c==1?16:c==2?22:32);}
static u32 rw(BR*r){int c=rb(r,2);u32 v=rb(r,c==0?8:c==1?16:c==2?22:32);return c==1?v<<16:c==2?v<<10:v;}
// ---- 1. the own player as a row of words
#define OF(T,f) (u32)__builtin_offsetof(T,f)
typedef struct{u32 a,b;}Rg;
static const Rg RP[]={{OF(Player,alive),OF(Player,p)},{OF(Player,hp),OF(Player,in)},{OF(Player,xp),OF(Player,mp.pp)},{OF(Player,mp.poN),OF(Player,b)}},
 RV_[]={{OF(Veh,ob),OF(Veh,p)},{OF(Veh,hp),OF(Veh,fwd)},{OF(Veh,spinT),OF(Veh,roll)},{OF(Veh,tw),OF(Veh,hitAcc)},{OF(Veh,flipT),OF(Veh,alt)},{OF(Veh,hitCool),OF(Veh,why)},{OF(Veh,r),OF(Veh,mv.pp)},{OF(Veh,mv.pwN),sizeof(Veh)}},
 RM[]={{OF(Match,nu),OF(Match,nfree)},{OF(Match,gone),OF(Match,p)},{OF(Match,g.ns),OF(Match,mv)},{OF(Match,d.nf),OF(Match,w)},{OF(Match,mv.open),OF(Match,d)},{OF(Match,w.rq),OF(Match,w.ft)},{OF(Match,w.k),OF(Match,w.nh)}};
#define NR_(r) (int)(sizeof r/sizeof*r)
SF_(u32*) at_(void*p,u32 o){return(u32*)((u8*)p+o);}
static int row(void*p,const Rg*R_,int n,u32*o,int k,int in){for(int i=0;i<n;i++)for(u32 a=R_[i].a&~3u;a<R_[i].b&&k<OWN;a+=4,k++)if(in==2);else if(in)*at_(p,a)=o[k];else o[k]=*at_(p,a);return k;}
// the server keeps to what fits in the packet, so both ends go on from the very same numbers
static void settle(Veh*v){u32*f=(u32*)&v->hp;f[0]&=~0x3ffu;f=(u32*)&v->boost;for(int i=0;i<(int)((OF(Veh,fwd)-OF(Veh,boost))/4);i++)f[i]&=~0x3ffu;f=(u32*)&v->spinT;for(int i=0;i<5;i++)f[i]&=~0x3ffu;f=(u32*)v->tw;f[0]&=~0x3ffu;f[1]&=~0x3ffu;f=(u32*)&v->flipT;for(int i=0;i<(int)((OF(Veh,alt)-OF(Veh,flipT))/4);i++)f[i]&=~0x3ffu;}
static void wbody(BW*w,const Veh*v){wb(w,(u32)rnd_(wr(v->p.x)*2048)&0x3fffff,22);wb(w,(u32)rnd_(wr(v->p.z)*2048)&0x3fffff,22);wb(w,rnd_(cl(v->p.y+90,0,1023)*1024),20);wq(w,v->q,15);for(int i=0;i<3;i++)wf(w,(&v->v.x)[i],-128,128,18);for(int i=0;i<3;i++)wf(w,(&v->w.x)[i],-16,16,17);}
static void rbody(BR*r,Veh*v){i32 x=rb(r,22)<<10,z=rb(r,22)<<10;v->p.x=(x>>10)/2048.f;v->p.z=(z>>10)/2048.f;v->p.y=rb(r,20)/1024.f-90;v->q=rq(r,15);for(int i=0;i<3;i++)(&v->v.x)[i]=rf(r,-128,128,18);for(int i=0;i<3;i++)(&v->w.x)[i]=rf(r,-16,16,17);}
static void wown(BW*w,const u32*im,const u16*chg,int n,const Link*l){int g=(n+7)/8,at=w->n;for(int i=0;i<g;i++)wb(w,0,1);for(int i=0;i<g;i++){int m=0;for(int j=0;j<8&&i*8+j<n;j++)if(!l->anyAck||newer(chg[i*8+j],l->ackd))m|=1<<j;if(!m)continue;w->b[(at+i)>>3]|=1<<((at+i)&7);wb(w,m,8);for(int j=0;j<8;j++)if(m>>j&1)ww(w,im[i*8+j]);}}
// ---- 2. everything with an Obj
typedef struct{u32 at;u16 step,n,pos;u8 d;}Lt;
#define LT(f,T,n_,p_,d_) {OF_(f),sizeof(T),n_,p_,d_}
#define OF_(f) (u32)__builtin_offsetof(Match,f)
#define FAR 0xffff
static const Lt OL[]={LT(w.c,Core,NP,FAR,6),LT(w.lv,Live,NLV,FAR,3),LT(w.tr,Cargo,1,FAR,3),LT(w.cr,Crate,NCR,FAR,1),LT(w.tl,Tele,NTL,OF(Tele,p),6),LT(w.bm,Boom,NBM,OF(Boom,p),2),
 LT(d.s,Strike,NSTRIKE,OF(Strike,p),6),LT(d.mi,Mine,NMINE,OF(Mine,x),2),LT(d.tu,Turret,NV,FAR,1),LT(mv.po,Port,NP,FAR,4),LT(mv.r,Rope,NP,FAR,4),LT(mv.ice,Ice,NICE,FAR,5),
 LT(g.s,Shot,NSHOT,OF(Shot,p),5),LT(g.d,Disc,NP,OF(Disc,p),6),LT(g.b,Bomb,NP*NBOMB,OF(Bomb,p),4),LT(g.m,Miss,NMISS,OF(Miss,p),4),LT(g.f,Fire,NFIRE,OF(Fire,p),2)};
#define NOL NR_(OL)
#define K_VEH MAXU
#define K_FOOT (MAXU+NV)
#define K_OBJ (MAXU+NV+NP)
SF_(int) olOf(int*k){int i=0;while(*k>=OL[i].n)*k-=OL[i++].n;return i;}
#define ICP (int)sizeof(IceP)
static void wobj(BW*w,Match*m,int k){int q=olOf(&k);const Lt*L=OL+q;u32*o=at_(m,L->at+L->step*k);Obj*h=(Obj*)o;wb(w,h->on>0,1);wb(w,h->ver,16);if(!h->on)return;for(u32 i=0;i<L->step/4u;i++)if(i)ww(w,o[i]);else wb(w,o[0]>>16,16);
  if(q==11){Ice*s=(Ice*)o;wb(w,s->np,8);for(int j=0;j<s->np;j++){IceP p=m->mv.pt[s->blk[j>>3]*8+(j&7)];wb(w,(u16)p.x,16);wb(w,(u16)p.y,16);wb(w,(u16)p.z,16);}}} // a strip brings its points along
static void robj(BR*r,Match*m,int k,int old){int q=olOf(&k);const Lt*L=OL+q;u32*o=at_(m,L->at+L->step*k),t[80];int on=rb(r,1),ver=rb(r,16);if(!on){if(!old&&!r->bad)((Obj*)o)->on=0,((Obj*)o)->ver=ver;return;}t[0]=rb(r,16)<<16|ver;for(u32 i=1;i<L->step/4u;i++)t[i]=rw(r);if(q==11){Ice*s=(Ice*)t;int n=rb(r,8);for(int j=0;j<n;j++){IceP p;p.x=rb(r,16);p.y=rb(r,16);p.z=rb(r,16);int b=s->blk[j>>3&7]*8+(j&7);if(!old&&!r->bad&&b<NIP)m->mv.pt[b]=p;}}if(old||r->bad)return;cpy(o,t,L->step);if(q==11)iceDerive(m,k);}
// ---- units and vehicles
SF_(u8) hp31(float h,float M){return mx(1,rnd_(cl(h/M,0,1)*31));}
static void wunit(BW*w,Match*m,Ku*U,int i){Unit*e=m->u+i;wb(w,e->used,1);if(!e->used){U->meta[i]=U->hp[i]=0;return;}u16 X=qp(ux(m,e)),Z=qp(uz(m,e));int vx=rnd_(cl(e->vx*8,-127,127)),vz=rnd_(cl(e->vz*8,-127,127)),h=hp31(e->hp,e->maxHp);U->meta[i]=1+(e->gen&15)+(e->type<<4);U->x[i]=up_(X);U->z[i]=up_(Z);U->vx[i]=vx*.125f;U->vz[i]=vz*.125f;U->hp[i]=h;
  wb(w,X,16);wb(w,Z,16);int mv=vx||vz;wb(w,mv,1);if(mv){wb(w,(u8)vx,8);wb(w,(u8)vz,8);}wb(w,h,5);wb(w,e->type,4);wb(w,e->gen,8);wb(w,e->o,4);wb(w,e->held,1);int up=fab(e->y-hfast(up_(X),up_(Z)))>.6f;wb(w,up,1);if(up)wf(w,e->y,-10,246,11);if(e->type==U_brute||e->type==U_boss||e->type==U_titan||e->type==U_beast)wb(w,e->w.cs,2);}
static void runit(BR*r,Match*m,int i,u32 tick){Unit u;zero(&u,sizeof u);u.used=rb(r,1);if(u.used){u.x=up_(rb(r,16));u.z=up_(rb(r,16));if(rb(r,1)){u.vx=(i8)rb(r,8)*.125f;u.vz=(i8)rb(r,8)*.125f;}u.hp=rb(r,5);u.type=rb(r,4);u.gen=rb(r,8);u.o=rb(r,4);u.held=rb(r,1);if(u.type>=U_N){r->bad=1;return;}u.maxHp=UD[u.type].hp;u.hp*=u.maxHp/31;u.y=rb(r,1)?rf(r,-10,246,11):hfast(u.x,u.z);if(u.type==U_brute||u.type==U_boss||u.type==U_titan||u.type==U_beast)u.w.cs=rb(r,2);}u.sln=tick;if(!r->bad&&(i32)(tick-m->u[i].sln)>=0)m->u[i]=u;}
static void wveh(BW*w,Match*m,Known*k,int i){Veh*v=m->v+i;wb(w,v->ob.on,1);if(!v->ob.on){k->meta=0;return;}Player*P=m->p+v->o;k->meta=1+(v->gen&31)*4+v->driver;k->x=qp(v->p.x);k->z=qp(v->p.z);k->hp=hp31(v->hp,v->maxHp);k->vx=rnd_(cl(v->v.x*2,-127,127));k->vz=rnd_(cl(v->v.z*2,-127,127));
  wb(w,k->x,16);wb(w,k->z,16);wf(w,v->p.y,-10,246,14);wq(w,v->q,9);wb(w,v->type,3);wb(w,v->gen,8);wb(w,v->o,3);wb(w,v->driver,1);wf(w,v->hp,0,2047,11);wf(w,v->maxHp,0,2047,8);wb(w,v->safe>m->t,1);wb(w,v->empT>m->t,1);int mv=!v->parked;wb(w,mv,1);if(mv){for(int j=0;j<3;j++)wf(w,(&v->v.x)[j],-128,128,12);for(int j=0;j<3;j++)wf(w,(&v->w.x)[j],-14,14,7);}
  if(v->driver){wb(w,P->in.yaw>>7,9);wb(w,(P->in.pit>>8)+128,8);wb(w,v->boosting,1);wb(w,v->ground>0,1);wf(w,v->steer,-1,1,4);wb(w,P->in.k&K_FIRE?1:0,1);wb(w,v->mv.pw,2);}}
static void rveh(BR*r,Match*m,int i,u32 tick,int old){Veh*o=m->v+i,v;int on=rb(r,1),own=m->p[m->me].veh==i;if(!on){if(!old&&!own&&!r->bad){if(o->driver&&m->p[o->o].veh==i)m->p[o->o].veh=-1;o->ob.on=o->driver=0;}return;}v=*o;v.ob.on=1;v.p.x=up_(rb(r,16));v.p.z=up_(rb(r,16));v.p.y=rf(r,-10,246,14);v.q=rq(r,9);v.type=rb(r,3);v.gen=rb(r,8);v.o=v.ob.o=rb(r,3);v.driver=rb(r,1);v.hp=rf(r,0,2047,11);v.maxHp=rf(r,0,2047,8);v.safe=rb(r,1)?m->t+.5f:0;v.empT=rb(r,1)?m->t+.5f:0;v.parked=!rb(r,1);v.v=v.w=V(0,0,0);if(!v.parked){for(int j=0;j<3;j++)(&v.v.x)[j]=rf(r,-128,128,12);for(int j=0;j<3;j++)(&v.w.x)[j]=rf(r,-14,14,7);}
  int yaw=0,pit=0,fire=0;if(v.driver){yaw=rb(r,9)<<7;pit=((int)rb(r,8)-128)*256;v.boosting=rb(r,1);v.ground=rb(r,1);v.steer=rf(r,-1,1,4);fire=rb(r,1);v.mv.pw=rb(r,2);}if(v.type>=V_N)r->bad=1;if(old||own||r->bad)return;v.speed=len(v.v);v.byT=(float)tick;if(o->driver&&o->o!=v.o&&m->p[o->o].veh==i)m->p[o->o].veh=-1;*o=v;if(v.o==m->me)return;Player*P=m->p+v.o;if(v.driver){P->veh=i;P->p=v.p;P->in.yaw=yaw;P->in.pit=pit;P->in.k=fire?K_FIRE:0;P->yaw=yaw*(2*PI/65536);P->pitch=pit*(PI/65535);}else if(P->veh==i)P->veh=-1;}
// a rival: what everyone may know, and where they walk
static u16 pubV(const Player*p){return(u16)(1+p->pn*7+p->ln*1009+p->lvl*31+p->kills*131+p->deaths*577+p->alive*4099+p->out*8219+p->bot*16411+(p->veh<0)*2053+p->g.gs*32771+p->nau*61);}
static void wfoot(BW*w,Match*m,Known*k,int i,int all){Player*P=m->p+i;k->x=qp(P->p.x);k->z=qp(P->p.z);u16 v=pubV(P);wb(w,all,1);if(all){k->vx=(i8)(v&255);k->vz=(i8)(v>>8);wb(w,P->lvl,5);wb(w,P->kills,12);wb(w,P->deaths,10);wb(w,P->alive,1);wb(w,P->out,1);wb(w,P->bot,1);wb(w,P->name,5);wb(w,P->g.gs,1);int n=0;for(int c=1;c<C_N;c++)n+=P->ca[c]>0;wb(w,n,6);for(int c=1;c<C_N;c++)if(P->ca[c]){wb(w,c,8);wb(w,P->ca[c],4);}}
  int f=P->veh<0;wb(w,f,1);if(f){wb(w,k->x,16);wb(w,k->z,16);wf(w,P->p.y,-10,246,14);for(int j=0;j<3;j++)wf(w,(&P->v.x)[j],-64,64,10);wf(w,P->hp,0,511,9);wb(w,P->in.yaw>>8,8);wb(w,P->ground,1);wb(w,P->onTrain,3);}}
static void rfoot(BR*r,Match*m,int i,int old){Player*o=m->p+i,P=*o;int all=rb(r,1);if(all){P.lvl=rb(r,5);P.kills=rb(r,12);P.deaths=rb(r,10);P.alive=rb(r,1);P.out=rb(r,1);P.bot=rb(r,1);P.name=rb(r,5);P.g.gs=rb(r,1);int n=rb(r,6);zero(P.ca,C_N);for(int j=0;j<n;j++){int c=rb(r,8),q=rb(r,4);if(c<C_N)P.ca[c]=q;}}if(rb(r,1)){P.veh=-1;P.p.x=up_(rb(r,16));P.p.z=up_(rb(r,16));P.p.y=rf(r,-10,246,14);for(int j=0;j<3;j++)(&P.v.x)[j]=rf(r,-64,64,10);P.hp=rf(r,0,511,9);P.yaw=(P.in.yaw=rb(r,8)<<8)*(2*PI/65536);P.ground=rb(r,1);P.onTrain=rb(r,3);}if(old||r->bad||i==m->me)return;*o=P;if(all)cardsNew(m,i);}
// ---- 3. events that must arrive
SF_(int) must(int k){return k==E_kill||k==E_coreLost||k==E_raid||k==E_took||k==E_scored||k==E_horn||k==E_level||k==E_msg||k==E_grab||k==E_trick||k==E_dropped||k==E_enter;}
static int mine(const Match*m,const Ev*e,int p,V3 at){(void)m;if(e->k==E_dealt||e->k==E_ouch||e->k==E_deny||e->k==E_charge)return e->a==p;if(e->k==E_kill&&e->c==T_UNIT)return e->a==p;if(must(e->k)||e->a==p)return 1;return(e->p.x==0&&e->p.z==0)||dxz(e->p.x,e->p.z,at.x,at.z)<(e->k==E_boom||e->k==E_shot?220:140);}
static void wev(BW*w,const Ev*e,u32 id){wb(w,id,16);wb(w,e->k,7);wb(w,e->a,8);wb(w,e->b,8);int c=e->c>0,v=e->v||e->w,p=e->p.x||e->p.y||e->p.z,q=e->q.x||e->q.y||e->q.z;wb(w,c|v<<1|p<<2|q<<3,4);if(c)wb(w,e->c,8);if(v){wb(w,e->v,16);wb(w,e->w,16);}if(p)w3(w,e->p);if(q)w3(w,e->q);}
static Ev rev_(BR*r,u32*id){Ev e;zero(&e,sizeof e);*id=rb(r,16);e.k=rb(r,7);e.a=rb(r,8);e.b=rb(r,8);int f=rb(r,4);if(f&1)e.c=rb(r,8);if(f&2){e.v=rb(r,16);e.w=rb(r,16);}if(f&4)e.p=r3(r);if(f&8)e.q=r3(r);return e;}
void l_init(Link*l){zero(l,sizeof*l);}
static void lose(Link*l,Sent*s){for(int i=0;i<s->n;i++){int j=s->s[i];if(j<MAXU){if(l->u.seq[j]==s->seq)l->u.st[j]=2;}else if(j<K_OBJ){if(l->k[j-MAXU].seq==s->seq)l->k[j-MAXU].known=2;}else if(l->o[j-K_OBJ].seq==s->seq)l->o[j-K_OBJ].lost=1;}for(int i=0;i<s->ne;i++)if(l->nrel<32)l->rel[l->nrel++]=s->e[i];s->used=0;l->lost++;}
typedef struct{float s;u16 i;}Qe;
// what all eight packets of a tick look at, side by side. Made once for the match
typedef struct{const Match*m;u32 n,nev;int nu,nobj;float x[MAXU],z[MAXU],hr[MAXU];u8 meta[MAXU],hp[MAXU];u16 ov[NKO];float ox[NKO],oz[NKO];u8 od[NKO];u16 pv[NP];}View;
static _Thread_local View VW;
static View*view(Match*m){View*v=&VW;if(v->m==m&&v->n==m->n&&v->nev==m->nev)return v;v->m=m;v->n=m->n;v->nev=m->nev;v->nu=(m->nu+7)&~7;for(int i=0;i<v->nu;i++){Unit*e=m->u+i;v->x[i]=ux(m,e);v->z[i]=uz(m,e);v->meta[i]=e->used?1+(e->gen&15)+(e->type<<4):0;v->hp[i]=e->used?hp31(e->hp,e->maxHp):0;}
  int j=0;for(int q=0;q<NOL;q++){const Lt*L=OL+q;u8*b=(u8*)m+L->at;for(int i=0;i<L->n;i++,j++,b+=L->step){v->ov[j]=((Obj*)b)->ver;if(L->pos==FAR||!((Obj*)b)->on)v->od[j]=0;else{float*f=(float*)(b+L->pos);v->od[j]=1;v->ox[j]=f[0];v->oz[j]=q==7?f[1]:f[2];}}}v->nobj=j;for(int i=0;i<NP;i++)v->pv[i]=pubV(m->p+i);return v;}
int l_write(Match*m,Link*l,int p,u8*buf,int cap){BW w={buf,0,cap*8};Player*P=m->p+p;Veh*me=rideOf(m,p);u16 seq=++l->out;Sent*s=l->r+seq%RING;if(s->used)lose(l,s);s->seq=seq;s->used=1;s->n=s->ne=0;
  wb(&w,seq,16);wb(&w,l->in,16);wb(&w,l->inBits,32);wb(&w,m->n,24);wb(&w,P->last,24);wb(&w,mn(P->ready,15),4);wb(&w,m->phase,2);wb(&w,m->winner,4);wb(&w,me!=0,1);
  if(me)settle(me);u32 im[OWN];cpy(im,l->img,sizeof im);int k0=row(P,RP,NR_(RP),im,0,0),k1=row(m,RM,NR_(RM),im,k0,0),k2=me?row(me,RV_,NR_(RV_),im,k1,0):k1;if(me&&l->k[P->veh].known)l->k[P->veh].known=0;
  if(me){int at=w.n;wbody(&w,me);BR r={buf,at,w.n,0};rbody(&r,me);P->p=me->p;}else{u32*f=(u32*)&P->p;for(int i=0;i<3;i++)f[i]&=~0x1fu;f=(u32*)&P->v;for(int i=0;i<3;i++)f[i]&=~0x3ffu;for(int i=0;i<3;i++)wb(&w,*at_(&P->p,i*4)>>5,27);for(int i=0;i<3;i++)wb(&w,*at_(&P->v,i*4)>>10,22);}
  for(int i=0;i<k2;i++)if(im[i]!=l->img[i]){l->img[i]=im[i];l->chg[i]=seq;}{int a=w.n;wown(&w,l->img,l->chg,k2,l);ST(1,w.n-a);ST(0,a);}V3 at=P->p;int a0=w.n;
  // events: first what must arrive
  if(m->nev-l->evAt>NEV-16)l->evAt=m->nev-(NEV-16);int room=w.n+(w.cap-w.n)/2;for(;l->nrel&&s->ne<8&&w.n<room;){u32 id=l->rel[0];for(int i=1;i<l->nrel;i++)l->rel[i-1]=l->rel[i];l->nrel--;if(m->nev-id>NEV)continue;int n=w.n;wb(&w,1,1);wev(&w,m->ev+(id&(NEV-1)),id);if(w.n>w.cap){back(&w,n);l->rel[l->nrel++]=id;break;}s->e[s->ne++]=id;}
  for(;l->evAt!=m->nev;l->evAt++){Ev*e=m->ev+(l->evAt&(NEV-1));if(!mine(m,e,p,at))continue;int M=must(e->k);if(w.n>=room||(M&&s->ne>=8)){if(M&&l->nrel<32)l->rel[l->nrel++]=l->evAt;continue;}wb(&w,1,1);wev(&w,e,l->evAt);if(M)s->e[s->ne++]=l->evAt;}wb(&w,0,1);ST(2,w.n-a0);
  // how far off is what that page draws? Only what you could notice gets in line, the worst first
  Qe Q[MAXU+NV+NP+NKO];int n=0;float px=at.x,pz=at.z;
#define LINE(j,a) {l->pri[j]+=(a);Q[n].s=l->pri[j];Q[n++].i=(j);}
  View*vw=view(m);int nu=vw->nu;float er[MAXU],D2[MAXU];u8 no[MAXU];const Ku*U=&l->u;
  for(int i=0;i<nu;i++){float t=(float)(int)(m->n-U->at[i])*DT;t=t>.5f?.5f:t;float X=vw->x[i]-px,Z=vw->z[i]-pz,A=U->x[i]+U->vx[i]*t-vw->x[i],B=U->z[i]+U->vz[i]*t-vw->z[i];X-=SIZE*(X>HALF)-SIZE*(X<-HALF);Z-=SIZE*(Z>HALF)-SIZE*(Z<-HALF);A-=SIZE*(A>HALF)-SIZE*(A<-HALF);B-=SIZE*(B>HALF)-SIZE*(B<-HALF);D2[i]=X*X+Z*Z;er[i]=A*A+B*B;}
  for(int i=0;i<nu;i++)no[i]=(U->meta[i]!=vw->meta[i])|(U->hp[i]!=vw->hp[i])|(U->st[i]==2)|((er[i]>.09f)&(vw->meta[i]>0));
  for(int b=0;b<nu;b+=8){u64 any;cpy(&any,no+b,8);for(;any;any&=any-1){int i=b+(__builtin_ctzll(any)>>3);any&=~(0xfeull<<((i-b)*8));if(!vw->meta[i]){LINE(i,2)continue;}float D=D2[i],a,near=D<40000?1:D<160000?3:10;
    if(U->meta[i]!=vw->meta[i])a=D<62500?6:.7f;else{float t=(.3f+D*1e-5f)*(D<40000?1:D<160000?2:4),e=er[i]/(t*t);a=e>1?1+mn(e,16)*.25f:0;if(!a&&U->hp[i]!=vw->hp[i]&&D<40000)a=.5f;if(!a&&U->st[i]==2)a=1;}
    if(a==0){l->pri[i]=0;continue;}LINE(i,a/near)}}
  for(int i=0;i<NV;i++){Veh*v=m->v+i;int j=K_VEH+i;Known*k=l->k+j-MAXU;if(v==me)continue;if(!v->ob.on){if(k->known&&(k->meta||k->known==2))LINE(j,6)continue;}float D=dxz(v->p.x,v->p.z,px,pz);u8 meta=1+(v->gen&31)*4+v->driver;int still=k->known==1&&k->meta==meta&&(v->parked||m->phase)&&fab(up_(k->x)-v->p.x)<.1f&&k->hp==hp31(v->hp,v->maxHp);if(still){l->pri[j]=0;continue;}u32 age=m->n-k->at;int fresh=k->known==1&&k->meta==meta&&k->hp==hp31(v->hp,v->maxHp)&&D>45&&age<(D<160?12:D<320?30:90); // from 45 m on only when its straight way on is wrong
    if(fresh){float t=age*DT,A=wr(up_(k->x)+k->vx*.5f*t-v->p.x),B=wr(up_(k->z)+k->vz*.5f*t-v->p.z);if(A*A+B*B<(D<160?.05f:D<320?.6f:6))continue;}LINE(j,(k->meta!=meta?20:0)+(D<160?12:D<320?4:1.5f))}
  for(int i=0;i<NP;i++){Player*q=m->p+i;int j=K_FOOT+i;Known*k=l->k+j-MAXU;if(i==p)continue;int all=k->known!=1||(u16)((u8)k->vx|(u8)k->vz<<8)!=vw->pv[i];k->meta=all;if(all)LINE(j,4)else if(q->veh<0&&q->alive){float D=dxz(q->p.x,q->p.z,px,pz);if(qp(q->p.x)!=k->x||qp(q->p.z)!=k->z)LINE(j,D<160?8:1)}}
  {int j=0;for(int q=0;q<NOL;q++)for(int e=j+OL[q].n;j<e;j++){if(vw->ov[j]==l->o[j].ver&&!l->o[j].lost)continue;float a=OL[q].d;if(vw->od[j]){float D=dxz(vw->ox[j],vw->oz[j],px,pz);if(D>150)a*=D>300?.12f:.4f;}LINE(K_OBJ+j,a)}}
  // the best of them, no need to sort the rest
  int want=n<PKU?n:PKU;for(int lo=0,hi=n-1;lo<hi&&want<n;){float pv=Q[(lo+hi)/2].s;int i=lo,j=hi;while(i<=j){while(Q[i].s>pv)i++;while(Q[j].s<pv)j--;if(i<=j){Qe t=Q[i];Q[i]=Q[j];Q[j]=t;i++;j--;}}if(want-1<=j)hi=j;else if(want>=i)lo=i;else break;}
  for(int i=1;i<want;i++){Qe t=Q[i];int j=i;for(;j&&Q[j-1].s<t.s;j--)Q[j]=Q[j-1];Q[j]=t;}
  int miss=0;for(int q=0;q<want&&miss<4;q++){int j=Q[q].i,a=w.n;wb(&w,1,1);
    if(j<MAXU){u8 o=l->u.meta[j];wb(&w,0,1);wb(&w,j,10);wunit(&w,m,&l->u,j);if(w.n>=w.cap){l->u.meta[j]=o;l->u.st[j]=2;back(&w,a);miss++;continue;}l->nunit++;l->u.seq[j]=seq;l->u.at[j]=m->n;l->u.st[j]=1;}
    else if(j<K_OBJ){Known*k=l->k+j-MAXU,o=*k;wb(&w,1,2);wb(&w,j-MAXU,5);if(j<K_FOOT)wveh(&w,m,k,j-K_VEH);else wfoot(&w,m,k,j-K_FOOT,k->meta);if(w.n>=w.cap){*k=o;back(&w,a);miss++;continue;}}
    else{wb(&w,3,2);wb(&w,j-K_OBJ,11);wobj(&w,m,j-K_OBJ);if(w.n>=w.cap){back(&w,a);miss++;continue;}int k=j-K_OBJ;KnownO*o=l->o+k;int c=olOf(&k);o->ver=((Obj*)((u8*)m+OL[c].at+OL[c].step*k))->ver;o->seq=seq;o->lost=0;}
    ST(j<MAXU?3:j<K_FOOT?4:j<K_OBJ?5:6+({int k=j-K_OBJ;olOf(&k);}),w.n-a);if(j>=MAXU&&j<K_OBJ){Known*k=l->k+j-MAXU;k->seq=seq;k->at=m->n;k->known=1;}l->pri[j]=0;s->s[s->n++]=j;}
  if(miss)l->full++;wb(&w,0,1);l->sent++;int by=(w.n+7)/8;l->bytes+=by;return by;}
static void acks(Link*l,u16 a,u32 bits){Sent*z=l->r+a%RING;if(z->seq==a&&z->used&&(!l->anyAck||newer(a,l->ackd))){l->ackd=a;l->anyAck=1;}for(int d=0;d<=32;d++){u16 q=a-d;Sent*s=l->r+q%RING;if(!s->used||s->seq!=q)continue;if(!d||bits>>(d-1)&1)s->used=0;else if(d>=3)lose(l,s);}}
int l_read(Match*m,Link*l,int p,const u8*b,int len){BR r={b,0,len*8,0};u16 seq=rb(&r,16),a=rb(&r,16);u32 bits=rb(&r,32),st=rb(&r,24);int n=rb(&r,5);if(r.bad)return 0;In L[32];In in={0};for(int i=0;i<n;i++){if(!rb(&r,1)||!i){in.k=rb(&r,13);in.yaw=rb(&r,14)<<2;in.pit=(i16)(rb(&r,13)<<3);in.lag=rb(&r,6);}in.act=in.arg=0;if(rb(&r,1)){in.act=rb(&r,4);in.arg=rb(&r,5);}L[i]=in;}if(r.bad)return 0;
  got(&l->in,&l->inBits,&l->any,seq);acks(l,a,bits);for(int i=n-1;i>=0;i--)if(st>(u32)i)m_input(m,p,st-i,L[i]);return 1;}
// ===== the player's side
void c_init(Client*c,int seat){zero(c,sizeof*c);c->seat=seat;Match*m=&c->m;m->pred=1;m->me=seat;for(int i=0;i<NP;i++){m->p[i].veh=-1;m->p[i].gun[0]=m->p[i].gun[1]=0xff;}for(int i=0;i<GN*GN;i++)m->gr[i]=-1;for(int i=0;i<64;i++)c->seen[i]=~0u;}
static void clock_(Match*m,u32 n){m->n=n;m->t=n*DT;}
static V3 whereMe(Client*c){Veh*v=rideOf(&c->m,c->seat);return v?v->p:c->m.p[c->seat].p;}
// everything but the own player goes on for a step
static void world(Client*c){Match*m=&c->m;clock_(m,++c->world);for(int i=0;i<NV;i++){Veh*v=m->v+i;if(!v->ob.on||v->parked||m->p[c->seat].veh==i||c->world-(u32)v->byT>30)continue;v->p=wrap(add(v->p,mul(v->v,DT)));if(VD[v->type].heli==0&&!v->ground)v->v.y-=TN_gravity*DT;v->q=qturn(v->q,v->w,DT);if(v->driver)m->p[v->o].p=v->p;float g=hfast(v->p.x,v->p.z);if(v->p.y<g)v->p.y=g;}
  for(int i=0;i<NP;i++)if(i!=c->seat&&m->p[i].veh<0&&m->p[i].alive)m->p[i].p=wrap(add(m->p[i].p,mul(m->p[i].v,DT)));if(m->n%4==0){int n=m->nu>MAXU?MAXU:m->nu;for(int i=0;i<n;i++){Unit*e=m->u+i;if(e->used&&m->n-e->sln>30&&(e->vx||e->vz)){e->x=ux(m,e);e->z=uz(m,e);e->vx=e->vz=0;e->sln=m->n;}}grid(m);}
  warWorld(m);dartWorld(m);moveWorld(m);rideWorld(m);gunWorld(m);}
void c_step(Client*c,In in){in.yaw&=~3;in.pit&=~7;c->step++;c->own++;int lag=(int)(c->own-c->world);in.lag=lag<0?0:lag>63?63:lag;c->h[c->step&127]=in;Match*m=&c->m;if(!c->snaps)return;int d=c->over>0;if(d)c->over--;else world(c);clock_(m,c->own);p_step(m,c->seat,in);c->hp[c->step&127]=whereMe(c);c->err=mul(c->err,len(c->err)>1?.85f:.95f);}
int c_write(Client*c,u8*buf){BW w={buf,0,0};wb(&w,++c->out,16);wb(&w,c->in,16);wb(&w,c->inBits,32);wb(&w,c->step,24);int n=c->step-c->last;n=n>24?24:n<1?1:n;if((u32)n>c->step)n=c->step;wb(&w,n,5);for(int i=0;i<n;i++){In a=c->h[(c->step-i)&127],b=c->h[(c->step-i+1)&127];int same=i&&a.k==b.k&&a.yaw==b.yaw&&a.pit==b.pit&&a.lag==b.lag;if(i)wb(&w,same,1);else wb(&w,0,1);if(!same){wb(&w,a.k,13);wb(&w,a.yaw>>2,14);wb(&w,(u16)a.pit>>3,13);wb(&w,a.lag,6);}wb(&w,a.act>0,1);if(a.act){wb(&w,a.act,4);wb(&w,a.arg,5);}}return(w.n+7)/8;}
void c_read(Client*c,const u8*b,int bl){BR r={b,0,bl*8,0};Match*m=&c->m;u16 seq=rb(&r,16);rb(&r,16);rb(&r,32);if(r.bad)return;int old=c->any&&!newer(seq,c->in);u32 tick=rb(&r,24),last=rb(&r,24);int depth=rb(&r,4),ph=rb(&r,2),wi=rb(&r,4),ride=rb(&r,1);
  Veh B;zero(&B,sizeof B);u32 F[6];if(ride)rbody(&r,&B);else{for(int i=0;i<3;i++)F[i]=rb(&r,27)<<5;for(int i=0;i<3;i++)F[3+i]=rb(&r,22)<<10;}
  u32 im[OWN];cpy(im,c->img,sizeof im);int k2=row(0,RP,NR_(RP),0,0,2);k2=row(0,RM,NR_(RM),0,k2,2);if(ride)k2=row(0,RV_,NR_(RV_),0,k2,2);int G=(k2+7)/8;u8 gm[OWN/8];for(int i=0;i<G;i++)gm[i]=rb(&r,1);for(int i=0;i<G;i++)if(gm[i]){int q=rb(&r,8);for(int j=0;j<8;j++)if(q>>j&1){u32 v=rw(&r);if(i*8+j<OWN)im[i*8+j]=v;}}if(r.bad)return;
  got(&c->in,&c->inBits,&c->any,seq);int me=c->seat;Player*P=m->p+me;V3 before=whereMe(c);int first=!c->snaps,had=P->alive;
  if(!old){if(first)c->world=tick;while((i32)(tick-c->world)>0&&tick-c->world<20)world(c);if((i32)(tick-c->world)>0)c->world=tick;else c->over=c->world-tick>2?c->world-tick-1:0;c->snaps++;c->depth=depth;c->last=last;m->phase=ph;m->winner=wi;cpy(c->img,im,sizeof im);
    clock_(m,tick);u8 cw[C_N];cpy(cw,P->ca,C_N);int k=row(P,RP,NR_(RP),im,0,1);k=row(m,RM,NR_(RM),im,k,1);for(int i=0;i<C_N;i++)if(cw[i]!=P->ca[i]){cardsNew(m,me);break;}
    if(ride&&P->veh>=0&&P->veh<NV){Veh*v=m->v+P->veh;row(v,RV_,NR_(RV_),im,k,1);v->p=B.p;v->q=B.q;v->v=B.v;v->w=B.w;v->mv.pp=v->p;v->speed=len(v->v);v->fwd=dot(v->v,fwd_(v->q));v->upY=qrot(v->q,V(0,1,0)).y;v->ob.on=1;P->p=v->p;P->v=V(0,0,0);}else{cpy(&P->p,F,12);cpy(&P->v,F+3,12);P->veh=-1;}P->mp.pp=P->p;}
  while(rb(&r,1)){u32 id;Ev e=rev_(&r,&id);if(r.bad)return;if(c->seen[id&63]==id)continue;c->seen[id&63]=id;c->ev[c->nEv++&63]=e;}
  while(rb(&r,1)){if(r.bad)break;if(!rb(&r,1)){int i=rb(&r,10);runit(&r,m,i,tick);}else if(!rb(&r,1)){int i=rb(&r,5);if(i<NV)rveh(&r,m,i,tick,old);else if(i<NV+NP)rfoot(&r,m,i-NV,old);else r.bad=1;}else{int i=rb(&r,11);if(i<NKO)robj(&r,m,i,old);else r.bad=1;}if(r.bad)return;}
  if(old)return;
  // from what the server knows on through every step it has not seen yet
  u32 s0=last?last:c->step;if(c->step-s0>=120)s0=c->step;c->own=tick+(c->step-s0);if(first||!had||!P->alive)c->sync=c->step;int ok=last>c->sync;if(ok){V3 g=c->hp[last&127],q=whereMe(c);float e=len(wv(g,q));c->sumErr+=e;c->nErr++;if(e>c->maxErr)c->maxErr=e;}
  c->hp[s0&127]=whereMe(c);for(u32 i=s0+1;i<=c->step;i++){clock_(m,tick+(i-s0));p_step(m,me,c->h[i&127]);c->hp[i&127]=whereMe(c);}c->err=ok?add(c->err,wv(before,whereMe(c))):V(0,0,0);if(len(c->err)>12)c->err=V(0,0,0);}
u32 net_version(void){return VER*65536u^(u32)sizeof(Match)^((u32)map.nprop<<20^(u32)map.npt);}
