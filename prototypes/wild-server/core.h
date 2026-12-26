// One match, all in one flat block: a copy of the bytes is a save, a move to another machine or a hand-over to another host.
#pragma once
typedef unsigned char u8;typedef signed char i8;typedef unsigned short u16;typedef short i16;typedef unsigned int u32;typedef int i32;typedef unsigned long long u64;
#define NP 8
#define NEU 8
#define MAXU 1024
#define DT (1.f/60)
#define SUB 2
#define SIZE 1080.f
#define HALF 540.f
#define GC 30.f
#define GN 36
typedef struct{float x,y,z;}V3;typedef struct{float x,y,z,w;}Q4;
enum{K_F=1,K_B=2,K_L=4,K_R=8,K_JUMP=16,K_BOOST=32,K_FIRE=64};
typedef struct{u8 k;u8 lag;u16 yaw;i16 pit;}In; // lag: how many steps old the picture was that the player aimed at
enum{RUNNER,BRUTE,FLYER,HUNTER,BEAST,NTYPE};enum{T_NO,T_UNIT,T_VEH,T_CORE};
typedef struct{float x,z,y,vx,vz,hp,look,atk,losT,off,hx,hz;u32 sln;u16 wp,tgen,ti;u8 type,o,to,from,tk,held,los,home,used,gen,helpO,lane2;float helpT,yaw;}Unit;
typedef struct{V3 p;Q4 q;V3 v,w;float steer,boost,grip,air;u8 ground,type;u8 pad[2];}Body; // what a client needs to drive on by itself
typedef struct{Body b;float hp,cool,dead,safe;u8 fire,bot;u16 yaw;i16 pit;float fwd,ay,ap;
  u16 bk,bto,bfrom,tgen,ti;u8 tk;float look,stuck,rev;V3 hp3[16];}Veh; // hp3: where it was in the last 16 steps
typedef struct{float x,y,z,hp;u8 alive,by;}Core;
typedef struct{u8 t,a,b,c;u16 v;}Ev;enum{E_KILL=1,E_BASE,E_LEVEL,E_END};
typedef struct{u32 xp;u16 kills,lvl;float tt[4];In in;In q[16];u32 qs[16];u32 last;u8 human,miss,ready,rate;}Player;
typedef struct{u32 n,rs,nev;float t;u8 phase,winner;u16 nu,free_,hi;i16 nfree;Player p[NP];Veh v[NP];Core c[NP];Ev ev[256];float pk[256];
  i16 g[GN*GN],nx[MAXU],fr[MAXU];Unit u[MAXU];}Match;
// ---- one player's connection: what we believe that page shows right now
#define RING 64
#define PKU 110
typedef struct{u16 x,z;i8 vx,vz;u8 hp,meta;u32 at;u16 seq;u8 known,pad;}Known;
typedef struct{u16 seq,n;u8 used,ack;u32 ev;u16 s[PKU];}Sent;
typedef struct{u16 out,in,ackd;u32 inBits,evAck,bytes,sent,nunit,lost;i16 credit;u8 any,core;Sent r[RING];Known k[MAXU];float pri[MAXU];}Link;
// ---- the other end
typedef struct{float x,z,vx,vz;u32 at;u8 hp,meta,on;}CUnit;
typedef struct{u32 tick,evAt;u16 out,in;u32 inBits;u8 any,seat,depth;Body me,o[NP];float hp[NP],core[NP],ovy[NP];u8 seen[NP],fire[NP];CUnit u[MAXU];In h[128];Body hb[128];u32 step,sync;V3 err;float maxErr,sumErr;u32 nErr,nEv,snaps;Ev lastEv[8];}Client;
typedef struct{i32 N,nc,nr,npk;V3 core[NP];i32 lane[NP*NP][2];const float*road,*pk,*st,*H;const u8*sf;i16*sg,*sn;}Map;
extern Map map;
void map_init(const void*file,void*scratch);u32 map_scratch(void);
void m_init(Match*m,u32 seed);void m_step(Match*m);void m_input(Match*m,int p,u32 step,In in);void veh_step(Body*b,In in,u32 n);
int l_write(Match*m,Link*l,int p,u8*buf,int cap);void l_read(Match*m,Link*l,int p,const u8*buf,int len);
void c_init(Client*c,int seat);void c_step(Client*c,In in);int c_write(Client*c,u8*buf);void c_read(Client*c,const u8*buf,int len);
