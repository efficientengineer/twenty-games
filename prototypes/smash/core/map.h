#pragma once
#include "base.h"
#define SGN 144
#define NW 432
typedef struct{float t,x,y,z,r,h,yaw;}Prop;enum{P_TREE,P_ROCK,P_POST,P_FENCE,P_BARREL,P_CRATE};
typedef struct{float x,y,z,yaw,a,h,b,k,prop;}Stat; // k 0: cylinder, a its radius. 1: box, a and b half its sides. Both from y up to y+h. 2: ball round y, a its radius. prop: which prop it is, or -1
typedef struct{float x,z,ux,uz,l,h,w,vh,vy,T,cx,cy,cz,soft,far,sky,isle,wild,rev,top,two,ab0,ab1,to,o,du;}Super; // a super jump: x z its lip, ux uz its way, vh vy the speed it throws with. to: 1 r 2 x 3 k 4 f
typedef struct{float x,y,z,ux,uz,l,r;}Tunnel;typedef struct{float x,y,z,k,e;}Site; // k: 0 m 1 c 2 x 3 k 4 f. e: bits of the bases it belongs to
typedef struct{float a,b,lane,len,at,n;}Edge;typedef struct{float x,y,z,s;}RailP;typedef struct{float x,y,z,ux,uz,w,ph;}Spike;typedef struct{float x,z;}P2;typedef struct{float x,z,k;}Pack;
typedef struct{const float*H;const u8*sf;const V3*core;const Prop*prop;const Stat*st;const Super*sup;const Tunnel*tun;const Site*site;const i32*link;const P2*node;const Edge*edge;const P2*pt;const float*misc;const RailP*rail;const Pack*pack;const V3*boom;const Spike*spike;const float*gate;const float*lot;
  int nprop,nst,nsup,ntun,nsite,nlink,nnode,nedge,npt,nrail,npack,nboom,nspike,ngate,nlot;u8 supg[36*36];V3 crp[32];float crb[32];float raillen,railoff,skx,skz,SKY,SKR,ringR,s0;u16*sg,*sn,*pg,*pn;}Map; // pg, pn: the same for props, 30 m squares. sg: where the list of a 7.5 m square starts in sn
extern Map map;
int map_init(const void*file,u32 len,void*scratch);u32 map_scratch(void);
SF_(int) in_(int i){return i<0?i+NW:i>=NW?i-NW:i;}
SF_(float) hat(int i,int j){return map.H[in_(j)*NW+in_(i)];}
#define SF_VOID 9
#define VOIDY -60.f
SF_(int) surf(float x,float z);
SF_(float) hfast(float x,float z){if(surf(x,z)==SF_VOID)return VOIDY;float fx=(x+HALF)/2.5f,fz=(z+HALF)/2.5f;int i=ifl(fx),j=ifl(fz);float u=fx-i,v=fz-j;i=in_(i);j=in_(j);if(i<NW-1&&j<NW-1){const float*H=map.H+j*NW+i;return lerp(lerp(H[0],H[1],u),lerp(H[NW],H[NW+1],u),v);}return lerp(lerp(hat(i,j),hat(i+1,j),u),lerp(hat(i,j+1),hat(i+1,j+1),u),v);}
float ground(float x,float z,V3*n); // the smooth ground wheels run on. n: which way it faces, or 0
SF_(int) surf(float x,float z){int N=NW*2,i=ifl((x+HALF)/1.25f),j=ifl((z+HALF)/1.25f);return map.sf[(j+N)%N*N+(i+N)%N];}
SF_(int) onSky(float x,float z){float a=wr(x-map.skx),b=wr(z-map.skz);return a*a+b*b<map.SKR*map.SKR;}
