#include "game.h"
#define kk_(b) (!!(in->k&(b)))
#define G_ TN_gravity
static const float WIND=.08f,HIT=.2f,BACK=.45f; // the fist: the last pull back, it shoots out and the speed builds up with it, it comes home
__attribute__((weak)) int gunDown(Match*m,int i){(void)m;(void)i;return 0;}
SF_(int) emp(const Match*m,const Veh*v){return v->empT>m->t;}
SF_(void) soft(Match*m,Veh*v,float t,float s){v->softT=m->t+t;v->softV=s;}
SF_(float) ptop(V3 p,float y,int smooth){return p.y>map.SKY-y&&onSky(p.x,p.z)?map.SKY:mx(smooth?ground(p.x,p.z,0):hfast(p.x,p.z),0);} // the ground at p, water or the floating island
SF_(int) floats(const Veh*v){return VD[v->type].heli>0;}
SF_(void) turnBy(Veh*v,float a){v->q=qmul(qyaw(a),v->q);}
SF_(int) upOf(const Match*m,const Veh*v){int c=mvOf(m,v->o);return c==C_ice&&floats(v)?0:c;}
// a line against what stands still, past what doesn't count. skip: 1 trees and masts, 2 rocks, 4 tunnels, 8 the island
static float fray(Match*m,V3 o,V3 d,float max,int mask,int skip,V3*n){float at=0;for(int i=0;i<12&&at<max;i++){Tgt t;V3 p=add(o,mul(d,at));float w=ray(m,p,d,max-at,mask,n,&t);if(w>=max-at)return max;if(t.k!=T_STAT)return at+w;if(t.i==0xfffe){if(!(skip&8))return at+w;mask&=~R_STAT;continue;}if(t.i==0xffff){if(!(skip&4))return at+w;at+=w+.05f;continue;}
    const Stat*e=map.st+t.i;if(e->k==1||(e->k==2&&!(skip&2))||(e->k==0&&!(skip&1)))return at+w;int y=e->k==2;float X=wr(p.x-e->x),Y=y?p.y-e->y:0,Z=wr(p.z-e->z),D=y?d.y:0,A=d.x*d.x+d.z*d.z+D*D,Q=X*d.x+Z*d.z+Y*D,C=X*X+Z*Z+Y*Y-e->a*e->a;if(A<1e-6f)return max;at+=mx(w,(-Q+sq(mx(0,Q*Q-A*C)))/A)+.02f;}return max;}

static Q4 qOf(V3 a,V3 b,V3 c){float t=a.x+b.y+c.z;Q4 q=t>0?(Q4){b.z-c.y,c.x-a.z,a.y-b.x,1+t}:a.x>b.y&&a.x>c.z?(Q4){1+a.x-b.y-c.z,a.y+b.x,a.z+c.x,b.z-c.y}:b.y>c.z?(Q4){a.y+b.x,1+b.y-a.x-c.z,b.z+c.y,c.x-a.z}:(Q4){c.x+a.z,b.z+c.y,1+c.z-a.x-b.y,a.y-b.x};float l=1/sq(q.x*q.x+q.y*q.y+q.z*q.z+q.w*q.w);return(Q4){q.x*l,q.y*l,q.z*l,q.w*l};}

// ==== ice slides: everyone can ride them, from either end
#define STEP 5.f
#define HALFW 2.2f
#define BEAM 3.2f
#define THIN .8f
#define WALL 20.f
#define BASE 2
#define SPAN 16
#define RUN 40
#define TALL 30.f
#define FALL 20.f
#define LIFE 24.f
#define SLIP .7f
#define F8(x) (i16)cl((x)*256,-32000,32000)
#define U8(x) ((x)/256.f)
SF_(int) ipi(const Ice*s,int j){return s->blk[j>>3]*8+(j&7);}
SF_(V3) ip(const Match*m,const Ice*s,int j){const IceP*p=m->mv.pt+ipi(s,j);return V(p->x/60.f,p->y/60.f,p->z/60.f);}
V3 icePt(const Match*m,int s,int j){return ip(m,m->mv.ice+s,j);}
SF_(int) bit(u64 b,int j){return b>>j&1;}
SF_(int) iceOn(const Ice*s,int j){return j>=0&&j<s->np-1&&!bit(s->br,j);}
SF_(int) hang(const Match*m,const Ice*s,int j){return m->mv.q[ipi(s,j)].ov>0||bit(s->hol,j);}
SF_(int) liveS(const Match*m,int s){for(int i=0;i<NP;i++)if(m->p[i].mp.lay==s+1)return 1;return 0;}
SF_(int) iceFar(const Ice*s,float x,float z,float r){float X=wr(x-s->bx),Z=wr(z-s->bz),R=s->r+r;return X*X+Z*Z>R*R;}
// piece j as a curve from its first point: middle, and the way it runs
typedef struct{V3 A,D,a,b;float b0,b1;}Crv;typedef struct{V3 p,t,r;float x;}Smp;
static V3 itan(const Match*m,const Ice*s,int i){int k=s->np-1,a=i>0?i-1:0,b=i<k?i+1:k;return mul(wv(ip(m,s,b),ip(m,s,a)),a==i||b==i?1:.5f);}
static float ibank(const Match*m,const Ice*s,int i){if(i<=0||i>=s->np-1)return 0;V3 p=ip(m,s,i),a=wv(p,ip(m,s,i-1)),b=wv(ip(m,s,i+1),p);return cl(matan2(b.x*a.z-b.z*a.x,a.x*b.x+a.z*b.z)/STEP*8,-.22f,.22f);}
static Crv icrv(const Match*m,const Ice*s,int j){Crv c;c.A=ip(m,s,j);c.D=wv(ip(m,s,j+1),c.A);c.a=itan(m,s,j);c.b=itan(m,s,j+1);return c;}
SF_(void) ibanks(const Match*m,const Ice*s,int j,Crv*c){c->b0=ibank(m,s,j);c->b1=ibank(m,s,j+1);}
SF_(V3) crvP(const Crv*c,float u){float v=u*u,w=v*u;return add(add(mul(c->a,w-2*v+u),mul(c->D,3*v-2*w)),mul(c->b,w-v));}
SF_(V3) crvT(const Crv*c,float u){float v=u*u;return norm(add(add(mul(c->a,3*v-4*u+1),mul(c->D,6*u-6*v)),mul(c->b,3*v-2*u)));}
SF_(void) crvN(const Crv*c,V3 t,float u,V3*n,V3*r){V3 R=norm(cross(t,V(0,1,0)));float b=lerp(c->b0,c->b1,u);*n=sub(mul(cross(R,t),mcos(b)),mul(R,msin(b)));*r=cross(t,*n);}
static float ice_ray0(Match*m,V3 o,V3 d,float max,V3*n,Tgt*t,int skip);
// what a base stands on: ground, floating island, bridges, walls or other ice, how far under p. -1: nothing within 40 m
static float under(Match*m,float x,float y,float z,int skip,Tgt*w){float b=1e9f;Tgt t={0,0,0};int k=ifl((wr(x)+HALF)/7.5f)%SGN*SGN+ifl((wr(z)+HALF)/7.5f)%SGN;for(int q=map.sg[k];q<map.sg[k+1];q++){const Stat*e=map.st+map.sn[q];if(e->k!=1)continue;float X=wr(x-e->x),Z=wr(z-e->z),c=mcos(e->yaw),s=msin(e->yaw);if(fab(X*c-Z*s)>e->a||fab(X*s+Z*c)>e->b||y<e->y)continue;b=mn(b,mx(0,y-e->y-e->h));}
  for(int i=0;i<map.ntun;i++){const Tunnel*q=map.tun+i;float X=wr(x-q->x),Z=wr(z-q->z),W=Z*q->ux-X*q->uz,R=q->r+.6f;if(fab(X*q->ux+Z*q->uz)>q->l/2||fab(W)>R)continue;float T=y-q->y-sq(R*R-W*W);if(T>=0)b=mn(b,T);}
  if(y>map.SKY-10&&onSky(x,z))b=mn(b,mx(0,y-map.SKY));if(m->nice){float r=ice_ray0(m,V(x,y,z),V(0,-1,0),mn(b,40),0,&t,skip);if(r<mn(b,40))b=r;else t.k=0;}if(w)*w=t;return b<=40?b:-1;}
static float iceBase(Match*m,float x,float z,float y,int s){float g=y>map.SKY-2&&onSky(x,z)?map.SKY:hfast(x,z),h=under(m,x,y-.2f,z,s,0);return h>=0?mx(g,y-.2f-h):g;}
// up to 20 m high a piece is a wall down into the ground, wider at its foot. Higher up it's a slab, as deep as the wall where it starts and thinner the further out it gets
static float iceTh(const IceQ*q,float u){if(!q->ov)return BEAM;float a=cl((q->ov-1+u)/SPAN,0,1);return THIN+(U8(q->h0)-THIN)*(1-a)*(1-a);}
// what follows from the points of piece j. The ice shoots out from its origin: what's under a point stands further back, the more so the deeper. x: way along the map, L: how far behind that its foot stands.
// The foot only ever moves forward, and what leads down to it stays under the deck and doesn't twist far round a bend, so no piece cuts through another
static void iceBuild(Match*m,int k,int j){Ice*s=m->mv.ice+k;m->mv.hv[ipi(s,j)]=0;IceQ*q=m->mv.q+ipi(s,j),*e=j?m->mv.q+ipi(s,j-1):0;int j0=j>9?j-9:0,n=0,b=(j-j0)*5;Smp T[52];float x=j?m->mv.q[ipi(s,j0)].x0:s->fl&4?60:0,d[6],f[6]={0};
  for(int J=j0;J<=j;J++){Crv c=icrv(m,s,J);ibanks(m,s,J,&c);for(int i=0;i<(J==j?6:5);i++,n++){V3 N;T[n].p=add(c.A,crvP(&c,i/5.f));T[n].t=crvT(&c,i/5.f);crvN(&c,T[n].t,i/5.f,&N,&T[n].r);if(n){V3 D=wv(T[n].p,T[n-1].p);x+=sq(D.x*D.x+D.z*D.z);}T[n].x=x;}}
  q->x0=T[b].x;{V3 A=ip(m,s,j),B=ip(m,s,j+1);int w=1;float h=0;if(j>=BASE){h=mn(A.y-ptop(A,2,1),B.y-ptop(B,2,1));w=h<WALL;}else h=mn(A.y-ptop(A,2,1),B.y-ptop(B,2,1));q->ov=w?0:(e?e->ov:0)+1;q->h0=w?F8(cl(h,3,WALL+3)):e?e->h0:F8(WALL);}
  for(int i=0;i<6;i++){Smp*c=T+b+i;V3 p=c->p;float u=i/5.f;int dn=!i&&e&&e->ov&&!q->ov;d[i]=q->ov?iceTh(q,u):mx(.5f,p.y-ptop(p,2,0));if(!i&&e&&!dn){f[0]=c->x-U8(e->L[2]);continue;}
    float L=mn(c->x*.75f,dn?d[i]*U8(e->L[2])/U8(e->d[1]):d[i]*1.2f),tx=c->t.x,tz=c->t.z,tl=sq(tx*tx+tz*tz); // where a slab comes down to be a wall again, its end face goes on straight to the ground
    for(Smp*a=c-1;a>=T;a--){float l=c->x-a->x;if(l>=L)break;if(a->t.x*tx+a->t.z*tz<.87758f*tl*sq(a->t.x*a->t.x+a->t.z*a->t.z)){L=l;break;}if(p.y>a->p.y+.05f)L=mn(L,mx(l*.9f*d[i]/(p.y-a->p.y),0));}
    f[i]=i?mn(c->x,mx(c->x-L,f[i-1]+(c->x-c[-1].x)*.2f)):c->x-L;}
  for(int i=0;i<3;i++){int k_=i==2?5:i*2;q->L[i]=F8(T[b+k_].x-f[k_]);}q->d[0]=F8(d[0]);q->d[1]=F8(d[5]);
  // the two bottom corners under both ends, and the middle of those under the middle
  int o=q->ov>0||bit(s->hol,j),h_=bit(s->hol,j);V3 A=T[b].p;float x0=mn(-2.5f,T[b+5].p.x-A.x-2.5f),x1=mx(2.5f,T[b+5].p.x-A.x+2.5f),z0=mn(-2.5f,T[b+5].p.z-A.z-2.5f),z1=mx(2.5f,T[b+5].p.z-A.z+2.5f);
  for(int w=0;w<3;w++){int i=w==1?5:w;Smp*c=T+b+i,*a;V3 p=c->p,C,Rr=c->r;float u=i/5.f,D=o?iceTh(q,u):mx(.5f,p.y-iceBase(m,p.x,p.z,p.y,k)),F=h_?c->x-(c->x-f[i])*mn(1,BEAM/d[i]):f[i],W;C=p;
    for(a=c;;a--){if(a==T){float l=(a->x-F)/mx(.01f,sq(a->t.x*a->t.x+a->t.z*a->t.z));C=V(a->p.x-a->t.x*l,0,a->p.z-a->t.z*l);Rr=a->r;break;}Smp*g=a-1;if(g->x<=F){float K=cl((F-g->x)/mx(1e-4f,a->x-g->x),0,1);V3 G=wv(a->p,g->p);C=V(g->p.x+G.x*K,0,g->p.z+G.z*K);Rr=add(mul(g->r,1-K),mul(a->r,K));break;}}
    W=HALFW*1.1f+.14f*D;if(q->ov)W=lerp(W,HALFW*.65f,cl((q->ov-1+u)/5,0,1));else if(h_)W=HALFW*.8f;float l=mx(.01f,sq(Rr.x*Rr.x+Rr.z*Rr.z));V3 M[2];for(int E=0;E<2;E++){float K=(E?W:-W)/l,X=C.x+Rr.x*K,Z=C.z+Rr.z*K,g=iceBase(m,X,Z,p.y,k)-.5f;M[E]=V(wr(X-A.x),(o?mx(p.y-D,g):mn(g,p.y-.5f))-A.y,wr(Z-A.z));}
    if(w==2){V3 pp=T[b+2].p;q->mid[0]=F8((M[0].x+M[1].x)/2-wr(pp.x-A.x));q->mid[1]=F8((M[0].y+M[1].y)/2+A.y-pp.y);q->mid[2]=F8((M[0].z+M[1].z)/2-wr(pp.z-A.z));}
    else for(int E=0;E<2;E++){i16*g=q->ft[w*2+E];g[0]=F8(M[E].x);g[1]=F8(M[E].y-(o?0:1));g[2]=F8(M[E].z);x0=mn(x0,M[E].x);x1=mx(x1,M[E].x);z0=mn(z0,M[E].z);z1=mx(z1,M[E].z);}}
  q->cx=(i8)((x0+x1)/2);q->cz=(i8)((z0+z1)/2);q->cr=(u8)(sq((x1-x0)*(x1-x0)+(z1-z0)*(z1-z0))/2+2.5f);float X=wr(A.x+q->cx-s->bx),Z=wr(A.z+q->cz-s->bz),r=sq(X*X+Z*Z)+q->cr+1;if(r>s->r)s->r=(u16)r;}
