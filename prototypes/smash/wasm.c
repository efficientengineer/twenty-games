#include "core/game.h"
#define X __attribute__((visibility("default")))
void m_start(Match*m,u32 seed,int n,int ty,int w);void m_tick(Match*m);float*view(Match*m);void m_in(int k,int yaw,int pit);void*xevs(void);void demo(int on);
static Match M;
X void start(u32 seed,int n,int ty,int w){m_start(&M,seed,n,ty,w);}X void tick(int k,int yaw,int pit){m_in(k,yaw,pit);m_tick(&M);}X float*w_view(void){return view(&M);}X void*w_ev(void){return xevs();}
X const u8*w_mask(void){return map.sf;}X const float*w_h(void){return map.H;}X float w_ground(float x,float z){return ground(x,z,0);}X void w_demo(int on){demo(on);}
