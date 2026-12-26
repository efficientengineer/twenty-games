#include "game.h"
#ifdef STAT
long net_st[32];
#define ST(i,n) net_st[i]+=n
#else
#define ST(i,n)
#endif
typedef struct{u8*b;int n,cap;}BW;typedef struct{const u8*b;int n,cap,bad;}BR;
// writes eight bytes at a time: whoever gives the room leaves that much behind the end
SF_(void) wb(BW*w,u32 v,int k){u8*b=w->b+(w->n>>3);int o=w->n&7;u64 x=(*b&((1u<<o)-1))|(v&((1ull<<k)-1))<<o;cpy(b,&x,8);w->n+=k;}
static u32 rb(BR*r,int k){if(r->n+k>r->cap){r->bad=1;return 0;}u32 v=0;if(r->n+64<=r->cap){u64 x;cpy(&x,r->b+(r->n>>3),8);x>>=r->n&7;r->n+=k;return x&((1ull<<k)-1);}int g=0;while(g<k){int o=r->n&7,t=8-o<k-g?8-o:k-g;v|=(u32)((r->b[r->n>>3]>>o)&((1u<<t)-1))<<g;g+=t;r->n+=t;}return v;}
static void back(BW*w,int n){w->n=n;if(n&7)w->b[n>>3]&=(1<<(n&7))-1;}
static void wf(BW*w,float x,float a,float b,int k){wb(w,rnd_(cl((x-a)/(b-a),0,1)*((1u<<k)-1)),k);}
static float rf(BR*r,float a,float b,int k){return a+(b-a)*rb(r,k)/(float)((1u<<k)-1);}
// a turn as its three smallest parts
static void wq(BW*w,Q4 q,int k){float a[4]={q.x,q.y,q.z,q.w};int m=0;for(int i=1;i<4;i++)if(fab(a[i])>fab(a[m]))m=i;wb(w,m,2);for(int i=0;i<4;i++)if(i!=m)wf(w,a[m]<0?-a[i]:a[i],-.70711f,.70711f,k);}
static Q4 rq(BR*r,int k){int m=rb(r,2);float a[4],s=0;for(int i=0;i<4;i++)if(i!=m){a[i]=rf(r,-.70711f,.70711f,k);s+=a[i]*a[i];}a[m]=sq(mx(0,1-s));return(Q4){a[0],a[1],a[2],a[3]};}
SF_(u16) qp(float x){return(u16)(i32)rnd_(wr(x)*(65536/SIZE));}
SF_(float) up_(u16 v){return(i16)v*(SIZE/65536);}
SF_(int) newer(u16 a,u16 b){return(i16)(a-b)>0;}
static void w3(BW*w,V3 p){wb(w,qp(p.x)+2>>2,14);wb(w,qp(p.z)+2>>2,14);wf(w,p.y,-60,964,13);}static V3 r3(BR*r){V3 p;p.x=up_(rb(r,14)<<2);p.z=up_(rb(r,14)<<2);p.y=rf(r,-60,964,13);return p;}
// a place, or a way to look. How big it is says how it goes
SF_(int) un3(V3 p){return fab(p.x)<=1&&fab(p.y)<=1&&fab(p.z)<=1;}
static void wp(BW*w,V3 p){int c=!(p.x||p.y||p.z)?0:un3(p)?1:p.y>-60&&p.y<964?2:3;wb(w,c,2);if(c==1)for(int i=0;i<3;i++)wf(w,(&p.x)[i],-1,1,11);else if(c==2){wb(w,qp(p.x),16);wb(w,qp(p.z),16);wf(w,p.y,-60,964,16);}else if(c)for(int i=0;i<3;i++)wb(w,((u32*)&p)[i],32);}
static V3 rp(BR*r){V3 p={0};int c=rb(r,2);if(c==1)for(int i=0;i<3;i++)(&p.x)[i]=rf(r,-1,1,11);else if(c==2){p.x=up_(rb(r,16));p.z=up_(rb(r,16));p.y=rf(r,-60,964,16);}else if(c)for(int i=0;i<3;i++)((u32*)&p)[i]=rb(r,32);return p;}
static void wv3(BW*w,V3 p){float a=mx(fab(p.x),mx(fab(p.y),fab(p.z)));int c=a==0?0:a<=64?1:a<=256?2:3;wb(w,c,2);for(int i=0;i<3&&c;i++)if(c==3)wb(w,((u32*)&p)[i],32);else wf(w,(&p.x)[i],c==1?-64:-256,c==1?64:256,c==1?12:13);}
static V3 rv3(BR*r){V3 p={0};int c=rb(r,2);for(int i=0;i<3&&c;i++)if(c==3)((u32*)&p)[i]=rb(r,32);else(&p.x)[i]=rf(r,c==1?-64:-256,c==1?64:256,c==1?12:13);return p;}
// a number: a moment close to now, or anything else short enough to be right within 0.4%
static void wg(BW*w,u32 v,float now){float x;cpy(&x,&v,4);int c=!v?0:fab(x-now)<16?1:fab(x)<256?2:3;wb(w,c,2);if(c==1)wb(w,rnd_((x-now)*64)+1024,11);else if(c==2)wb(w,(v+0x7fff)>>16,16);else if(c)wb(w,v,32);}
static u32 rg(BR*r,float now){int c=rb(r,2);if(!c)return 0;if(c==1){float x=now+((int)rb(r,11)-1024)/64.f;u32 v;cpy(&v,&x,4);return v;}return c==2?rb(r,16)<<16:rb(r,32);}
static void w4(BW*w,u32 v){for(int i=0;i<4;i++){u32 b=v>>i*8&255;wb(w,b>0,1);if(b)wb(w,b,8);}}static u32 r4_(BR*r){u32 v=0;for(int i=0;i<4;i++)if(rb(r,1))v|=rb(r,8)<<i*8;return v;}
static void got(u16*in,u32*bits,u8*any,u16 s){if(!*any){*any=1;*in=s;*bits=0;return;}int d=(i16)(s-*in);if(d>0){*bits=(d>31?0:*bits<<d)|(d<=32?1u<<(d-1):0);*in=s;}else if(d<0&&d>=-32)*bits|=1u<<(-d-1);}
// a word: most are a small number, or a float the server has rounded
static void ww(BW*w,u32 v){int c=v<256?0:!(v&0xffff)?1:!(v&0x3ff)?2:3;wb(w,c,2);wb(w,c==1?v>>16:c==2?v>>10:v,c==0?8:c==1?16:c==2?22:32);}
static u32 rw(BR*r){int c=rb(r,2);u32 v=rb(r,c==0?8:c==1?16:c==2?22:32);return c==1?v<<16:c==2?v<<10:v;}
// ---- 1. the own player as a row of words
#define OF(T,f) (u32)__builtin_offsetof(T,f)
typedef struct{u32 a,b;}Rg;
static const Rg RP[]={{OF(Player,alive),OF(Player,p)},{OF(Player,hp),OF(Player,in)},{OF(Player,xp),OF(Player,mp.pp)},{OF(Player,mp.poN),OF(Player,b)}},
 RV_[]={{OF(Veh,ob),OF(Veh,p)},{OF(Veh,hp),OF(Veh,fwd)},{OF(Veh,spinT),OF(Veh,roll)},{OF(Veh,tw),OF(Veh,hitAcc)},{OF(Veh,flipT),OF(Veh,alt)},{OF(Veh,hitCool),OF(Veh,why)},{OF(Veh,r),OF(Veh,mv.pp)},{OF(Veh,mv.pwN),sizeof(Veh)}},
 RM[]={{OF(Match,nu),OF(Match,nfree)},{OF(Match,gone),OF(Match,p)},{OF(Match,d.nf),OF(Match,w)},{OF(Match,mv.open),OF(Match,d)},{OF(Match,w.rq),OF(Match,w.ft)},{OF(Match,w.k),OF(Match,w.nh)}};