void iceDerive(Match*m,int k){Ice*s=m->mv.ice+k;s->r=3;for(int j=0;j<s->np-1;j++)iceBuild(m,k,j);}
static void iceKill(Match*m,int k){Ice*s=m->mv.ice+k;s->ob.on=0;touch(s);if(m->nice)m->nice--;for(int i=0;i<NP;i++)if(m->p[i].mp.lay==k+1)m->p[i].mp.lay=0;for(int i=0;i<NV;i++)if(m->v[i].mv.si==k+1)m->v[i].mv.si=0;}
static int oldest(Match*m,int not){int b=-1;for(int i=0;i<NICE;i++)if(m->mv.ice[i].ob.on&&i!=not&&!liveS(m,i)&&(b<0||m->mv.ice[i].last<m->mv.ice[b].last))b=i;if(b>=0)iceKill(m,b);return b;}
// a new strip in a free place. Is there none, the oldest one goes
static int iceNew(Match*m,int o,float yaw,float pit,int up){int k=0;while(k<NICE&&m->mv.ice[k].ob.on)k++;if(k==NICE)k=oldest(m,-1);if(k<0)return -1;Ice*s=m->mv.ice+k;u16 v=s->ob.ver+1;u8 n=s->n+1;zero(s,sizeof*s);s->ob=(Obj){v,1,o};s->n=n;s->yaw=yaw;s->pit=pit;s->fl=up;m->nice++;return k;}
static int icePush(Match*m,int k,V3 p){Ice*s=m->mv.ice+k;int i=s->np;if(i>=64)return 0;if(!(i&7)){int b=-1;do{u8 U[NBLK]={0};for(int j=0;j<NICE;j++)if(m->mv.ice[j].ob.on)for(int q=0;q*8<m->mv.ice[j].np;q++)U[m->mv.ice[j].blk[q]]=1;for(int j=0;j<NBLK&&b<0;j++)if(!U[j])b=j;}while(b<0&&oldest(m,k)>=0);if(b<0)return 0;s->blk[i>>3]=b;}
  p=wrap(p);IceP*P=m->mv.pt+ipi(s,i);*P=(IceP){(i16)rnd_(p.x*60),(i16)rnd_(p.y*60),(i16)rnd_(p.z*60)};IceQ*q=m->mv.q+ipi(s,i);q->hp[0]=q->hp[1]=60*256;s->np++;s->last=m->t;s->fl|=8;touch(s);EV(m,E_frost,s->ob.o,.p=p);
  if(!i){s->bx=(i16)p.x;s->bz=(i16)p.z;s->r=3;for(int j=0;j<NICE;j++){const Ice*t=m->mv.ice+j;if(j!=k&&t->ob.on&&t->ob.o==s->ob.o&&t->np&&len(wv(ip(m,t,t->np-1),p))<.6f)s->fl|=4;}
    if(!(s->fl&4)){Tgt t;if(under(m,p.x,p.y-.2f,p.z,k,&t)>=0&&t.k==T_ICE){s->rs=1+(t.i>>7);s->rj=t.i>>1&63;s->rn=t.g;}}return 1;}
  if(i>1)iceBuild(m,k,i-2);iceBuild(m,k,i-1);return 1;}
// ---- a piece as a body: eight corners, six faces
typedef struct{V3 n;float d;}Pln;
static void iceHull_(const Match*m,const Ice*s,int j,Pln P[6]){const IceQ*q=m->mv.q+ipi(s,j);Crv c=icrv(m,s,j);ibanks(m,s,j,&c);V3 K[8],M=V(0,0,0);for(int w=0;w<2;w++){V3 p=w?c.D:V(0,0,0),t=crvT(&c,w),n,r;crvN(&c,t,w,&n,&r);p.y-=.12f;K[w*2]=sub(p,mul(r,HALFW));K[w*2+1]=add(p,mul(r,HALFW));for(int e=0;e<2;e++)K[4+w*2+e]=V(U8(q->ft[w*2+e][0]),U8(q->ft[w*2+e][1]),U8(q->ft[w*2+e][2]));}
  for(int i=0;i<8;i++)M=add(M,mul(K[i],.125f));static const u8 X[6][4]={{0,1,3,2},{4,5,7,6},{0,2,6,4},{1,3,7,5},{0,1,5,4},{2,3,7,6}};for(int f=0;f<6;f++){V3 a=K[X[f][0]],b=K[X[f][1]],e=K[X[f][2]],g=K[X[f][3]],n=norm(cross(sub(e,a),sub(g,b)));float d=dot(n,mul(add(add(a,b),add(e,g)),.25f));if(dot(n,M)>d){n=mul(n,-1);d=-d;}P[f]=(Pln){n,d};}}
// kept until the piece is built again
static const Pln*iceHull(Match*m,const Ice*s,int j){int k=ipi(s,j);Pln*P=(Pln*)m->mv.hl[k];if(!m->mv.hv[k]){iceHull_(m,s,j,P);m->mv.hv[k]=1;}return P;}
// a hit low on a tall wall only knocks its foot out and leaves a beam. T_ICE: i is strip, piece and whether it was low
static Tgt iceId(const Match*m,int k,int j,float y){const Ice*s=m->mv.ice+k;const IceQ*q=m->mv.q+ipi(s,j);int low=0;if(!hang(m,s,j)&&q->mid[1]<-6.5f*256){Crv c=icrv(m,s,j);low=y<c.A.y+crvP(&c,.4f).y-BEAM-.2f;}return(Tgt){T_ICE,s->n,(u16)((k*64+j)*2+low)};}
static float ice_ray0(Match*m,V3 o,V3 d,float max,V3*n,Tgt*t,int skip){float h=d.x*d.x+d.z*d.z;int K=-1,J=0;for(int k=0;k<NICE;k++){const Ice*s=m->mv.ice+k;if(!s->ob.on||k==skip||s->np<2)continue;float X=wr(s->bx-o.x),Z=wr(s->bz-o.z),a=h>1e-6f?cl((X*d.x+Z*d.z)/h,0,max):0,x=X-d.x*a,z=Z-d.z*a,R=s->r+1.5f;if(x*x+z*z>R*R)continue;
    for(int j=0;j<s->np-1;j++){if(bit(s->br,j))continue;int id=ipi(s,j);const IceQ*q=m->mv.q+id;V3 A=ip(m,s,j);X=wr(A.x+q->cx-o.x);Z=wr(A.z+q->cz-o.z);a=h>1e-6f?cl((X*d.x+Z*d.z)/h,0,max):0;x=X-d.x*a;z=Z-d.z*a;if(x*x+z*z>q->cr*q->cr)continue;V3 B=ip(m,s,j+1);float top=mx(A.y,B.y)+1,y1=o.y+d.y*max;if(mn(o.y,y1)>top)continue;
      const Pln*P=iceHull(m,s,j);V3 p=wv(o,A),N={0,0,0};float t0=0,t1=max;for(int f=0;f<6&&t0<=t1;f++){float v=dot(P[f].n,d),e=P[f].d-dot(P[f].n,p);if(fab(v)<1e-7f){if(e<0)t1=-1;continue;}float w=e/v;if(v<0){if(w>t0){t0=w;N=P[f].n;}}else if(w<t1)t1=w;}if(t0<=t1&&t0<max){max=t0;K=k;J=j;if(n)*n=N;}}}
  if(K>=0&&t)*t=iceId(m,K,J,o.y+d.y*max);return max;}
float ice_ray(Match*m,V3 o,V3 d,float max,V3*n,Tgt*t){return ice_ray0(m,o,d,max,n,t,-1);}
int iceNear(Match*m,V3 p,float R){if(!m->nice)return 0;R+=6;for(int k=0;k<NICE;k++){const Ice*s=m->mv.ice+k;if(!s->ob.on||iceFar(s,p.x,p.z,R))continue;for(int j=0;j<s->np;j++){V3 a=ip(m,s,j);float X=wr(p.x-a.x),Z=wr(p.z-a.z);if(X*X+Z*Z<R*R)return 1;}}return 0;}
int ice_ball(Match*m,V3 p,float r,Bump*B,int cap){int c=0;for(int k=0;k<NICE&&c<cap;k++){const Ice*s=m->mv.ice+k;if(!s->ob.on||s->np<2||iceFar(s,p.x,p.z,r))continue;for(int j=0;j<s->np-1&&c<cap;j++){if(bit(s->br,j))continue;const IceQ*q=m->mv.q+ipi(s,j);V3 A=ip(m,s,j);float X=wr(p.x-A.x-q->cx),Z=wr(p.z-A.z-q->cz),R=q->cr+r;if(X*X+Z*Z>R*R||p.y-r>mx(A.y,ip(m,s,j+1).y)+1)continue;
      const Pln*P=iceHull(m,s,j);V3 l=wv(p,A),S={0,0,0};float D=-1e9f,Q=0;int f0=0;for(int f=0;f<6;f++){float e=dot(P[f].n,l)-P[f].d;if(e>D){D=e;f0=f;}if(e>0){Q+=e*e;S=add(S,mul(P[f].n,e));}}V3 N=P[f0].n;if(D>0){D=sq(Q);if(D>=r)continue;N=norm(S);}B[c++]=(Bump){N,r-D,iceId(m,k,j,p.y)};}}return c;} // at an edge the ways out of both faces count together
// the block at a point on the map that stands higher than y: which side of it, and how far to its face
typedef struct{int s,j;V3 n;float d;}IWall;
static int iceWall(Match*m,float x,float y,float z,float r,int os,int oj,float h,const Veh*skip,IWall*w){for(int k=os>=0?os:0;k<(os>=0?os+1:NICE);k++){const Ice*s=m->mv.ice+k;if(!s->ob.on||(os<0&&iceFar(s,x,z,10+r)))continue;for(int j=os>=0?oj:0;j<(os>=0?oj+1:s->np-1);j++){V3 A=ip(m,s,j);float X=wr(x-A.x),Z=wr(z-A.z);if(X>38||X<-38||Z>38||Z<-38||!iceOn(s,j))continue;
      if(skip){int q=k+1;if((skip->mv.ic&1&&skip->mv.si==q&&j-skip->mv.sj<5&&skip->mv.sj-j<5)||(m->p[skip->o].mp.lay==q&&j<6))continue;}V3 B=ip(m,s,j+1);const IceQ*q=m->mv.q+ipi(s,j);float bx=wr(B.x-A.x),bz=wr(B.z-A.z),L=sq(bx*bx+bz*bz);if(L<.01f)L=1;float W=(Z*bx-X*bz)/L,u=(X*bx+Z*bz)/L;if(u>L+r||fab(W)>9+r)continue;
      float d0=mx(.01f,U8(q->d[0])),d1=mx(.01f,U8(q->d[1])),a=-U8(q->L[0])/d0*cl(A.y-y,0,d0),b=L-U8(q->L[2])/d1*cl(B.y-y,0,d1);if(u<a-r||u>b+r)continue;float K=cl((u-a)/(fab(b-a)>1e-4f?b-a:1),0,1),T=lerp(A.y,B.y,K);int o=hang(m,s,j);float R_=r+HALFW*1.1f+(o?0:.14f*cl(T-y,0,WALL));if(fab(W)>R_||T<y+.9f||(o&&T-iceTh(q,K)>y+h))continue;
      float e=W<0?-1:1;*w=(IWall){k,j,V(-bz/L*e,0,bx/L*e),R_-fab(W)};return 1;}}return 0;}
