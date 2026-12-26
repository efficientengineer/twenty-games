// One match, all in one flat block: a copy of the bytes is a save, a move to another machine or a hand-over to another host. Who owns which file: see README.md
#pragma once
#include "map.h"
#include "gen.h"
#define MAXU 1024
#define NV 24
#define NEV 256
#define GC 30.f
#define GN 36
typedef struct Match Match;typedef struct Veh Veh;typedef struct Unit Unit;typedef struct Player Player;typedef struct GunS GunS;
// something that can be hit. g: for units and vehicles, which one had the slot
enum{T_NO,T_UNIT,T_VEH,T_FOOT,T_CORE,T_BARREL,T_MINE,T_ICE,T_TRAIN,T_STAT,T_GROUND};typedef struct{u8 k,g;u16 i;}Tgt;
typedef struct{V3 n;float d;Tgt t;}Bump;
enum{R_GROUND=1,R_STAT=2,R_ICE=4,R_TRAIN=8,R_NEAR=16,R_SOLID=6}; // R_NEAR: the ground from the first metre on
// what a player holds down, and one short order a step
enum{K_F=1,K_B=2,K_L=4,K_R=8,K_JUMP=16,K_BOOST=32,K_FIRE=64,K_ALT=128,K_ZOOM=256,K_WHEEL=512,K_UP=1024,K_DOWN=2048,K_REFL=4096}; // K_ALT right mouse: rope, ice, portals. K_WHEEL: E, the wheelie
enum{A_NO,A_PICK,A_REROLL,A_SWAP,A_RIDE,A_USE,A_DART,A_MINES,A_PORT}; // A_PICK: arg is the place in the hand (offer), A_USE: F, A_DART: throw the special where the crosshair is
typedef struct{u16 k,yaw;i16 pit;u8 lag,act,arg,pad;}In; // lag: how many steps old the picture was that the player aimed at
// ---- everything others must see lies in an array whose things start with this. ver goes up (touch) when something happens to it that the state so far and the clock don't tell: born, bounced, hurt, gone. It is then sent whole, and in between the player's own machine moves it with the same code
typedef struct{u16 ver;u8 on,o;}Obj;
#define touch(x) ((x)->ob.ver++)
// why someone is hurt: a weapon (W_), or
enum{SR_CARD=W_N,SR_RAM,SR_FIRE,SR_BOOM,SR_SQUAD,SR_CRASH,SR_WATER,SR_SPIKE,SR_KEEPER,SR_TRAIN,SR_TREE,SR_FALL,SR_DART,SR_TURRET,SR_DOOM};
typedef struct{u8 k,a,b,c;u16 v,w;V3 p,q;}Ev; // k: E_. a: whose. p, q: where, and where to or which way. The rest is up to the event: write it beside the ev() call in events.md
#include "guns.h"
#include "rides.h"
#include "move.h"
#include "darts.h"
#include "war.h"
#include "bots.h"
// ---- a vehicle. Times are the moment something ends, on the clock m->t, never a count down: what does not change costs nothing to send
struct Veh{Obj ob;u8 type,gen,o,driver;V3 p;Q4 q;V3 v,w; // p: middle, v w: speed and turning about the centre of mass. o: whose
  float hp,maxHp,boost,steer,grip,drift,air,landV,fwd,speed,beta,upY,spinT,spinW,spinA,whl,bs,roll,tw[2],hitAcc,flipT,rot,hy,tp,tr,power,alt; // spin*: a handbrake turn. tw: turns made in this jump. hy tp tr power alt: aircraft
  float hitCool,offT,softT,softV,safe,punT,flat,emp,gdT,crT,crS,looseT,sink,still,trkT,flT,lastR,ramT,empT,topK;
  u8 ground,wet,boosting,fallen,parked,ghost,latF,latB,latJ,airB,hop,spin,sup,fl,trk,plan,hangs; // fallen: 1 lies there, 2 something hard to stand on is near, 4 a bike that glides over the ground. hangs: over a portal in the ground, 1 right in its opening. plan: 1 bots may do a trick now, upper half the last trick. sup, fl: 1 + which super jump it runs up, flies. ground: wheels that touch
  i8 thr;u8 why,by,bySq;float byT;V3 lastV,gn,dry[2];float dryYaw[2],planTo;i8 planD;u8 pad3[3];
  V3 past[16]; // where it was in the last 16 steps
  RideV r;MoveV mv;GunV gv;};
