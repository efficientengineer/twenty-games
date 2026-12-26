#define GEN
#include "game.h"
Map map;
u32 map_scratch(void){return(SGN*SGN+1+16384+36*36+1+2048)*2;}
// 0: not our map, or not all of it
int map_init(const void*f,u32 len,void*scr){const i32*h=f;const u8*b=f;static const u8 SZ[19]={4,1,12,28,36,104,28,20,12,8,24,8,4,16,12,12,28,24,20};if(len<160||h[0]!=843923799||h[1]!=19)return 0;h+=2;for(int i=0;i<19;i++)if(h[i*2]<0||h[i*2]>1<<20||(u32)h[i*2+1]+(u32)h[i*2]*SZ[i]!=(i<18?(u32)h[i*2+3]:len))return 0;
#define SEC(i) (void*)(b+h[(i)*2+1])
  map.H=SEC(0);map.sf=SEC(1);map.core=SEC(2);map.prop=SEC(3);map.st=SEC(4);map.sup=SEC(5);map.tun=SEC(6);map.site=SEC(7);map.link=SEC(8);map.node=SEC(9);map.edge=SEC(10);map.pt=SEC(11);map.misc=SEC(12);map.rail=SEC(13);map.pack=SEC(14);map.boom=SEC(15);map.spike=SEC(16);map.gate=SEC(17);map.lot=SEC(18);
  int*n=&map.nprop,o[]={3,4,5,6,7,8,9,10,11,13,14,15,16,17,18};for(int i=0;i<15;i++)n[i]=h[o[i]*2];cpy(&map.raillen,map.misc,32);
  // still things by 7.5 m squares, each in every square it can touch: counted first, then filled in
  map.sg=scr;map.sn=map.sg+SGN*SGN+1;zero(scr,map_scratch());for(int pass=0;pass<2;pass++){for(int i=0;i<map.nst;i++){const Stat*c=map.st+i;float R=(c->k==1?sq(c->a*c->a+c->b*c->b):c->a)+2;int x0=ifl((c->x-R+HALF)/7.5f),x1=ifl((c->x+R+HALF)/7.5f),z0=ifl((c->z-R+HALF)/7.5f),z1=ifl((c->z+R+HALF)/7.5f);for(int x=x0;x<=x1;x++)for(int z=z0;z<=z1;z++){int k=(x+SGN)%SGN*SGN+(z+SGN)%SGN;if(pass)map.sn[--map.sg[k]]=i;else map.sg[k]++;}}
    if(!pass){int s=0;for(int i=0;i<=SGN*SGN;i++){s+=map.sg[i];map.sg[i]=s;}}}
  map.pg=map.sn+16384;map.pn=map.pg+36*36+1;for(int pass=0;pass<2;pass++){for(int i=0;i<map.nprop;i++){int k=ifl((wr(map.prop[i].x)+HALF)/30)*36+ifl((wr(map.prop[i].z)+HALF)/30);if(pass)map.pn[--map.pg[k]]=i;else map.pg[k]++;}if(!pass){int s=0;for(int i=0;i<=36*36;i++){s+=map.pg[i];map.pg[i]=s;}}}crInit();
  for(int i=0;i<36*36;i++){map.supg[i]=0;for(int k=0;k<map.nsup;k++){const Super*s=map.sup+k;float X=wr((i/36+.5f)*30-HALF-s->x),Z=wr((i%36+.5f)*30-HALF-s->z),r=sq(s->l*s->l+s->w*s->w)+22;map.supg[i]|=X*X+Z*Z<r*r;}}return 1;}