#define NR_(r) (int)(sizeof r/sizeof*r)
SF_(u32*) at_(void*p,u32 o){return(u32*)((u8*)p+o);}
static int row(void*p,const Rg*R_,int n,u32*o,int k,int in){if(!in){for(int i=0;i<n;i++){u32 a=R_[i].a&~3u;int c=R_[i].b>a?(R_[i].b-a+3)/4:0;if(c>OWN-k)c=OWN-k;cpy(o+k,at_(p,a),c*4);k+=c;}return k;}for(int i=0;i<n;i++)for(u32 a=R_[i].a&~3u;a<R_[i].b&&k<OWN;a+=4,k++)if(in==2);else if(in)*at_(p,a)=o[k];else o[k]=*at_(p,a);return k;}
// the server keeps to what fits in the packet, so both ends go on from the very same numbers
static void settle(Veh*v){u32*f=(u32*)&v->hp;f[0]&=~0x3ffu;f=(u32*)&v->boost;for(int i=0;i<(int)((OF(Veh,fwd)-OF(Veh,boost))/4);i++)f[i]&=~0x3ffu;f=(u32*)&v->spinT;for(int i=0;i<5;i++)f[i]&=~0x3ffu;f=(u32*)v->tw;f[0]&=~0x3ffu;f[1]&=~0x3ffu;f=(u32*)&v->flipT;for(int i=0;i<(int)((OF(Veh,alt)-OF(Veh,flipT))/4);i++)f[i]&=~0x3ffu;}
static void wbody(BW*w,const Veh*v){wb(w,(u32)rnd_(wr(v->p.x)*512)&0xfffff,20);wb(w,(u32)rnd_(wr(v->p.z)*512)&0xfffff,20);wb(w,rnd_(cl(v->p.y+90,0,1023)*512),19);wq(w,v->q,14);for(int i=0;i<3;i++)wf(w,(&v->v.x)[i],-128,128,16);for(int i=0;i<3;i++)wf(w,(&v->w.x)[i],-16,16,15);}
static void rbody(BR*r,Veh*v){i32 x=rb(r,20)<<12,z=rb(r,20)<<12;v->p.x=(x>>12)/512.f;v->p.z=(z>>12)/512.f;v->p.y=rb(r,19)/512.f-90;v->q=rq(r,14);for(int i=0;i<3;i++)(&v->v.x)[i]=rf(r,-128,128,16);for(int i=0;i<3;i++)(&v->w.x)[i]=rf(r,-16,16,15);}
// which words: a bit for every 64, then for every 8, then for each
static void wown(BW*w,const u32*im,const u16*chg,int n,const Link*l){u8 d[OWN+8],g[OWN/8]={0},t[OWN/64]={0};int any=l->anyAck;u16 A=l->ackd;for(int i=0;i<n;i++)d[i]=!any|((i16)(chg[i]-A)>0);for(int i=n;i<n+7;i++)d[i]=0;for(int i=0;i*8<n;i++){u64 x;cpy(&x,d+i*8,8);if(x){g[i]=x*0x0102040810204080ull>>56;t[i>>3]|=1<<(i&7);}}
  for(int i=0;i*64<n;i++)wb(w,t[i]>0,1);for(int i=0;i*64<n;i++)if(t[i])wb(w,t[i],8);for(int i=0;i*8<n;i++)if(g[i]){wb(w,g[i],8);for(u32 q=g[i];q;q&=q-1)ww(w,im[i*8+__builtin_ctz(q)]);}}
static void rown(BR*r,u32*im,int n){u8 t[OWN/64]={0};for(int i=0;i*64<n;i++)t[i]=rb(r,1);for(int i=0;i*64<n;i++)if(t[i])t[i]=rb(r,8);for(int i=0;i*8<n;i++)if(t[i>>3]>>(i&7)&1){int q=rb(r,8);for(int j=0;j<8;j++)if(q>>j&1){u32 v=rw(r);if(i*8+j<OWN)im[i*8+j]=v;}}}
// ---- 2. everything with an Obj
typedef struct{u32 at;u16 step,n,pos;u8 d;const char*s;}Lt; // s: what its words are. p a place or a way, v a speed, g a number, b four bytes, w anything
#define LT(f,T,n_,p_,d_,s_) {OF_(f),sizeof(T),n_,p_,d_,s_}
#define OF_(f) (u32)__builtin_offsetof(Match,f)
#define FAR 0xffff
static const Lt OL[]={LT(w.c,Core,NP,FAR,6,"pggggb"),LT(w.lv,Live,NLV,FAR,3,"bbggggggggg"),LT(w.tr,Cargo,1,FAR,3,"bbggggggggggb"),LT(w.cr,Crate,NCR,FAR,1,"w"),LT(w.tl,Tele,NTL,OF(Tele,p),6,"bbppgw"),LT(w.bm,Boom,NBM,OF(Boom,p),2,"pvggb"),
 LT(d.s,Strike,NSTRIKE,OF(Strike,p),6,"bbpppgggpppppppp"),LT(d.mi,Mine,NMINE,OF(Mine,x),2,"bppggggggggg"),LT(d.tu,Turret,NV,FAR,1,"bgggg"),LT(mv.po,Port,NP,FAR,4,"ppggb"),LT(mv.r,Rope,NP,FAR,4,"bpwggwb"),LT(mv.ice,Ice,NICE,FAR,5,"bbbwwwwggggggwwb"),
 LT(g.s,Shot,NSHOT,OF(Shot,p),5,"pvgbggggg"),LT(g.d,Disc,NP,OF(Disc,p),6,"pppgggggggggggbbbb"),LT(g.b,Bomb,NP*NBOMB,OF(Bomb,p),4,"pvgggggggggbbbb"),LT(g.m,Miss,NMISS,OF(Miss,p),4,"pppggggggggbbbbb"),LT(g.f,Fire,NFIRE,OF(Fire,p),2,"pggb")};