// the piece of wall at p: how far off its middle and how high over it
typedef struct{int s,j;float h,lat,D;V3 n,R,t;}IFind;
static int iceFind(const Match*m,V3 p,float lo,float hi,int only,IFind*b){int ok=0;for(int k=only>=0?only:0;k<(only>=0?only+1:NICE);k++){const Ice*s=m->mv.ice+k;if(!s->ob.on||iceFar(s,p.x,p.z,4))continue;for(int j=0;j<s->np-1;j++){V3 A=ip(m,s,j);if(fab(wr(p.x-A.x))>9||fab(wr(p.z-A.z))>9||bit(s->br,j))continue;V3 B=ip(m,s,j+1);if(p.y>mx(A.y,B.y)+hi+3||p.y<mn(A.y,B.y)+lo-3)continue;
      Crv c=icrv(m,s,j);V3 l=wv(p,A),a=V(0,0,0),ta=crvT(&c,0);int bk=0;for(int i=0;i<5;i++){V3 e=crvP(&c,(i+1)/5.f),te=crvT(&c,(i+1)/5.f),r=sub(l,a),E=sub(e,a),pa=a,qa=ta;a=e;ta=te;(void)pa;float L=len(E);if(L<1e-4f)L=1;float S=dot(r,qa);if(S<-.12f||S>L+.12f)continue;if(!bk){ibanks(m,s,j,&c);bk=1;}
        float u=cl(S/L,0,1);V3 n0,r0,n1,r1;crvN(&c,qa,i/5.f,&n0,&r0);crvN(&c,te,(i+1)/5.f,&n1,&r1);V3 n=norm(add(mul(n0,1-u),mul(n1,u))),R=norm(add(mul(r0,1-u),mul(r1,u))),o=sub(r,mul(E,u));float h=dot(o,n),la=dot(o,R);if(fab(la)>HALFW+.2f||h<lo||h>hi||(ok&&fab(h)>=fab(b->h)))continue;ok=1;*b=(IFind){k,j,h,la,1,n,R,norm(add(mul(qa,1-u),mul(te,u)))};}}}return ok;}
int iceTop(Match*m,V3 p,float*y){IFind f;if(!m->nice||!iceFind(m,p,-1.2f,1.2f,-1,&f))return 0;*y=p.y-f.h/f.n.y;return 1;}
// ---- breaking and falling
static void icePop(Match*m,int k,int j){Ice*s=m->mv.ice+k;if(j<0||j>=s->np-1||bit(s->br,j))return;const IceQ*q=m->mv.q+ipi(s,j);Crv c=icrv(m,s,j);V3 p=wrap(add(c.A,crvP(&c,.4f))),r=norm(cross(crvT(&c,.4f),V(0,1,0)));int n=R(m,s->ob.o,C_iboom);s->br|=1ull<<j;s->fl|=8;EV(m,E_crack,s->ob.o,.p=p,.q=r,.v=(u16)(cl(-U8(q->mid[1]),1,WALL)*100));
  if(n&&!m->pred&&m->t>s->ibT){s->ibT=m->t+.12f;EV(m,E_boom,s->ob.o,.p=p,.v=900);area(m,s->ob.o,p,9,75*n*atkOf(m,s->ob.o),0,SR_CARD);}}
static void iceBreak(Match*m,int k,int j,int low){Ice*s=m->mv.ice+k;if(m->pred||!iceOn(s,j))return;s->at=j;if(!low){icePop(m,k,j);touch(s);return;}IceQ*q=m->mv.q+ipi(s,j);if(bit(s->hol,j)||q->ov)return;Crv c=icrv(m,s,j);V3 p=add(add(c.A,crvP(&c,.4f)),V(U8(q->mid[0]),U8(q->mid[1])+2,U8(q->mid[2])));s->hol|=1ull<<j;s->fl|=8;touch(s);iceBuild(m,k,j);EV(m,E_crack,s->ob.o,.b=1,.p=wrap(p));}
void iceHurt(Match*m,Tgt t,float d,int by){(void)by;int k=t.i>>7,j=t.i>>1&63,low=t.i&1;if(m->pred||k>=NICE)return;Ice*s=m->mv.ice+k;if(!s->ob.on||s->n!=t.g||!iceOn(s,j)||(low&&bit(s->hol,j)))return;i16*h=m->mv.q[ipi(s,j)].hp+low;int x=*h-(int)(mn(d,120)*256);*h=x>0?x:0;if(x<=0)iceBreak(m,k,j,low);}
static void iceHit(Match*m,int k,int j,float y){iceBreak(m,k,j,iceId(m,k,j,y).i&1);}
void iceBlast(Match*m,V3 p,float r,int by){if(!m->nice||m->pred)return;for(int k=0;k<NICE;k++){const Ice*s=m->mv.ice+k;if(!s->ob.on||iceFar(s,p.x,p.z,r*1.5f+8))continue;for(int j=0;j<s->np-1;j++){if(bit(s->br,j))continue;V3 A=ip(m,s,j);if(fab(wr(A.x-p.x))>r+31||fab(wr(A.z-p.z))>r+31)continue;const IceQ*q=m->mv.q+ipi(s,j);Crv c=icrv(m,s,j);V3 Q=add(A,crvP(&c,.4f)),a=wv(Q,p),b=V(U8(q->mid[0]),U8(q->mid[1]),U8(q->mid[2]));float u=cl(-dot(a,b)/mx(1e-4f,dot(b,b)),0,1);if(len(add(a,mul(b,u)))<r+2)iceHurt(m,iceId(m,k,j,Q.y+b.y*u+r*.4f),200,by);}}}
// squads stop at a wall and hack through it, a charging brute hits hard, a walker just walks through. hit: 0 four steps of hacking, below 0 so many seconds of it, else that much damage
int iceStop(Match*m,Unit*e,float r,float hit){const UnitT*E=UD+e->type;IWall q;if(!m->nice||E->air||!(E->spd>0))return 0;float x=ux(m,e),z=uz(m,e);if(!iceWall(m,x,e->y,z,r+(e->type==U_boss?1:.2f),-1,0,E->h,0,&q))return 0;if(e->type==U_boss){iceHit(m,q.s,q.j,e->y+E->h);return 0;}
  offRail(m,e-m->u);e->x=wr(e->x+q.n.x*q.d);e->z=wr(e->z+q.n.z*q.d);float k=e->vx*q.n.x+e->vz*q.n.z;if(k<0){float t=(m->n-e->sln)*DT;e->x+=q.n.x*k*t;e->z+=q.n.z*k*t;e->vx-=q.n.x*k;e->vz-=q.n.z*k;}iceHurt(m,iceId(m,q.s,q.j,e->y+E->h),hit>0?hit:(e->type==U_brute?70:28)*(hit<0?-hit:4*DT),255);return 1;}
static void iceTrain(Match*m){for(int i=0;i<4;i++){Car c=carNow(m,i);if(!(c.L>0))continue;for(int k=0;k<4;k++){float a=(k*.3f-.45f)*c.L;IWall q;if(iceWall(m,c.x-msin(c.yaw)*a,c.y-.6f,c.z-mcos(c.yaw)*a,1.9f,-1,0,4.6f,0,&q))iceHit(m,q.s,q.j,c.y+4.2f);}}} // the train goes through anything
// what still stands: a piece on the ground holds itself, the others hang on the nearest one that does, either way along the ice, and carry one missing foot more than when they were built
static void iceWorld(Match*m){if(!m->nice)return;if((m->n&3)==0)iceTrain(m);for(int k=0;k<NICE;k++){Ice*s=m->mv.ice+k;if(!s->ob.on)continue;int n=s->np-1,live=liveS(m,k);if(s->sw<=0&&m->t-s->last>LIFE&&!live)s->sw=.01f;
    if(s->rs){const Ice*r=m->mv.ice+s->rs-1;if(!r->ob.on||r->n!=s->rn||bit(r->br,s->rj)){s->rs=0;for(int j=0;j<BASE;j++)icePop(m,k,j);}} // it stood on ice that broke
    if(s->sw>0)for(s->sw+=FALL*DT;s->sj<n&&s->sw>=1;s->sw--)icePop(m,k,s->sj++); // melting goes from the origin outward. What hangs on nothing falls, nearest to the hit first
    if(s->fl&8){u8 D[64];int c=0,d=200;for(int j=0;j<n;j++)D[j]=d=bit(s->br,j)?200:hang(m,s,j)?(d<200?d+1:200):0;d=200;for(int j=n;j--;){d=bit(s->br,j)?200:hang(m,s,j)?(d<200?d+1:200):0;if(d<D[j])D[j]=d;}
      s->fw+=FALL*DT;for(;;){int b=-1;c=0;for(int j=0;j<n;j++)if(!bit(s->br,j)&&D[j]>m->mv.q[ipi(s,j)].ov+1){int a=j-s->at,e=b-s->at;c=1;if(b<0||(a<0?-a:a)<(e<0?-e:e))b=j;}if(b<0||s->fw<1)break;s->fw--;icePop(m,k,b);}if(!c){s->fl&=~8;s->fw=0;}}
    u64 all=n>0?(n>63?~0ull:(1ull<<n)-1):0;if(n>1&&bit(s->br,n-1)){for(int i=0;i<NP;i++)if(m->p[i].mp.lay==k+1)m->p[i].mp.lay=0;live=0;}if((s->br&all)==all&&(n>0||!live))iceKill(m,k);}}
// whoever stands where a block comes up is pushed aside
static void shove(Match*m,int k,int j){IWall q;for(int i=0;i<NV;i++){Veh*v=m->v+i;if(!v->ob.on||v->mv.ic&1||(m->pred&&v->o!=m->me)||(v->driver&&m->p[v->o].mp.lay==k+1))continue;V3 p=v->p;if(!iceWall(m,p.x,p.y,p.z,VD[v->type].half[0]+.3f,k,j,1.6f,0,&q))continue;v->p=wrap(add(p,mul(q.n,q.d)));v->p.y=mx(v->p.y,hfast(v->p.x,v->p.z)+rideH(v->type));if(!v->parked)v->v=add(v->v,mul(q.n,7));}
  for(int i=0;i<NP;i++){Player*P=m->p+i;if(!P->alive||P->out||P->veh>=0||(m->pred&&i!=m->me)||!iceWall(m,P->p.x,P->p.y,P->p.z,.6f,k,j,1.6f,0,&q))continue;P->p=wrap(add(P->p,mul(q.n,q.d)));P->p.y=mx(P->p.y,hfast(P->p.x,P->p.z));P->v=add(P->v,mul(q.n,6));}}
// ---- riding it
static int myIce(Match*m,const Veh*v){Player*P=m->p+v->o;return P->veh>=0&&m->v+P->veh==v?P->mp.lay-1:-1;}
SF_(void) offIce(Match*m,Veh*v,float t){v->mv.icNo=m->t+t;v->mv.ic|=4;}
static int iceAt(Match*m,Veh*v,IFind*c){float H=rideH(v->type);V3 p=v->p;int my=myIce(m,v),ic=v->mv.ic&1,on=v->mv.ic>>1&1;if(!((my>=0&&iceFind(m,p,H-3,H+1.5f,my,c))||iceFind(m,p,H-(on?3:ic?2:1.4f),H+(ic?1:on?.7f:.4f),-1,c))||v->mv.ic&4)return 0;if(c->s==my){c->D=1;return 1;} // your own catches you however you tumble
  if(on||(ic&&m->t<v->mv.icT+1.2f)){c->D=dot(v->v,c->t)<0?-1:1;return 1;} // getting on: where you're moving counts, not where your nose points
  if(qrot(v->q,V(0,1,0)).y<.1f)return 0;float D=dot(fwd_(v->q),c->t);if(!ic&&(fab(D)<.4f||dot(v->v,c->n)>5))return 0;c->D=D<0?-1:1;return 1;}
