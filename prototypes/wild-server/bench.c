#include "core/game.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include <stddef.h>
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec*1e3+t.tv_nsec/1e6;}
static int cmp(const void*a,const void*b){double x=*(double*)a-*(double*)b;return x<0?-1:x>0;}
int main(int ac,char**av){FILE*f=fopen("map.bin","rb");fseek(f,0,2);long n=ftell(f);rewind(f);void*b=malloc(n);if(fread(b,1,n,f)){}if(!map_init(b,n,malloc(map_scratch())))return puts("not a map"),1;const char*k=ac>1?av[1]:"match";int seed=ac>2?atoi(av[2]):77;
  if(!strcmp(k,"match")){Match*m=malloc(sizeof*m);printf("match %zu KB\n",sizeof(Match)/1024);m_init(m,seed);static double T[3600];for(int mi=0;mi<30&&!m->phase;mi++){double s=0;long bad=0;for(int i=0;i<3600;i++){double t=now();m_step(m);s+=T[i]=now()-t;for(int j=0;j<NV;j++)if(m->v[j].ob.on&&!(fabsf(m->v[j].p.x)<=541&&m->v[j].hp==m->v[j].hp))bad++;}qsort(T,3600,8,cmp);int ki=0,lv=0,al=0,dr=0,de=0;float v=0;for(int p=0;p<8;p++){ki+=m->p[p].kills;de+=m->p[p].deaths;lv+=m->p[p].lvl;al+=alive(m,p);Veh*q=m->p[p].veh>=0?m->v+m->p[p].veh:0;if(q)dr++,v+=hypotf(q->v.x,q->v.z);}
      printf("min %2d  %.4f ms p95 %.3f max %.2f  units %d bases %d kills %d deaths %d level %.1f driving %d speed %.1f bad %ld\n",mi+1,s/3600,T[3420],T[3599],m->nu,al,ki,de,lv/8.,dr,v/(dr?dr:1),bad);fflush(stdout);}
    for(int p=0;p<8;p++){Player*q=m->p+p;printf("%d lv %d k %d d %d hp %.0f core %.0f:",p,q->lvl,q->kills,q->deaths,q->hp,m->w.c[p].hp);for(int c=1;c<C_N;c++)if(q->ca[c])printf(" %s%d",CD[c].id,q->ca[c]);puts("");}}
  if(!strcmp(k,"hash")){Match*m=malloc(sizeof*m);m_init(m,9);for(int i=0;i<3600*3;i++)m_step(m);u32 h=2166136261u;for(u32 i=0;i<sizeof*m;i++)h=(h^((u8*)m)[i])*16777619u;printf("hash %08x\n",h);}
  if(!strcmp(k,"full")){int N=atoi(av[2]);double sec=atof(av[3]);int mi=ac>4?atoi(av[4]):6;Match*m=malloc(N*sizeof*m);Link*l=calloc(N*8,sizeof*l);for(int i=0;i<N;i++)m_init(m+i,i+1);for(int i=0;i<N;i++)for(int j=0;j<3600*(mi+i%4);j++)m_step(m+i);u8 buf[1500];long st=0;double sim=0,net=0,by=0;double end=now()+sec*1e3;for(int i=0;i<N*8;i++)l_init(l+i);for(int tick=0;now()<end;tick++)for(int i=0;i<N;i++){double a=now();m_step(m+i);double d=now();sim+=d-a;st++;if((tick+i)%3==0){for(int p=0;p<8;p++){Link*L=l+i*8+p;by+=l_write(m+i,L,p,buf,372);
          u8 r[16];u16 q=L->out;memset(r,0,16);r[0]=q&255;r[1]=q>>8;u16 A=q-2;r[2]=A&255;r[3]=A>>8;memset(r+4,255,4);l_read(m+i,L,p,r,12);}net+=now()-d;}}
    printf("%d matches from minute %d: rules %.4f ms a step, packets %.4f, together %.4f -> %.0f matches a core\n",N,mi,sim/st,net/st,(sim+net)/st,1000/60./((sim+net)/st));
#ifdef STAT
extern long tm_st[16];static const char*TN[]={"","grid","inputs+bots","war","darts","vehicles","foot","pairs","p_step","move","rides","guns","turrets","units"};double tt=0;for(int i=1;i<14;i++)tt+=tm_st[i];for(int i=1;i<14;i++)printf("%s %.1f%%  ",TN[i],100*tm_st[i]/tt);puts("");
#endif
printf("%.0f bytes a packet, %.1f kbit/s to a player with 28 of header\n",by/(st/3.*8),(by/(st/3.*8)+28)*20*8/1000);}
  if(!strcmp(k,"net")){float loss=atof(av[2])/100;int d=atof(av[3])/1000*30+1,mi=ac>4?atoi(av[4]):5,secs=ac>5?atoi(av[5]):60;Match*m=malloc(sizeof*m);m_init(m,getenv("SEED")?atoi(getenv("SEED")):5);for(int i=0;i<3600*mi;i++)m_step(m);Link*l=calloc(8,sizeof*l);Client*c=calloc(8,sizeof*c);for(int p=0;p<8;p++){c_init(c+p,p);l_init(l+p);m->p[p].human=1;}
    typedef struct{int at,len;u8 b[1500];}Pk;Pk*dn=calloc(8*64,sizeof*dn),*up=calloc(8*64,sizeof*up);int nd[8]={0},nu[8]={0};double e[3][3]={{0}},ve[3]={0},hb=0;long cnt[3]={0},vn=0,vbad=0;long eh[6]={0},miss=0,ghost=0,all=0,ob=0,obad=0;static long wc[OWN];
    int T=60*secs;double tc=0;for(int s=1;s<=T;s++){
      for(int p=0;p<8;p++){Client*C=c+p;for(int t=0;t<64;t++){Pk*q=dn+p*64+t;if(q->at==s){double o=C->sumErr;long n=C->nErr;double t0=now();c_read(C,q->b,q->len);tc+=now()-t0;hb+=q->len;if(C->nErr>n){double x=C->sumErr-o;int z=x<.01?0:x<.05?1:x<.25?2:x<1?3:x<5?4:5;eh[z]++;if(z>=3&&getenv("V")){Veh*v=m->p[p].veh>=0?m->v+m->p[p].veh:0;printf("step %d seat %d off %.2f veh %d type %d hp %.0f fl %d ic %d pw %d rope %d g%d k %x\n",s,p,x,m->p[p].veh,v?v->type:-1,v?v->hp:0,v?v->fl:0,v?v->mv.ic:0,v?v->mv.pw:0,m->mv.r[p].ob.on,v?v->ground:0,m->p[p].in.k);}}}}
        In in={0};if(alive(m,p)&&!m->phase){in=bot(m,p);botPick(m,p);}int sl=C->depth>3&&s%8==0;if(!sl)c_step(C,in);if(s%2==0){Pk*q=&up[p*64+nu[p]++%64];q->len=c_write(C,q->b);q->at=rand()<loss*(float)RAND_MAX?-1:s+d+rand()%3;}
        for(int t=0;t<64;t++)if(up[p*64+t].at==s)l_read(m,l+p,p,up[p*64+t].b,up[p*64+t].len);}
      m_step(m);if(s%3==0)for(int p=0;p<8;p++){Pk*q=&dn[p*64+nd[p]++%64];q->len=l_write(m,l+p,p,q->b,372);for(int i=0;i<OWN;i++)wc[i]+=l[p].chg[i]==l[p].out;q->at=rand()<loss*(float)RAND_MAX?-1:s+d+rand()%3;}
      if(s>600&&s%5==0)for(int p=0;p<8;p++){Client*C=c+p;V3 me=m->p[p].p;float td=(int)(m->n-C->world)*DT;for(int i=0;i<m->nu;i++){Unit*u=&m->u[i],*q=&C->m.u[i];if(!u->used){ghost+=q->used>0;continue;}float D=hypotf(wr(u->x-me.x),wr(u->z-me.z));int z=D<100?0:D<250?1:2;all++;if(!q->used||q->type!=u->type||q->gen!=u->gen){miss++;continue;}
          Match*M=&C->m;u32 sn=M->n;M->n=C->world;float x=ux(m,u)-u->vx*td,y=uz(m,u)-u->vz*td,r=hypotf(wr(ux(M,q)-x),wr(uz(M,q)-y));M->n=sn;e[z][0]+=r;if(r>e[z][1])e[z][1]=r;e[z][2]+=r>1.5f;cnt[z]++;}
        for(int i=0;i<NV;i++){Veh*v=m->v+i,*q=C->m.v+i;if(!v->ob.on||m->p[p].veh==i)continue;V3 w=sub(v->p,mul(v->v,td));float D=len(wv(v->p,me));if(D>160)continue;vn++;if(!q->ob.on||q->type!=v->type){vbad++;continue;}float r=len(wv(q->p,w));ve[0]+=r;if(r>ve[1])ve[1]=r;ve[2]+=r>1.5f;}}}
    const char*nm[3]={"under 100 m","100-250 m","further"};for(int z=0;z<3;z++)printf("units %-12s off by %.2f m on average, over 1.5 m %.1f%%\n",nm[z],e[z][0]/cnt[z],100*e[z][2]/cnt[z]);printf("unknown to a page %.2f%%, already gone %.2f%%\n",100.*miss/all,100.*ghost/all);printf("rivals' vehicles under 160 m: off by %.2f m, worst %.1f, over 1.5 m %.1f%%, unknown %.2f%%\n",ve[0]/vn,ve[1],100*ve[2]/vn,100.*vbad/vn);
    double sE=0,nE=0,mE=0;for(int p=0;p<8;p++){sE+=c[p].sumErr;nE+=c[p].nErr;if(c[p].maxErr>mE)mE=c[p].maxErr;}printf("own: guess off by %.3f m on average, worst %.1f (%.0f)  <1cm %.1f%% <5cm %.1f%% <25cm %.1f%% <1m %.1f%% <5m %.1f%% more %.1f%%\n",sE/nE,mE,nE,100*eh[0]/nE,100*eh[1]/nE,100*eh[2]/nE,100*eh[3]/nE,100*eh[4]/nE,100*eh[5]/nE);
    double by=0,ub=0,ls=0,ev=0,sn=0,fu=0;for(int p=0;p<8;p++){by+=l[p].bytes;ub+=l[p].nunit;ls+=l[p].lost;ev+=c[p].nEv;sn+=l[p].sent;fu+=l[p].full;}printf("%.1f kbit/s to a player, %.0f bytes, %.1f units a packet, %.1f%% lost, %.0f%% full, events %.0f of %u; a packet costs the page %.3f ms\n",(by/sn+28)*20*8/1000,by/sn,ub/sn,100*ls/sn,100*fu/sn,ev/8,m->nev,tc/sn);
    // what fills the packets: words of the own block that change most
    if(getenv("W")){
#ifdef STAT
extern long net_st[32];static const char*N[]={"head+body","own words","events","units","vehicles","players","core","live","train","crate","tele","barrel","strike","mine","turret","portal","rope","ice","shot","disc","bomb","missile","fire"};printf("bytes a packet:");for(int i=0;i<23;i++)printf(" %s %.1f",N[i],net_st[i]/8./sn);puts("");printf("ranges: P %zu..%zu, %zu..%zu, %zu..%zu, %zu..\n",offsetof(Player,alive)/4,offsetof(Player,p)/4,offsetof(Player,hp)/4,offsetof(Player,in)/4,offsetof(Player,xp)/4,offsetof(Player,mp.pp)/4,offsetof(Player,mp.poN)/4);
#endif
double tot=0;for(int i=0;i<OWN;i++)tot+=wc[i];printf("words a packet %.1f:",tot/sn);for(int i=0;i<OWN;i++)if(wc[i]>sn*.08)printf(" %d:%.2f",i,wc[i]/sn);puts("");}}}
