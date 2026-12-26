// The core for phones and PCs: node, a browser page or a worker. No library, memory laid out by hand.
#include "core.h"
#define X __attribute__((visibility("default")))
extern u8 __heap_base;static u8*top=&__heap_base;
X void*alloc(u32 n){u8*p=(u8*)(((u32)top+15)&~15u);top=p+n;u32 need=((u32)top+65535)/65536,have=__builtin_wasm_memory_size(0);if(need>have)__builtin_wasm_memory_grow(0,need-have);return p;}
X void w_map(void*f){map_init(f,alloc(map_scratch()));}
X u32 s_match(void){return sizeof(Match);}X u32 s_link(void){return sizeof(Link);}X u32 s_client(void){return sizeof(Client);}
X void w_init(Match*m,u32 s){m_init(m,s);}X void w_steps(Match*m,int n){while(n--)m_step(m);}X void w_human(Match*m,int p,int on){m->p[p].human=on;m->v[p].bot=!on;}
X u32 w_hash(Match*m){u32 h=2166136261u;for(u32 i=0;i<sizeof*m;i++)h=(h^((u8*)m)[i])*16777619u;return h;}X u32 w_units(Match*m){return m->nu;}
X int w_send(Match*m,Link*l,int p,u8*b,int cap){return l_write(m,l,p,b,cap);}X void w_recv(Match*m,Link*l,int p,u8*b,int n){l_read(m,l,p,b,n);}
X void w_cinit(Client*c,int s){c_init(c,s);}X void w_cstep(Client*c,int k,int yaw,int pit){In i={k,0,yaw,pit};c_step(c,i);}X int w_cwrite(Client*c,u8*b){return c_write(c,b);}X void w_cread(Client*c,u8*b,int n){c_read(c,b,n);}
// what the page draws: own vehicle, the others, units. Floats: see page
X int w_view(Client*c,float*o){int n=0;for(int k=0;k<NP;k++){int me=k==c->seat;Body*b=me?&c->me:&c->o[k];o[n++]=me?c->hp[k]>0:c->seen[k];o[n++]=b->p.x+(me?c->err.x:0);o[n++]=b->p.y+(me?c->err.y:0);o[n++]=b->p.z+(me?c->err.z:0);o[n++]=b->q.x;o[n++]=b->q.y;o[n++]=b->q.z;o[n++]=b->q.w;o[n++]=c->hp[k];o[n++]=b->type;o[n++]=c->fire[k];o[n++]=c->core[k];}
  int at=n++;int q=0;for(int i=0;i<MAXU;i++){CUnit*u=&c->u[i];if(!u->on)continue;float t=(int)(c->tick-u->at)*DT;if(t>.5f)t=.5f;o[n++]=u->x+u->vx*t;o[n++]=u->z+u->vz*t;o[n++]=u->vx;o[n++]=u->vz;o[n++]=u->hp;o[n++]=u->meta;o[n++]=i;q++;}o[at]=q;return n;}
X float w_err(Client*c){return c->nErr?c->sumErr/c->nErr:0;}
