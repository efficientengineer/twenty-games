// how the drop goes: node-less, from wild-c: clang -O2 -ffp-contract=off -w core/sim.c core/bots.c core/drop.c core/prey.c tools/drop.c -lm -o build/drop
#include "../core/sim.h"
#include <stdio.h>
#include <stdlib.h>
int main(int c,char**v){int np=c>1?atoi(v[1]):2048,sec=c>2?atoi(v[2]):180;FILE*f=fopen("build/world.bin","rb");fseek(f,0,2);long n=ftell(f);rewind(f);void*b=aligned_alloc(16,(n+15)&~15);fread(b,1,n,f);world_init(b,n);printf("ponds %d:",W_.npond);for(int i=0;i<W_.npond;i++)printf(" %.0f,%.0f",W_.pond[i].x,W_.pond[i].z);puts("");
  static Match m;m_init(&m,1,np,6,1);static float in[NP],from[NP];float stay=0,died=0;int outs=0,die=0,ne=0,cnt[8]={0};for(int k=0;k<sec*60;k++){m_step(&m);for(;ne<m.d.ne;ne++){DEv*e=m.d.e+ne%64;cnt[e->k]++;if(e->k==DE_OUT&&m.t-in[e->b]<sec){stay+=m.t-in[e->b];outs++;}}
    for(int i=0;i<np;i++){int ce=m.b[i].cell;if(ce&&!from[i]){from[i]=1;in[i]=m.t;}if(!ce)from[i]=0;}
    if(k%(sec*10)==0){int t[4]={0};float top=0;for(int q=0;q<NC;q++)if(m.d.c[q].on){float M=m.d.c[q].m;t[M>1.5f+(M>4)*0]++;if(M>4)t[2]++;if(M>8)t[3]++;if(M>top)top=M;}int st[4]={0},on=0;for(int i=0;i<np;i++)if(m.b[i].on)st[m.b[i].st]++,on++;printf("t %.0f in water %d (new %d, >1.5 %d, >4 %d, >8 %d) land %d: %d %d %d %d\n",m.t,m.d.n,t[0],t[1],t[2],t[3],on,st[0],st[1],st[2],st[3]);}}
  printf("eat %d bite %d die %d lunge %d tongue %d out %d, mean %.0f s in the water\n",cnt[1],cnt[2],cnt[3],cnt[4],cnt[5],cnt[6],stay/(outs+.01));}
