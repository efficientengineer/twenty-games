// One match in one flat block: a copy of the bytes is a save, a hand-over, or what a server keeps. No pointers, nothing allocated
#pragma once
#include "base.h"
enum{K_F=1,K_B=2,K_L=4,K_R=8,K_BRAKE=16,K_BOOST=32,K_PUNCH=64,K_HOOK=128};
typedef struct{u8 k;i8 pad;i16 pit;u16 yaw;}In;
enum{ROPE_NO,ROPE_WORLD,ROPE_BALL};
typedef struct{i16 big;V3 off;u8 k,low,in,nd,go,hop,set;i8 sd;i16 o;V3 p;float L,t,hd,rv;}Rope;
typedef struct{float ay,ap,think,stuck,rev,fiT,hkT,hkE,pc,esN,sideT,turnT;i16 tgt,ptgt;u8 k,up,side,queue;V3 dir;}Bot;
typedef struct{V3 p,v,pv,n;float yaw,yaw0,boost,air,pct,speed;
  float stunT,safeT,punT,puT,bnT,softT,softV,offT,hitT,thT,grT,backT,hkP; // moments, not counters
  u8 on,ground,latJ,fly,boosting,braking,lives,bot,out;i16 by,sup,hkby;
  u8 pw;float pt,ph,pc,ps,pcap,puD;V3 pe,pw_,pd;u8 pset;
  In in;Rope r;Bot b;u16 kos;float outT;
  float s,vs,js,tp,ls,mass,leak,rideT;V3 rn,rv,hp;i16 cell;u8 st,wet;}Ball; // s: how big, 1 is a ball of 2.5 m. vs, tp, ls: what that does to speeds, to the clock it lives by, and to reach