SF_(void) onGround(Veh*v,V3 n){int w=VD[v->type].na*(VD[v->type].track>0?2:1);v->ground=w?w:1;v->air=v->landV=0;v->gn=n;v->beta=0;v->wet=0;}
static void ride(Match*m,Veh*v,const In*in,const IFind*c){const VehT*d=VD+v->type;const float h=HH;V3 u=v->v,t=mul(c->t,c->D),R_=mul(c->R,c->D);int own=myIce(m,v)>=0,bo;float st=own?0:kk_(K_R)-kk_(K_L),sp=dot(u,t),thr=kk_(K_F)-kk_(K_B);if(own&&!kk_(K_B)&&!kk_(K_JUMP))thr=1;bo=kk_(K_BOOST)&&v->boost>.02f&&thr>0;float top=(bo?46:37)-mx(0,t.y)*30;
  v->boost=cl(v->boost+(bo?-h/2.6f:h/11*(1+.5f*R(m,v->o,C_nitro))),0,1);if(kk_(K_JUMP)||(thr<0&&sp>1))sp=appr(sp,0,26*h);else if(thr>0)sp=appr(sp,top,(sp<top?28:5)*h);else if(thr<0)sp=appr(sp,-8,12*h);else sp+=(-G_*t.y*.8f-sgn(sp))*h;
  v->mv.ib=(thr!=0||own)&&len(u)<1?v->mv.ib+h:0;if(v->mv.ib>.8f){v->mv.ib=0;offIce(m,v,1.5f);if(own){m->p[v->o].mp.lay=0;m->p[v->o].mp.end=1;}return;} // held against a post or a wall: off the ice, not stuck on it
  float lat=c->lat*c->D,side=own?cl(-lat*5,-12,12):st!=0?st*9:-lat*2.5f;v->v=add(add(mul(t,sp),mul(R_,side)),add(mul(c->n,cl((rideH(v->type)-c->h)*12,-14,14)),V(0,G_*h,0)));V3 f=fwd_(v->q),U=qrot(v->q,V(0,1,0));v->w=mul(add(cross(f,norm(add(t,mul(R_,side*.03f)))),cross(U,c->n)),9);
  v->mv.si=c->s+1;v->mv.sj=c->j;v->mv.sn=m->mv.ice[c->s].n;if(!(v->mv.ic&1)){v->mv.icT=m->t;v->tw[0]=v->tw[1]=0;v->fl=v->sup=0;v->drift=0;}v->mv.ic=1;soft(m,v,40,6);onGround(v,c->n);v->fwd=v->speed=sp;v->thr=thr;v->boosting=bo;v->whl+=sp/d->r*h;}
// coming off the ice onto the ground: for a moment it's held over the slope and turned to it, then the wheels take over
static int iceLand(Match*m,Veh*v,const In*in){V3 p=v->p,n,u=v->v;const float h=HH,H=rideH(v->type);float g=ground(p.x,p.z,&n),y=(p.y-g)*n.y,t=m->t-v->mv.icX;V3 f=fwd_(v->q),U=qrot(v->q,V(0,1,0)),w=sub(u,mul(n,dot(u,n)));if(p.y<H||y>H+3||t>.9f||(t>.2f&&dot(U,n)>.96f&&fab(y-H)<.35f)){v->mv.ic&=~8;v->lastV=u;v->hitAcc=0;return 0;}
  w=len(w)>.3f?norm(w):norm(sub(f,mul(n,dot(f,n))));int F=kk_(K_F),B=kk_(K_B);float s=v->mv.icS=appr(v->mv.icS,F>B?mx(v->mv.icS,12):0,(F>B?14:B||kk_(K_JUMP)?24:3)*h),D=dot(f,w)<-.3f?-1:1;v->v=add(mul(w,s),V(n.x*(H-y)*12,n.y*cl((H-y)*12,-12,16)+G_*h,n.z*(H-y)*12));v->w=mul(add(cross(f,mul(w,D)),cross(U,n)),11);onGround(v,n);v->fwd=s*D;v->speed=s;v->whl+=v->fwd/VD[v->type].r*h;return 1;}
int iceRide(Match*m,Veh*v,const In*in){if(v->mv.ic&8&&iceLand(m,v,in))return 1;if(m->nice||v->mv.ic&1){IFind c;if(m->nice&&v->mv.near&1&&v->driver&&iceAt(m,v,&c)){ride(m,v,in,&c);return 1;}v->mv.ic&=~1;}return 0;}
// where a slab ends at a hill or a wall. At a small angle you slide on along the surface, at a big one you crash
static void iceEnds(Match*m,Veh*v){if(!(v->mv.ic&1)||!v->mv.si)return;const Ice*s=m->mv.ice+v->mv.si-1;int j=v->mv.sj,my=myIce(m,v)==v->mv.si-1;if(!s->ob.on||s->n!=v->mv.sn||(my&&!(s->fl&2)))return;V3 u=v->v,p=v->p,N;float l=len(u),H=rideH(v->type);int last=j>=s->np-4,low=(last||j>2)&&p.y-H<hfast(p.x,p.z)-(last?.1f:.6f);if(!last&&!low)return;
  V3 d=l>.5f?mul(u,1/l):fwd_(v->q),at=p;int gr=low;if(!low){float M=VD[v->type].half[2]+.8f+l*.05f,w=fray(m,p,d,M,R_STAT,3,&N),g=groundRay(p,d,M,0);if(g<w){w=g;gr=1;}if(w>=M)return;at=add(p,mul(d,w));gr|=at.y<hfast(at.x,at.z)+.6f;}if(gr)ground(at.x,at.z,&N);float dv=mx(0,-dot(u,N));if(dv<=0&&!low)return;
  v->mv.si=0;v->mv.ic=0;offIce(m,v,.4f);v->ramT=m->t+.5f;if(myIce(m,v)>=0){m->p[v->o].mp.lay=0;m->p[v->o].mp.end=1;}int sl=l<1e-3f||dv/l<SLIP;
  if(sl||dv<10){V3 a=add(u,mul(N,dv));float sp=sl?l*(1-dv/mx(l,1e-3f)*.3f):len(a);v->hitAcc=0;v->hitCool=m->t+.8f;soft(m,v,1.5f,6);if(gr){v->mv.icX=m->t;v->mv.icS=sp;v->mv.ic|=8;return;}
    V3 w=mul(norm(a),sp);if(N.y>.6f){V3 f=norm(w),R_=norm(cross(f,N)),b=mul(f,-1);v->q=qOf(R_,N,b);if(p.y<at.y+H/N.y)v->p.y=at.y+H/N.y;}v->v=w;v->w=V(0,0,0);v->lastV=w;return;}
  EV(m,E_crash,v->o,.b=v->type,.v=(u16)(dv*100),.p=p);v->v=add(mul(add(u,mul(N,dv)),.35f),mul(N,dv*.3f));crashHurt(m,v,mpow(dv-4,1.35f)*(VD[v->type].mass>3000?1.6f:2));}
// any vehicle at speed smashes the piece it hits, riders of other ice included. Trucks hardly notice
static void iceRam(Match*m,Veh*v){MoveV*M=&v->mv;const VehT*d=VD+v->type;V3 p=v->p,u=v->v;IWall q;if(M->ic&2&&m->t>M->icOn)M->ic&=~2;if(M->ic&4){if(M->ic&8||m->t<M->icNo||(m->nice&&iceWall(m,p.x,p.y-.3f,p.z,d->half[2]*.8f,-1,0,1.8f,0,&q)))return;M->ic&=~4;}if(!m->nice||!v->driver)return;float l=len(u);if(l<1e-3f||!(M->near&4)||!iceNear(m,p,8+l*.1f))return;float k=(d->half[2]+.4f)/l+.07f;
  // running up onto its top at a small angle, or coming down on it from above, isn't a ram: you get on
  if(!(M->ic&1)&&l>3&&!floats(v)){float H=rideH(v->type);static const float X[5]={1.4f,1,.6f,.3f,0};for(int i=0;i<5;i++){IFind c;float ct=k*X[i];if(!iceFind(m,add(p,mul(u,ct)),H-3.4f,H+.6f,-1,&c))continue;float n=dot(u,c.n),a=n/l,L=len(sub(u,mul(c.n,n))),D=dot(u,c.t)/(L>0?L:1);if(fab(D)>.5f&&a<.3f&&(a>-.64f||(n>-25&&c.h-n*ct>H*.5f))){M->ic|=2;M->icOn=m->t+.3f;return;}break;}}
  if(M->ic&2||v->speed<9||!iceWall(m,p.x+u.x*k,p.y-.4f,p.z+u.z*k,.2f,-1,0,1.6f,v,&q))return;int big=d->mass>3000;Tgt t=iceId(m,q.s,q.j,p.y+d->half[1]+.6f);iceHurt(m,t,200,v->o);iceBreak(m,q.s,q.j,t.i&1);if(m->t<v->ramT)return;v->ramT=m->t+.5f;EV(m,E_crash,v->o,.b=v->type,.c=1,.v=(u16)((big?6:l*.6f)*100),.p=p);if(!big)crashHurt(m,v,l*.7f);if(!v->ob.on)return;v->v=mul(u,big?.9f:.5f);if(M->ic&1)v->speed=len(u)*(big?.9f:.5f);}
// ---- laying: the head stays a little ahead of you. A and D bend it, looking up or down tilts it, and it never goes below the ground
static int icePut(Match*m,int k,V3 p){if(!icePush(m,k,p))return 0;int n=m->mv.ice[k].np;if(n>1)shove(m,k,n-2);return 1;}
// the next point. Only the base keeps itself out of the ground. After that it goes where you point it, into a hill or a tree too, and you with it
static V3 iceNext(Match*m,Ice*s,V3 e,float want0,float sp,float st){float want=mn(want0,(ptop(e,4,1)+TALL-e.y)/25);int n=s->np;s->yaw=ang(s->yaw+st*mn(.045f,1.15f/sp)*STEP);if(!(s->fl&1)||n>BASE)s->pit=appr(s->pit,want,(s->pit<want-.5f?.07f:.035f)*STEP);V3 d=look(s->yaw,s->pit),p=add(e,mul(d,STEP)),N;
  for(int i=0;i<40&&n<=BASE&&p.y<ptop(p,4,1)+.12f&&s->pit<1.4f;i++){s->pit+=.05f;p=add(e,mul(look(s->yaw,s->pit),STEP));}for(int i=0;i<30&&p.y>ptop(p,4,1)+TALL+1&&s->pit>-1;i++){s->pit-=.05f;p=add(e,mul(look(s->yaw,s->pit),STEP));}
  d=look(s->yaw,s->pit);float h=ray(m,add(e,V(0,.8f,0)),d,STEP,R_STAT,&N,0);if(h<STEP){s->fl|=2;p=add(e,mul(d,mx(1.5f,h)));}else if(p.y<ptop(p,4,1)){s->fl|=2;float a=0,b=1;V3 M=sub(p,e);for(int i=0;i<8;i++){float k=(a+b)/2;V3 q=add(e,mul(M,k));if(q.y<ptop(q,4,1))b=k;else a=k;}p=add(e,mul(M,mx(b,.25f)));}return p;}
static void iceLay(Match*m,int i,Veh*v,int on,const In*in){Player*P=m->p+i;MoveP*C=&P->mp;if(!on)C->end=0;if(!on||!v||upOf(m,v)!=C_ice||emp(m,v)){C->lay=0;return;}float dy=P->aim.d.y,st=kk_(K_L)-kk_(K_R),want0=cl(masin(dy)*1.3f+.1f,-.6f,.6f),sp=mx(v->speed,14);
  // knocked off it, or at its end with something in the way: a new one starts under you
  if(C->lay){if(v->mv.ic&1)C->layT=m->t;else if(m->t-C->layT>.2f)C->lay=0;}
  // back on the button near the end of your own: it goes on from there
  if(!C->lay&&v->mv.ic&1&&v->mv.si){const Ice*o=m->mv.ice+v->mv.si-1;int n=o->np,j=v->mv.sj;if(o->ob.on&&o->ob.o==i&&o->sw<=0&&n>1&&!bit(o->br,n-2)&&!(o->fl&2)&&m->mv.q[ipi(o,n-2)].ov<SPAN&&n-j<8){C->lay=v->mv.si;C->layT=m->t;}}
  if(!C->lay){if(C->end)return;V3 u=v->v,f=fwd_(v->q),d=!v->ground&&len(u)>6?norm(u):norm(f);int up=v->ground&&want0>-.1f;V3 b=add(add(v->p,V(0,-rideH(v->type),0)),mul(d,up?-1.2f:-3)); // from the ground the base rears up, so it's a wall worth the name
    float h=under(m,b.x,b.y+.6f,b.z,-1,0),D=b.y-mx(ptop(b,4,1),h>=0?b.y+.6f-h:-99);if(D>4&&!(u.y<0&&D<-u.y*.45f))return;P->safe=0;v->mv.ic&=~4;int k=iceNew(m,i,matan2(-d.x,-d.z),up?.48f:cl(masin(d.y),-.25f,.6f),up);if(k<0)return;C->lay=k+1;C->layT=m->t+.3f;if(!icePut(m,k,b)){iceKill(m,k);return;}}
  for(int n_=0;n_<8;n_++){int k=C->lay-1;if(k<0)return;Ice*s=m->mv.ice+k;V3 e=ip(m,s,s->np-1);if(s->np>1&&len(wv(e,v->p))>9+v->speed*.22f)break;
    // so far a slab carries. A long wall on the ground goes on as a new one
    int n=s->np-1,out=n>0?m->mv.q[ipi(s,n-1)].ov:0;if(s->fl&2){C->end=1;break;}if(out>=SPAN)break;if((!out&&n>=RUN)||n>=62){int q=iceNew(m,i,s->yaw,s->pit,0);if(q<0)break;C->lay=q+1;C->layT=m->t+.3f;if(!icePut(m,q,e)){iceKill(m,q);break;}continue;}
    if(!icePut(m,k,iceNext(m,s,e,want0,sp,st)))break;}}

