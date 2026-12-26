#include "game.h"
// stand-ins, so every file can be built and tried before the others are done. Weak: the real one wins
#pragma GCC diagnostic ignored "-Wunused-parameter"
#define W_K __attribute__((weak))
W_K const Aug AUG_G[C_N]={0};W_K const Aug AUG_R[C_N]={0};
W_K void ev(Match*m,Ev e){}
W_K int spot(const Match*m,Tgt t,V3*p,float*r){return 0;}
W_K int foes(Match*m,int o,float x,float z,float R,int kinds,Tgt*L,int cap){return 0;}
W_K int owner(const Match*m,Tgt t){return 0;}
W_K int isAir(const Match*m,Tgt t){return 0;}
W_K float hurt(Match*m,Tgt t,float d,int by,int src){return 0;}
W_K float deal(Match*m,int i,Tgt t,float d,int src){return 0;}
W_K void area(Match*m,int i,V3 p,float r,float d,GunS*s,int src){}
W_K void proc(Match*m,int i,Tgt t,V3 p,float d,int fire){}
W_K void lit(Match*m,int i,Tgt t,float d,float time,int src){}
W_K void heal(Match*m,int i,float x){}
W_K void gain(Match*m,int i,float xp,int from){}
W_K int level(const Match*m,int i){return 0;}
W_K float avgLv(const Match*m){return 0;}
W_K float atkOf(const Match*m,int i){return 1;}
W_K float hpOf(const Match*m,int i){return 1;}
W_K float cdOf(const Match*m,int i){return 1;}
W_K float crit(Match*m,int i){return 1;}
W_K int vehOf(const Match*m,int i){return 0;}
W_K int mvOf(const Match*m,int i){return 0;}
W_K int spOf(const Match*m,int i){return 0;}
W_K int gunsOf(const Match*m,int i,int*L){return 0;}
W_K int gunOf(const Match*m,int i){return 0;}
W_K int waOf(const Match*m,int i,int w){return 0;}
W_K int vaOf(const Match*m,int i){return 0;}
W_K int alive(const Match*m,int i){return 1;}
W_K int guarded(const Match*m,const Veh*v){return 0;}
W_K int here(Match*m,float x,float z,float r,int sky){return 0;}
W_K void order(Match*m,int i,int act,int arg){}
W_K void award(Match*m,int i,int c){}
W_K void m_init(Match*m,u32 seed){}
W_K void m_step(Match*m){}
W_K void m_input(Match*m,int p,u32 step,In in){}
W_K void p_step(Match*m,int i,In in){}
W_K void setAim(Match*m,int i,In in){}
W_K float groundRay(V3 o,V3 d,float max,float from){return 0;}
W_K float ray(Match*m,V3 o,V3 d,float max,int mask,V3*n,Tgt*hit){return 0;}
W_K int balls(Match*m,V3 p,float r,int mask,Bump*B,int cap){return 0;}
W_K float groundAt(Match*m,float x,float z,float y){return 0;}
W_K int open_(Match*m,V3 a,V3 b,int hard){return 0;}
W_K Rb rb_(const Veh*v){return(Rb){0};}
W_K V3 invI(const Rb*r,V3 t){return(V3){0};}
W_K void impAt(Veh*v,const Rb*r,V3 j,V3 at){}
W_K void push(Veh*v,V3 j){}
W_K void torque(Veh*v,const Rb*r,V3 j){}
W_K V3 inertia(const Veh*v){return(V3){0};}
W_K void drive(Match*m,Veh*v,const In*in){}
W_K void fly(Match*m,Veh*v,const In*in){}
W_K int pre(Match*m,Veh*v,const In*in){return 0;}
W_K void trickLand(Match*m,Veh*v,V3 up,V3 n,V3 fwd){}
W_K float rideH(int type){return 0;}
W_K void rightUp(Match*m,Veh*v,float lift){}
W_K int makeVeh(Match*m,int type,float x,float y,float z,float yaw,int o){return 0;}
W_K void dropVeh(Match*m,Veh*v){}
W_K int dropRide(Match*m,int i,int type){return 0;}
W_K void enter(Match*m,int i,int v){}
W_K void leave(Match*m,int i,int silent){}
W_K void nextRide(Match*m,int i){}
W_K void hurtVeh(Match*m,Veh*v,float d,int why,int by){}
W_K void crashHurt(Match*m,Veh*v,float d){}
W_K void explode(Match*m,Veh*v,int why){}
W_K void hurtFoot(Match*m,int i,float d,int why,int by){}
W_K void breakProp(Match*m,int k,V3 v){}
W_K void vehStep(Match*m,Veh*v,const In*in){}
W_K void vehPairs(Match*m){}
W_K void footStep(Match*m,int i,const In*in){}
W_K void props(Match*m,Veh*v){}
W_K void kick(Match*m,int i,V3 d){}
W_K GunS gunStats(Match*m,int i,int w){return(GunS){0};}
W_K void gunStep(Match*m,int i,const In*in){}
W_K void gunWorld(Match*m){}
W_K void load(Match*m,int i){}
W_K void swapGun(Match*m,int i){}
W_K int fireRay(Match*m,int i,GunS*s,V3 o,V3 d,float max,float dmg,int pierce,V3*end){return 0;}
W_K float land1(Match*m,int i,GunS*s,Tgt t,V3 p,float D,V3 d,int burn){return 0;}
W_K int airOf(Match*m,int i){return 0;}
W_K int rideDrive(Match*m,Veh*v,const In*in){return 0;}
W_K int rideHit(Match*m,Veh*v,V3 before){return 0;}
W_K void rideWorld(Match*m){}
W_K void cardTick(Match*m,int i){}
W_K void moveStep(Match*m,int i,const In*in){}
W_K void moveWorld(Match*m){}
W_K void moveOrder(Match*m,int i,int act,int arg){}
W_K float ice_ray(Match*m,V3 o,V3 d,float max,V3*n,Tgt*t){return max;}
W_K int ice_ball(Match*m,V3 p,float r,Bump*B,int cap){return 0;}
W_K int iceRide(Match*m,Veh*v,const In*in){return 0;}
W_K void iceHurt(Match*m,Tgt t,float d,int by){}
W_K void iceBlast(Match*m,V3 p,float r,int by){}
W_K int iceStop(Match*m,Unit*e,float r,float hit){return 0;}
W_K int portRay(Match*m,V3 o,V3 d,float max,float*t){return -1;}
W_K void portGo(Match*m,int k,V3*o,V3*d){}
W_K int portCross(Match*m,V3 a,V3*b,V3*v){return 0;}
W_K int portGap(Match*m,V3 p){return 0;}
W_K void dartOrder(Match*m,int i,int act,int arg){}
W_K void dartWorld(Match*m){}
W_K void turretStep(Match*m,Veh*v){}
W_K void mineHurt(Match*m,int k,float d,int by){}
W_K void mineBlast(Match*m,V3 p,float r,int by){}
W_K int inField(Match*m,V3 p,int o){return 0;}
W_K void warInit(Match*m){}
W_K void warWorld(Match*m){}
W_K void unitsStep(Match*m){}
W_K void grid(Match*m){for(int i=0;i<GN*GN;i++)m->gr[i]=-1;}
W_K int spawn(Match*m,int type,int o,int to,float x,float z){return -1;}
W_K int monster(Match*m,int type,float x,float z,float hp){return -1;}
W_K void dropUnit(Match*m,int i){}
W_K void shoveUnit(Match*m,int i,float vx,float vz){}
W_K float train_ray(Match*m,V3 o,V3 d,float max,Tgt*t){return max;}
W_K Car carAt(float t,int i){return(Car){0};}
W_K int trainAt(Match*m,V3 p,V3*local){return -1;}
W_K void lightBarrel(Match*m,int k,int by,float in){}
W_K void barrelBlast(Match*m,V3 p,float r,int by){}
W_K void hazards(Match*m,int i){}
W_K void coreHit(Match*m,int c,float d,int by){}
W_K void march(Match*m,int i){}
W_K float behind(const Match*m,int i){return 0;}
W_K int laneAt(Match*m,int from,int to,int k,float*x,float*z){return 0;}
W_K In bot(Match*m,int i){return(In){0};}
W_K void botPick(Match*m,int i){}
W_K void botInit(Match*m,int i){}
W_K int wheelAt(Match*m,Veh*v,V3 hub,V3 up,float maxT,V3*n,float*t,int*surf){return 0;}
W_K int roped(Match*m,int i){return 0;}
W_K int portZone(Match*m,V3 p){return 0;}
W_K V3 portFoot(Match*m,V3 p){return p;}
W_K void died(Match*m,int victim,int by,V3 p){}
W_K void unitHurt(Match*m,int k,float d,int by,int src){}
W_K void unitDead(Match*m,int k,int by,int src){}
W_K void clash(Match*m,int by,int victim,V3 p){}
W_K int canBoard(Match*m,int i){return 0;}
W_K void board(Match*m,int i,int car){}
W_K float worth(Match*m,int by,int o,int sq,V3 p){return 1;}
W_K void burnAdd(Match*m,int i,Tgt t,float d,float time,int src){}
W_K void fireAt(Match*m,int i,V3 p,float d,float time,int src){}
W_K int punching(Match*m,int i){return 0;}
W_K int iceNear(Match*m,V3 p,float R){return 0;}
W_K void crInit(void){}
W_K void offRail(Match*m,int i){}
W_K void railNext(Match*m,int i){}
W_K void relink(Match*m){}
W_K P2 railQ(int e,int w,float o){return(P2){0,0};}
W_K Car carNow(Match*m,int i){return(Car){0,-1e4f,0};}