#define NOL NR_(OL)
#define FARO 260 // shots, bombs, missiles and fires further off than this are told when they come closer
#define K_VEH MAXU
#define K_FOOT (MAXU+NV)
#define K_OBJ (MAXU+NV+NP)
SF_(int) olOf(int*k){int i=0;while(*k>=OL[i].n)*k-=OL[i++].n;return i;}
#define ICP (int)sizeof(IceP)
static void wobj(BW*w,Match*m,int k,KnownO*K,u16 seq,u8*sv){int q=olOf(&k);const Lt*L=OL+q;u32*o=at_(m,L->at+L->step*k);Obj*h=(Obj*)o;wb(w,h->on>0,1);wb(w,h->ver,8);if(!h->on)return;int e=h->on==1&&h->o<16;wb(w,e,1);wb(w,e?h->o:o[0]>>16,e?4:16);float now=m->n*DT;u32 i=1,W_=L->step/4u;
  for(const char*c=L->s;*c&&i<W_;c++){if(*c=='p'&&i+2<W_){wp(w,*(V3*)(o+i));i+=3;}else if(*c=='v'){wv3(w,*(V3*)(o+i));i+=3;}else if(*c=='g')wg(w,o[i++],now);else if(*c=='b')w4(w,o[i++]);else ww(w,o[i++]);}
  if(q==11){Ice*s=(Ice*)o;if(K->n!=s->n){K->n=s->n;K->cnp=0;K->ids=seq;}int f=mn(K->cnp,s->np);*sv=s->np;wb(w,f,7);IceP a={0};for(int j=f;j<s->np;j++){IceP p=m->mv.pt[s->blk[j>>3]*8+(j&7)];i16 d[3]={(i16)(p.x-a.x),(i16)(p.y-a.y),(i16)(p.z-a.z)};int n=j>f&&d[0]>-512&&d[0]<512&&d[1]>-512&&d[1]<512&&d[2]>-512&&d[2]<512;wb(w,n,1);for(int z=0;z<3;z++)wb(w,n?d[z]:(u16[]){p.x,p.y,p.z}[z],n?10:16);a=p;}}} // a strip brings its points along, each from the one before, and only those that page has not confirmed
static void robj(BR*r,Match*m,int k,int old,u32 tick){int q=olOf(&k);const Lt*L=OL+q;u32*o=at_(m,L->at+L->step*k),t[80]={0};int on=rb(r,1),ver=rb(r,8);if(!on){if(!old&&!r->bad)((Obj*)o)->on=0,((Obj*)o)->ver=ver;return;}t[0]=(rb(r,1)?1|rb(r,4)<<8:rb(r,16))<<16|ver;float now=tick*DT;u32 i=1,W_=L->step/4u;
  for(const char*c=L->s;*c&&i<W_;c++){if(*c=='p'&&i+2<W_){*(V3*)(t+i)=rp(r);i+=3;}else if(*c=='v'){*(V3*)(t+i)=rv3(r);i+=3;}else if(*c=='g')t[i++]=rg(r,now);else if(*c=='b')t[i++]=r4_(r);else t[i++]=rw(r);}
  if(q==11){Ice*s=(Ice*)t;int n=s->np>64?64:s->np;u16 p[3]={0};for(int j=rb(r,7);j<n;j++){int e=rb(r,1);for(int z=0;z<3;z++)p[z]=e?p[z]+((i32)(rb(r,10)<<22)>>22):rb(r,16);int b=s->blk[j>>3&7]*8+(j&7);if(!old&&!r->bad&&b<NIP){m->mv.pt[b].x=p[0];m->mv.pt[b].y=p[1];m->mv.pt[b].z=p[2];}}}if(old||r->bad)return;cpy(o,t,L->step);if(q==11)iceDerive(m,k);
  if(!q)m->w.rel=1;if(q==12&&k>=m->g.ns)m->g.ns=k+1;if(q==15&&k>=m->g.nm)m->g.nm=k+1;if(q==16&&k>=m->g.nf)m->g.nf=k+1;}
// ---- units and vehicles
SF_(u8) hp31(float h,float M){return mx(1,rnd_(cl(h/M,0,1)*31));}
// where a unit on rails is when it has walked this leg from its start and has k steps left
static V3 onLeg(int ed,int wp,float off,int k,int type){P2 b=railQ(ed,wp,off),a;if(!wp)return V(b.x,0,b.z);a=railQ(ed,wp-1,off);float X=wr(b.x-a.x),Z=wr(b.z-a.z),l=mx(sq(X*X+Z*Z),.01f);int K=-ifl(-l*30/UD[type].spd)*2;float t=mn(1,k/(float)K);return V(wr(b.x-X*t),0,wr(b.z-Z*t));}
// near: 7 cm steps from the player's own place, all the way round the world, else 13 cm ones. What it is only until the page has said it knows. On rails: which road and how long until the next point. hpo: its health is all that's new
static void wunit(BW*w,Match*m,Ku*U,int i,u16 X0,u16 Z0,u16 seq,int hpo,int far){Unit*e=m->u+i;const Trk*T=&m->tk;wb(w,e->used,1);if(!e->used){U->meta[i]=U->hp[i]=U->conf[i]=0;U->ver[i]=T->ver[i];return;}int h=T->hp[i];U->hp[i]=h;wb(w,hpo,1);if(hpo){wb(w,h,5);return;}
  u8 me=T->meta[i];if(me!=U->meta[i]){U->conf[i]=0;U->ids[i]=seq;U->meta[i]=me;}U->ver[i]=T->ver[i];U->fseq[i]=seq;int R_=e->rail,L=!R_&&!T->rail[i]&&!far;float t=(int)(m->n-T->n[i])*DT,fx=L?wr(T->x[i]+T->vx[i]*t):ux(m,e),fz=L?wr(T->z[i]+T->vz[i]*t):uz(m,e);
  int k=m->tend[i]-m->n+1>>1,im=0;if(R_){V3 q=onLeg(e->edge,e->wp,e->off,k*2,e->type);im=dxz(q.x,q.z,fx,fz)<.3f;}wb(w,R_,1);if(R_)wb(w,im,1);
  u16 X=qp(fx),Z=qp(fz);int dx=(i16)(X-X0),dz=(i16)(Z-Z0),n=dx>-4090&&dx<4090&&dz>-4090&&dz<4090;if(!im){wb(w,n,1);if(n){wb(w,dx+4098>>2,11);wb(w,dz+4098>>2,11);}else{wb(w,X+4>>3,13);wb(w,Z+4>>3,13);}}
  wb(w,h<31,1);if(h<31)wb(w,h,5);int c=U->conf[i];wb(w,c,1);if(!c){wb(w,e->type,4);wb(w,e->gen,8);wb(w,e->o,4);if(e->type==U_gunner)wb(w,e->to,1);}
  if(R_){wb(w,e->edge,7);wb(w,e->wp,6);wb(w,e->from,3);wb(w,e->to,3);wb(w,(int)(e->off*8)+32,6);wb(w,k,8);return;}
  float ax=L?T->vx[i]:far?0:e->vx,az=L?T->vz[i]:far?0:e->vz,sp=sq(ax*ax+az*az);int v=mn(rnd_(sp*4),127);wb(w,v>0,1);if(v){wb(w,v,7);wb(w,rnd_(matan2(az,ax)*(128/(2*PI)))&127,7);}
  wb(w,e->held,1);int up=fab(e->y-hfast(fx,fz))>.6f;wb(w,up,1);if(up)wf(w,e->y,-10,246,11);int cs=e->type==U_brute||e->type==U_boss||e->type==U_titan||e->type==U_beast?e->w.cs:0;wb(w,cs>0,1);if(cs)wb(w,cs,2);}
