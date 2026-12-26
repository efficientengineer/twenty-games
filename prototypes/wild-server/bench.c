// ./bench match            one match alone, minute by minute
// ./bench full N SEC       N matches with 8 connected players each on one core, late in the game, in turns: caches as cold as on a full machine
// ./bench net LOSS MS      one match, 8 players over a bad line: how far off is what they see
#include "core.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec*1e3+t.tv_nsec/1e6;}
static int cmp(const void*a,const void*b){double x=*(double*)a-*(double*)b;return x<0?-1:x>0;}
static float w(float d){return d-SIZE*floorf(d/SIZE+.5f);}
int main(int ac,char**av){FILE*f=fopen("map.bin","rb");fseek(f,0,2);long n=ftell(f);rewind(f);void*b=malloc(n);if(fread(b,1,n,f)){}double t0=now();map_init(b,malloc(map_scratch()));printf("map %.1f ms, match %zu KB, 8 connections %zu KB\n",now()-t0,sizeof(Match)/1024,sizeof(Link)*8/1024);
  const char*k=ac>1?av[1]:"match";
  if(!strcmp(k,"match")){Match*m=malloc(sizeof*m);t0=now();m_init(m,77);printf("start %.2f ms\n",now()-t0);static double T[3600];for(int mi=0;mi<14;mi++){double s=0;for(int i=0;i<3600;i++){double t=now();m_step(m);s+=T[i]=now()-t;}qsort(T,3600,8,cmp);int ki=0,lv=0,al=0;float v=0;for(int p=0;p<8;p++){ki+=m->p[p].kills;lv+=m->p[p].lvl;al+=m->c[p].alive;v+=hypotf(m->v[p].b.v.x,m->v[p].b.v.z)/8;}
      printf("min %2d  %.4f ms a step  p95 %.3f  max %.2f  units %d  bases %d  kills %d  level %.1f  speed %.1f\n",mi+1,s/3600,T[3420],T[3599],m->nu,al,ki,lv/8.,v);}}
  if(!strcmp(k,"hash")){Match*m=malloc(sizeof*m);m_init(m,9);for(int i=0;i<3600*3;i++)m_step(m);u32 h=2166136261u;for(u32 i=0;i<sizeof*m;i++)h=(h^((u8*)m)[i])*16777619u;printf("hash %08x\n",h);}
  if(!strcmp(k,"full")){int N=atoi(av[2]);double sec=atof(av[3]);Match*m=malloc(N*sizeof*m);Link*l=calloc(N*8,sizeof*l);Client*c=malloc(8*sizeof*c);for(int i=0;i<N;i++)m_init(m+i,i+1);for(int i=0;i<N;i++)for(int j=0;j<3600*(6+i%6);j++)m_step(m+i);printf("%d matches at minute 6 to 11\n",N);u8 buf[1500];long st=0;double sim=0,net=0,by=0;double end=now()+sec*1e3;for(int tick=0;now()<end;tick++)for(int i=0;i<N;i++){double a=now();m_step(m+i);double d=now();sim+=d-a;st++;if((tick+i)%3==0){for(int p=0;p<8;p++){Link*L=l+i*8+p;by+=l_write(m+i,L,p,buf,340);
          // everything arrives, one round trip later
          u8 r[16];u16 q=L->out;memset(r,0,16);r[0]=q&255;r[1]=q>>8;u16 A=q-2;r[2]=A&255;r[3]=A>>8;memset(r+4,255,4);l_read(m+i,L,p,r,12);}net+=now()-d;}}
    printf("rules %.4f ms a step, packets %.4f, together %.4f -> %.0f matches a core at 60 a second\n",sim/st,net/st,(sim+net)/st,1000/60./((sim+net)/st));printf("%.0f bytes a packet, %.1f kbit/s to a player with 28 of header\n",by/(st/3.*8),(by/(st/3.*8)+28)*20*8/1000);}
  if(!strcmp(k,"net")){float loss=atof(av[2])/100;int d=atof(av[3])/1000*30+1;Match*m=malloc(sizeof*m);m_init(m,5);for(int i=0;i<3600*5;i++)m_step(m);Link*l=calloc(8,sizeof*l);Client*c=malloc(8*sizeof*c);for(int p=0;p<8;p++){c_init(c+p,p);m->p[p].human=1;m->v[p].bot=0;}
    typedef struct{int at,len;u8 b[1200];}Pk;Pk*dn=calloc(8*256,sizeof*dn),*up=calloc(8*256,sizeof*up);int nd[8]={0},nu[8]={0};double e[3][3]={{0}};long cnt[3]={0};double ve=0,vm=0;long vc=0;long eh[5]={0};long miss=0,ghost=0,all=0;Match*bm=malloc(sizeof*bm);
    int T=60*90;for(int s=1;s<=T;s++){
      for(int p=0;p<8;p++){ // the player: a bot's hands on a page that only knows what it was sent
        Client*C=c+p;In in={0};int sl=C->depth>3&&s%8==0;for(int t=0;t<256;t++)if(dn[p*256+t].at==s){{double o=C->sumErr;long q=C->nErr;c_read(C,dn[p*256+t].b,dn[p*256+t].len);if(C->nErr>q){double x=C->sumErr-o;eh[x<.01?0:x<.05?1:x<.25?2:x<1?3:4]++;if(x>5&&getenv("V"))printf("step %d seat %d off %.1f hp %.0f dead %.1f\n",s,p,x,C->hp[p],m->v[p].dead);}}}
        if(C->hp[p]>0){double er=C->sumErr;(void)er;int ph=(s+p*37)/50;in.k=K_F|((ph*7+p)%5==0?K_L:(ph*3+p)%4==0?K_R:0)|(ph%9==0?K_JUMP:0)|(ph%6==0?K_BOOST:0)|((s/20+p)%3?K_FIRE:0);in.yaw=s*90+p*8000;}
        if(!sl)c_step(C,in);if(s%2==0){Pk*q=&up[p*256+nu[p]++%256];q->len=c_write(C,q->b);q->at=rand()<loss*(float)RAND_MAX?-1:s+d+rand()%3;}
        for(int t=0;t<256;t++)if(up[p*256+t].at==s)l_read(m,l+p,p,up[p*256+t].b,up[p*256+t].len);}
      m_step(m);if(s%3==0)for(int p=0;p<8;p++){Pk*q=&dn[p*256+nd[p]++%256];q->len=l_write(m,l+p,p,q->b,340);q->at=rand()<loss*(float)RAND_MAX?-1:s+d+rand()%3;}
      if(s>600&&s%5==0)for(int p=0;p<8;p++){Client*C=c+p;V3 me=m->v[p].b.p;for(int i=0;i<MAXU;i++){Unit*u=&m->u[i];CUnit*q=&C->u[i];if(!u->used){ghost+=q->on>0;continue;}float D=hypotf(w(u->x-me.x),w(u->z-me.z));int z=D<100?0:D<250?1:2;all++;if(!q->on||(q->meta&7)!=u->type){miss++;continue;}
          // against the truth of the moment the page is drawing
          float td=(int)(m->n-C->tick)*DT,x=u->x+u->vx*(m->n-u->sln)*DT-u->vx*td,y=u->z+u->vz*(m->n-u->sln)*DT-u->vz*td,a=(int)(C->tick-q->at)*DT;if(a>.5f)a=.5f;float r=hypotf(w(q->x+q->vx*a-x),w(q->z+q->vz*a-y));e[z][0]+=r;if(r>e[z][1])e[z][1]=r;e[z][2]+=r>1.5f;cnt[z]++;}}}
    const char*nm[3]={"under 100 m","100-250 m","further"};for(int z=0;z<3;z++)printf("units %-12s off by %.2f m on average, over 1.5 m %.1f%%\n",nm[z],e[z][0]/cnt[z],100*e[z][2]/cnt[z]);printf("unknown to a page %.2f%%, already gone %.2f%%\n",100.*miss/all,100.*ghost/all);
    for(int p=0;p<8;p++){ve+=c[p].sumErr;vc+=c[p].nErr;if(c[p].maxErr>vm)vm=c[p].maxErr;}printf("own vehicle: guess off by %.3f m on average, worst %.1f (%ld corrections)\n",ve/vc,vm,vc);printf("  under 1 cm %.1f%%, 5 cm %.1f%%, 25 cm %.1f%%, 1 m %.1f%%, more %.1f%%\n",100.*eh[0]/vc,100.*eh[1]/vc,100.*eh[2]/vc,100.*eh[3]/vc,100.*eh[4]/vc);double by=0,ub=0,ls=0,ev=0;for(int p=0;p<8;p++){by+=l[p].bytes/8.;ub+=l[p].nunit/8.;ls+=l[p].lost/8.;ev+=c[p].nEv/8.;}printf("%.1f kbit/s to a player, %.1f units a packet, %.0f of %d packets lost, events %u of %.0f\n",(by/l[0].sent+28)*20*8/1000,ub/l[0].sent,ls,l[0].sent,m->nev,ev);}
}
