// The core for phones and PCs: node, a browser page or a worker. No library, memory laid out by hand.
#include "core/game.h"
#define X __attribute__((visibility("default")))
extern u8 __heap_base;static u8*top=&__heap_base;
void*memset(void*p,int v,unsigned long n){u8*b=p;while(n--)*b++=v;return p;}void*memcpy(void*a,const void*b,unsigned long n){u8*x=a;const u8*y=b;while(n--)*x++=*y++;return a;}
X void*alloc(u32 n){u8*p=(u8*)(((u32)top+15)&~15u);top=p+n;u32 need=((u32)top+65535)/65536,have=__builtin_wasm_memory_size(0);if(need>have)__builtin_wasm_memory_grow(0,need-have);return p;}
X int w_map(void*f,u32 n){return map_init(f,n,alloc(map_scratch()));}
X u32 s_match(void){return sizeof(Match);}X u32 s_link(void){return sizeof(Link);}X u32 s_client(void){return sizeof(Client);}X u32 w_version(void){return net_version();}
X void w_init(Match*m,u32 s){m_init(m,s);}X void w_steps(Match*m,int n){while(n--)m_step(m);}X void w_human(Match*m,int p,int on){m->p[p].human=on;m->p[p].bot=!on;if(on)m->p[p].last=0;}X void w_linit(Link*l){l_init(l);}
X u32 w_hash(Match*m){u32 h=2166136261u;for(u32 i=0;i<sizeof*m;i++)h=(h^((u8*)m)[i])*16777619u;return h;}X u32 w_units(Match*m){return m->nu;}
X int w_send(Match*m,Link*l,int p,u8*b,int cap){return l_write(m,l,p,b,cap);}X int w_recv(Match*m,Link*l,int p,u8*b,int n){return l_read(m,l,p,b,n);}
X void w_cinit(Client*c,int s){c_init(c,s);}X void w_cstep(Client*c,int k,int yaw,int pit,int act,int arg){In i={.k=k,.yaw=yaw,.pit=pit,.act=act,.arg=arg};c_step(c,i);}X int w_cwrite(Client*c,u8*b){return c_write(c,b);}X void w_cread(Client*c,u8*b,int n){c_read(c,b,n);}
X int w_depth(Client*c){return c->depth;}X float w_err(Client*c){return c->nErr?c->sumErr/c->nErr:0;}X u32 w_step(Client*c){return c->step;}
// what a page draws, as floats. me: 8 numbers, then vehicles of 14, units of 6, bases of 4
X int w_view(Client*c,float*o){Match*m=&c->m;int n=0,at;Player*P=m->p+c->seat;Veh*r=rideOf(m,c->seat);V3 q=r?r->p:P->p;o[n++]=q.x+c->err.x;o[n++]=q.y+c->err.y;o[n++]=q.z+c->err.z;o[n++]=P->alive;o[n++]=P->hp;o[n++]=r?r->hp:0;o[n++]=P->lvl;o[n++]=c->nEv;
  at=n++;int k=0;for(int i=0;i<NV;i++){Veh*v=m->v+i;if(!v->ob.on)continue;int me=v==r;o[n++]=i;o[n++]=v->type;o[n++]=v->driver?v->o:-1;o[n++]=v->p.x+(me?c->err.x:0);o[n++]=v->p.y+(me?c->err.y:0);o[n++]=v->p.z+(me?c->err.z:0);o[n++]=v->q.x;o[n++]=v->q.y;o[n++]=v->q.z;o[n++]=v->q.w;o[n++]=v->hp;o[n++]=v->maxHp;o[n++]=m->p[v->o].in.k&K_FIRE?1:0;o[n++]=v->o;k++;}o[at]=k;
  at=n++;k=0;u32 s=m->n;m->n=c->world;for(int i=0;i<m->nu;i++){Unit*u=m->u+i;if(!u->used)continue;o[n++]=ux(m,u);o[n++]=uz(m,u);o[n++]=u->type;o[n++]=u->o;o[n++]=u->hp/u->maxHp;o[n++]=u->y;k++;}m->n=s;o[at]=k;
  for(int i=0;i<NP;i++){Core*b=m->w.c+i;o[n++]=b->p.x;o[n++]=b->p.z;o[n++]=b->ob.on?b->hp:0;o[n++]=b->maxHp;}return n;}