static void runit(BR*r,Match*m,int i,u32 tick,u16 X0,u16 Z0){Unit u,*b=m->u+i;zero(&u,sizeof u);u32 te=~0u;int fresh=(i32)(tick-b->sln)>=0||!b->used;u.used=rb(r,1);if(u.used&&rb(r,1)){int h=rb(r,5);if(!r->bad&&b->used)b->hp=h*b->maxHp/31;return;}
  if(u.used){u16 X=0,Z=0;int R_=rb(r,1),im=R_&&rb(r,1);if(im);else if(rb(r,1)){X=X0+rb(r,11)*4-4096;Z=Z0+rb(r,11)*4-4096;}else{X=rb(r,13)<<3;Z=rb(r,13)<<3;}u.x=up_(X);u.z=up_(Z);u.hp=rb(r,1)?rb(r,5):31;if(rb(r,1)){u.type=b->type;u.gen=b->gen;u.o=b->o;u.to=b->to;}else{u.type=rb(r,4);u.gen=rb(r,8);u.o=rb(r,4);if(u.type==U_gunner)u.to=rb(r,1);}if(u.type>=U_N){r->bad=1;return;}u.maxHp=UD[u.type].hp;u.hp*=u.maxHp/31;
    if(R_){u.edge=rb(r,7);u.wp=rb(r,6);u.from=rb(r,3);u.to=rb(r,3);u.off=((int)rb(r,6)-32)*.125f;int k=rb(r,8)*2;if(u.edge>=map.nedge*2||u.wp>=(int)map.edge[u.edge>>1].n){r->bad=1;return;}if(k<2)k=2;if(im){V3 p=onLeg(u.edge,u.wp,u.off,k,u.type);u.x=p.x;u.z=p.z;}P2 q=railQ(u.edge,u.wp,u.off);u.rail=1;te=tick+k;u.vx=wr(q.x-u.x)*60/k;u.vz=wr(q.z-u.z)*60/k;u.y=UD[u.type].air?mx(hfast(u.x,u.z),0)+11:mx(hfast(u.x,u.z),-1);}
    else{u.y=mx(hfast(u.x,u.z),-1);if(rb(r,1)){float v=rb(r,7)*.25f,a=rb(r,7)*(2*PI/128);u.vx=mcos(a)*v;u.vz=msin(a)*v;}u.held=rb(r,1);if(rb(r,1))u.y=rf(r,-10,246,11);if(rb(r,1))u.w.cs=rb(r,2);}}
  u.sln=tick;if(!r->bad&&fresh){m->u[i]=u;m->tend[i]=te;}}
static void wveh(BW*w,Match*m,Known*k,int i,u16 seq){Veh*v=m->v+i;wb(w,v->ob.on,1);if(!v->ob.on){k->meta=0;k->id=k->conf=0;return;}Player*P=m->p+v->o;k->meta=1+(v->gen&31)*4+v->driver;k->x=qp(v->p.x);k->z=qp(v->p.z);k->hp=hp31(v->hp,v->maxHp);k->vx=rnd_(cl(v->v.x*2,-127,127));k->vz=rnd_(cl(v->v.z*2,-127,127));
  wb(w,k->x,16);wb(w,k->z,16);wf(w,v->p.y,-10,246,14);wq(w,v->q,9);u16 id=1+v->type+v->o*7+v->gen*59+rnd_(v->maxHp/8)*5449;if(id!=k->id){k->id=id;k->ids=seq;k->conf=0;}wb(w,k->conf,1);if(!k->conf){wb(w,v->type,3);wb(w,v->gen,8);wb(w,v->o,3);wf(w,v->maxHp,0,2040,8);}wb(w,v->driver,1);wf(w,v->hp/v->maxHp,0,1,8);wb(w,v->safe>m->t,1);wb(w,v->empT>m->t,1);int mv=!v->parked;wb(w,mv,1);if(mv){for(int j=0;j<3;j++)wf(w,(&v->v.x)[j],-128,128,11);for(int j=0;j<3;j++)wf(w,(&v->w.x)[j],-14,14,7);}
  if(v->driver){wb(w,P->in.yaw>>7,9);wb(w,(P->in.pit>>8)+128,8);wb(w,v->boosting,1);wb(w,v->ground>0,1);wf(w,v->steer,-1,1,4);wb(w,P->in.k&K_FIRE?1:0,1);wb(w,v->mv.pw,2);}}
static void rveh(BR*r,Match*m,int i,u32 tick,int old){Veh*o=m->v+i,v;int on=rb(r,1),own=m->p[m->me].veh==i;if(!on){if(!old&&!own&&!r->bad){if(o->driver&&m->p[o->o].veh==i)m->p[o->o].veh=-1;o->ob.on=o->driver=0;}return;}v=*o;v.ob.on=1;v.p.x=up_(rb(r,16));v.p.z=up_(rb(r,16));v.p.y=rf(r,-10,246,14);v.q=rq(r,9);if(!rb(r,1)){v.type=rb(r,3);v.gen=rb(r,8);v.o=v.ob.o=rb(r,3);v.maxHp=rf(r,0,2040,8);}v.driver=rb(r,1);v.hp=rf(r,0,1,8)*v.maxHp;v.safe=rb(r,1)?m->t+.5f:0;v.empT=rb(r,1)?m->t+.5f:0;v.parked=!rb(r,1);v.v=v.w=V(0,0,0);if(!v.parked){for(int j=0;j<3;j++)(&v.v.x)[j]=rf(r,-128,128,11);for(int j=0;j<3;j++)(&v.w.x)[j]=rf(r,-14,14,7);}
  int yaw=0,pit=0,fire=0;if(v.driver){yaw=rb(r,9)<<7;pit=((int)rb(r,8)-128)*256;v.boosting=rb(r,1);v.ground=rb(r,1);v.steer=rf(r,-1,1,4);fire=rb(r,1);v.mv.pw=rb(r,2);}if(v.type>=V_N)r->bad=1;if(old||own||r->bad)return;v.speed=len(v.v);v.byT=(float)tick;if(o->driver&&o->o!=v.o&&m->p[o->o].veh==i)m->p[o->o].veh=-1;*o=v;if(v.o==m->me)return;Player*P=m->p+v.o;if(v.driver){P->veh=i;P->p=v.p;P->in.yaw=yaw;P->in.pit=pit;P->in.k=fire?K_FIRE:0;P->yaw=yaw*(2*PI/65536);P->pitch=pit*(PI/65535);}else if(P->veh==i)P->veh=-1;}
