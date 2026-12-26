// ./server run MATCHES THREADS [SEC] [PORT]    one thread, one socket, its own matches: nothing shared but the map
// ./server load MATCHES THREADS SEC [PORT]     8 pretend players a match, real UDP
#define _GNU_SOURCE
#include "core.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>
#define BAT 64
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec/1e9;}
static double cpu(void){struct timespec t;clock_gettime(CLOCK_THREAD_CPUTIME_ID,&t);return t.tv_sec+t.tv_nsec/1e9;}
static void nap(double s){if(s>0){struct timespec t={(time_t)s,(long)((s-(time_t)s)*1e9)};nanosleep(&t,0);}}
static int M,T,port=9400;static double secs=1e9;
typedef struct{int id,n;double cpu,late,worst;long steps,over,in,out,bin,bout;}Th;
static int sock(int p){int s=socket(AF_INET,SOCK_DGRAM|SOCK_NONBLOCK,0),b=4<<20;setsockopt(s,SOL_SOCKET,SO_RCVBUF,&b,sizeof b);setsockopt(s,SOL_SOCKET,SO_SNDBUF,&b,sizeof b);struct sockaddr_in a={.sin_family=AF_INET,.sin_port=htons(p),.sin_addr.s_addr=htonl(p?INADDR_ANY:INADDR_LOOPBACK)};if(bind(s,(void*)&a,sizeof a))perror("bind"),exit(1);return s;}
typedef struct{struct mmsghdr h[BAT];struct iovec v[BAT];struct sockaddr_in a[BAT];u8 b[BAT][1300];int n;}Batch;
static void bat(Batch*b,int len){for(int i=0;i<BAT;i++){b->v[i]=(struct iovec){b->b[i],len};b->h[i].msg_hdr=(struct msghdr){.msg_name=&b->a[i],.msg_namelen=sizeof b->a[i],.msg_iov=&b->v[i],.msg_iovlen=1};}}
static void flush(int s,Batch*b){int o=0;while(o<b->n){int k=sendmmsg(s,b->h+o,b->n-o,0);if(k<=0)break;o+=k;}b->n=0;}
static void*serve(void*x){Th*t=x;int n=t->n,s=sock(port+t->id);Match*m=aligned_alloc(4096,(n*sizeof*m+4095)&~4095ul);Link*l=calloc(n*8,sizeof*l);struct sockaddr_in*who=calloc(n*8,sizeof*who);Batch*r=calloc(1,sizeof*r),*w=calloc(1,sizeof*w);
  // a running server has matches at every age
  for(int i=0;i<n;i++){if(i>7){m[i]=m[i%8];m[i].rs+=i*7919;continue;}m_init(m+i,t->id*1000+i+1);for(int j=0;j<60*60*i;j++)m_step(m+i);}
  double t0=now(),c0=cpu(),end=t0+secs;long*st=calloc(n,sizeof*st);
  while(now()<end){bat(r,1300);int k;while((k=recvmmsg(s,r->h,BAT,0,0))>0){for(int i=0;i<k;i++){int len=r->h[i].msg_len;u8*b=r->b[i];int q=b[0]|b[1]<<8,p=b[2];t->in++;t->bin+=len+28;if(len<15||q>=n||p>=NP)continue;Player*P=&m[q].p[p];if(!P->human){P->human=1;m[q].v[p].bot=0;P->last=0;memset(&l[q*8+p],0,sizeof(Link));}who[q*8+p]=r->a[i];l_read(m+q,l+q*8+p,p,b+3,len-3);}bat(r,1300);if(k<BAT)break;}
    double at=now(),next=at+1;bat(w,0);
    for(int i=0;i<n;i++){double due=t0+(st[i]+(double)i/n)/60;if(at>=due){double lt=at-due;t->late+=lt;if(lt>t->worst)t->worst=lt;if(lt>1/60.)t->over++;m_step(m+i);st[i]++;t->steps++;due+=1/60.;
        if((st[i]+i)%3==0)for(int p=0;p<NP;p++)if(who[i*8+p].sin_port){int j=w->n;int len=l_write(m+i,l+i*8+p,p,w->b[j],400-28);w->v[j].iov_len=len;w->a[j]=who[i*8+p];t->out++;t->bout+=len+28;if(++w->n==BAT)flush(s,w);}}
      if(due<next)next=due;}
    flush(s,w);nap(next-now());}
  t->cpu=(cpu()-c0)/(now()-t0);return 0;}
