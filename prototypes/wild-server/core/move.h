// Owner: move.c
#pragma once
// ---- ice: strips of points 5 m apart, a smooth bend between them. br: pieces gone, hol: foot knocked out, one bit a piece (piece j lies between points j and j+1)
#define NICE 24
#define NBLK 80 // the points of all strips, in blocks of 8
#define NIP (NBLK*8)
typedef struct{i16 x,y,z;}IceP; // 60 a metre
typedef struct{Obj ob;u8 np,fl,blk[8],n,rs,rn,rj;u64 br,hol;float last,sw,fw,yaw,pit,ibT;i16 bx,bz;u16 r;u8 sj,at;}Ice; // blk: where its points are. fl: 1 rears up from the ground, 2 its head hit something, 4 goes on from another wall, 8 look whether it still stands. n: count of the slot. rs rn rj: 1 + the strip it stands on, its n, the piece. last: when the last point came. sw: melting, fw: falling
typedef struct{float x0;i16 L[3],d[2],h0,mid[3],ft[4][3];i8 cx,cz;u8 cr,ov;i16 hp[2];}IceQ; // worked out from the points (iceDerive), only hp is not. See iceBuild
// ---- portals: two orbs per player, only the middle counts. dp: how far down the shaft under it goes
typedef struct{Obj ob;V3 p[2];float dp[2];u8 on,air,pad[2];}Port; // on, air: bits of the two. air: stands free
// ---- the rope of player [index]
typedef struct{Obj ob;Tgt t;V3 p;u32 n0;float L,rv;u16 fl;u8 v,vg;}Rope; // t: what it holds, else p. v: the vehicle it hangs on. rv: how fast it winds in
enum{RP_IN=1,RP_GO=2,RP_LOW=4,RP_ND=8,RP_SET=16,RP_L0=32,RP_HOP=64,RP_SDP=128,RP_SDM=256}; // IN: wound in, it only holds. LOW: a post, else you hang under it. ND: a ring on a mast. SD: which side it passes
typedef struct{float grT,puT,puD,gpT,turn,layT;V3 pp;u32 poN;u8 alt,fk,lay,end,refl,pad[3];}MoveP; // puT: when the fist is ready again, puD: how long that took. turn: how far portals turned the player so far: the page turns its camera along with it. lay: 1 + the strip being laid. fk: who has the fire button: 1 fist, 2 gun, 3 portal. poN: step the right button went down, 0: up
typedef struct{float icOn,icNo,icT,icX,icS,ib,c,pcap,rt,ptT,hvT,div;V3 pp,e,w;u32 pwN;u8 ic,pw,si,sj,sn,was,near;}MoveV; // ic: 0 or the hull goes through ice: 1 rides on it, 2 gets on, 4 just came off, 8 slides off it onto the ground (then the hull goes through the ground too). pw: 1 the fist is being charged since step pwN, 2 on its way. si: 1 + strip, sj: piece it rides on. div: a portal pulls it in
typedef struct{Ice ice[NICE];IceP pt[NIP];IceQ q[NIP];float hl[NIP][24];u8 hv[NIP];Port po[NP];Rope r[NP];struct{u16 u;u8 g;float t;}wu[16];u8 open,wn,rn;}MoveW; // open: bits of the players with both portals. rn: how many ropes. hl, hv: a piece as a body, and whether that is worked out. wu: units that came through lately
int roped(Match*m,int i);                  // 0, 1 a rope holds, 2 wound in
int punching(Match*m,int i);               // the fist of i is on its way: legs and wheels let go
int punchHolds(Match*m,int i,const In*in); // 1: the fire button belongs to the fist (or a portal) this step, the gun must not fire
int gunDown(Match*m,int i);                // guns.c: 1 when a click does something else first (sticky charges blow up). Weak 0 here
int portZone(Match*m,V3 p);V3 portFoot(Match*m,V3 p);int portNear(Match*m,V3*p,V3*v); // portNear: close to an opening and heading in is enough: moves p and v out at the other end
int iceNear(Match*m,V3 p,float R);         // any ice within about R. MoveV.near: asked once a step, so nobody else looks
int iceTop(Match*m,V3 p,float*y);          // the top of the ice a person at p stands on or in
void iceDerive(Match*m,int s);             // after the points of a strip came over the wire: works out the rest
V3 icePt(const Match*m,int s,int j);       // point j of strip s
