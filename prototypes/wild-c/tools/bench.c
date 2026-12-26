// bench players [seconds] [seed]: bot matches without a picture
#include "../core/sim.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec*1e-9;}
int main(int c,char**v){int np=c>1?atoi(v[1]):32,sec=c>2?atoi(v[2]):900,seed=c>3?atoi(v[3]):1;FILE*f=fopen("build/world.bin","rb");fseek(f,0,2);long n=ftell(f);rewind(f);void*b=aligned_alloc(16,(n+15)&~15);if(fread(b,1,n,f)!=n||!world_init(b,n)){puts("no world");return 1;}
  static Match m;m_init(&m,seed,np,c>4?6:1,c>5);int cnt[32]={0},pit=0,sky=0,own=0,s3=0,s6=0,tot=0;double pct=0,worst=0,sum=0;float thr=0;u32 e=0;int k=0;float maxv=0;for(;k<sec*60&&!m.phase;k++){double t=now();m_step(&m);t=now()-t;sum+=t;if(t>worst)worst=t;for(;e<m.nev;e++){Ev*E=m.ev+e%NEV;cnt[E->k]++;if(E->k==E_KO){if(E->v)sky++;else pit++;own+=E->a<0;pct+=m.b[E->b].pct;}if(E->k==E_HIT)thr+=E->v;}
    if(k%30==0)for(int i=0;i<np;i++)if(m.b[i].on){int q=0;for(int j=0;j<np;j++)q+=j!=i&&m.b[j].on&&dxz(m.b[i].p.x,m.b[i].p.z,m.b[j].p.x,m.b[j].p.z)<45;s3+=q>2;s6+=q>5;tot++;}
    for(int i=0;i<np;i++){Ball*b=m.b+i;if(b->p.x!=b->p.x||fab(b->p.x)>HALF+.01f||b->v.x!=b->v.x){printf("bad %d at %d\n",i,k);return 1;}if(b->on&&len(b->v)>maxv)maxv=len(b->v);}}
  u32 h=2166136261u;for(u32 i=0;i<sizeof m;i++)h=(h^((u8*)&m)[i])*16777619u;
  if(m.grow){int n[4]={0},ev[3]={0};double ms[4]={0};float top=0;for(int i=0;i<np;i++){Ball*b=m.b+i;n[b->st]++;ms[b->st]+=b->mass;if(b->mass>top)top=b->mass;}printf("sizes %d %d %d %d, mean mass %.0f %.0f %.0f %.0f, top %.0f, you %.0f, grew %d broke %d ate %d\n",n[0],n[1],n[2],n[3],ms[0]/(n[0]+.01),ms[1]/(n[1]+.01),ms[2]/(n[2]+.01),ms[3]/(n[3]+.01),top,m.b[0].mass,cnt[E_GROW],cnt[E_BREAK],cnt[E_EAT]);}
  printf("%d players, %.0f s, winner %d, %.4f ms a step, worst %.3f | pit %d sky %d, alone %d, %% at the end %.0f | hits %d mean throw %.0f, crunch %d, slam %d, punch %d, hook %d snap %d yank %d, clang %d tree %d jump %d | 3+ near %.0f%% 6+ %.0f%% | fastest %.0f | match %zu bytes, %08x\n",np,m.t,m.win,sum/k*1e3,worst*1e3,pit,sky,own,pct/(pit+sky+.01),cnt[E_HIT],thr/(cnt[E_HIT]+.01),cnt[E_CRUNCH],cnt[E_SLAM],cnt[E_PUNCH],cnt[E_HOOK],cnt[E_SNAP],cnt[E_YANK],cnt[E_CLANG],cnt[E_TREE],cnt[E_JUMP],100.*s3/tot,100.*s6/tot,maxv,sizeof m,h);return 0;}
