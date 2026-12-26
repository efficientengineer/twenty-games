// ./server run MATCHES THREADS [SEC] [PORT] [LOSS %]    one thread, one socket, its own matches: nothing shared but the map
// ./server load MATCHES THREADS SEC [PORT]     8 pretend players a match, real UDP
#define _GNU_SOURCE
#include "core/game.h"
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
typedef struct{int id,n;double cpu,late,worst;long steps,over,in,out,bin,bout,bad,left;double err;long nerr;}Th;
static int sock(int p){int s=socket(AF_INET,SOCK_DGRAM|SOCK_NONBLOCK,0),b=4<<20;setsockopt(s,SOL_SOCKET,SO_RCVBUF,&b,sizeof b);setsockopt(s,SOL_SOCKET,SO_SNDBUF,&b,sizeof b);struct sockaddr_in a={.sin_family=AF_INET,.sin_port=htons(p),.sin_addr.s_addr=htonl(p?INADDR_ANY:INADDR_LOOPBACK)};if(bind(s,(void*)&a,sizeof a))perror("bind"),exit(1);return s;}
typedef struct{struct mmsghdr h[BAT];struct iovec v[BAT];struct sockaddr_in a[BAT];u8 b[BAT][1300];int n;}Batch;
static void bat(Batch*b,int len){for(int i=0;i<BAT;i++){b->v[i]=(struct iovec){b->b[i],len};b->h[i].msg_hdr=(struct msghdr){.msg_name=&b->a[i],.msg_namelen=sizeof b->a[i],.msg_iov=&b->v[i],.msg_iovlen=1};}}
static void flush(int s,Batch*b){int o=0;while(o<b->n){int k=sendmmsg(s,b->h+o,b->n-o,0);if(k<=0)break;o+=k;}b->n=0;}
// up: match 16, seat 8, conn 32, token 32, then the page's packet. Down: kind 8, conn 16, then 0: token 32, version 32. 1: a snapshot. 2: taken
// The token comes from the sender's address and a secret. Until a page sends it back nothing longer than its own packet goes there, and nobody sits down: a made-up address gets nothing out of us
#define UP 11
static u64 key[2];
#define ROT(x,b) ((x)<<(b)|(x)>>(64-(b)))
#define SIP a+=b;b=ROT(b,13);b^=a;a=ROT(a,32);c+=d;d=ROT(d,16);d^=c;a+=d;d=ROT(d,21);d^=a;c+=b;b=ROT(b,17);b^=c;c=ROT(c,32);
static u32 token(const struct sockaddr_in*w,u32 conn){u64 a=key[0]^0x736f6d6570736575ull,b=key[1]^0x646f72616e646f6dull,c=key[0]^0x6c7967656e657261ull,d=key[1]^0x7465646279746573ull,q[3]={(u64)w->sin_addr.s_addr<<32|conn,w->sin_port,16ull<<56};for(int i=0;i<3;i++){d^=q[i];SIP SIP a^=q[i];}c^=255;SIP SIP SIP SIP return(u32)(a^b^c^d);}
static u32 r4(const u8*b){return b[0]|b[1]<<8|b[2]<<16|(u32)b[3]<<24;}static void p4(u8*b,u32 v){for(int i=0;i<4;i++)b[i]=v>>i*8;}
typedef struct{struct sockaddr_in a;u32 conn;double heard;u8 on;}Seat;
static void*serve(void*x){Th*t=x;int n=t->n,s=sock(port+t->id);Match*m=aligned_alloc(4096,(n*sizeof*m+4095)&~4095ul);Link*l=calloc(n*8,sizeof*l);Seat*S=calloc(n*8,sizeof*S);Batch*r=calloc(1,sizeof*r),*w=calloc(1,sizeof*w);
  // a running server has matches at every age
  for(int i=0;i<n;i++){if(i>7){m[i]=m[i%8];m[i].rs+=i*7919;continue;}m_init(m+i,t->id*1000+i+1);for(int j=0;j<60*100*i;j++)m_step(m+i);}
  double t0=now(),c0=cpu(),end=t0+secs;long*st=calloc(n,sizeof*st);bat(w,0);
  while(now()<end){bat(r,1300);int k;double at=now();while((k=recvmmsg(s,r->h,BAT,0,0))>0){for(int i=0;i<k;i++){int len=r->h[i].msg_len;u8*b=r->b[i];int q=b[0]|b[1]<<8,p=b[2];u32 conn=r4(b+3);t->in++;t->bin+=len+28;if(len<UP+12||q>=n||p>=NP){t->bad++;continue;}Seat*z=S+q*8+p;
        int mine=z->on&&z->conn==conn&&z->a.sin_addr.s_addr==r->a[i].sin_addr.s_addr&&z->a.sin_port==r->a[i].sin_port;
        if(!mine){int say=-1;u32 k_=token(r->a+i,conn);if(r4(b+7)!=k_)say=0;else if(z->on&&z->conn!=conn&&at-z->heard<3)say=2;
          if(say>=0){int j=w->n;u8*o=w->b[j];o[0]=say;o[1]=conn;o[2]=conn>>8;p4(o+3,k_);p4(o+7,net_version());w->v[j].iov_len=say?3:11;w->a[j]=r->a[i];if(++w->n==BAT)flush(s,w);continue;}
          if(!z->on||z->conn!=conn){Player*P=m[q].p+p;P->human=1;P->bot=0;P->last=0;P->miss=0;memset(P->qs,0,sizeof P->qs);l_init(l+q*8+p);}z->a=r->a[i];z->conn=conn;z->on=1;} // the same page from a new address goes on where it was
        if(l_read(m+q,l+q*8+p,p,b+UP,len-UP))z->heard=at;else t->bad++;}bat(r,1300);if(k<BAT)break;}
    at=now();double next=at+1;
    for(int i=0;i<n;i++){double due=t0+(st[i]+(double)i/n)/60;if(at>=due){double lt=at-due;t->late+=lt;if(lt>t->worst)t->worst=lt;if(lt>1/60.)t->over++;m_step(m+i);st[i]++;t->steps++;due+=1/60.;
        if((st[i]+i)%3==0)for(int p=0;p<NP;p++){Seat*z=S+i*8+p;if(!z->on)continue;if(at-z->heard>5){z->on=0;m[i].p[p].human=0;m[i].p[p].bot=1;t->left++;continue;} // gone: a bot plays on
            int j=w->n;u8*o=w->b[j];o[0]=1;o[1]=z->conn;o[2]=z->conn>>8;int len=3+l_write(m+i,l+i*8+p,p,o+3,372-3);w->v[j].iov_len=len;w->a[j]=z->a;t->out++;t->bout+=len+28;if(++w->n==BAT)flush(s,w);}}
      if(due<next)next=due;}
    flush(s,w);nap(next-now());}
  t->cpu=(cpu()-c0)/(now()-t0);return 0;}