// a page that only confirms and presses keys
typedef struct{u16 out,in;u32 bits;u8 any;}LC;
static void*load(void*x){Th*t=x;int n=t->n*8,s=sock(0);LC*c=calloc(n,sizeof*c);Batch*r=calloc(1,sizeof*r),*w=calloc(1,sizeof*w);double t0=now(),end=t0+secs;long*st=calloc(n,sizeof*st);
  while(now()<end){int k;bat(r,1300);while((k=recvmmsg(s,r->h,BAT,0,0))>0){t->in+=k;for(int i=0;i<k;i++){t->bin+=r->h[i].msg_len;}
      bat(r,1300);if(k<BAT)break;}
    double at=now();bat(w,0);for(int i=0;i<n;i++){double due=t0+(st[i]+(double)i/n)/30;if(at<due)continue;st[i]++;LC*q=c+i;q->out++;u32 step=st[i]*2;u16 a=q->out*2/3;u8 b[40]={0};b[0]=i/8&255;b[1]=i/8>>8;b[2]=i%8;b[3]=q->out;b[4]=q->out>>8;b[5]=a;b[6]=a>>8;memset(b+7,255,4);b[11]=step;b[12]=step>>8;b[13]=step>>16;b[14]=8|6<<4;
      // 8 inputs, all alike: gas, some steering, fire
      u32 bitp=15*8;int key=K_F|((st[i]/20+i)%4==0?K_L:(st[i]/20+i)%5==0?K_R:0)|(st[i]%90<50?K_FIRE:0);u64 v=(u64)(key<<1)|(u64)((st[i]*40+i*999)&16383)<<8;for(int z=0;z<34;z++)if(v>>z&1)b[(bitp+z)>>3]|=1<<((bitp+z)&7);bitp+=34;for(int z=0;z<7;z++,bitp++)b[bitp>>3]|=1<<(bitp&7);
      int j=w->n;int len=(bitp+7)/8;memcpy(w->b[j],b,len);w->v[j].iov_len=len;w->a[j]=(struct sockaddr_in){.sin_family=AF_INET,.sin_port=htons(port+t->id),.sin_addr.s_addr=htonl(INADDR_LOOPBACK)};t->out++;if(++w->n==BAT)flush(s,w);}
    flush(s,w);nap(.0005);}return 0;}
int main(int ac,char**av){if(ac<4)return puts("run|load MATCHES THREADS [SEC] [PORT]"),1;int ld=av[1][0]=='l';M=atoi(av[2]);T=atoi(av[3]);if(ac>4)secs=atof(av[4]);if(ac>5)port=atoi(av[5]);FILE*f=fopen("map.bin","rb");fseek(f,0,2);long n=ftell(f);rewind(f);void*b=malloc(n);if(fread(b,1,n,f)!=(size_t)n)return 1;map_init(b,malloc(map_scratch()));
  Th*t=calloc(T,sizeof*t);pthread_t*h=calloc(T,sizeof*h);for(int i=0;i<T;i++){t[i].id=i;t[i].n=M/T;pthread_create(h+i,0,ld?load:serve,t+i);}for(int i=0;i<T;i++)pthread_join(h[i],0);
  for(int i=0;i<T;i++){Th*q=t+i;if(ld)printf("load %d: sent %ld, got %ld\n",i,q->out,q->in);else printf("thread %d: %d matches, %.0f%% of a core, late %.2f ms on average, worst %.1f, over a step %.3f%%, in %.0f and out %.0f packets a second, %.1f kbit/s to a player\n",i,q->n,q->cpu*100,q->late/q->steps*1e3,q->worst*1e3,100.*q->over/q->steps,q->in/secs,q->out/secs,q->bout*8/secs/1000/(q->n*8));}}