SF_(float) crom(float a,float b,float c,float d,float t){return b+.5f*t*(c-a+t*(2*a-5*b+4*c-d+t*(3*(b-c)+d-a)));}
SF_(float) crd(float a,float b,float c,float d,float t){return .5f*(c-a+t*(2*(2*a-5*b+4*c-d)+t*3*(3*(b-c)+d-a)));}
typedef float f4 __attribute__((vector_size(16)));
#define CROM(a,b,c,d,t) (b+.5f*t*(c-a+t*(2*a-5*b+4*c-d+t*(3*(b-c)+d-a))))
#define CRD(a,b,c,d,t) (.5f*(c-a+t*(2*(2*a-5*b+4*c-d)+t*3*(3*(b-c)+d-a))))
float ground(float x,float z,V3*n){if(surf(x,z)==SF_VOID){if(n)*n=V(0,1,0);return VOIDY;}float fx=(x+HALF)/2.5f,fz=(z+HALF)/2.5f;int i=ifl(fx),j=ifl(fz);float u=fx-i,v=fz-j;f4 a,b,c,e;i=in_(i);j=in_(j);
  if(i&&j&&i<NW-2&&j<NW-2){const float*H=map.H+(j-1)*NW+i-1;f4 q[4];for(int k=0;k<4;k++)__builtin_memcpy(q+k,H+k*NW,16);f4 s=__builtin_shufflevector(q[0],q[1],0,4,1,5),t=__builtin_shufflevector(q[2],q[3],0,4,1,5),y=__builtin_shufflevector(q[0],q[1],2,6,3,7),w=__builtin_shufflevector(q[2],q[3],2,6,3,7);a=__builtin_shufflevector(s,t,0,1,4,5);b=__builtin_shufflevector(s,t,2,3,6,7);c=__builtin_shufflevector(y,w,0,1,4,5);e=__builtin_shufflevector(y,w,2,3,6,7);}
  else for(int k=0;k<4;k++){int J=j-1+k;a[k]=hat(i-1,J);b[k]=hat(i,J);c[k]=hat(i+1,J);e[k]=hat(i+2,J);}
  f4 r=CROM(a,b,c,e,u);if(n){f4 d=CRD(a,b,c,e,u);*n=norm(V(-crom(d[0],d[1],d[2],d[3],v)/2.5f,1,-crd(r[0],r[1],r[2],r[3],v)/2.5f));}return crom(r[0],r[1],r[2],r[3],v);}
SF_(int) gone(const Match*m,const Stat*s){int p=(int)s->prop;return p>=0&&m->gone[p>>5]>>(p&31)&1;}
// how far along a line of slope v from p until it is inside -h..h. 0: never
SF_(int) slab(float p,float v,float h,float*t0,float*t1,int*ax,int id){if(fab(v)<1e-9f)return fab(p)<=h;float a=(-h-p)/v,b=(h-p)/v;if(a>b){float c=a;a=b;b=c;}if(a>*t0){*t0=a;*ax=id;}if(b<*t1)*t1=b;return*t0<=*t1;}
static float stRay(const Stat*e,V3 o,V3 d,float max,V3*n){float X=wr(o.x-e->x),Y=o.y-e->y,Z=wr(o.z-e->z),t0=0,t1=max;int ax=0;
  if(e->k==1){float c=mcos(e->yaw),s=msin(e->yaw),dx=d.x*c-d.z*s,dz=d.x*s+d.z*c;if(!slab(Y-e->h/2,d.y,e->h/2,&t0,&t1,&ax,2)||!slab(X*c-Z*s,dx,e->a,&t0,&t1,&ax,1)||!slab(X*s+Z*c,dz,e->b,&t0,&t1,&ax,3)||t0>=max)return max;
    if(n){float u=ax==1?-sgn(dx):0,w=ax==3?-sgn(dz):0;*n=ax==2?V(0,-sgn(d.y),0):V(u*c+w*s,0,-u*s+w*c);}return t0;}
  int y=e->k==2;if(!y&&!slab(Y-e->h/2,d.y,e->h/2,&t0,&t1,&ax,2))return max;float A=d.x*d.x+d.z*d.z+y*d.y*d.y,Q=X*d.x+Z*d.z+y*Y*d.y,C=X*X+Z*Z+y*Y*Y-e->a*e->a;if(A<1e-12f){if(C>0)return max;}else{float D=Q*Q-A*C;if(D<0)return max;float s=sq(D),a=(-Q-s)/A,b=(-Q+s)/A;if(a>t0){t0=a;ax=4;}if(b<t1)t1=b;}
  if(t0>t1||t0>=max)return max;if(n)*n=ax==2?V(0,-sgn(d.y),0):norm(V(X+d.x*t0,y?Y+d.y*t0:0,Z+d.z*t0));return t0;}