// a rival: what everyone may know, and where they walk
static u16 pubV(const Player*p){return(u16)(1+p->pn*7+p->ln*1009+p->lvl*31+p->kills*131+p->deaths*577+p->alive*4099+p->out*8219+p->bot*16411+(p->veh<0)*2053+p->g.gs*32771+p->nau*61);}
static void wfoot(BW*w,Match*m,Known*k,int i,int all){Player*P=m->p+i;k->x=qp(P->p.x);k->z=qp(P->p.z);u16 v=pubV(P);wb(w,all,1);if(all){k->vx=(i8)(v&255);k->vz=(i8)(v>>8);wb(w,P->lvl,5);wb(w,P->kills,12);wb(w,P->deaths,10);wb(w,P->alive,1);wb(w,P->out,1);wb(w,P->bot,1);wb(w,P->name,5);wb(w,P->g.gs,1);int n=0;for(int c=1;c<C_N;c++)n+=P->ca[c]>0;wb(w,n,6);for(int c=1;c<C_N;c++)if(P->ca[c]){wb(w,c,8);wb(w,P->ca[c],4);}}
  int f=P->veh<0;wb(w,f,1);if(f){wb(w,k->x,16);wb(w,k->z,16);wf(w,P->p.y,-10,246,14);for(int j=0;j<3;j++)wf(w,(&P->v.x)[j],-64,64,10);wf(w,P->hp,0,511,9);wb(w,P->in.yaw>>8,8);wb(w,P->ground,1);wb(w,P->onTrain,3);}}
static void rfoot(BR*r,Match*m,int i,int old){Player*o=m->p+i,P=*o;int all=rb(r,1);if(all){P.lvl=rb(r,5);P.kills=rb(r,12);P.deaths=rb(r,10);P.alive=rb(r,1);P.out=rb(r,1);P.bot=rb(r,1);P.name=rb(r,5);P.g.gs=rb(r,1);int n=rb(r,6);zero(P.ca,C_N);for(int j=0;j<n;j++){int c=rb(r,8),q=rb(r,4);if(c<C_N)P.ca[c]=q;}}if(rb(r,1)){P.veh=-1;P.p.x=up_(rb(r,16));P.p.z=up_(rb(r,16));P.p.y=rf(r,-10,246,14);for(int j=0;j<3;j++)(&P.v.x)[j]=rf(r,-64,64,10);P.hp=rf(r,0,511,9);P.yaw=(P.in.yaw=rb(r,8)<<8)*(2*PI/65536);P.ground=rb(r,1);P.onTrain=rb(r,3);}if(old||r->bad||i==m->me)return;*o=P;if(all)cardsNew(m,i);}
// ---- 3. events that must arrive
SF_(int) must(int k){return k==E_kill||k==E_coreLost||k==E_raid||k==E_took||k==E_scored||k==E_horn||k==E_level||k==E_msg||k==E_grab||k==E_trick||k==E_dropped||k==E_enter;}
static int mine(const Match*m,const Ev*e,int p,V3 at){(void)m;if(e->k==E_dealt||e->k==E_ouch||e->k==E_deny||e->k==E_charge)return e->a==p;if(e->k==E_kill&&e->c==T_UNIT)return e->a==p;if(must(e->k)||e->a==p)return 1;return(e->p.x==0&&e->p.z==0)||dxz(e->p.x,e->p.z,at.x,at.z)<(e->k==E_boom||e->k==E_shot?220:140);}
static void wev(BW*w,const Ev*e,u32 id,u32*pr){u32 g=id-*pr-1;wb(w,g<16,1);wb(w,g<16?g:id,g<16?4:16);*pr=id;wb(w,e->k,7);wb(w,e->a,8);wb(w,e->b,8);int c=e->c>0,v=e->v||e->w,p=e->p.x||e->p.y||e->p.z,q=e->q.x||e->q.y||e->q.z;wb(w,c|v<<1|p<<2|q<<3,4);if(c)wb(w,e->c,8);if(v){wb(w,e->v,16);wb(w,e->w,16);}if(p)w3(w,e->p);if(q)w3(w,e->q);}
static Ev rev_(BR*r,u32*id,u32*pr){Ev e;zero(&e,sizeof e);*id=rb(r,1)?(*pr+1+rb(r,4))&0xffff:rb(r,16);*pr=*id;e.k=rb(r,7);e.a=rb(r,8);e.b=rb(r,8);int f=rb(r,4);if(f&1)e.c=rb(r,8);if(f&2){e.v=rb(r,16);e.w=rb(r,16);}if(f&4)e.p=r3(r);if(f&8)e.q=r3(r);return e;}
void l_init(Link*l){zero(l,sizeof*l);}
static void lose(Link*l,Sent*s){for(int i=0;i<s->n;i++){int j=s->s[i];if(j<MAXU){if(l->u.seq[j]==s->seq||l->u.fseq[j]==s->seq)l->u.ver[j]=0;}else if(j<K_OBJ){if(l->k[j-MAXU].seq==s->seq)l->k[j-MAXU].known=2;}else if(l->o[j-K_OBJ].seq==s->seq)l->ov[j-K_OBJ]|=0x10000;}for(int i=0;i<s->ne;i++)if(l->nrel<32)l->rel[l->nrel++]=s->e[i];s->used=0;l->lost++;}
typedef struct{float s;u16 i;}Qe;
// what all eight packets of a tick look at, side by side. Made once for the match
typedef struct{const Match*m;u32 n,nev;u32 ov[NKO+7];float ox[NKO],oz[NKO];u8 od[NKO],on[NKO];u16 pv[NP];}View;
static _Thread_local View VW;
static View*view(Match*m){View*v=&VW;if(v->m==m&&v->n==m->n&&v->nev==m->nev)return v;v->m=m;v->n=m->n;v->nev=m->nev;
  int j=0;for(int q=0;q<NOL;q++){const Lt*L=OL+q;u8*b=(u8*)m+L->at;for(int i=0;i<L->n;i++,j++,b+=L->step){v->ov[j]=((Obj*)b)->ver;v->on[j]=((Obj*)b)->on>0;if(L->pos==FAR||!((Obj*)b)->on)v->od[j]=0;else{float*f=(float*)(b+L->pos);v->od[j]=1;v->ox[j]=f[0];v->oz[j]=q==7?f[1]:f[2];}}}for(int i=0;i<NP;i++)v->pv[i]=pubV(m->p+i);return v;}
