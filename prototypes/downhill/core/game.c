#include "base.h"
#include "courses.h"
#include "world.h"
#include "state.h"
#include "rails.h"
#include "hoops.h"
#include "tricks.h"
#include "rider.h"
#include "race.h"
#include "ride.h"
#include "gl.h"
#include "props.h"
#include "mesh.h"
#include "draw.h"
#include "hud.h"
#include "paint.h"
#include "coach.h"
#include "sports/snow.h"
#include "sports/skate.h"
#include "sports/surf.h"
#include "sports/moto.h"
#include "sports/ice.h"
// ---- what the page calls. It asks for nothing else, and nothing here ever takes more memory than it had at the start
static F acc,band;
EX(init)void init(void){meshes();}
// the course number i is made, in the place of the one before; the sport comes with it
EX(course)void courseSet(int i){if(i==crI)return;crI=i;CR=CRS[i];GM=GMS[CR->sport];SL=CR->slope;THM=CR->theme;SP=&GM->sp;GV=SP->grav;(GM->world?GM->world:world)();(GM->park?GM->park:park)();(GM->hoop?GM->hoop:hoops)();courseMesh();if(GM->mesh)GM->mesh();reset();}EX(courseLap)F courseLap(int i){return CRS[i]->lap;}EX(courseLen)F courseLen(int i){const Course*c=CR;CR=CRS[i];sections();CR=c;F s=secSum;sections();return s;}EX(sport)int sportOf(int i){return CRS[i]->sport;}EX(ncourse)int nCourse(void){return NEL(CRS);}
EX(stat)void*stat(void){return&SC;}EX(rider)void*rdr(void){return&P;}EX(evs)F*evs(void){return EV[0];}EX(name)char*name(int i){return NM[i];}EX(names)short*names(int last){return last?lastN:bestN;}
EX(again)void again(void){reset();}EX(go)void go(int n,int newb,int rk){reset();hudReset();runs=n;first_=newb;rook=rk;mode=1;run=1;gate_=0;acc=band=0;jOn=tOn=!(newb&&n<2);ev(E_START,0,0,0,0);}
EX(mode)void setMode(int m){mode=m;}EX(stop)void stop(void){run=0;}EX(best)void setBest(F b,int b1){best=b;SC.b1st=b1;}EX(hands)void hands(int v){touch=v;}EX(mute)void mute(int v){muted=v;}EX(rook)void rookie(int v){rook=v;}
EX(input)void input(F x,F y,int j,int k){in.x=x;in.y=y;in.j=j;in.t=k&1;in.k=k>>1&1;in.p=k>>2&1;}EX(stick)void stick(int on,F x,F y,F dx,F dy){ST_.on=on;ST_.x=x;ST_.y=y;ST_.dx=dx;ST_.dy=dy;}EX(drop)void lift(void){P.jp=0;P.ch=0;}
EX(drain)int drain(void){int n=nEv;nEv=0;return n;}
// waiting at the top of the very first run
EX(gate)void gate(F dt){mode=1;gate_=1;P.v[2]=0;P.v[0]=P.v[1]=0;(GM->view?GM->view:view)(dt,0);}
static F SN[11];static void share(void){FOR(i,3)SN[i]=P.v[i];SN[3]=P.a;SN[4]=P.air;SN[5]=P.lean;SN[6]=P.press;SN[7]=P.fall;SN[8]=P.g.r!=0;SC.live=CB.live;SC.lap=P.lap;SC.d=P.d;SC.speed=spd();SC.air=P.air;SC.mult=CB.mult;SC.t=t;SC.ch=P.ch;SC.gaps=0;}
EX(ride)void ride(F dt){if(SC.slo>0){SC.slo-=dt;dt*=SC.slo<.15?.7:.4;}F k=rnd0(dt*120);acc+=k&&fabs(dt-k/120)<.0025?k/120:dt;while(acc>1/120.-1e-4){step(1/120.);acc-=1/120.;if(!run)break;}share();}
EX(draw)void drawIt(F now){draw(now);}
static F SN[11];EX(snd)F*snd(void){return SN;}EX(first)void isFirst(void){first_=1;}
EX(test)F*test(void){static F o[16];o[0]=P.x;o[1]=P.s;o[2]=P.v[2];o[3]=nH;F k=chasm(P.s);o[4]=k<0?0:P.y+SL*P.s-prof(lipOf(P.s));if(CR->sport==MOTO)mTest(o);return o;}