// a tunnel is a half pipe upside down, .6 m thick, open at both ends
static float tunRay(const Tunnel*k,V3 o,V3 d,float max,V3*n){float X=wr(o.x-k->x),Y=o.y-k->y,Z=wr(o.z-k->z),a=X*k->ux+Z*k->uz,w=Z*k->ux-X*k->uz,da=d.x*k->ux+d.z*k->uz,dw=d.z*k->ux-d.x*k->uz,A=dw*dw+d.y*d.y;if(A<1e-9f)return max;
  for(int i=0;i<2;i++){float R=k->r+i*.6f,Q=w*dw+Y*d.y,D=Q*Q-A*(w*w+Y*Y-R*R);if(D<0)continue;D=sq(D);for(int j=-1;j<2;j+=2){float t=(-Q+j*D)/A;if(t<=0||t>=max||Y+d.y*t<-1.5f||fab(a+da*t)>k->l/2)continue;max=t;if(n){float W=(w+dw*t)/R,V_=(Y+d.y*t)/R,s=W*dw+V_*d.y>0?-1:1;*n=V(-W*k->uz*s,V_*s,W*k->ux*s);}}}return max;}
float groundRay(V3 o,V3 d,float max,float from){float a=from,y0=-1;for(float t=from;;t+=t<30?1:2.5f){if(t>max)t=max;float y=o.y+d.y*t-hfast(o.x+d.x*t,o.z+d.z*t);if(y<0)return t==from?t:a+(t-a)*(y0>0?y0/(y0-y):1);if(t>=max)return max;a=t;y0=y;}}
float ray(Match*m,V3 o,V3 d,float max,int mask,V3*n,Tgt*hit){Tgt H={0,0,0};float t;V3 N;
  if(mask&R_GROUND){t=groundRay(o,d,max,mask&R_NEAR?0:1.5f);if(t<max){max=t;H.k=T_GROUND;if(n)ground(o.x+d.x*t,o.z+d.z*t,n);}}
  if(mask&R_STAT){float D=o.y>map.SKY+30&&d.y>=0?0:max;int i=ifl((wr(o.x)+HALF)/7.5f),j=ifl((wr(o.z)+HALF)/7.5f),sx=d.x>0?1:-1,sz=d.z>0?1:-1;float fx=wr(o.x)+HALF-i*7.5f,fz=wr(o.z)+HALF-j*7.5f,ix=fab(d.x)>1e-6f?1/fab(d.x):1e6f,iz=fab(d.z)>1e-6f?1/fab(d.z):1e6f,tx=(sx>0?7.5f-fx:fx)*ix,tz=(sz>0?7.5f-fz:fz)*iz,at=0;
    while(at<D){int k=(i+SGN*8)%SGN*SGN+(j+SGN*8)%SGN;for(int q=map.sg[k];q<map.sg[k+1];q++){const Stat*e=map.st+map.sn[q];if(gone(m,e))continue;t=stRay(e,o,d,max,n?&N:0);if(t<max){max=t;H.k=T_STAT;H.i=map.sn[q];if(n)*n=N;}}if(max<D)D=max+4;if(tx<tz){at=tx;tx+=7.5f*ix;i+=sx;}else{at=tz;tz+=7.5f*iz;j+=sz;}}
    for(int k=0;k<map.ntun;k++){const Tunnel*q=map.tun+k;float X=wr(q->x-o.x),Z=wr(q->z-o.z),s=cl(X*d.x+Z*d.z,0,max),a=X-d.x*s,b=Z-d.z*s;if(a*a+b*b>700)continue;t=tunRay(q,o,d,max,n?&N:0);if(t<max){max=t;H.k=T_STAT;H.i=0xffff;if(n)*n=N;}}
    {float X=wr(o.x-map.skx),Z=wr(o.z-map.skz);if(o.y+mx(d.y*max,0)>map.SKY-10&&o.y+mn(d.y*max,0)<map.SKY){Stat e={map.skx,map.SKY-10,map.skz,0,map.SKR,10,0,0,-1};float s=cl(-(X*d.x+Z*d.z),0,max),a=X+d.x*s,b=Z+d.z*s;if(a*a+b*b<4000){t=stRay(&e,o,d,max,n?&N:0);if(t<max){max=t;H.k=T_STAT;H.i=0xfffe;if(n)*n=N;}}}}}
  if(mask&R_ICE&&m->nice){t=ice_ray(m,o,d,max,n?&N:0,&H);if(t<max){max=t;if(n)*n=N;}}
  if(mask&R_TRAIN){Tgt h;t=train_ray(m,o,d,max,&h);if(t<max){max=t;H=h;if(n)*n=mul(d,-1);}}
  if(hit)*hit=H;return max;}