struct Player{u8 alive,out,bot,human,ground,jumped,name,pad;i16 veh;u16 nextGen;V3 p,v;float yaw,pitch,hp,max,deadT,safe,glide,hurtT,exitT,flT,bikeAt,tkT,phx,trT;V3 pull;u8 fl,onTrain,rideWant,why;float av; // p: also inside a vehicle. fl: super jump on foot
  In in;struct{V3 o,d;}aim;
  u32 xp;u16 kills,deaths,lvl,pn,ln;u8 ca[C_N],hook[24],nhook,au[24],nau,offN,off[12],offK;u16 rrU;u8 gun[2],ngun,mvc,spc,vhc,vac,wac[W_N]; // au: rarities of augments owed. off: the hand on offer. gun..: looked up from ca by cardsNew
  u8 inv[8];float spT;float dsT[4];u8 hitBy,hitSq,got,pad2;float hitT;
  GunP g;MoveP mp;DartP dp;WarP wp;BotP b;
  In q[16];u32 qs[16];u32 last;u8 miss,ready,ndl;struct{Tgt t;float d;V3 p;u8 dead;}dl[8];};
#define touchP(p) (void)(p)
// A unit marching undisturbed is on rails: from point to point of its road, `off` beside it, at its own even speed, there at step tend. Everybody works that out alike, so it costs no thinking and no bytes
// Trk: what every page draws. A straight line, or rails. ver goes up when that is wrong enough to notice: found out once for all eight, in war.c
typedef struct{float x[MAXU],z[MAXU],vx[MAXU],vz[MAXU];u32 n[MAXU];u16 ver[MAXU];u8 rail[MAXU],st[MAXU],hp[MAXU],meta[MAXU];}Trk;
struct Unit{float x,z,y,vx,vz,hp,maxHp,look,atk,losT,off,hx,hz,yaw;u32 sln;Tgt tg;u16 wp;u8 type,o,to,from,held,los,home,used,gen,helpO,edge,by,rail;float helpT,ramT;UnitW w;};
struct Match{u32 n,rs,nev,seed;float t;u8 phase,winner,pred,me;u16 nu,nice;i16 nfree;u32 gone[32];Player p[NP];Veh v[NV];Ev ev[NEV];GunW g;MoveW mv;DartW d;WarW w;RideW r;
  i16 gr[GN*GN],nx[MAXU],fr[MAXU];Unit u[MAXU];u32 tend[MAXU];Trk tk;}; // pred: this is a player's own machine guessing ahead for player me: nothing is hurt, born or told
// ---- cards. What a card does when something happens. All get the match, whose card, and last how often it is held
typedef struct{void(*stat)(Match*,int i,GunS*s,int n);void(*hit)(Match*,int i,GunS*s,Tgt t,V3 p,float D,V3 d,int n);void(*burst)(Match*,int i,GunS*s,V3 p,float r,float d,int n);void(*shot)(Match*,int i,GunS*s,V3 o,V3 d,Veh*v,int n);
  void(*tick)(Match*,int i,Veh*v,V3 at,int n);void(*land)(Match*,int i,Veh*v,float air,float speed,int n);void(*ram)(Match*,int i,Veh*v,Tgt t,float speed,int n);void(*wreck)(Match*,int i,Veh*v,int why,int n);float(*hurt)(Match*,int i,Veh*v,float d,int why,int n);
  void(*kill)(Match*,int i,Tgt t,V3 p,int n);void(*trick)(Match*,int i,Veh*v,int n);
  int(*trig)(Match*,int i,GunS*s,int held);void(*fire)(Match*,int i,GunS*s,V3 o,V3 d,Veh*v);}Aug; // trig, fire: replaces how its weapon works
