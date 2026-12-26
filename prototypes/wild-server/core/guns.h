// Owner: guns.c
#pragma once
#define BLAST 64 // added to a W_ as the reason: a blast of that weapon, which armour stops differently from a bullet. Take it off (&63) before you look the weapon up
// what a weapon is right now, with every card counted in. up, fast: what bonuses add, over +100% counts half (pw: how much that made of the damage a second). bot est vs: only for choosing, see events-guns.md
struct GunS{int k,a,n,ev,pierce,pel,shots,bn,tubes,clip,max,lob;const WpT*W;
  float dmg,rate,range,sp,sv,rad,fat,armor,up,fast,pw,v0,lift,g,prox,bw,bot,est,vs[2],thin,lock,cone,spd,life,turn,see,fuse,arm,re,vent,fork;
  u8 melt,siph,lockd,cold,white,laser,wolf,jav,sleep,mini;Tgt said;int kn;struct{Tgt t;int n;V3 d;}kt[12];}; // kt: what a blast of pellets hit, for the shove. said: the last one the shooter was told of
#define NLOCK 12
typedef struct{float ready[W_N],shotT,swT;u8 gs,swU,held,nade,on,told,jug,arOh; // ready: the moment each weapon can fire again. gs: which of the two. on: 1 + the weapon that was in hand last step. swU: the swap bonus is used up. jug: catches in a row
  float spN,spT,trT,napT,raiT,raiAt,raiR,raiD,siS,siT,dvT,dvOn,thuT,kegT,stoN,stoT,wreT,ghoT,ignT;V3 raiP;Tgt trO;u8 trN,arRest,pad[2]; // augments and combinations
  Tgt arT,arF[2];V3 arE;float arOn,arHit,arR,arH,arSi,arSiT; // arc: what it holds, the two forks, where a loose beam ends, when it fired and held last, stage, heat. All as they were then: arcHeat and arcR say what is left now
  float dcDn,dcQ,dcCd,dcHotT;u8 dcTap,dcWait,dcHot,nlk; // disc
  float clip,clipT,hold,wireT;u8 bombN,pad2[3]; // sticky: bombs loaded at clipT, more come by themselves
  Tgt lk[NLOCK],lkC;float lkOut[NLOCK],lkT,lkF,swA,swS,swB;u8 lkN[NLOCK];}GunP; // swarm: locks, the one it is taking and since when
typedef struct{float lkT;}GunV;
// a grenade or a fireball. t: when it was thrown or bounced, x: how near the nearest was (proximity fuse), or -1
typedef struct{Obj ob;V3 p,v;float t;u8 w,a,bn,c;float dmg,r,rate,pw,x;}Shot;
// the saw. md: 0 flies, 1 hangs or is stuck, 2 circles its owner. rc: called back (2: while it hung). rt: when it turned, path: how far it flew out
typedef struct{Obj ob;V3 p,d,hd;float sp,max,path,rt,vy,k,hu,ht,dmg,rate,pw;Tgt st,mk;u8 n,sk,ret,hot,rc,md,a,tk;}Disc;
// a sticky bomb. on: what it sticks to, off: where on it (T_GROUND: which way that wall faces, 0 0 0 for the ground). x: when it goes off in a row of dominoes, or 0
typedef struct{Obj ob;V3 p,v,off;float t,dmg,r,rate,pw,x;Tgt on;u8 fl,hull,n,a,dn,pad[3];}Bomb;
// a missile. st: 0 waits for its turn (until t), 1 flies, 2 sleeps on the ground (until z)
typedef struct{Obj ob;V3 p,d,e;float v,t,z,zt,see,dmg,rate,pw;Tgt tg;u16 n;u8 j,st,lost,hid,hold,mini,wk,a;}Miss;
typedef struct{Tgt t;u8 i,w,pad[2];float d,till;}Burn; // i set it on fire with w
typedef struct{Obj ob;V3 p;float t,d;u8 w,pad[3];}Fire; // burning ground, until t
#define NSHOT 160
#define NBOMB 12
#define NMISS 160
#define NBURN 256
#define NFIRE 200
typedef struct{Shot s[NSHOT];Disc d[NP];Bomb b[NP][NBOMB];Miss m[NMISS];Fire f[NFIRE];Tgt see[NP][32];u8 nsee[NP];Burn burn[NBURN];u16 ns,nm,nburn,fn,nf,vn;}GunW; // see: what each disc has cut since its last bounce. ns nm nburn nf: no more than these are in use
Burn*burning(Match*m,int i,Tgt t);void burnAdd(Match*m,int i,Tgt t,float d,float time,int w);void fireAt(Match*m,int i,V3 p,float d,float time,int w);
float arcHeat(const Match*m,int i),arcR(const Match*m,int i),clipOf(const Match*m,int i,const GunS*s);int arcAim(Match*m,int i,Tgt*t,V3*p,float*D); // for the picture and for bots. arcAim: 1 it would take hold, 2 too far away
float bombVal(Match*m,int i,int*hot,int*kill,int*all);int bombReady(const Match*m,int i);int inbound(Match*m,Tgt t,float*time);int nadePath(Match*m,int i,V3*L,int cap); // bombVal: what your bombs would do now. inbound: 1 + the missile that comes first