// what a ball sticks into: up to cap places, each with the way out and how deep
int balls(Match*m,V3 p,float r,int mask,Bump*B,int cap){int c=0;if(mask&R_STAT){int k=ifl((wr(p.x)+HALF)/7.5f)%SGN*SGN+ifl((wr(p.z)+HALF)/7.5f)%SGN;for(int q=map.sg[k];q<map.sg[k+1]&&c<cap;q++){const Stat*e=map.st+map.sn[q];float X=wr(p.x-e->x),Z=wr(p.z-e->z),Y=p.y-e->y;if(gone(m,e))continue;V3 n;float D;
      if(e->k==2){float l=sq(X*X+Y*Y+Z*Z);D=e->a+r-l;if(D<=0||l<1e-4f)continue;n=mul(V(X,Y,Z),1/l);}
      else{if(Y>e->h+r||Y<-r)continue;float cx=0,cz=0,ex,ez,cy=cl(Y,0,e->h),R=0;if(e->k==1){float co=mcos(e->yaw),s=msin(e->yaw),A=X*co-Z*s,b=X*s+Z*co,ca=cl(A,-e->a,e->a),cb=cl(b,-e->b,e->b);if(ca==A&&cb==b&&cy==Y){float dx=e->a-fab(A),dz=e->b-fab(b),dy=e->h-Y;if(dy<dx&&dy<dz)n=V(0,1,0),D=dy+r;else{float u=dx<dz?sgn(A):0,w=dx<dz?0:sgn(b);n=V(u*co+w*s,0,-u*s+w*co);D=mn(dx,dz)+r;}B[c++]=(Bump){n,D,(Tgt){T_STAT,0,map.sn[q]}};continue;}cx=ca*co+cb*s;cz=-ca*s+cb*co;}
        else{float l=sq(X*X+Z*Z);if(l<e->a){if(cy==Y){float up=e->h-Y;if(up<e->a-l)n=V(0,1,0),D=up+r;else n=l>1e-4f?V(X/l,0,Z/l):V(1,0,0),D=e->a-l+r;B[c++]=(Bump){n,D,(Tgt){T_STAT,0,map.sn[q]}};continue;}cx=X;cz=Z;}else{cx=X/l*e->a;cz=Z/l*e->a;}}
        ex=X-cx;ez=Z-cz;float ey=Y-cy,l=sq(ex*ex+ey*ey+ez*ez);D=r-l;if(D<=0||l<1e-5f)continue;(void)R;n=V(ex/l,ey/l,ez/l);}
      B[c++]=(Bump){n,D,(Tgt){T_STAT,0,map.sn[q]}};}
    for(int i=0;i<map.ntun&&c<cap;i++){const Tunnel*q=map.tun+i;float X=wr(p.x-q->x),Z=wr(p.z-q->z),Y=p.y-q->y,a=X*q->ux+Z*q->uz,w=Z*q->ux-X*q->uz;if(fab(a)>q->l/2+r||fab(w)>q->r+2+r||Y>q->r+2+r||Y<-1.5f)continue;float l=sq(w*w+Y*Y),M=q->r+.3f,o=l-M,D=r+.3f-fab(o);if(D<=0||l<.1f)continue;float s=o<0?-1/l:1/l,e=fab(a)-q->l/2;if(e>0){float E=sq(e*e+o*o);if(E>r+.3f)continue;}B[c++]=(Bump){V(-w*q->uz*s,Y*s,w*q->ux*s),D,(Tgt){T_STAT,0,0xffff}};}
    if(p.y>map.SKY-10-r&&p.y<map.SKY+r&&c<cap){float X=wr(p.x-map.skx),Z=wr(p.z-map.skz),l=sq(X*X+Z*Z);if(l<map.SKR+r){float up=map.SKY+r-p.y,si=map.SKR+r-l,dn=p.y-(map.SKY-10-r);B[c++]=up<=si&&up<=dn?(Bump){V(0,1,0),up,(Tgt){T_STAT,0,0xfffe}}:si<dn?(Bump){V(X/l,0,Z/l),si,(Tgt){T_STAT,0,0xfffe}}:(Bump){V(0,-1,0),dn,(Tgt){T_STAT,0,0xfffe}};}}}
  if(mask&R_ICE&&m->nice)c+=ice_ball(m,p,r,B+c,cap-c);return c;}