// pretend players over real UDP with some packets lost on purpose. The first 64 of a thread are whole pages that guess ahead, the rest only confirm and press keys
typedef struct{u16 out,in;u32 bits,tok,step,last;Client*c;}LC;static double lossy;
static In keys(int i,long s){In in={0};int ph=(s+i*37)/50;in.k=K_F|((ph*7+i)%5==0?K_L:(ph*3+i)%4==0?K_R:0)|(ph%9==0?K_JUMP:0)|(ph%6==0?K_BOOST:0)|((s/20+i)%3?K_FIRE:0);in.yaw=s*90+i*8000;if(s%97==i%97)in.act=A_PICK;return in;}
static void*loadTh(void*x){Th*t=x;int n=t->n*8,s=sock(0);LC*c=calloc(n,sizeof*c);Batch*r=calloc(1,sizeof*r),*w=calloc(1,sizeof*w);double t0=now(),end=t0+secs;long*st=calloc(n,sizeof*st);unsigned rs=t->id+1;for(int i=0;i<n&&i<64;i++){c[i].c=malloc(sizeof(Client));c_init(c[i].c,i%8);}
  while(now()<end){int k;bat(r,1300);while((k=recvmmsg(s,r->h,BAT,0,0))>0){for(int i=0;i<k;i++){int len=r->h[i].msg_len;u8*b=r->b[i];int id=(b[1]|b[2]<<8)-1;t->in++;t->bin+=len;if(id<0||id>=n||rand_r(&rs)<lossy*RAND_MAX)continue;LC*q=c+id;if(b[0]==0){q->tok=r4(b+3);if(r4(b+7)!=net_version())t->bad++;}else if(b[0]==1){if(q->c)c_read(q->c,b+3,len-3);else{u16 sq=b[3]|b[4]<<8;int d=(short)(sq-q->in);if(d>0){q->bits=d>31?0:q->bits<<d|1u<<(d-1);q->in=sq;}}}}
      bat(r,1300);if(k<BAT)break;}
    double at=now();bat(w,0);for(int i=0;i<n;i++){double due=t0+(st[i]+(double)i/n)/60;if(at<due)continue;st[i]++;LC*q=c+i;In in=keys(i,st[i]);if(q->c){if(q->c->depth<4||st[i]%8)c_step(q->c,in);}if(st[i]&1)continue;int j=w->n;u8*b=w->b[j];b[0]=i/8;b[1]=i/8>>8;b[2]=i%8;p4(b+3,i+1);p4(b+7,q->tok);int len;
      if(q->c)len=c_write(q->c,b+UP);else{static _Thread_local Client*g;if(!g)g=calloc(1,sizeof*g);g->out=q->out++;g->in=q->in;g->inBits=q->bits;g->step=st[i];g->last=st[i]>8?st[i]-8:0;for(int z=0;z<9;z++)g->h[(st[i]-z)&127]=keys(i,(st[i]-z)/16*16);len=c_write(g,b+UP);}
      if(rand_r(&rs)<lossy*RAND_MAX)continue;w->v[j].iov_len=len+UP;w->a[j]=(struct sockaddr_in){.sin_family=AF_INET,.sin_port=htons(port+t->id),.sin_addr.s_addr=htonl(INADDR_LOOPBACK)};t->out++;if(++w->n==BAT)flush(s,w);}
    flush(s,w);nap(.0005);}for(int i=0;i<n&&i<64;i++){t->err+=c[i].c->sumErr;t->nerr+=c[i].c->nErr;}return 0;}