// ==== portals: you go in from any side and leave the other one from the same side, the same way round. With both on one spot you are turned about. They stay until their owner shoots new ones
#define PW 2.7f
typedef struct{V3 p,n,u,r;}Fr;typedef struct{Fr F,G;V3 l;int o,i;}PZ;
SF_(V3) pIn(const Fr*F,V3 p){V3 d=wv(p,F->p);return V(dot(d,F->r),dot(d,F->u),dot(d,F->n));}
SF_(V3) pOut(const Fr*F,V3 l){return add(F->p,add(add(mul(F->r,l.x),mul(F->u,l.y)),mul(F->n,l.z)));}
SF_(V3) pMap(const Fr*A,const Fr*B,V3 p){V3 l=pIn(A,p);return pOut(B,V(-l.x,l.y,-l.z));}
SF_(V3) pVec(const Fr*A,const Fr*B,V3 v){return add(add(mul(B->r,-dot(v,A->r)),mul(B->u,dot(v,A->u))),mul(B->n,-dot(v,A->n)));}
SF_(float) pTurn(const Fr*A,const Fr*B){return ang(matan2(B->n.x,B->n.z)-matan2(-A->n.x,-A->n.z));}
// near the ground an orb is a dome on a shaft that goes all the way down: in the shaft its centre is as high as you are, and you come out as high above the ground as you went in
static float pDepAt(Match*m,V3 p,float X,float Z){float g=ptop(V(X,p.y,Z),4,1),t=ray(m,V(X,p.y,Z),V(0,-1,0),9,R_STAT,0,0);return mx(g,t<9?p.y-t:-99);}
static float pDep(Match*m,V3 p){float g=pDepAt(m,p,p.x,p.z);if(p.y-g>7)return 0;for(int k=0;k<8;k++)g=mn(g,pDepAt(m,p,p.x+mcos(k*.785f)*PW,p.z+msin(k*.785f)*PW));return cl(p.y-g,.1f,9);}
// the orb at i as a disc through its centre that faces n, and the disc on the far side. Any such pair gives the same shift
static void pPair(const Port*q,int i,V3 p,const V3*N,float y,Fr*F,Fr*B){V3 a=q->p[i],b=q->p[1-i];float dA=q->dp[i],dB=q->dp[1-i],yA=cl(y,a.y-dA,a.y);int same=a.x==b.x&&a.y==b.y&&a.z==b.z;if(dA>0&&dB>0)b.y=mn(b.y,b.y-dB+yA-a.y+dA);a.y=yA;V3 n=N?*N:wv(p,a);n=len(n)<1e-5f?V(0,0,1):norm(n);V3 e=fab(n.y)>.98f?V(0,0,1):V(0,1,0),u=norm(sub(e,mul(n,dot(e,n)))),k=mul(n,-1),U=u;if(same){k.x=-k.x;k.z=-k.z;U.x=-U.x;U.z=-U.z;}*F=(Fr){a,n,u,cross(u,n)};*B=(Fr){b,k,U,cross(U,k)};}
// inside an open portal the wall and the hill behind it are not there: the ground goes on level from its foot
static int pZone(const Match*m,V3 p,const V3*from,PZ*z){for(int o=0;o<NP;o++)if(m->mv.open>>o&1)for(int i=0;i<2;i++){const Port*q=m->mv.po+o;V3 c=q->p[i];float X=wr(p.x-c.x),Z=wr(p.z-c.z);if(X*X+Z*Z>14.44f||p.y-c.y>4||p.y<c.y-mx(4,q->dp[i]+1.5f))continue;V3 n;if(from)n=wv(*from,p);pPair(q,i,p,from?&n:0,p.y,&z->F,&z->G);z->l=pIn(&z->F,p);z->o=o;z->i=i;return 1;}return 0;}
int portZone(Match*m,V3 p){PZ z;return m->mv.open&&pZone(m,p,0,&z);}
V3 portFoot(Match*m,V3 p){PZ z;return m->mv.open&&pZone(m,p,0,&z)&&z.l.z<.2f?pOut(&z.F,V(z.l.x,z.l.y,.2f)):p;}
int portGap(Match*m,V3 p){(void)m;(void)p;return 0;} // no portal lies flat any more: since they are orbs there is always ground in them. The JS still asks, and always gets a no
static int pRay(const Match*m,V3 o,V3 d,float max,int only,float*t,Fr*F,Fr*B){int b=-1;*t=max;if(!m->mv.open)return -1;float h=d.x*d.x+d.z*d.z;V3 n=mul(d,-1);for(int k=only>=0?only:0;k<(only>=0?only+1:NP*2);k++){if(!(m->mv.open>>(k>>1)&1))continue;const Port*q=m->mv.po+(k>>1);V3 c=q->p[k&1];float X=wr(c.x-o.x),Z=wr(c.z-o.z),a=X*d.x+Z*d.z;if(h>1e-4f){float w=X*d.z-Z*d.x;if(w*w>h*PW*PW*1.1f||a<-PW*2)continue;}Fr f,g;pPair(q,k&1,o,&n,o.y+(h>1e-4f?d.y*mx(0,a)/h:0),&f,&g);float K=-dot(d,f.n);V3 l=pIn(&f,o);if(K<1e-3f||l.z<=0)continue;float T=l.z/K;if(T>=*t)continue;float x=(l.x+dot(d,f.r)*T)/PW,y=(l.y+dot(d,f.u)*T)/PW;if(x*x+y*y<1){b=k;*t=T;if(F)*F=f,*B=g;}}return b;}
int portRay(Match*m,V3 o,V3 d,float max,float*t){float T;int k=pRay(m,o,d,max,-1,&T,0,0);if(k>=0&&t)*t=T;return k;}
void portGo(Match*m,int k,V3*o,V3*d){Fr F,B;float t;if(k<0||pRay(m,*o,*d,1e6f,k,&t,&F,&B)<0)return;V3 e=pVec(&F,&B,*d);*o=add(pMap(&F,&B,add(*o,mul(*d,t))),mul(e,.05f));*d=e;} // o and d must be those portRay was asked with
// did something go through the opening on its way from a to b
static int pCross(const Match*m,V3 a,V3 b,PZ*q){if(!m->mv.open||!pZone(m,b,&a,q)||q->l.z>0)return 0;V3 l=pIn(&q->F,a);if(l.z<=0||l.z>5)return 0;float t=l.z/(l.z-q->l.z),x=lerp(l.x,q->l.x,t)/PW,y=lerp(l.y,q->l.y,t)/PW;return x*x+y*y<1.05f;}
int portCross(Match*m,V3 a,V3*b,V3*v){PZ q;if(!pCross(m,a,*b,&q))return 0;*b=pMap(&q.F,&q.G,*b);if(v)*v=pVec(&q.F,&q.G,*v);return 1+q.o*2+q.i;}
int portNear(Match*m,V3*p,V3*v){PZ q;V3 f=sub(*p,*v);if(!m->mv.open||!pZone(m,*p,&f,&q)||q.l.z<-1||q.l.z>1.1f||(q.l.x*q.l.x+q.l.y*q.l.y)/PW/PW>1||v->x*q.F.n.x+v->z*q.F.n.z>-.5f)return 0;*p=pOut(&q.G,V(-q.l.x,q.l.y,1.3f));*v=pVec(&q.F,&q.G,*v);return 1;}
// a dive that comes out just above the ground turns into speed along it
SF_(int) pDive(const Fr*B,V3 u){return u.y<-7&&B->p.y-ptop(B->p,4,0)<6;}
static V3 pFling(const Fr*A,const Fr*B,V3 u,float yaw){float s=len(u);u=pVec(A,B,u);float l=sq(u.x*u.x+u.z*u.z),t=yaw+pTurn(A,B),k=sq(mx(36,s*s-20));V3 d=l>3?V(u.x/l,0,u.z/l):V(-msin(t),0,-mcos(t));return V(d.x*k,4.5f,d.z*k);}
// and the vehicle comes round onto its wheels, nose along the way it flies. Also after a pull on the rope or a punch
static void pRight(Match*m,Veh*v){if((v->ground&&m->t>v->mv.rt-1.9f)||m->t>v->mv.rt){v->mv.rt=0;return;}V3 u=v->v;float l=sq(u.x*u.x+u.z*u.z);if(l<1)return;V3 f=norm(V(u.x/l,cl(u.y/l,-.5f,.6f),u.z/l)),R_=norm(cross(f,V(0,1,0))),U=cross(R_,f);Q4 e=qmul(qOf(R_,U,mul(f,-1)),qinv(v->q));V3 w=V(e.x,e.y,e.z);float M=len(w),a=2*matan2(M,fab(e.w));v->w=M>1e-4f?mul(w,(e.w<0?-1:1)*mn(a*7,6)/M):V(0,0,0);v->tw[0]=v->tw[1]=0;}
static void portVeh(Match*m,Veh*v,int mine){MoveV*M=&v->mv;if(M->rt>0)pRight(m,v);if(!m->mv.open){M->pp=v->p;return;}Player*P=m->p+v->o;if(len(wv(v->p,M->pp))>20)M->pp=v->p;const Port*q=m->mv.open>>v->o&1?m->mv.po+v->o:0;V3 u=v->v;
  // a helicopter flying at one of its own is lined up with it, and a flight that ends near one ends in it
  if(q&&floats(v)&&!v->ground&&m->t>M->hvT)for(int i=0;i<2;i++){Fr F,B;pPair(q,i,v->p,0,v->p.y,&F,&B);V3 l=pIn(&F,v->p);float k=-dot(u,F.n);if(l.z<.1f||l.z>45||k<4)continue;float T=l.z/k,x=l.x+dot(u,F.r)*T,y=l.y+dot(u,F.u)*T;if(T>1.6f||x*x+y*y>49)continue;float w=mn(1,DT*10)/mx(T,.12f);v->v=add(u,add(mul(F.r,-x*w),mul(F.u,-y*w)));break;}
  if(q&&!floats(v)&&m->t>M->ptT&&!v->ground&&v->air>.1f)for(int i=0;i<2;i++){V3 d=wv(q->p[i],v->p);float D=len(d);if(D<1e-3f)D=1;float k=dot(u,d)/D,a=-G_*d.y/D,T=a>1?(sq(mx(0,k*k+2*a*D))-k)/a:D/k;if(k<6||D>60||!(T<1.3f))continue;V3 e=sub(add(mul(u,T),V(0,-G_*T*T/2,0)),d);float l=len(e);if(l>8||l<.3f)continue;M->div=m->t;v->fl=0;v->v=add(u,mul(e,-mn(1,DT*8)/mx(T,.12f)));break;}
  PZ z;if(m->t<M->ptT||!pCross(m,M->pp,v->p,&z)){M->pp=v->p;return;}const Fr*A=&z.F,*B=&z.G;int T=!floats(v)&&pDive(B,v->v);V3 nv=T?pFling(A,B,v->v,mine?P->yaw:0):pVec(A,B,v->v);float d=T?ang(matan2(-nv.x,-nv.z)-P->yaw):pTurn(A,B);V3 p=pMap(A,B,v->p);Q4 Q=qOf(pVec(A,B,V(1,0,0)),pVec(A,B,V(0,1,0)),pVec(A,B,V(0,0,1)));
  v->q=qmul(Q,v->q);if(!floats(v)){const VehT*t=VD+v->type;p.y=mx(p.y,(p.y>map.SKY-6&&onSky(p.x,p.z)?map.SKY:ground(p.x,p.z,0))+t->half[1]+t->r);}v->p=M->pp=wrap(p);if(T){M->rt=m->t+2.4f;M->ptT=m->t+.7f;M->div=0;}soft(m,v,5,6);v->v=v->lastV=nv;v->w=pVec(A,B,v->w);v->hitCool=mx(v->hitCool,m->t+.1f);M->hvT=m->t+1;M->near|=4;v->fl=0;v->tw[0]=v->tw[1]=0;if(v->type==V_heli)v->hy=ang(v->hy+d);
  if(mine){P->p=v->p;P->yaw=ang(P->yaw+d);P->mp.turn=ang(P->mp.turn+d);}EV(m,E_warp,v->o,.b=1,.c=T,.v=(u16)(v-m->v),.w=(u16)(i16)(d*10000),.p=v->p,.q=z.F.p);}
