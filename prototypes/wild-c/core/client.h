// What a player sees and touches, all of it on top of the rules and never inside them
#pragma once
#include "sim.h"
#include "gl.h"
enum{S_MENU,S_PLAY,S_PAUSE,S_END};
typedef struct{V3 p,up;float yaw,ph,bend,air,st,du,fl,dust;i8 h[4];u8 on;}Look; // one of them in the picture: where, which way up, where in its stride (st: its length, du: the share of it a foot stands), how high the ground is under each foot
typedef struct{V3 p,v;float t,l,s,g,gr;u8 c[4],tile,add;}Puff;
typedef struct{V3 p;float t,v;u8 c[4];}Num;
typedef struct{i16 a,b;float t;u8 sky;}Feed;
typedef struct{int scr,me,view,np,touch,fps,showmap,sound,locked,pick,wide,grow;float w,h,s,W,H,dpr,t,acc,al,yaw,pit,D,fov,shake,endT,koT,koBy,slow,hitT,spin;V3 cam,fw;float orb;int bare;int in,dk,by;float dx,dz,dr,fade;u32 dseen;u32 keys,held,seen;float vf;float VP[16],f[5][4];Match m;Look a[NP],b[NP];
  int aimK,aimB;V3 aimP;Puff pf[1024];int npf;Num nm[24];int nnm;Feed fd[6];int nfd;
  struct{int id,b;float x,y;}tc[8];float sx,sy,ox,oy;int st,quads,draws,tris;float cx,cy;}Client;
extern Client C;
void h_lock(int on);void h_save(int k,int v);int h_load(int k);void h_ground(u32 tex);
// draw.c
void d_init(void);void d_frame(void);V3 d_screen(V3 rel);
typedef struct{V3 p;float s;V3 a;float k;u8 c[4],tile,add,z[2];}Spr;void spr(V3 rel,float size,V3 axis,int kind,const u8*c,int a,int tile,int add);
typedef struct{float x,y;u16 u,v;u8 c[4];}UV_;extern UV_ UQ[];extern int nuq;void d_ui(void);void d_map(float x,float y,float r,float yaw,float range);
void camera_(void);
// water.c
void w_init(void);void w_events(void);void w_frame(float dt);
// ui.c
void ui_frame(void);int ui_click(float x,float y);int ui_touch(int id,int ph,float x,float y);
// game.c
void g_start(int np);void g_screen(int s);void puff(V3 p,V3 v,const u8*c,float size,float life,int tile,int add,float grow,float grav);
// snd.c
void s_tone(float f0,float f1,float d,float v,int shape);void s_noise(float d,float f0,float f1,float v);
SF_(V3) rel(V3 p){return wv(p,C.cam);}
SF_(float) yawOf_(const Ball*b){return b->v.x*b->v.x+b->v.z*b->v.z>16?matan2(-b->v.x,-b->v.z):b->yaw;}
SF_(const u8*) colr(int i){return W_.col+i%200*4;}
