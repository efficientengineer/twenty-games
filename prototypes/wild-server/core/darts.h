// Owner: darts.c
#pragma once
enum{I_STRIKE,I_EMP,I_MINES,I_NONE,I_GRAV,I_METEOR,I_NOVA}; // places in Player.inv
// a dart on its way (m->t<at) and what it does where it stuck. It homes in, so it always ends where it was aimed. Its life: SLIFE[k] seconds from at on
typedef struct{Obj ob;u8 k,nv,spare,drv;Tgt t;V3 p,a,m;float t0,at,c;V3 via[8];}Strike; // k: I_. p: the marker, a little behind what it sticks to. m: that thing itself. a: thrown from. via: in and out of nv/2 portals. spare: seats that jumped out of the vehicle it sticks to. c: next bang
typedef struct{Obj ob;u8 m,d;float x,z,a,t0,r[5],hp[5];}Mine; // five side by side. m: armed, d: gone for good, one bit each. r: when that one is armed again
typedef struct{Obj ob;Tgt t;float yaw,pitch,cool,scan;}Turret; // the gun on the roof of vehicle [index]. on: 1 repeater, 2 flak. t: what it aims at
typedef struct{Tgt t;u8 by;float t0,x,z;}Flung; // thrown out of a vortex: hurt when it lands
typedef struct{float t,l;}Band; // how long in the outer band of a gravity dart, and when last
#define DARTR 430.f // how far a dart goes
#define NSTRIKE 24
#define NMINE 24
#define NFLUNG 160
typedef struct{V3 gp;Band g;float k;}DartP; // gp: what the band adds to someone's own speed. k: how fast the special recharges now
typedef struct{Strike s[NSTRIKE];Mine mi[NMINE];Turret tu[NV];Band g[NV];Flung f[NFLUNG];u16 nf;u8 ns,nm,ne;}DartW; // ns nm ne: how many strikes, strips, shock fields there are
// what a line meets, forgiving. via: portals on the way. D: how far
typedef struct{V3 o,p,via[8];float D;Tgt t;u8 nv,sky;}Tag;
static const float SLIFE[7]={12,8,0,1,10,5.4f,4.6f},SAREA[7]={17,14,11,16,24,44,38};
int tagAim(Match*m,int i,V3 o,V3 d,float max,int all,Tag*T); // all 0: only rivals, for darts. 1: barrels too, 2: the hook's narrower aim, no portals. ..>0: units of any side
int dartAt(const Match*m,const Strike*s,V3*p);             // where a dart is on its way. 0: it has landed
int tagSpot(const Match*m,Tgt t,V3*p);                     // where a marker sits on t
V3 mineAt(const Mine*M,int j);                             // T_MINE: i is strip*5+j
int mineSpot(const Match*m,int k,V3*p);                    // 0: that one is gone for good
int mineAim(Match*m,int i,float turn,Mine*M);              // where a strip would go
int spItem(const Match*m,int i);                           // I_ of the special i has, or -1