static void portFootStep(Match*m,int i){Player*P=m->p+i;MoveP*M=&P->mp;if(!m->mv.open||!P->alive||P->out||P->veh>=0){M->pp=P->p;return;}V3 H=V(0,.9f,0);PZ z;if(len(wv(P->p,M->pp))>20)M->pp=P->p;if(m->t<M->gpT||!pCross(m,add(M->pp,H),add(P->p,H),&z)){M->pp=P->p;return;}
  const Fr*A=&z.F,*B=&z.G;int T=pDive(B,P->v);V3 L=pVec(A,B,look(P->yaw,P->pitch));float d=T?ang(matan2(-L.x,-L.z)-P->yaw):pTurn(A,B);P->p=M->pp=wrap(sub(pMap(A,B,add(P->p,H)),H));P->v=T?pFling(A,B,P->v,P->yaw):pVec(A,B,P->v);P->yaw=ang(P->yaw+d);M->turn=ang(M->turn+d);if(T){P->pitch=cl(masin(L.y),-1.2f,.9f);P->glide=m->t+4;M->gpT=m->t+.6f;P->ground=0;}P->onTrain=0;P->fl=0;EV(m,E_warp,i,.b=0,.c=T,.w=(u16)(i16)(d*10000),.p=P->p,.q=z.F.p);}
// ---- where a shot at a place for one lands. 0: no room
static int treeBy(const Match*m,float x,float z,float r,int rocks){int c=ifl((wr(x)+HALF)/7.5f),e=ifl((wr(z)+HALF)/7.5f);for(int a=-1;a<2;a++)for(int b=-1;b<2;b++){int k=(c+a+SGN)%SGN*SGN+(e+b+SGN)%SGN;for(int q=map.sg[k];q<map.sg[k+1];q++){const Stat*s=map.st+map.sn[q];int p=(int)s->prop;if(p<0||m->gone[p>>5]>>(p&31)&1||(s->k==2&&!rocks))continue;if(dxz(s->x,s->z,x,z)<r+(s->k==2?s->a:0))return 1;}}return 0;}
static int mastBy(float x,float z,float r,float y){for(int i=map.nst;i--;){const Stat*s=map.st+i;if(s->prop>=0)break;if(s->k==0&&s->a==1.1f&&dxz(s->x,s->z,x,z)<r&&y<s->y+s->h+3)return 1;}return 0;}
SF_(float) land(float x,float z,int sky){return sky&&onSky(x,z)?map.SKY:mx(ground(x,z,0),0);}
// where you look: on the ground or a roof, off the wall you point at, or in the open air at the end of its reach
static int mouseAim(Match*m,int i,V3*P){Player*p=m->p+i;V3 o=p->aim.o,d=p->aim.d,N;float R_=90*(1+.35f*R(m,i,C_mag)),tw=fray(m,o,d,R_,R_SOLID,1,&N),tg=groundRay(o,d,R_,1.5f),t=mn(tw,tg);V3 q=add(o,mul(d,t));int sky=q.y>map.SKY-3&&onSky(q.x,q.z),hit=t<R_-.5f;V3 n=V(0,1,0),r=q;if(hit&&tw>=tg&&!sky&&q.y<.6f)return 0;if(hit){if(tw<tg)n=N;else if(!sky)ground(q.x,q.z,&n);if(n.y<.75f){float k=sq(n.x*n.x+n.z*n.z);if(k>.05f)r=add(q,mul(V(n.x/k,0,n.z/k),tw<tg?mn(9,mx(PW+.4f,t*.4f)):PW+.4f));}}
  float g=land(r.x,r.z,sky)+PW-.25f;int up=hit&&n.y>.5f;if(up||r.y<g||(!hit&&r.y-g<6))r.y=up&&tw<tg?mx(g,q.y+PW-.25f):g;*P=r;return 1;}
// right in front of you, both at once: you are turned about. A helicopter's hangs on its flight path
static int airAim(Match*m,int i,Veh*v,V3*P,int*air){V3 u=v->v,f=fwd_(v->q),o=v->p,N=V(0,0,0),n;float us=sq(u.x*u.x+u.z*u.z);if(f.x*f.x+f.z*f.z<.09f)f=look(m->p[i].yaw,0);f=norm(V(f.x,0,f.z));if(us>6&&(u.x*f.x+u.z*f.z)/us>.5f)f=V(u.x/us,0,u.z/us);float max=18+v->speed*.45f,y0=o.y+u.y*mn(1,max/mx(us,8)),tw=fray(m,o,f,max,R_SOLID,1,&N),t=2;if(tw>=max)tw=1e9f;
  for(;t<max&&t<tw;t+=1)if(hfast(o.x+f.x*t,o.z+f.z*t)>o.y)break;int ln=t<max&&t<tw,hit=ln||tw<max;V3 back=mul(f,-1);n=back;if(ln){V3 q;ground(o.x+f.x*t,o.z+f.z*t,&q);if(q.y<.8f)n=q;}else if(hit){if(fab(N.y)<.5f)n=N;t=tw;}else t=max;if(hit){float k=sq(n.x*n.x+n.z*n.z);n=k>.05f&&n.x*f.x+n.z*f.z<0?V(n.x/k,0,n.z/k):back;}
  // back until it stands clear of the slope, of trees and of masts
  float T0=t,x=o.x+f.x*t,z=o.z+f.z*t,g=mx(hfast(x,z),0)+PW-.25f;for(;t>4&&T0-t<(hit?14:40);t-=1){x=o.x+f.x*t;z=o.z+f.z*t;g=mx(hfast(x,z),0)+PW-.25f;if(hit&&g>y0)continue;if(!hit&&(mastBy(x,z,4,y0)||(y0-g<9&&treeBy(m,x,z,4,0))))continue;break;}*P=add(V(x,mx(y0,g),z),mul(n,hit?PW+.4f:0));*air=!hit;return 1;}
// where this flight comes down: the path is run ahead, guided jumps included
static int landing(Match*m,Veh*v,V3*P,V3*n,float*T){V3 p=v->p,u=v->v;const Super*k=v->fl?map.sup+v->fl-1:0;float dt=1/30.f,ft=k?m->t-v->flT:0;int on=k!=0;for(float t=0;t<9;t+=dt){int sky=p.y>map.SKY-1&&onSky(p.x,p.z);float g0=mx(hfast(p.x,p.z),0);if(on){ft+=dt;if(!k->sky&&ft>3&&p.y-g0<6){on=0;u=V(k->ux*20,-6,k->uz*20);}else if(k->sky&&u.y<0&&p.y<map.SKY+5&&onSky(p.x,p.z))u=V(k->ux*20,mx(u.y,-6),k->uz*20);else u=V(k->ux*k->vh,k->vy-G_*ft,k->uz*k->vh);}else u.y-=G_*dt;
    V3 s=mul(u,dt),q=add(p,s),N;float l=len(s);if(l>1e-4f&&((int)(t*30)&3)==0){float w=ray(m,p,mul(s,1/l),l*4,R_SOLID,&N,0);if(w<l*4&&N.y>.6f){V3 e=add(p,mul(s,w/l));if(!(e.y>map.SKY-1)){*P=wrap(e);*n=N;*T=t;return 1;}}}float g=land(q.x,q.z,sky);if(q.y<=g){*n=V(0,1,0);if(!(sky&&onSky(q.x,q.z))&&g>0)ground(q.x,q.z,n);*P=wrap(V(q.x,g,q.z));*T=t;return 1;}p=q;}return 0;}
SF_(float) deckAt(float x,float z,int deck){return deck?onSky(x,z)?map.SKY:-99:ground(x,z,0);}
static int pSet(V3 q,V3 n,V3 f,int deck,V3*P){float k=sq(n.x*n.x+n.z*n.z);k=1/(k>1e-4f?k:1)*(n.x*f.x+n.z*f.z>0?-1:1);n=V(n.x*k,0,n.z*k);V3 p=add(q,mul(n,PW+.4f));float g=deckAt(p.x+n.x*.8f,p.z+n.z*.8f,deck);if(g<.1f)return 0;p.y=g+PW-.25f;*P=p;return 1;}
static int pWall(Match*m,V3 a,V3 e,float M,float*t,V3*n){*t=fray(m,a,e,M,R_STAT,15,n);if(*t>=M||fab(n->y)>=.5f)return 0;n->y=0;return 1;}
static int nearAim(Match*m,int i,Veh*v,V3*P,int*air){*air=0;if(floats(v))return airAim(m,i,v,P,air);V3 d=fwd_(v->q),N,h;if(d.x*d.x+d.z*d.z<.09f)d=look(m->p[i].yaw,0);V3 f=norm(V(d.x,0,d.z)),o=add(v->p,V(0,.45f,0)),back=mul(f,-1);int deck=v->p.y>map.SKY-5&&onSky(v->p.x,v->p.z);float T,R_=8+VD[v->type].half[2]+v->speed*.45f,w;d=norm(d);
  if(!v->ground&&v->air>.15f&&v->p.y-mx(deckAt(v->p.x,v->p.z,deck),0)>1.8f&&landing(m,v,&h,&N,&T)&&T>.2f&&N.y>.75f){*P=add(h,V(0,PW-.25f,0));return 1;}
  int W=pWall(m,o,d,R_,&w,&N);float t=groundRay(o,d,W?w:R_,1.5f);if(W&&t>=w-.5f){V3 q=add(o,mul(d,w));if(q.y-deckAt(q.x,q.z,deck)<7&&pSet(q,N,f,deck,P))return 1;}else if(t<R_&&!deck){V3 q=add(o,mul(d,t)),n;ground(q.x,q.z,&n);if(n.y<.8f&&-(n.x*f.x+n.z*f.z)>.5f&&pSet(q,back,f,deck,P))return 1;}
  float L[90],y=deckAt(o.x,o.z,deck),hT=0,max=90*(1+.35f*R(m,i,C_mag));int nl=0,hit=0;for(float s=1.5f;s<=max&&nl<90;s+=1.5f){float x=o.x+f.x*s,z=o.z+f.z*s,g=deckAt(x,z,deck);if(g<-50)break;V3 a=V(x-f.x*1.5f,mx(y,0)+1.3f,z-f.z*1.5f),e=V(f.x*1.5f,mx(g,0)-mx(y,0),f.z*1.5f);float M=len(e);if(pWall(m,a,mul(e,1/M),M,&w,&N)){hit=pSet(add(a,mul(e,w/M)),N,f,deck,&h);hT=s;break;}if(g-y>2.6f){hit=pSet(V(x,g,z),back,f,deck,&h);hT=s;break;}y=g;L[nl++]=g;}
  if(hit&&hT<=R_+7){*P=h;return 1;}int k0=mn(nl,rnd_(R_/1.5f))-1; // dry ground with nothing right in front of it: near first, then further out
  for(int c=0;c<nl;c++){int j=c<=k0?k0-c:c;if(j<=k0&&j<2)continue;float g=L[j],x=o.x+f.x*(j+1)*1.5f,z=o.z+f.z*(j+1)*1.5f;if(g<.6f||(!deck&&(treeBy(m,x-f.x*2,z-f.z*2,3.4f,1)||treeBy(m,x+f.x*3,z+f.z*3,3.4f,1))))continue;V3 a;if(!pSet(V(x,g,z),back,f,deck,&a))continue;if(!deck&&deckAt(x+f.x*4,z+f.z*4,deck)-g>3){*P=a;return 1;}a.y=g+PW-.25f;*P=a;*air=1;return 1;}
  if(hit)*P=h;return hit;}