int main(int ac,char**av){if(ac<4)return puts("run|load MATCHES THREADS [SEC] [PORT]"),1;int ld=av[1][0]=='l';M=atoi(av[2]);T=atoi(av[3]);if(ac>4)secs=atof(av[4]);if(ac>5)port=atoi(av[5]);if(ac>6)lossy=atof(av[6])/100;{FILE*u=fopen("/dev/urandom","rb");if(!u||fread(key,1,16,u)!=16)return 1;fclose(u);}FILE*f=fopen("map.bin","rb");fseek(f,0,2);long n=ftell(f);rewind(f);void*b=malloc(n);if(fread(b,1,n,f)!=(size_t)n)return 1;if(!map_init(b,n,malloc(map_scratch())))return puts("not a map"),1;
  Th*t=calloc(T,sizeof*t);pthread_t*h=calloc(T,sizeof*h);for(int i=0;i<T;i++){t[i].id=i;t[i].n=M/T;pthread_create(h+i,0,ld?loadTh:serve,t+i);}for(int i=0;i<T;i++)pthread_join(h[i],0);
  for(int i=0;i<T;i++){Th*q=t+i;if(ld)printf("load %d: sent %ld, got %ld, wrong version %ld, own guess off by %.3f m on average (%ld)\n",i,q->out,q->in,q->bad,q->err/(q->nerr?q->nerr:1),q->nerr);else printf("thread %d: %d matches, %.0f%% of a core, late %.2f ms on average, worst %.1f, over a step %.3f%%, in %.0f and out %.0f packets a second, %.1f kbit/s to a player, %ld bad, %ld left\n",i,q->n,q->cpu*100,q->late/q->steps*1e3,q->worst*1e3,100.*q->over/q->steps,q->in/secs,q->out/secs,q->bout*8/secs/1000/(q->n*8),q->bad,q->left);}}
