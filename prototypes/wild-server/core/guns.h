// Owner: guns.c
#pragma once
// what a weapon is right now, with every card counted in. The fields a weapon augment or a mod's weapon needs on top: add them
struct GunS{int k,a,n,ev,pierce,pel,shots,bn;float dmg,rate,range,sp,sv,rad,fat,armor,up,fast,pw,v0,lift,g,prox,bw;const WpT*W;int kn;struct{Tgt t;int n;V3 d;}kt[8];};
typedef struct{float ready[W_N],recoil,shotT;u8 gs,nade,held,pad;u32 sh;float f[16];}GunP; // ready: when each weapon can fire again. f: whatever weapon and augments keep
typedef struct{float f[4];}GunV;
typedef struct{Obj ob;V3 p,v;float t;u8 w,a,bn,c;float dmg,r,x;Tgt tg;}Shot; // everything that flies: grenades, discs, stickies, swarm missiles
#define NSHOT 192
typedef struct{Shot s[NSHOT];}GunW;
