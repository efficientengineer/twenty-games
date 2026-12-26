#include "core/game.h"
#define X __attribute__((visibility("default")))
void m_start(Match*m,u32 seed,int n,int ty);void m_tick(Match*m);float*view(Match*m);void m_in(int k,int yaw,int pit);void*xevs(void);void demo(int on);void m_pit(int i,float x,float z,float r);
static Match M;extern u8 __heap_base;static u8*top_;
static void*alloc(u32 n){if(!top_)top_=&__heap_base;u8*p=(u8*)(((u32)top_+15)&~15u);top_=p+n;u32 need=((u32)top_+65535)>>16,h=__builtin_wasm_memory_size(0);if(need>h)__builtin_wasm_memory_grow(0,need-h);return p;}
X void*w_alloc(u32 n){return alloc(n);}X int w_map(void*f,u32 n){return map_init(f,n,alloc(map_scratch()));}X void w_pit(int i,float x,float z,float r){m_pit(i,x,z,r);}
X void start(u32 seed,int n,int ty){m_start(&M,seed,n,ty);}X void tick(int k,int yaw,int pit){m_in(k,yaw,pit);m_tick(&M);}X float*w_view(void){return view(&M);}X void*w_ev(void){return xevs();}
X float w_ground(float x,float z){return ground(x,z,0);}X void w_demo(int on){demo(on);}