// a quick right click puts the orange one (0) where you look, a click held for .2 s or more the blue one (1). The left button while the right one is down: both right in front of you (2). Each stays until its next click
static void portPut(Match*m,int i,int w){Player*P=m->p+i;Veh*v=rideOf(m,i);if(!v||!P->alive||upOf(m,v)!=C_portal)return;P->mp.poN=0;Port*q=m->mv.po+i;V3 a;int air=1;if(!(w==2?nearAim(m,i,v,&a,&air):mouseAim(m,i,&a))){EV(m,E_deny,i,.b=1);return;}a=V(rnd_(wr(a.x)*100)/100.f,rnd_(a.y*100)/100.f,rnd_(wr(a.z)*100)/100.f);
  P->safe=0;int b=w==2?0:1-w;if(w!=2&&q->on>>b&1&&dxz(q->p[b].x,q->p[b].z,a.x,a.z)<2.5f&&fab(q->p[b].y-a.y)<5){a=q->p[b];air=q->air>>b&1;} // near the other one: right into it
  float D=pDep(m,a);if(!q->ob.on){q->ob.on=1;q->ob.o=i;q->on=0;}for(int j=0;j<2;j++)if(w==2||w==j){q->p[j]=a;q->dp[j]=D;q->on|=1<<j;q->air=(q->air&~(1<<j))|air<<j;}touch(q);if(q->on==3)m->mv.open|=1<<i;EV(m,E_portal,i,.b=w==2?1:w,.c=w==2,.p=add(v->p,V(0,.45f,0)),.q=a);}
void moveOrder(Match*m,int i,int act,int arg){if(act==A_PORT&&arg>=0&&arg<3)portPut(m,i,arg);}

// ==== the rope: held, it hooks what you aim at. The heavy end stays, the light one flies. Letting go keeps the speed
#define ROPE 10.f
int roped(Match*m,int i){const Rope*r=m->mv.r+i;return !m->mv.rn||!r->ob.on?0:r->fl&RP_IN?2:1;}
static float bend(float D){return D>190?(D-190)*(D-190)*.0003f:0;} // the picture bends down past 190 m, so sight lines bend with it
static int sees(V3 o,V3 d,float max){float h=sq(d.x*d.x+d.z*d.z);for(float t=2;t<max;t+=t<40?1:2)if(o.y+d.y*t+bend(t*h)<hfast(o.x+d.x*t,o.z+d.z*t))return 0;return 1;}
// masts stand halfway along the roads between bases, with a ring to hook at each of eight arms. Calls it for mast k: the ring e, or 0 when there is no such mast
static int ring(int k,int e,V3*q){int n=0;for(int i=map.nst;i--;){const Stat*s=map.st+i;if(s->prop>=0)return 0;if(s->k!=0||s->a!=1.1f)continue;if(n++!=7-k)continue;if(e<0){*q=V(s->x,s->y,s->z);return 1;}V3 a=map.core[map.link[k*3]],b=map.core[map.link[k*3+1]];float ux_=wr(b.x-a.x),uz_=wr(b.z-a.z),l=1/sq(ux_*ux_+uz_*uz_),c=e&1?-1:1;ux_*=l*c;uz_*=l*c;int h=e>>1;*q=h==0?V(s->x-uz_*16,s->y+26,s->z+ux_*16):h==1?V(s->x+ux_*16,s->y+46,s->z+uz_*16):h==2?V(s->x-uz_*12,s->y+66,s->z+ux_*12):V(s->x+ux_*12,s->y+66,s->z+uz_*12);q->x=wr(q->x);q->z=wr(q->z);return 1;}return 0;}
// only what is under the crosshair or right beside it, and in reach. Nothing there: no hook
static int hookAim(Match*m,int i,Veh*v,Tgt*t,V3*p){V3 o=m->p[i].aim.o,d=m->p[i].aim.d,c=v->p;float GR=95+40*R(m,i,C_cable);Tag a;int ok=tagAim(m,i,o,d,GR+15,2,&a),thing=ok&&(a.t.k==T_UNIT||a.t.k==T_VEH||a.t.k==T_FOOT||a.t.k==T_CORE||a.t.k==T_TRAIN);*t=(Tgt){0,0,0};
  if(!thing&&!(ok&&a.sky)){float yw=matan2(d.x,d.z),pt=masin(d.y),M=1;int f=0; // the rings on the masts first
    for(int k=0;k<8;k++){V3 q;if(!ring(k,-1,&q)||dxz(q.x,q.z,c.x,c.z)>=GR+20)continue;for(int e=0;e<8;e++){ring(k,e,&q);V3 X=wv(q,o);float h=sq(X.x*X.x+X.z*X.z),l=len(wv(q,c));if(l<11||l>GR)continue;float A=ang(matan2(X.x,X.z)-yw),B=matan2(X.y,h)-pt,E=sq(A*A+B*B)/(.05f+1.5f/h);if(E<M&&sees(o,norm(X),l-3)){M=E;*p=q;f=1;}}}if(f)return 1;
    // a tree near the crosshair counts as hit: it is the post you turn around
    float h=sq(d.x*d.x+d.z*d.z);if(h<1e-3f)h=1;float x=d.x/h,z=d.z/h;for(int k=0;k<map.nprop;k++){const Prop*P=map.prop+k;if(P->t!=P_TREE||m->gone[k>>5]>>(k&31)&1)continue;float X=wr(P->x-o.x),Z=wr(P->z-o.z),s=X*x+Z*z;if(s<4||s>GR||(ok&&s>a.D+6))continue;float q=fab(X*z-Z*x)/(1+s*.03f);if(q>=M)continue;float g=hfast(P->x,P->z),y=o.y+d.y/h*s-g,l=dxz(P->x,P->z,c.x,c.z);if(y>-1&&y<P->h+1+s*.02f&&l>6&&l<GR-5){M=q;*p=V(P->x,g+2.5f,P->z);f=1;}}if(f)return 1;}
  if(!ok)return 0;float D=len(wv(a.p,c));if(D>=GR||D<=(thing?4:7))return 0;*p=wrap(a.p);if(thing)*t=a.t;return 1;}
static int endAt(Match*m,const Rope*r,V3*p){Tgt t=r->t;if(!t.k){*p=r->p;return 1;}if(t.k==T_VEH){const Veh*v=m->v+t.i;if(!v->ob.on||v->gen!=t.g)return 0;*p=v->p;return 1;}if(t.k==T_FOOT){const Player*P=m->p+t.i;if(!P->alive||P->out)return 0;*p=add(P->p,V(0,P->veh>=0?.3f:1.1f,0));return 1;}return tagSpot(m,t,p);}
static void letGo(Match*m,int i){Rope*r=m->mv.r+i;if(!r->ob.on)return;Veh*v=rideOf(m,i);if(v&&r->fl&RP_HOP&&v->ground&&!floats(v))v->v.y=mx(v->v.y,6);r->ob.on=0;touch(r);m->mv.rn--;m->p[i].mp.grT=m->t+.4f;EV(m,E_unhook,i);}
static void hook(Match*m,int i,Veh*v){Rope*r=m->mv.r+i;Tgt t;V3 p;if(r->ob.on||m->t<m->p[i].mp.grT||!hookAim(m,i,v,&t,&p)){EV(m,E_unhook,i,.b=1);return;}m->p[i].safe=0;u16 ve=r->ob.ver+1;zero(r,sizeof*r);r->ob=(Obj){ve,1,i};r->t=t;r->p=p;r->n0=m->n;r->v=v-m->v;r->vg=v->gen;m->mv.rn++;V3 B=p;endAt(m,r,&B);r->L=len(wv(B,v->p));if(v->ground&&!floats(v)&&p.y-v->p.y>7)v->v.y+=5.5f;EV(m,E_hook,i,.b=t.k,.v=t.i,.p=B);}
// one end of it. M: how heavy, INF can't be moved. go: it can
#define INF_ 1e9f
typedef struct{float M;V3 v;Veh*c;Player*f;Unit*e;int go,ours;}End;
static End carEnd(Match*m,Veh*v,int o){if(guarded(m,v)&&v->o!=o)return(End){.M=INF_,.v=v->v};return(End){.M=VD[v->type].mass,.v=v->parked?V(0,0,0):v->v,.c=v,.go=1,.ours=!m->pred||v->o==m->me};}
static End endOf(Match*m,Tgt t,int o){if(t.k==T_VEH)return carEnd(m,m->v+t.i,o);if(t.k==T_FOOT){Player*P=m->p+t.i;Veh*v=rideOf(m,t.i);if(v)return carEnd(m,v,o);return(End){.M=90,.v=P->v,.f=P,.go=!(m->t<P->safe&&o!=t.i),.ours=!m->pred||t.i==m->me};}
  if(t.k==T_UNIT){Unit*e=m->u+t.i;float w=UD[e->type].spd>0?UD[e->type].mass*1000:INF_;return(End){.M=w,.v=V(e->vx,0,e->vz),.e=e,.go=w<INF_,.ours=!m->pred};}return(End){.M=INF_};}
static void go(Match*m,End*b,V3 d,float x,V3 n){if(!b->ours)return;if(b->c){Veh*v=b->c;if(v->parked){if(x<.5f)return;v->parked=0;v->still=0;}if(x>1)v->fl=0;soft(m,v,2,6);v->v=add(v->v,d);}
  else if(b->f){Player*P=b->f;P->onTrain=0;P->fl=0;P->v=add(P->v,d);if(d.y>.05f||len(d)>.4f)P->ground=0;P->glide=mx(P->glide,m->t+2.5f);}else if(b->e){float q=mn(x,15*DT);b->e->x=wr(b->e->x+n.x*q);b->e->z=wr(b->e->z+n.z*q);}}