int l_write(Match*m,Link*l,int p,u8*buf,int cap){BW w={buf,0,cap*8};Player*P=m->p+p;Veh*me=rideOf(m,p);u16 seq=++l->out;Sent*s=l->r+seq%RING;if(s->used)lose(l,s);s->seq=seq;s->used=1;s->n=s->ne=0;
  int fu=!l->anyAck;wb(&w,seq,16);wb(&w,fu,1);wb(&w,m->n,fu?24:12);wb(&w,P->last>0,1);if(P->last)wb(&w,P->last,12);wb(&w,mn(P->ready,15),4);wb(&w,m->phase>0,1);if(m->phase){wb(&w,m->phase,2);wb(&w,m->winner,4);}wb(&w,me!=0,1);
  if(me)settle(me);u32 im[OWN];int k0=row(P,RP,NR_(RP),im,0,0),k1=row(m,RM,NR_(RM),im,k0,0),k2=me?row(me,RV_,NR_(RV_),im,k1,0):k1;if(me&&l->k[P->veh].known)l->k[P->veh].known=0;
  if(me){int at=w.n;wbody(&w,me);BR r={buf,at,w.n,0};rbody(&r,me);P->p=me->p;}else{u32*f=(u32*)&P->p;for(int i=0;i<3;i++)f[i]&=~0x1fu;f=(u32*)&P->v;for(int i=0;i<3;i++)f[i]&=~0x3ffu;for(int i=0;i<3;i++)wb(&w,*at_(&P->p,i*4)>>5,27);for(int i=0;i<3;i++)wb(&w,*at_(&P->v,i*4)>>10,22);}
  for(int b=0;b<k2;b+=8){u32 z=0;for(int i=b;i<b+8;i++)z|=im[i]^l->img[i];if(z)for(int i=b;i<b+8&&i<k2;i++)if(im[i]!=l->img[i]){l->img[i]=im[i];l->chg[i]=seq;}}{int a=w.n;wown(&w,l->img,l->chg,k2,l);ST(1,w.n-a);ST(0,a);}V3 at=P->p;int a0=w.n;
  // events: first what must arrive
  if(m->nev-l->evAt>NEV-16)l->evAt=m->nev-(NEV-16);int room=w.n+(w.cap-w.n)/2;u32 pr=1u<<20;for(;l->nrel&&s->ne<8&&w.n<room;){u32 id=l->rel[0];for(int i=1;i<l->nrel;i++)l->rel[i-1]=l->rel[i];l->nrel--;if(m->nev-id>NEV)continue;int n=w.n;wb(&w,1,1);u32 p0=pr;wev(&w,m->ev+(id&(NEV-1)),id,&pr);if(w.n>w.cap){back(&w,n);pr=p0;l->rel[l->nrel++]=id;break;}s->e[s->ne++]=id;}
  for(;l->evAt!=m->nev;l->evAt++){Ev*e=m->ev+(l->evAt&(NEV-1));if(!mine(m,e,p,at))continue;int M=must(e->k);if(w.n>=room||(M&&s->ne>=8)){if(M&&l->nrel<32)l->rel[l->nrel++]=l->evAt;continue;}wb(&w,1,1);wev(&w,e,l->evAt,&pr);if(M)s->e[s->ne++]=l->evAt;}wb(&w,0,1);ST(2,w.n-a0);
  // how far off is what that page draws? Only what you could notice gets in line, the worst first
  Qe Q[MAXU+NV+NP+NKO];int n=0;float px=at.x,pz=at.z;
#define LINE(j,a) {l->pri[j]+=(a);Q[n].s=l->pri[j];Q[n++].i=(j);}
  View*vw=view(m);const Trk*T=&m->tk;Ku*U=&l->u;u8 no[MAXU];int nu=((m->nu>l->nu?m->nu:l->nu)+7)&~7;l->nu=m->nu;
  for(int i=0;i<nu;i++)no[i]=(U->ver[i]!=T->ver[i])|(U->hp[i]!=T->hp[i]);
  for(int b=0;b<nu;b+=8){u64 any;cpy(&any,no+b,8);for(;any;any&=any-1){int i=b+(__builtin_ctzll(any)>>3),full=U->ver[i]!=T->ver[i];if(!T->meta[i]){if(!U->meta[i]&&!U->has[i]){U->ver[i]=T->ver[i];U->hp[i]=0;}else LINE(i,2)continue;}
    float X=wr(T->x[i]-px),Z=wr(T->z[i]-pz),D=X*X+Z*Z,a;u32 age=m->n-U->at[i];if(U->meta[i]!=T->meta[i]||!U->ver[i])a=D<62500?6:.7f;else if(!full)a=D<40000?.5f:0;else a=D<10000?2:D<40000?age<12?0:1:D<160000?age<90?0:.7f:age<300?0:.3f;if(a)LINE(i,a)}}
  for(int i=0;i<NV;i++){Veh*v=m->v+i;int j=K_VEH+i;Known*k=l->k+j-MAXU;if(v==me)continue;if(!v->ob.on){if(k->known&&(k->meta||k->known==2))LINE(j,6)continue;}float D=dxz(v->p.x,v->p.z,px,pz);u8 meta=1+(v->gen&31)*4+v->driver;int still=k->known==1&&k->meta==meta&&(v->parked||m->phase)&&fab(up_(k->x)-v->p.x)<.1f&&k->hp==hp31(v->hp,v->maxHp);if(still){l->pri[j]=0;continue;}u32 age=m->n-k->at;int fresh=k->known==1&&k->meta==meta&&k->hp==hp31(v->hp,v->maxHp)&&D>45&&age<(D<160?12:D<320?30:90); // from 45 m on only when its straight way on is wrong
    if(fresh){float t=age*DT,A=wr(up_(k->x)+k->vx*.5f*t-v->p.x),B=wr(up_(k->z)+k->vz*.5f*t-v->p.z);if(A*A+B*B<(D<160?.05f:D<320?.6f:6))continue;}LINE(j,(k->meta!=meta?20:0)+(D<160?12:D<320?4:1.5f))}
  for(int i=0;i<NP;i++){Player*q=m->p+i;int j=K_FOOT+i;Known*k=l->k+j-MAXU;if(i==p)continue;int all=k->known!=1||(u16)((u8)k->vx|(u8)k->vz<<8)!=vw->pv[i];k->meta=all;if(all)LINE(j,4)else if(q->veh<0&&q->alive){float D=dxz(q->p.x,q->p.z,px,pz);if(qp(q->p.x)!=k->x||qp(q->p.z)!=k->z)LINE(j,D<160?8:1)}}
  {int j=0;for(int q=0;q<NOL;q++)for(int e=j+OL[q].n;j<e;j++){if(e-j>=8){u32 z=0;for(int i=j;i<j+8;i++)z|=vw->ov[i]^l->ov[i];if(!z){j+=7;continue;}}if(vw->ov[j]==l->ov[j])continue;KnownO*ko=l->o+j;if(!vw->on[j]&&!ko->on){l->ov[j]=vw->ov[j];l->pri[K_OBJ+j]=0;continue;}float a=OL[q].d;if(vw->od[j]){float D=dxz(vw->ox[j],vw->oz[j],px,pz);if(D>FARO&&q>=12&&!ko->on)continue;if(D>150)a*=D>300?.12f:.4f;}LINE(K_OBJ+j,a)}}
  // the best of them, no need to sort the rest
  int want=n<PKU?n:PKU;for(int lo=0,hi=n-1;lo<hi&&want<n;){float pv=Q[(lo+hi)/2].s;int i=lo,j=hi;while(i<=j){while(Q[i].s>pv)i++;while(Q[j].s<pv)j--;if(i<=j){Qe t=Q[i];Q[i]=Q[j];Q[j]=t;i++;j--;}}if(want-1<=j)hi=j;else if(want>=i)lo=i;else break;}
  for(int i=1;i<want;i++){Qe t=Q[i];int j=i;for(;j&&Q[j-1].s<t.s;j--)Q[j]=Q[j-1];Q[j]=t;}
  u16 X0=qp(at.x),Z0=qp(at.z);int miss=0;for(int q=0;q<want&&miss<4;q++){int j=Q[q].i,a=w.n;wb(&w,1,1);
    if(j<MAXU){Ku*U=&l->u;wb(&w,0,1);wb(&w,j,10);wunit(&w,m,U,j,X0,Z0,seq,U->ver[j]==m->tk.ver[j]&&U->conf[j]&&U->meta[j]==m->tk.meta[j],m->u[j].tg.k&&dxz(m->tk.x[j],m->tk.z[j],P->p.x,P->p.z)>200);if(w.n>=w.cap){U->ver[j]=0;back(&w,a);miss++;continue;}l->nunit++;U->has[j]=m->u[j].used;U->seq[j]=seq;U->at[j]=m->n;}
    else if(j<K_OBJ){Known*k=l->k+j-MAXU,o=*k;wb(&w,1,2);wb(&w,j-MAXU,5);if(j<K_FOOT)wveh(&w,m,k,j-K_VEH,seq);else wfoot(&w,m,k,j-K_FOOT,k->meta);if(w.n>=w.cap){*k=o;k->conf=0;back(&w,a);miss++;continue;}}
    else{wb(&w,3,2);wb(&w,j-K_OBJ,11);u8 sv=0;wobj(&w,m,j-K_OBJ,l->o+j-K_OBJ,seq,&sv);s->v[s->n]=sv;if(w.n>=w.cap){back(&w,a);miss++;continue;}int k=j-K_OBJ;KnownO*o=l->o+k;int c=olOf(&k);l->ov[j-K_OBJ]=((Obj*)((u8*)m+OL[c].at+OL[c].step*k))->ver;o->seq=seq;int on=((Obj*)((u8*)m+OL[c].at+OL[c].step*k))->on>0;o->on|=on;o->off=!on;}
    ST(j<MAXU?3:j<K_FOOT?4:j<K_OBJ?5:6+({int k=j-K_OBJ;olOf(&k);}),w.n-a);if(j>=MAXU&&j<K_OBJ){Known*k=l->k+j-MAXU;k->seq=seq;k->at=m->n;k->known=1;}l->pri[j]=0;s->s[s->n++]=j;}
  if(miss)l->full++;wb(&w,0,1);l->sent++;int by=(w.n+7)/8;l->bytes+=by;return by;}