// is anything that stands still in reach of a ball of size R? Asked once a step, so most rides never look
int statNear(Match*m,V3 p,float R){float x=wr(p.x)+HALF,z=wr(p.z)+HALF;int i0=ifl((x-R)/7.5f),i1=ifl((x+R)/7.5f),j0=ifl((z-R)/7.5f),j1=ifl((z+R)/7.5f);for(int i=i0;i<=i1;i++)for(int j=j0;j<=j1;j++){int k=(i<0?i+SGN:i>=SGN?i-SGN:i)*SGN+(j<0?j+SGN:j>=SGN?j-SGN:j);for(int q=map.sg[k];q<map.sg[k+1];q++){const Stat*e=map.st+map.sn[q];float X=wr(p.x-e->x),Z=wr(p.z-e->z),r=(e->k==1?e->a+e->b:e->a)+R;if(X*X+Z*Z<r*r&&p.y-R<e->y+(e->k==2?e->a:e->h)&&p.y+R>e->y-(e->k==2?e->a:0))return 1;}}
  for(int i=0;i<map.ntun;i++){const Tunnel*q=map.tun+i;float X=wr(p.x-q->x),Z=wr(p.z-q->z),r=q->l/2+q->r+2+R;if(X*X+Z*Z<r*r)return 1;}
  if(p.y>map.SKY-10-R&&p.y<map.SKY+R){float X=wr(p.x-map.skx),Z=wr(p.z-map.skz),r=map.SKR+R;return X*X+Z*Z<r*r;}return 0;}
float groundAt(Match*m,float x,float z,float y){float g=ground(x,z,0),t=ray(m,V(x,y,z),V(0,-1,0),60,R_STAT|R_ICE,0,0);return t<60?mx(g,y-t):g;}
int open_(Match*m,V3 a,V3 b,int hard){V3 d=wv(b,a);int n=ifl(sq(d.x*d.x+d.z*d.z)/2.5f)+1;for(int i=1;i<n;i++){float t=(float)i/n;if(hfast(a.x+d.x*t,a.z+d.z*t)>a.y+d.y*t+.05f)return 0;}if(!hard&&!m->nice)return 1;float l=len(d);if(l<2.5f)return 1;return ray(m,a,mul(d,1/l),l-1.8f,hard?R_STAT|R_ICE|R_TRAIN:R_ICE,0,0)>=l-1.8f;}