typedef struct{float x,y,z,v,t;i16 c;}Orb; // scrap. c: whose, -1 lay there
typedef struct{u8 k,big;i16 a,b;float v;V3 p,q;}Ev;
enum{E_HIT=1,E_CRUNCH,E_CLANG,E_KO,E_PUNCH,E_CHARGE,E_SLAM,E_HOOK,E_UNHOOK,E_SNAP,E_YANK,E_LAND,E_JUMP,E_TREE,E_SPAWN,E_OUT,E_WIN,E_FOLD,E_EAT,E_GROW,E_BREAK};
#define NEV 2048
#define GN 32 // squares of 10 m in a tile
#define GMAX (GN*KMAX)
#define MAXPAIR 131072
#define NHIT 4096
#define NORB 32768
#define NWORB 24576
// ---- the drop (drop.c)
#define NC 900
#define NBIT 3600
#define DS 120.f
#define DG 48
#define OUTM 14.f // eaten this much: out onto the land
typedef struct{float x,z,px,pz,vx,vz,yaw,yaw0,m,r,ph,pw,lt,cd,safeT,boost,hurt,gulp,tt,tc,sd;i16 who,tg,tb,tw;u8 on,hit,kind;}Cell; // lt: lunging for so long yet. tg, tb: the cell or the crumb on its tongue
typedef struct{float x,y,z,v;int c;}Bit;typedef struct{float x,z,v;i16 a,b;u8 k;}DEv;enum{DE_EAT=1,DE_BITE,DE_DIE,DE_LUNGE,DE_TONG,DE_OUT};
typedef struct{float x,z,yaw,v,ph,sd;int run;}Fish;
#define NFISH 520
typedef struct{Cell c[NC];Fish f[NFISH];Bit b[NBIT];i16 g[DG*DG],nx[NC],bg[DG*DG],bn[NBIT];int n,last;DEv e[64];u32 ne;}Drop;
#define NPREY 14400
typedef struct{float x,z,yaw,v,ph;i16 foe;u8 k,on,sd;}Prey;extern const float PS[4],PV[4],WALK[4][4];
typedef struct{u32 n,rs,nev;float t;i16 np,alive,win;u8 phase;int K,gn;float foldT;u8 grow;int nw,od,nb;i16 bg[NP],bc[576],bx[NP],hg[64],nh,og[GMAX*GMAX],onx[NORB];Orb orb[NORB];u32 gone[KMAX*KMAX*2];i16 g[GMAX*GMAX],nx[NP];float last[NHIT];u16 lastA[NHIT],lastB[NHIT];Ball b[NP];Ev ev[NEV];Drop d;Prey prey[NPREY];int npr;}Match;
#define FORHUGE(m,q) for(int _k=0,q;_k<(m)->nh&&(q=(m)->hg[_k],1);_k++)
// ---- the world, the same for every match
typedef struct{float x,z,r,k,s;}Pit;typedef struct{float t,x,y,z,r,h;}Still;typedef struct{float x,z,ux,uz,l,w,vh,vy,soft;}Super;typedef struct{i32 v,nv,i,ni,ox,oz,y0,y1;}Part;
typedef struct{const i16*H;const u8*sf;const Pit*pit;const Still*st;const V3*ring;const Super*sup;const u8*col;const char*name;const Part*part;const u8*vtx;const u16*idx;const float*adv,*leg;const u8*font;int npit,nst,nring,nsup,npart,nvtx,nidx;float roof;i8 pitc[GN*GN];u32 supc[GN*GN];float ps[16][4];i16 sg[GN*GN+1],sn[512];struct{float x,y,z,r,h;u8 t,c;}det[4096];const V3*pond;int npond;}World; // det: small things for small players, one or none in a square of 5 m
enum{T_PEBBLE=1,T_SHROOM,T_FLOWER};
#define HUGE_ 30.f // nothing to look up: they are few, everybody asks each
#define TINY 1.3f // who is smaller sees and touches them
extern World W_;
#define BREAK(st) TOUGH[st]
#define TOP 3
extern const float NEED[5],BASE[4],LEAST[4],TOUGH[4];
// how far back the eye sits: not quite in step for the huge, or it would look round the world
SF_(float) eye_(float s){return s>20?20*mpow(s/20,.8f):s;}
#define LOW (-85.f)
#define BR 1.25f
int world_init(const void*file,u32 len);
void p_step(Match*m);void ev(Match*m,int k,int a,int b,float v,V3 p,V3 q);void d_init_(Match*m);int d_join(Match*m,int i,float mass);void d_leave(Match*m,int i);void d_step(Match*m);void d_home(Match*m,Ball*b,V3 p);void m_land(Match*m,int i);
float ground(float x,float z,V3*n);float hfast(float x,float z);int pitAt(float x,float z,float o);
void m_init(Match*m,u32 seed,int np,int tiles,int grow);void m_step(Match*m);void m_in(Match*m,int i,In in);
void aimRay(const Ball*b,V3*o,V3*d);int hookAim(Match*m,int i,int*ball,V3*p);int hooker(const Match*m,int i);
void bot_think(Match*m,int i);int rayWorld(V3 o,V3 d,float max,const Match*m,float*t);int seen(const Match*m,V3 a,V3 b);
int near_(Match*m,float x,float z,float R,i16*L,int cap);int pitB(const Ball*b,float x,float z,float o);int eats(const Ball*b,float v);void m_size(Match*m,int i,int st,float mass);float rnd(Match*m);int behind(const Ball*b,const Ball*o);int gone_(const Match*m,float x,float z,int i);void hookAt(Match*m,int i,int ball,V3 p);
// the big ones have a grid of their own, squares of 80 m
#define FORBIG(m,X,Z,R,q) for(int _n=(m)->gn/8,_r=1+(int)(((R)+46)*.0125f),_a=-_r;_a<=_r;_a++)for(int _b=-_r;_b<=_r;_b++)for(int q=(m)->bc[((int)((wr(X)+HALF)*.0125f)+_a+_n)%_n*_n+((int)((wr(Z)+HALF)*.0125f)+_b+_n)%_n];q>=0;q=(m)->bx[q])
#define FORNEAR(m,X,Z,R,q) for(int _r=1+(int)((R)/10),_a=-_r;_a<=_r;_a++)for(int _b=-_r;_b<=_r;_b++)for(int q=(m)->g[((int)((wr(X)+HALF)*.1f)+_a+(m)->gn)%(m)->gn*(m)->gn+((int)((wr(Z)+HALF)*.1f)+_b+(m)->gn)%(m)->gn];q>=0;q=(m)->nx[q])