static void acks(Link*l,u16 a,u32 bits){Sent*z=l->r+a%RING;if(z->seq==a&&z->used&&(!l->anyAck||newer(a,l->ackd))){l->ackd=a;l->anyAck=1;}for(int d=0;d<=32;d++){u16 q=a-d;Sent*s=l->r+q%RING;if(!s->used||s->seq!=q)continue;if(!d||bits>>(d-1)&1){s->used=0;for(int i=0;i<s->n;i++){int j=s->s[i];if(j<MAXU){if(l->u.meta[j]&&(i16)(s->seq-l->u.ids[j])>=0)l->u.conf[j]=1;}else if(j<K_FOOT){Known*k=l->k+j-MAXU;if(k->id&&(i16)(s->seq-k->ids)>=0)k->conf=1;}else if(j>=K_OBJ){KnownO*o=l->o+j-K_OBJ;if(o->seq==s->seq&&o->off)o->on=0;if((i16)(s->seq-o->ids)>=0&&s->v[i]>o->cnp)o->cnp=s->v[i];}}}else if(d>=3)lose(l,s);}}
int l_read(Match*m,Link*l,int p,const u8*b,int len){BR r={b,0,len*8,0};u16 seq=rb(&r,16),a=rb(&r,16);u32 bits=rb(&r,32),st=rb(&r,24);int n=rb(&r,5);if(r.bad)return 0;In L[32];In in={0};for(int i=0;i<n;i++){if(!rb(&r,1)||!i){in.k=rb(&r,13);in.yaw=rb(&r,14)<<2;in.pit=(i16)(rb(&r,13)<<3);in.lag=rb(&r,6);}in.act=in.arg=0;if(rb(&r,1)){in.act=rb(&r,4);in.arg=rb(&r,5);}L[i]=in;}if(r.bad)return 0;
  got(&l->in,&l->inBits,&l->any,seq);acks(l,a,bits);for(int i=n-1;i>=0;i--)if(st>(u32)i)m_input(m,p,st-i,L[i]);return 1;}
// ===== the player's side
void c_init(Client*c,int seat){zero(c,sizeof*c);c->seat=seat;Match*m=&c->m;m->pred=1;m->me=seat;for(int i=0;i<NP;i++){m->p[i].veh=-1;m->p[i].gun[0]=m->p[i].gun[1]=0xff;}for(int i=0;i<GN*GN;i++)m->gr[i]=-1;for(int i=0;i<MAXU;i++)m->tend[i]=~0u;for(int i=0;i<64;i++)c->seen[i]=~0u;}
static void clock_(Match*m,u32 n){m->n=n;m->t=n*DT;}
static V3 whereMe(Client*c){Veh*v=rideOf(&c->m,c->seat);return v?v->p:c->m.p[c->seat].p;}
// everything but the own player goes on for a step
static void world(Client*c){Match*m=&c->m;clock_(m,++c->world);for(int i=0;i<NV;i++){Veh*v=m->v+i;if(!v->ob.on||v->parked||m->p[c->seat].veh==i||c->world-(u32)v->byT>30)continue;v->p=wrap(add(v->p,mul(v->v,DT)));if(VD[v->type].heli==0&&!v->ground)v->v.y-=TN_gravity*DT;v->q=qturn(v->q,v->w,DT);if(v->driver)m->p[v->o].p=v->p;float g=hfast(v->p.x,v->p.z);if(v->p.y<g)v->p.y=g;}
  for(int i=0;i<NP;i++)if(i!=c->seat&&m->p[i].veh<0&&m->p[i].alive)m->p[i].p=wrap(add(m->p[i].p,mul(m->p[i].v,DT)));if(m->n%2==0)for(int i=0;i<MAXU;i++)while(m->n>=m->tend[i])railNext(m,i);
  if(m->n%4==0){int n=m->nu>MAXU?MAXU:m->nu;for(int i=0;i<n;i++){Unit*e=m->u+i;if(!e->used||(!e->vx&&!e->vz&&e->type!=U_drone&&e->type!=U_gunner))continue;if(e->type==U_drone){V3 q=dronePos(m->t,&e->yaw,0);e->x=q.x;e->y=q.y;e->z=q.z;e->vx=-msin(e->yaw)*22;e->vz=-mcos(e->yaw)*22;e->sln=m->n;continue;}if(e->type==U_gunner){Car c=carNow(m,e->to?3:1);e->x=c.x;e->z=c.z;e->y=c.y+2.9f;e->vx=-msin(c.yaw)*13;e->vz=-mcos(c.yaw)*13;e->sln=m->n;continue;}float h=mx(hfast(ux(m,e),uz(m,e)),UD[e->type].air?0:-1);e->y=UD[e->type].air?lerp(e->y,h+11,mn(1,DT*8)):h;}grid(m);}
  warWorld(m);dartWorld(m);moveWorld(m);rideWorld(m);gunWorld(m);}