extern const Aug AUG_G[C_N],AUG_R[C_N]; // guns.c: weapon augments and combinations. rides.c: vehicle augments and the plain cards that hook in
SF_(const Aug*) augOf(int c,int k){const void*const*g=(const void*const*)&AUG_G[c];return g[k]?&AUG_G[c]:&AUG_R[c];}
#define HK_(f) (int)(__builtin_offsetof(Aug,f)/sizeof(void*))
// a vehicle's augment only works in that vehicle, a weapon's hit, shot and burst only on that weapon's shots
#define EACH(m,i,f,...) for(int _j=0;_j<(m)->p[i].nhook;_j++){int _c=(m)->p[i].hook[_j];const Aug*_a=augOf(_c,HK_(f));if(_a->f&&(CD[_c].t!=CT_va||CD[_c].q==rideType(m,i)))_a->f(m,i,__VA_ARGS__,(m)->p[i].ca[_c]);}
// a hook with nothing after its vehicle
#define EACH0(m,i,f,v_) EACH(m,i,f,v_)
#define EACHG(m,i,s,f,...) for(int _j=0;_j<(m)->p[i].nhook;_j++){int _c=(m)->p[i].hook[_j];const Aug*_a=augOf(_c,HK_(f));if(_a->f&&(CD[_c].t!=CT_va||CD[_c].q==rideType(m,i))&&(CD[_c].t!=CT_wa||CD[_c].q==(s)->k))_a->f(m,i,s,__VA_ARGS__,(m)->p[i].ca[_c]);}
SF_(int) R(const Match*m,int i,int c){return i<NP?m->p[i].ca[c]:0;}
SF_(Veh*) rideOf(Match*m,int i){return i<NP&&m->p[i].veh>=0?&m->v[m->p[i].veh]:0;}
SF_(int) rideType(Match*m,int i){Veh*v=rideOf(m,i);return v?v->type:-1;}
SF_(float) rnd(Match*m){return rnd_u(&m->rs);}
SF_(float) ux(const Match*m,const Unit*e){return e->x+e->vx*DT*(m->n-e->sln);}
SF_(float) uz(const Match*m,const Unit*e){return e->z+e->vz*DT*(m->n-e->sln);}
SF_(int) gc(float x){int i=ifl((x+HALF)/GC);return i<0?0:i>=GN?GN-1:i;}
SF_(int) higher(float y){return y>map.SKY-7;} // up on the sky island or over it
// every unit in the squares within R. Brings some from further away: check the distance
#define NEARU(m,X,Z,R_,q) for(int _a=ifl(((X)-(R_)+HALF)/GC)+GN,_b=ifl(((X)+(R_)+HALF)/GC)+GN,_c=ifl(((Z)-(R_)+HALF)/GC)+GN,_d=ifl(((Z)+(R_)+HALF)/GC)+GN,_i=_a;_i<=_b;_i++)for(int _k=_c;_k<=_d;_k++)for(int q=(m)->gr[_i%GN*GN+_k%GN];q>=0;q=(m)->nx[q])
#define EV(m,k_,a_,...) ev(m,(Ev){.k=k_,.a=a_,__VA_ARGS__})
// ---- match.c: the step, orders, cards, damage
void ev(Match*m,Ev e);
int spot(const Match*m,Tgt t,V3*p,float*r);                    // the middle of a target and its size. 0: it is gone, dead or can't be hit
int foes(Match*m,int o,float x,float z,float R,int kinds,Tgt*L,int cap); // all rivals of o (-1: of nobody) within R, their size on top. kinds: bits 1<<T_UNIT ...
#define F_ALL (1<<T_UNIT|1<<T_VEH|1<<T_FOOT)
int owner(const Match*m,Tgt t);int isAir(const Match*m,Tgt t);
float hurt(Match*m,Tgt t,float d,int by,int src);              // the only way anything loses health. by: seat, NEU or 255 nobody. src: W_ or SR_
float deal(Match*m,int i,Tgt t,float d,int src);               // a player's weapon or card: armour comes off first
void area(Match*m,int i,V3 p,float r,float d,GunS*s,int src);  // a blast. s: the weapon it came from, or 0: then nothing more comes of it
void proc(Match*m,int i,Tgt t,V3 p,float d,int fire);          // what plain cards make of a hit
void lit(Match*m,int i,Tgt t,float d,float time,int src);      // on fire
void heal(Match*m,int i,float x);
void gain(Match*m,int i,float xp,int from);int level(const Match*m,int i);float avgLv(const Match*m);
float atkOf(const Match*m,int i),hpOf(const Match*m,int i),cdOf(const Match*m,int i),crit(Match*m,int i);
int vehOf(const Match*m,int i),mvOf(const Match*m,int i),spOf(const Match*m,int i),gunsOf(const Match*m,int i,int*L),gunOf(const Match*m,int i),waOf(const Match*m,int i,int w),vaOf(const Match*m,int i);
int alive(const Match*m,int i);int guarded(const Match*m,const Veh*v);int here(Match*m,float x,float z,float r,int sky);  // bits of the seats within r
typedef struct{u8 k,r,q;}Tok; // what a player may choose now: CT_, CT_kit a mixed hand, 0xff nothing. r: rarity
Tok tokOf(const Match*m,int i);int cardFits(const Match*m,int i,int k,Tok T);int cardMore(const Match*m,int i,int k);int rerollOk(const Match*m,int i);void cardTake(Match*m,int i,int k);void cardSkip(Match*m,int i);void owe(Match*m,int i,int r);void cardsNew(Match*m,int i); // owe: an augment of rarity r. hand: p->off
void order(Match*m,int i,int act,int arg);void award(Match*m,int i,int c); // award: gives a card, for tests and starts
void m_init(Match*m,u32 seed);void m_step(Match*m);void m_input(Match*m,int p,u32 step,In in);void p_step(Match*m,int i,In in); // p_step: all of one player that their own machine guesses ahead
void setAim(Match*m,int i,In in);                              // where the crosshair looks from and to: the same sum on the page
// ---- map.c
float groundRay(V3 o,V3 d,float max,float from);float ray(Match*m,V3 o,V3 d,float max,int mask,V3*n,Tgt*hit);int statNear(Match*m,V3 p,float R);int balls(Match*m,V3 p,float r,int mask,Bump*B,int cap);float groundAt(Match*m,float x,float z,float y);int open_(Match*m,V3 a,V3 b,int hard);
// ---- phys.c: bodies, wheels, crashes, wrecks, on foot
typedef struct{V3 com,Ii;float im;Q4 q,qi;}Rb;Rb rb_(const Veh*v);V3 invI(const Rb*r,V3 t);void impAt(Veh*v,const Rb*r,V3 j,V3 at);void push(Veh*v,V3 j); // j over the mass is the change in speed
void torque(Veh*v,const Rb*r,V3 j);V3 inertia(const Veh*v);
void drive(Match*m,Veh*v,const In*in);void fly(Match*m,Veh*v,const In*in);int pre(Match*m,Veh*v,const In*in); // pre: ice, super jumps, soft landings, what every ground vehicle shares. 1: that took over
int wheelAt(Match*m,Veh*v,V3 hub,V3 up,float maxT,V3*n,float*t,int*surf);void trickLand(Match*m,Veh*v,V3 up,V3 n,V3 fwd);float rideH(int type);void rightUp(Match*m,Veh*v,float lift);
int makeVeh(Match*m,int type,float x,float y,float z,float yaw,int o);void dropVeh(Match*m,Veh*v);int dropRide(Match*m,int i,int type);void enter(Match*m,int i,int v);void leave(Match*m,int i,int silent);void nextRide(Match*m,int i);
void hurtVeh(Match*m,Veh*v,float d,int why,int by);void crashHurt(Match*m,Veh*v,float d);void explode(Match*m,Veh*v,int why);void hurtFoot(Match*m,int i,float d,int why,int by);void breakProp(Match*m,int k,V3 v);
void vehStep(Match*m,Veh*v,const In*in);void vehPairs(Match*m);void footStep(Match*m,int i,const In*in);void props(Match*m,Veh*v);void kick(Match*m,int i,V3 d);
// ---- guns.c
GunS gunStats(Match*m,int i,int w);void gunStep(Match*m,int i,const In*in);void gunWorld(Match*m);void load(Match*m,int i);void swapGun(Match*m,int i);int fireRay(Match*m,int i,GunS*s,V3 o,V3 d,float max,float dmg,int pierce,V3*end);
float land1(Match*m,int i,GunS*s,Tgt t,V3 p,float D,V3 d,int burn);int airOf(Match*m,int i);
// ---- rides.c: ball, hover, mech and what augments do to vehicles
int rideDrive(Match*m,Veh*v,const In*in);int rideHit(Match*m,Veh*v,V3 before);void rideWorld(Match*m);void cardTick(Match*m,int i); // rideDrive: 1 when it is one of these three. cardTick: turret-less cards that work by themselves
// ---- move.c: rope and punch, portals, ice
void moveStep(Match*m,int i,const In*in);void moveWorld(Match*m);void moveOrder(Match*m,int i,int act,int arg);
float ice_ray(Match*m,V3 o,V3 d,float max,V3*n,Tgt*t);int ice_ball(Match*m,V3 p,float r,Bump*B,int cap);int iceRide(Match*m,Veh*v,const In*in);void iceHurt(Match*m,Tgt t,float d,int by);void iceBlast(Match*m,V3 p,float r,int by);int iceStop(Match*m,Unit*e,float r,float hit); // iceRide: 1 while it rides on ice
int portRay(Match*m,V3 o,V3 d,float max,float*t);void portGo(Match*m,int k,V3*o,V3*d);int portCross(Match*m,V3 a,V3*b,V3*v);int portGap(Match*m,V3 p); // portRay: which portal a line meets, or -1. portGo: out at the other end. portGap: the ground is open here
// ---- darts.c: specials, mines, turrets
void dartOrder(Match*m,int i,int act,int arg);void dartWorld(Match*m);void turretStep(Match*m,Veh*v);void mineHurt(Match*m,int k,float d,int by);void mineBlast(Match*m,V3 p,float r,int by);int inField(Match*m,V3 p,int o);
// ---- war.c: units, squads, packs, objectives, crates, train, spikes, barrels, keepers
void warInit(Match*m);void warWorld(Match*m);void unitsStep(Match*m);void grid(Match*m);int spawn(Match*m,int type,int o,int to,float x,float z);int monster(Match*m,int type,float x,float z,float hp);void dropUnit(Match*m,int i);void shoveUnit(Match*m,int i,float vx,float vz);
float train_ray(Match*m,V3 o,V3 d,float max,Tgt*t);typedef struct{float x,y,z,yaw,sl,L;}Car;Car carAt(float t,int i),carNow(Match*m,int i);int trainAt(Match*m,V3 p,V3*local);void lightBarrel(Match*m,int k,int by,float in);void barrelBlast(Match*m,V3 p,float r,int by);void hazards(Match*m,int i);void coreHit(Match*m,int c,float d,int by);void march(Match*m,int i);float behind(const Match*m,int i);
int laneAt(Match*m,int from,int to,int k,float*x,float*z);     // point k of the road from base to base, round living ones. 0: past the end
// ---- bots.c
In bot(Match*m,int i);void botPick(Match*m,int i);void botInit(Match*m,int i);
// ---- net.c: one connection, and the other end
#include "net.h"
