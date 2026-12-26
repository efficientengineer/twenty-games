#include "core/game.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
void m_start(Match*m,u32 seed,int n,int ty);void m_pit(int,float,float,float);void m_tick(Match*m);typedef struct{float k,a,b,v,x,y,z,n;}Xev;
static double now(){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec*1e3+t.tv_nsec/1e6;}
void w_stat(int*o);
int al_(void),win_(void);int main(int ac,char**av){setvbuf(stdout,0,_IOLBF,0);int n=atoi(av[1]);static u32 f[1<<20];FILE*q=fopen("build/map.bin","rb");u32 L=fread(f,1,sizeof f,q);if(!map_init(f,L,malloc(map_scratch())))return puts("no map"),1;q=fopen("build/pits.txt","r");float x,z,r;for(int i=0;fscanf(q,"%f %f %f",&x,&z,&r)==3;i++)m_pit(i,x,z,r);Match*m=malloc(sizeof*m);for(int s=1;s<=(ac>2?atoi(av[2]):3);s++){m_start(m,s,n,1);double a=now(),w=0;int st=0;int al[8]={0};while(!m->phase&&m->t<400){double b=now();m_tick(m);b=now()-b;if(b>w)w=b;st++;if(st%1800==0&&st/1800<8)al[st/1800]=al_();}printf("%d players seed %d: over at %.0f s, winner %d, left at 30/60/90/120 s %d %d %d %d, %.3f ms a step, worst %.2f\n",n,s,m->t,win_(),al[1],al[2],al[3],al[4],(now()-a)/st,w);int o[8];w_stat(o);printf("   out: pit %d side %d sky %d, credited %d, mean damage %d, hits %d, mean launch %d, alone before the crumbling %d\n",o[0],o[1],o[2],o[3],o[4]/(o[0]+o[1]+o[2]),o[5],o[6]/(o[5]+1),o[7]);}}
