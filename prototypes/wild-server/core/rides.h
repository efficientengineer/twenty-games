// Owner: rides.c
#pragma once
// what ball, hover, mech and vehicle augments keep on the vehicle. ...T: moments
typedef struct{float bnT,clT,sbT,rev,scr,pilY; // ball: off a wall, the keys are weak until bnT. clT, sbT: next clang, next blast. rev: how far it is revved up, 0 to 1. scr: scrap on it, up to 24. pilY: where its slam began
  float kT; // hover: when it last kicked off
  float ch,upT,lcT,lnT,pk; // mech: ch how deep it crouches, 0 to 1. upT: just leapt. lcT: it can leap again. lnT: when it landed. pk: the highest point of this flight
  u8 pil,jp,shL,ll,lr,hang,bo; // pil: it slams down. jp, shL, bo: Space, boost, boosting one step ago (bo: the pile driver's Space too). ll, lr: A and D held since the ground. hang: it hangs in the air
  u8 buf,lp,cn,cj,dj,wk;}RideV; // buf: Space came a little early. lp: in a leap. cn, cj: leaps in a row, now and when it took off. dj: second leap used. wk: walked off an edge
// one card's state: t ready again (or lasts until), u works until, n its charge
typedef struct{float t,u,n;}CardS;
enum{S_piled,S_spind,S_ghosts,S_layer,S_hang,S_press,S_showoff,S_escape,S_buzz,S_drift,S_gunner,S_shockb,S_topg,S_fort,S_plow,S_react,S_train,S_bay,S_gship,S_gust,S_flares,S_diveb,S_N};
typedef struct{CardS s[S_N];float puT,teT,qa,bombT;V3 bomb;P2 tl;u16 hv;u8 pit;}RideP; // puT, teT: next pulse, next bolt. qa: how long in the air. bomb: what the bomb layer dropped, until bombT. tl: last flame of the trail. hv: the ride all this belongs to
typedef struct{V3 p;float r,d;u8 i;}Later;
#define NLATER 32
typedef struct{RideP p[NP];Later q[NLATER];u8 nq;}RideW;
void blastLater(Match*m,int i,V3 p,float r,float d); // a blast of player i, in the order they came, five a step at most
void jolt(Match*m,int k,float x,float z);            // throws vehicle k about, unless it is guarded. The JS 'kn' for vehicles
V3 mechAim(Match*m,const Veh*v,const In*in,float c);  // the speed a leap would start with, crouched c deep
int mechArc(V3 p,V3 u,float g,V3*L,int cap);          // the way it flies: points every .06 s down to the ground
int mechPlan(Match*m,const Veh*v,V3 T,float*yaw,float*pitch,float*c,float*time); // how to leap onto T: look there, crouch until v->r.ch>=c, let go. 0: can't
