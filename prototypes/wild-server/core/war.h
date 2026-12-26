// Owner: war.c
#pragma once
#define SQUAD_(t) ((t)<4) // runner, brute, flyer, hunter: what comes in waves
#define NBM 72
#define KBM 16
#define NCR 32
#define NTL 16
#define NLV 5
#define NPK 144
#define NRQ 16
#define ROOF 3.4f
#define TSP 13.f
typedef struct{Obj ob;V3 p;float hp,maxHp,hit,at;u8 by,sh;}Core; // ob.on: it stands. hit, at: when it was last hit, when it fell. by: who hit it last. sh: shields against raids, 3 at most
typedef struct{Obj ob;V3 p,v;float fuse,at;u8 by,kb;}Boom; // a red barrel. The first map.nboom stand on the map, at: when a blown one is back. The last KBM are thrown by keepers (kb), at: when it goes away by itself. fuse: when it blows, 0 not lit
typedef struct{Obj ob;u8 k,i;Tgt u;V3 p,from;float r;u32 at;}Tele; // what a keeper is about to do. k: 0 a barrel comes down (i: which), 1 slam, 2 vortex. at: the step it lands
typedef struct{Obj ob;u8 s,titan,who,by;Tgt u;float hp,sc[NP];}Live; // an objective that is up. s: the site. u: its keeper, u.k 0: a place to hold. hp: a keeper's health or how far it is held, 0 to 1. who: the only one there. sc: each one's part
typedef struct{Obj ob;i16 n;}Crate; // ob.on: hangs there. Where: crAt
typedef struct{Obj ob;Tgt g[2];float hp,at,sc[NP];u8 who,by,n;}Cargo; // the train. ob.on: loaded. g: its gunners. hp: how far the only one aboard (who) has it. at: when the next load comes
typedef struct{Tgt u;i16 n;u8 by;float sc[NP];}Drone;typedef struct{float t,d;u8 o,k,on;}Raid;typedef struct{float x,y,z,t;}Fight;
typedef struct{float tt[4],clT,grT,spT,shT;u8 clO,nem,ko,pad;}WarP; // tt: when each kind of troop goes out next. nem: 1 + who took this one out last and has not paid for it yet. ko: 1 + who did it this time, for the death screen
typedef struct{float ch,off2,rushT,shock,ptT,cT,cc,cx,cz;u32 slp,ht;Tgt cg;u8 rushO,cs,pack,kl;}UnitW; // cs: a brute's charge, 1 winds up, 2 runs along cx cz, 3 out of breath. A keeper's 1: it is casting. slp: asleep until this step. shock: stands still until.
typedef struct{u8 n,e[15];u16 k;}Path; // a way over the roads: edges (index*2, +1 the other way round), from point k of the first
typedef struct{float x,y,z,yaw,sl,L;}CarW;
typedef struct{Core c[NP];Boom bm[NBM];Tele tl[NTL];Live lv[NLV];Crate cr[NCR];Cargo tr;Drone dr;Raid rq[NRQ];Fight ft[4];
  u8 k,ncr,rv[NP][NP],nrv[NP],zone[NP],nh[28][NP],pn[NPK];float pk[NPK];u32 tcn;CarW tc[4];u8 dash,rel;}WarW; // k: rounds so far. rv: a base's rivals, nearest first. zone: bits of the bases its roads reach before they meet a living one. nh: at this crossing, the next road to that base. pn, pk: how many of a pack live, when it is back
void unitHurt(Match*m,int k,float d,int by,int src);void unitDead(Match*m,int k,int by,int src);void clash(Match*m,int by,int victim,V3 p);
void died(Match*m,int o,int by,V3 p);float worth(Match*m,int by,int o,int sq,V3 p); // died: XP for the driver, revenge, the missile. The kill itself is counted by whoever calls it. What the vehicle was worth: ask worth() before this
float heatOf(const Match*m),siegeOf(const Match*m);V3 dronePos(float t,float*yaw,float*L);V3 crAt(int i,float*br);void crInit(void);void relink(Match*m);void railNext(Match*m,int i);void offRail(Match*m,int i);P2 railQ(int edge,int wp,float off);
int canBoard(Match*m,int i);void board(Match*m,int i,int car);int byTrain(Match*m,float x,float z,float r);V3 carSpot(int car,float t,float a,float b); // canBoard: 1 + the car, or 0. carSpot: a along it, b to the right, on the roof
void pathTo(const Match*m,float x,float z,int to,int own,Path*L);int pathAt(const Path*L,int i,float*x,float*z); // to: a base or a node of the map. pathAt: 0 past the end
float roundAt(int k),endsAt(const Match*m,const Live*l),holdR(int kind);int spikeUp(int k,float t);