// turns the speed and the vehicle together
static void spin(Veh*v,V3 t,float M){V3 u=v->v;float th=cl(matan2(u.z*t.x-u.x*t.z,u.x*t.x+u.z*t.z),-M,M),c=mcos(th),s=msin(th);v->v=V(u.x*c+u.z*s,u.y,-u.x*s+u.z*c);turnBy(v,th);}
// taut from the first moment: it never gets longer, it turns your speed around the anchor, none lost, and winds itself in to ROPE metres, past the anchor on the side you are on. Then it only holds.
// A low anchor is a post: the turn is flat. Under a high one you hang and swing
static void rope(Match*m,int i,const In*in){Rope*r=m->mv.r+i;Player*P=m->p+i;Veh*v=rideOf(m,i);V3 A,B;if(!r->ob.on)return;if(!v||v-m->v!=r->v||v->gen!=r->vg||!P->alive||!alive(m,i)||!endAt(m,r,&B)){letGo(m,i);return;}if(m->n-r->n0<6)return;A=v->p;const V3 cam=P->aim.d;const float cap=m->t<v->punT?mx(46,v->mv.pcap):46;int kl=kk_(K_L),kr=kk_(K_R);
  V3 d=wv(B,A);float D0=mx(.01f,len(d)),H=mx(.01f,sq(d.x*d.x+d.z*d.z));V3 n0=mul(d,1/D0);if(!(r->fl&RP_SET)){r->fl|=RP_SET|(d.y<mx(7,H*.2f)?RP_LOW:0);if(!r->t.k)for(int k=0;k<8;k++){V3 q;if(!ring(k,-1,&q)||dxz(q.x,q.z,B.x,B.z)>=22)continue;for(int e=0;e<8;e++){ring(k,e,&q);if(dxz(q.x,q.z,B.x,B.z)<1&&fab(q.y-B.y)<1)r->fl|=RP_ND;}}}
  int low=r->fl&RP_LOW;float D=low?H:D0;V3 n=low?V(d.x/H,0,d.z/H):n0;End a=carEnd(m,v,i),b=endOf(m,r->t,i);float sh=b.M==INF_?1:b.M/(a.M+b.M);V3 rel=sub(a.v,b.v);float k=dot(rel,n),sp=len(rel);int fix=sh>.85f&&len(b.v)<2;const V3 Z=V(0,0,0);
  if(k>6)r->fl|=RP_GO;if(!(r->fl&RP_IN)&&D<(sh>.5f?ROPE:8)&&!(low&&D0>ROPE+4&&!v->ground)){r->fl|=RP_IN;touch(r);if(sh<=.6f&&b.go&&k>0){go(m,&b,mul(n,k*(1-sh)),0,mul(n,-1));go(m,&a,mul(n,-k*sh),2,Z);}}int inn=r->fl&RP_IN;
  r->L=mx(8,r->fl&RP_L0?mn(r->L,D):D);r->fl|=RP_L0;if(b.c&&sh<1&&b.ours)b.c->hitCool=mx(b.c->hitCool,m->t+.4f);v->hitCool=mx(v->hitCool,m->t+.4f);V3 g=Z;
  if(!inn&&sh>.02f&&dot(a.v,n0)<44){V3 p=n0;if(low&&sh>.5f&&D>1){V3 Q=V(-n.z,0,n.x);float ms=k>1?-dot(rel,Q)*D/k:0;int sd=kl!=kr&&fab(ms)<6?kl?1:-1:r->fl&RP_SDP?1:r->fl&RP_SDM?-1:0;if(!sd){float s=ms!=0?ms:-dot(rel,Q);sd=s>0?-1:1;}r->fl=(r->fl&~(RP_SDP|RP_SDM))|(sd>0?RP_SDP:RP_SDM);p=norm(add(d,mul(Q,sd*(ROPE-1))));
      if(k>1&&sp>8&&(fab(ms)<ROPE-2||ms*sd>0))spin(v,V(p.x,0,p.z),5*DT);
      // the nose follows the pull
      else if(v->ground&&sp>8){V3 u=v->v,f=fwd_(v->q);float th=matan2(f.z*u.x-f.x*u.z,f.x*u.x+f.z*u.z);if(fab(th)<2)turnBy(v,cl(th,-4*DT,4*DT));}}
    // a swing point is passed underneath, or on the side you are on
    else if(!low&&r->fl&RP_ND){V3 Q=sub(rel,mul(n,k));if(len(Q)<6)Q=add(V(0,-1,0),mul(n,n.y));p=norm(add(d,mul(norm(Q),ROPE-1)));}
    g=mul(p,(low&&sh>.5f?mx(60,1.7f*(sp*sp-k*k)/D):60)*sh*DT);if(low&&sh>.5f&&k<0)g=add(g,mul(n,-k*2.5f*DT));}
  if(!v->ground&&sh>.4f){if(!low||!inn)g.y+=G_*(inn?.3f:.6f)*DT;if(!low){g.x+=cam.x*12*DT;g.z+=cam.z*12*DT;}if(!floats(v))v->mv.rt=inn&&(kk_(K_B)||kl||kr)?0:m->t+.4f;}
  if(sh>.4f){V3 u=v->v,w=add(u,g);float l=len(w),c=mx(cap,len(u)-20*DT);if(l>c)g=sub(mul(w,c/l),u);}if(len(g)>0)go(m,&a,g,2,Z);
  // taut
  V3 u=v->v;float o=-dot(sub(u,b.v),n),rv=r->rv=inn||!fix?0:o>-r->rv-1.5f?mn(16,r->rv+45*DT):r->rv;
  if(D>=r->L-.05f&&o>-rv){if(!fix){float x=o+cl((D-r->L)*3,0,8);v->v=add(u,mul(n,x*sh));if(b.go)go(m,&b,mul(n,-x*(1-sh)),(1-sh)*34*DT,mul(n,-1));}
    else if(low){float q0=mx(0,-o),l=sq(mx(0,u.x*u.x+u.z*u.z-q0*q0));if(l>.5f){u.x-=n.x*q0;u.z-=n.z*q0;float tx=u.x+n.x*mx(0,o),tz=u.z+n.z*mx(0,o),t=sq(tx*tx+tz*tz);if(t<l*.12f){V3 Q=V(-n.z,0,n.x);float q=kl!=kr?kl?-1:1:dot(cam,Q)<0?-1:1;tx=Q.x*q;tz=Q.z*q;t=1;}tx/=t;tz/=t;
        // turned, at most so fast; what is left over the rope pays out
        float full=matan2(u.z*tx-u.x*tz,u.x*tx+u.z*tz),M=mx(7,l/r->L*1.3f)*DT,th=cl(full,-M,M),c=mcos(th),q=msin(th),l2=l>cap?mx(cap,l-20*DT)/l:1,x=(u.x*c+u.z*q)*l2,z=(-u.x*q+u.z*c)*l2;if(fab(full)>M)r->L=mx(r->L,mn(D,40));else{float e=mx(rv,cl((D-r->L)*4,0,6));x+=n.x*e;z+=n.z*e;}
        float lq=sq(x*x+z*z),cq=mx(cap,l-20*DT);if(lq>cq){x*=cq/lq;z*=cq/lq;}v->v=V(x,u.y,z);turnBy(v,th);r->fl|=RP_HOP;}}
    else{V3 t=add(u,mul(n,o));float lt=len(t),ex=o<0?0:mx(0,o-G_*1.5f*DT),e=mx(rv,cl((D-r->L)*4,0,6)),cq=mx(cap,len(u)-20*DT),want=mn(sq(lt*lt+ex*ex),cq);V3 q=add(mul(t,lt>.5f?want/lt:1),mul(n,e));float lq=len(q);if(lq>cq)q=mul(q,cq/lq);v->v=q;}}
  else if(low&&!inn&&k>10)r->fl|=RP_HOP;
  if(b.go&&sh<1&&!inn)go(m,&b,mul(n0,-mn(1,mx(0,34+dot(b.v,n0))*.1f)*70*(1-sh)*DT),(1-sh)*34*DT,mul(n0,-1)); // a light one comes to you
  if(!m->pred&&r->t.k==T_VEH){Veh*w=m->v+r->t.i;if(w->o!=i&&!guarded(m,w)){Player*Q=m->p+w->o;w->by=Q->hitBy=i;w->byT=Q->hitT=m->t;w->bySq=Q->hitSq=0;}}}

// ==== the fist: hold the left button to charge, let go to fly. While it cools down the button fires the gun
int punching(Match*m,int i){const Veh*v=rideOf(m,i);return v&&v->mv.pw==2;}
static int canPunch(Match*m,int i,const Veh*v){const Player*P=m->p+i;return v&&P->alive&&!P->out&&!v->mv.pw&&m->t>=P->mp.puT&&upOf(m,v)==C_grapple;}
static int fireBy(Match*m,int i,const In*in){Veh*v=rideOf(m,i);if(!v)return 2;if((m->p[i].mp.poN||kk_(K_ALT))&&upOf(m,v)==C_portal)return 3;return !kk_(K_ZOOM)&&canPunch(m,i,v)&&!gunDown(m,i)?1:2;}
int punchHolds(Match*m,int i,const In*in){if(!kk_(K_FIRE))return 0;int f=m->p[i].mp.fk?m->p[i].mp.fk:fireBy(m,i,in);return f==3||(f==1&&!kk_(K_ZOOM));}
SF_(float) mix(float a,float b,float c){return a+(b-a)*c;}
static void fist(Match*m,int i,Veh*v){MoveV*M=&v->mv;Player*P=m->p+i;V3 u=v->v,d=P->aim.d;
  if(M->pw==1){float c=cl((m->n-M->pwN+1)*DT,0,1);M->e=d;if((int)(M->c*8)<(int)(c*8))EV(m,E_charge,i,.v=(u16)(c*100));M->c=c;if(P->mp.fk==0){M->pw=2;M->pwN=m->n;M->was=0;P->mp.puD=mix(1.5f,4,c)*cdOf(m,i);P->mp.puT=m->t+P->mp.puD;v->fl=0;v->tw[0]=v->tw[1]=0;soft(m,v,2,6);}}
  else if(M->pw==2){float t=(m->n-M->pwN)*DT,c=M->c;if(!floats(v))M->rt=m->t+1.2f;if(t<WIND)M->e=norm(v->ground?V(d.x,mx(d.y,.12f),d.z):d);
    else{float k=cl((t-WIND)/HIT,0,1),k0=cl((t-DT-WIND)/HIT,0,1),s=k*k*(3-2*k),s0=M->was?k0*k0*(3-2*k0):0;if(s0<1){V3 e=M->e;if(!M->was){float q=dot(u,e),l=len(u);M->w=add(mul(e,mx(q,mn(mix(46,72,c),mx(q,l*(.3f+.5f*c))+mix(7,38,c)))),mul(sub(u,mul(e,q)),1-.75f*c));v->punT=m->t+HIT+.4f+c;M->pcap=mx(46,len(M->w));M->was=1;}
        V3 q=add(u,mul(sub(M->w,u),(s-s0)/(1-s0)));if(s0<.5f&&s>=.5f)EV(m,E_punch,i,.v=(u16)(c*100),.p=v->p,.q=q);v->v=v->lastV=q;}if(t>WIND+HIT+BACK)M->pw=0;}}
  if(m->t<v->punT){v->hitCool=mx(v->hitCool,m->t+.3f);float l=len(u);if(l>18){V3 q=add(v->p,mul(u,2.5f/l));Tgt L[24];int n=foes(m,i,q.x,q.z,4,F_ALL,L,24);for(int j=0;j<n;j++){V3 p;float r;if(!spot(m,L[j],&p,&r)||dxz(p.x,p.z,q.x,q.z)>=r+3.2f||fab(p.y-q.y)>=4)continue;v->punT=0;area(m,i,q,7,l*(1.6f+1.6f*M->c)*atkOf(m,i)*(1+.6f*R(m,i,C_ram)),0,SR_CARD);EV(m,E_slam,i,.v=700,.p=q);break;}}}}

// every vehicle of i that is loose or driven. v: the one i sits in
static void owned(Match*m,int i,Veh*v){for(int k=0;k<NV;k++){Veh*w=m->v+k;if(!w->ob.on||w->o!=i||w->parked||(m->pred&&w!=v))continue;if(w!=v)w->mv.pw=0;if(m->mv.open||w->mv.rt>0)portVeh(m,w,w==v);if(m->nice||w->mv.ic){iceEnds(m,w);if(w->ob.on)iceRam(m,w);}}}
// ==== one player's step, after everything moved
void moveStep(Match*m,int i,const In*in){Player*P=m->p+i;MoveP*C=&P->mp;Veh*v=rideOf(m,i);int up=v&&P->alive?upOf(m,v):0,alt=kk_(K_ALT);
  if(!kk_(K_FIRE))C->fk=0;else if(!C->fk){C->fk=fireBy(m,i,in);if(C->fk==1){P->safe=0;v->mv.pw=1;v->mv.pwN=m->n;v->mv.c=0;}else if(C->fk==3){portPut(m,i,2);C->alt=alt;}}else if(C->fk==1&&kk_(K_ZOOM)){C->fk=2;if(v&&v->mv.pw==1)v->mv.pw=0;}
  if(kk_(K_REFL)&&!C->refl)portPut(m,i,2);C->refl=kk_(K_REFL);
  if(v){if(up!=C_grapple)v->mv.pw=0;else if(v->mv.pw||m->t<v->punT)fist(m,i,v);}
  if(alt&&!C->alt){if(up==C_grapple)hook(m,i,v);if(up==C_portal)C->poN=m->n+!m->n;}
  if(!alt){if(m->mv.r[i].ob.on)letGo(m,i);if(C->poN){if(up==C_portal)portPut(m,i,m->n-C->poN>12);C->poN=0;}}C->alt=alt;
  if(m->mv.rn)rope(m,i,in);portFootStep(m,i);iceLay(m,i,v,up==C_ice&&alt,in);
  owned(m,i,v);}
// ==== what goes on by itself
void moveWorld(Match*m){iceWorld(m);if(m->pred)return;MoveW*M=&m->mv;
  for(int i=0;i<NP;i++){Player*P=m->p+i;if(P->alive&&!P->out)continue;letGo(m,i);P->mp.lay=P->mp.fk=P->mp.alt=0;P->mp.poN=0;owned(m,i,0);} // the dead don't get a step of their own
  if((m->n&15)==0)for(int i=0;i<NP;i++)if(!alive(m,i)){if(M->po[i].ob.on){M->po[i].ob.on=M->po[i].on=0;touch(M->po+i);M->open&=~(1<<i);}if(M->r[i].ob.on)letGo(m,i);}
  if(M->rn&&m->n%24==0)for(int i=0;i<NP;i++){const Rope*r=M->r+i;int n=R(m,i,C_gyank);Tgt t=r->t;if(r->ob.on&&n&&(t.k==T_UNIT||t.k==T_VEH||t.k==T_FOOT)&&owner(m,t)!=i)deal(m,i,t,16*n*atkOf(m,i),SR_CARD);}
  // units march through too
  if(M->open&&(m->n&1))for(int o=0;o<NP;o++)if(M->open>>o&1)for(int k=0;k<2;k++){V3 c=M->po[o].p[k];NEARU(m,c.x,c.z,5,q){Unit*e=m->u+q;float x=ux(m,e),z=uz(m,e);if(e->o==NEU||UD[e->type].air||e->type==U_boss||e->hp<=0||dxz(x,z,c.x,c.z)>4)continue;int b=0;for(int j=0;j<16;j++)b|=M->wu[j].u==q&&M->wu[j].g==e->gen&&m->t<M->wu[j].t;if(b)continue;V3 p=V(x,e->y+1,z),u=V(e->vx,0,e->vz);if(!portNear(m,&p,&u))continue;
      M->wu[M->wn&15].u=q;M->wu[M->wn&15].g=e->gen;M->wu[M->wn++&15].t=m->t+4;offRail(m,q);float t=DT*(m->n-e->sln);e->x=wr(p.x-e->vx*t);e->z=wr(p.z-e->vz*t);e->y=p.y-1;float D=1e9f,X,Z;for(int w=0;w<250&&laneAt(m,e->o,e->to,w,&X,&Z);w++){float l=dxz(X,Z,p.x,p.z);if(l<D){D=l;e->wp=w;}}EV(m,E_warp,o,.b=2,.v=q,.p=p);}}}