void c_step(Client*c,In in){in.yaw&=~3;in.pit&=~7;c->step++;c->own++;int lag=(int)(c->own-c->world);in.lag=lag<0?0:lag>63?63:lag;c->h[c->step&127]=in;Match*m=&c->m;if(!c->snaps)return;int d=c->over>0;if(d)c->over--;else world(c);clock_(m,c->own);p_step(m,c->seat,in);c->hp[c->step&127]=whereMe(c);c->err=mul(c->err,len(c->err)>1?.85f:.95f);}
int c_write(Client*c,u8*buf){BW w={buf,0,0};wb(&w,++c->out,16);wb(&w,c->in,16);wb(&w,c->inBits,32);wb(&w,c->step,24);int n=c->step-c->last;n=n>24?24:n<1?1:n;if((u32)n>c->step)n=c->step;wb(&w,n,5);for(int i=0;i<n;i++){In a=c->h[(c->step-i)&127],b=c->h[(c->step-i+1)&127];int same=i&&a.k==b.k&&a.yaw==b.yaw&&a.pit==b.pit&&a.lag==b.lag;if(i)wb(&w,same,1);else wb(&w,0,1);if(!same){wb(&w,a.k,13);wb(&w,a.yaw>>2,14);wb(&w,(u16)a.pit>>3,13);wb(&w,a.lag,6);}wb(&w,a.act>0,1);if(a.act){wb(&w,a.act,4);wb(&w,a.arg,5);}}return(w.n+7)/8;}
void c_read(Client*c,const u8*b,int bl){BR r={b,0,bl*8,0};Match*m=&c->m;u16 seq=rb(&r,16);int old=c->any&&!newer(seq,c->in);u32 tick,last=0;if(rb(&r,1))tick=rb(&r,24);else tick=c->world+((i32)((rb(&r,12)-c->world)<<20)>>20);if(rb(&r,1))last=c->step-((c->step-rb(&r,12))&4095);int depth=rb(&r,4),ph=0,wi=c->m.winner,ride;if(rb(&r,1)){ph=rb(&r,2);wi=rb(&r,4);}ride=rb(&r,1);if(r.bad)return;
  Veh B;zero(&B,sizeof B);u32 F[6];if(ride)rbody(&r,&B);else{for(int i=0;i<3;i++)F[i]=rb(&r,27)<<5;for(int i=0;i<3;i++)F[3+i]=rb(&r,22)<<10;}
  u32 im[OWN];cpy(im,c->img,sizeof im);int k2=row(0,RP,NR_(RP),0,0,2);k2=row(0,RM,NR_(RM),0,k2,2);if(ride)k2=row(0,RV_,NR_(RV_),0,k2,2);rown(&r,im,k2);if(r.bad)return;
  got(&c->in,&c->inBits,&c->any,seq);int me=c->seat;Player*P=m->p+me;V3 before=whereMe(c);int first=!c->snaps,had=P->alive;
  if(!old){if(first)c->world=tick;while((i32)(tick-c->world)>0&&tick-c->world<20)world(c);if((i32)(tick-c->world)>0)c->world=tick;else c->over=c->world-tick>2?c->world-tick-1:0;c->snaps++;c->depth=depth;c->last=last;m->phase=ph;m->winner=wi;cpy(c->img,im,sizeof im);
    clock_(m,tick);u8 cw[C_N];cpy(cw,P->ca,C_N);int k=row(P,RP,NR_(RP),im,0,1);k=row(m,RM,NR_(RM),im,k,1);for(int i=0;i<C_N;i++)if(cw[i]!=P->ca[i]){cardsNew(m,me);break;}
    if(ride&&P->veh>=0&&P->veh<NV){Veh*v=m->v+P->veh;row(v,RV_,NR_(RV_),im,k,1);v->p=B.p;v->q=B.q;v->v=B.v;v->w=B.w;v->mv.pp=v->p;v->speed=len(v->v);v->fwd=dot(v->v,fwd_(v->q));v->upY=qrot(v->q,V(0,1,0)).y;v->ob.on=1;P->p=v->p;P->v=V(0,0,0);}else{cpy(&P->p,F,12);cpy(&P->v,F+3,12);P->veh=-1;}P->mp.pp=P->p;}
  u32 pr=1u<<20;while(rb(&r,1)){u32 id;Ev e=rev_(&r,&id,&pr);if(r.bad)return;if(c->seen[id&63]==id)continue;c->seen[id&63]=id;c->ev[c->nEv++&63]=e;}
  u16 X0=qp(ride?B.p.x:*(float*)F),Z0=qp(ride?B.p.z:*(float*)(F+2));while(rb(&r,1)){if(r.bad)break;if(!rb(&r,1)){int i=rb(&r,10);runit(&r,m,i,tick,X0,Z0);}else if(!rb(&r,1)){int i=rb(&r,5);if(i<NV)rveh(&r,m,i,tick,old);else if(i<NV+NP)rfoot(&r,m,i-NV,old);else r.bad=1;}else{int i=rb(&r,11);if(i<NKO)robj(&r,m,i,old,tick);else r.bad=1;}if(r.bad)return;}
  if(old)return;if(m->w.rel){m->w.rel=0;relink(m);}
  // from what the server knows on through every step it has not seen yet
  u32 s0=last?last:c->step;if(c->step-s0>=120)s0=c->step;c->own=tick+(c->step-s0);if(first||!had||!P->alive)c->sync=c->step;int ok=last>c->sync;if(ok){V3 g=c->hp[last&127],q=whereMe(c);float e=len(wv(g,q));c->sumErr+=e;c->nErr++;if(e>c->maxErr)c->maxErr=e;}
  c->hp[s0&127]=whereMe(c);for(u32 i=s0+1;i<=c->step;i++){clock_(m,tick+(i-s0));p_step(m,me,c->h[i&127]);c->hp[i&127]=whereMe(c);}c->err=ok?add(c->err,wv(before,whereMe(c))):V(0,0,0);if(len(c->err)>12)c->err=V(0,0,0);}
u32 net_version(void){return VER*65536u^(u32)sizeof(Match)^((u32)map.nprop<<20^(u32)map.npt);}
