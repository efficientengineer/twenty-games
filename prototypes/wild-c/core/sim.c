// The rules: roll, punch, hook. Damage makes you fly further, a pit or the sky takes a life. Same numbers as ../wild-smash unless a line says otherwise
#include "sim.h"
#define G_ 13.f
World W_;TLS_ float SIZE=TS,HALF=TS/2;
static void size_(const Match*m){SIZE=TS*m->K;HALF=SIZE/2;}
// ==== the world
int world_init(const void*f,u32 len){const u32*h=f;const u8*b=f;World*w=&W_;if(len<256||h[0]!=0x31574c57||h[1]!=16)return 0;
#define S(i) ((const void*)(b+h[4+(i)*2]))
#define L(i) h[5+(i)*2]
  w->H=S(0);w->sf=S(1);w->pit=S(2);w->st=S(3);w->ring=S(4);w->sup=S(5);w->col=S(6);w->name=S(7);w->part=S(8);w->vtx=S(9);w->idx=S(10);w->roof=*(const float*)S(11);w->adv=S(12);w->font=S(13);w->pond=S(14);w->leg=S(15);
  w->npit=L(2)/20;w->nst=L(3)/24;w->nring=L(4)/12;w->nsup=L(5)/36;w->npart=L(8)/32;w->nvtx=L(9)/16;w->nidx=L(10)/2;w->npond=L(14)/12;
  for(int i=0;i<w->npit;i++){float s=w->pit[i].s;w->ps[i][0]=msin(s);w->ps[i][1]=mcos(s);w->ps[i][2]=msin(2*s);w->ps[i][3]=mcos(2*s);}
  // which pit can reach into a square of 10 m: never more than one
  for(int i=0;i<GN*GN;i++){w->pitc[i]=-1;float B=0;for(int k=0;k<w->npit;k++){const Pit*p=w->pit+k;float d=dxz((i/GN+.5f)*10-160,(i%GN+.5f)*10-160,p->x,p->z)-p->r*(1+p->k*1.6f)-14;if(d<B){B=d;w->pitc[i]=k;}}}
  // and which super jumps have their run-up there
  for(int i=0;i<w->nsup&&i<32;i++){const Super*s=w->sup+i;for(float a=-s->l-4;a<=4;a+=2)for(float b=-s->w-2;b<=s->w+2;b+=2){float x=tw(s->x+s->ux*a-s->uz*b),z=tw(s->z+s->uz*a+s->ux*b);w->supc[(int)((x+160)*.1f)%GN*GN+(int)((z+160)*.1f)%GN]|=1u<<i;}}
  for(int pass=0;pass<2;pass++){for(int i=0;i<w->nst;i++){const Still*s=w->st+i;float R=s->r+2;for(int x=ifl((s->x-R+160)*.1f);x<=ifl((s->x+R+160)*.1f);x++)for(int z=ifl((s->z-R+160)*.1f);z<=ifl((s->z+R+160)*.1f);z++){int k=(x+GN)%GN*GN+(z+GN)%GN;if(pass)w->sn[--w->sg[k]]=i;else w->sg[k]++;}}
    if(!pass){int s=0;for(int i=0;i<=GN*GN;i++){s+=w->sg[i];w->sg[i]=s;}if(s>512)return 0;}}
  // small things: from the place alone, so everybody has the same
  for(int i=0;i<4096;i++){u32 h=(i*7919u+13)*2654435761u;h^=h>>15;h*=2246822519u;h^=h>>13;float x=(i/64)*5-160+1+(h&255)*.0117f,z=(i%64)*5-160+1+(h>>8&255)*.0117f,r=(h>>16&63)/63.f;int k=h>>22&15,sf=w->sf[((int)((z+160)*.4f)&127)*128+((int)((x+160)*.4f)&127)]&3,t=sf==0?0:k<3?T_PEBBLE:sf==3?k<5?T_SHROOM:k<9?T_FLOWER:0:k<5?T_PEBBLE:0;w->det[i].t=0;if(!t||pitAt(x,z,2.5f)>=0||w->supc[(int)((x+160)*.1f)%GN*GN+(int)((z+160)*.1f)%GN])continue;int ok=1;for(int q=0;q<w->nst;q++)ok&=dxz(x,z,w->st[q].x,w->st[q].z)>w->st[q].r+1.5f;if(!ok)continue;
    w->det[i].t=t;w->det[i].c=h>>26&3;w->det[i].x=x;w->det[i].z=z;w->det[i].r=t==1?.25f+.75f*r*r:t==2?.45f+.65f*r:.5f;w->det[i].h=t==2?1+2.2f*r:2+1.6f*r;w->det[i].y=ground(x,z,0)+(t==1?w->det[i].r*.3f:0);}
  for(int e=0;e<w->npond;e++)for(int q=0;q<4096;q++)if(dxz(w->det[q].x,w->det[q].z,w->pond[e].x,w->pond[e].z)<7)w->det[q].t=0;
  return 1;}
#undef S
#undef L
#define N_ 128
#define hat(i,j) (W_.H[((j)&127)*N_+((i)&127)]*(1/512.f))
SF_(float) crom(float a,float b,float c,float d,float t){return b+.5f*t*(c-a+t*(2*a-5*b+4*c-d+t*(3*(b-c)+d-a)));}
SF_(float) crd(float a,float b,float c,float d,float t){return .5f*(c-a+t*(2*(2*a-5*b+4*c-d)+t*3*(3*(b-c)+d-a)));}
// the ground, smooth. Under a pit it goes on: whether there is a hole, ask pitAt
float ground(float x,float z,V3*n){float fx=(x+160)*.4f,fz=(z+160)*.4f;int i=ifl(fx),j=ifl(fz);float u=fx-i,v=fz-j,r[4],d[4];for(int k=0;k<4;k++){float a=hat(i-1,j-1+k),b=hat(i,j-1+k),c=hat(i+1,j-1+k),e=hat(i+2,j-1+k);r[k]=crom(a,b,c,e,u);if(n)d[k]=crd(a,b,c,e,u);}
  if(n)*n=norm(V(-crom(d[0],d[1],d[2],d[3],v)*.4f,1,-crd(r[0],r[1],r[2],r[3],v)*.4f));return crom(r[0],r[1],r[2],r[3],v);}
float hfast(float x,float z){float fx=(x+160)*.4f,fz=(z+160)*.4f;int i=ifl(fx),j=ifl(fz);float u=fx-i,v=fz-j,a=hat(i,j),b=hat(i,j+1);return(a+(hat(i+1,j)-a)*u)*(1-v)+(b+(hat(i+1,j+1)-b)*u)*v;}
// how far a pit reaches towards (c,s)
static float pitR(int i,float c,float s){const Pit*p=W_.pit+i;const float*q=W_.ps[i];return p->r*(1+p->k*(2*s*c*q[1]+(c*c-s*s)*q[0])+.6f*p->k*(s*(3-4*s*s)*q[3]+c*(4*c*c-3)*q[2]));}
// the pit at a place, or one less than o metres from it. -1: none
int pitAt(float x,float z,float o){x=tw(x);z=tw(z);int i=W_.pitc[(int)((x+160)*.1f)%GN*GN+(int)((z+160)*.1f)%GN];if(i<0)return -1;float X=tw(x-W_.pit[i].x),Z=tw(z-W_.pit[i].z),d=sq(X*X+Z*Z);if(d<.01f)return i;return d<pitR(i,X/d,Z/d)+o?i:-1;}
float rnd(Match*m){return rnd_u(&m->rs);}
void ev(Match*m,int k,int a,int b,float v,V3 p,V3 q){m->ev[m->nev++%NEV]=(Ev){k,0,a,b,v,p,q};}
static int tile(const Match*m,float x,float z){int K=m->K;return((ifl(x/TS+.5f)%K+K)%K*K+(ifl(z/TS+.5f)%K+K)%K)*64;}
int gone_(const Match*m,float x,float z,int i){i+=tile(m,x,z);return m->gone[i>>5]>>(i&31)&1;}
// ---- sizes. Same game at each: a big one is faster over the ground but slow for its size, reaches further and weighs more
const float NEED[5]={0,110,600,2200,12000},BASE[4]={.08f,.8f,8,64},LEAST[4]={0,1.2f,4,25},TOUGH[4]={0,140,300,500};
static float sizeOf(const Ball*b){int k=b->st;return BASE[k]*(1+(k?.5f:1)*cl((b->mass-NEED[k])/(NEED[k+1]-NEED[k]),0,1));}
static void setS(Ball*b,float s){b->s=s;if(s==1)b->vs=b->ls=b->tp=b->js=1;else{
  // the middle is the fastest, as with animals. And time runs slower for the big, as when a model is filmed to look full size
  b->vs=s<1?s:mpow(s,-.32f);b->js=s<1?mpow(s,.6f):b->vs;b->tp=s<1?1:mpow(s,-.35f);b->ls=s<1?mpow(s,.6f):mn(5,mpow(s,.4f));}}
void m_size(Match*m,int i,int st,float mass){Ball*b=m->b+i;b->st=st;b->mass=mass;setS(b,sizeOf(b));}
// a pit only counts for those it can swallow
int pitB(const Ball*b,float x,float z,float o){int i=pitAt(x,z,o);return i>=0&&b->s>1.8f&&W_.pit[i].r*.95f<BR*b->s?-1:i;}
// everybody near: the small from the grid, the big from their list, by their skin
int near_(Match*m,float x,float z,float R,i16*L,int cap){int n=0;FORNEAR(m,x,z,R,q)if(n<cap&&m->b[q].s<2)L[n++]=q;if(m->nb)FORBIG(m,x,z,R,q){if(n<cap&&m->b[q].on&&dxz(m->b[q].p.x,m->b[q].p.z,x,z)<R+m->b[q].s*BR+7)L[n++]=q;}FORHUGE(m,q)if(n<cap&&dxz(m->b[q].p.x,m->b[q].p.z,x,z)<R+m->b[q].s*BR+7)L[n++]=q;return n;}
// a big one rests on the mean of what is under it
static float under(const Ball*b,float x,float z,V3*n){if(b->s<2)return ground(x,z,n);float r=b->s*BR*.55f,h[8],s=2*hfast(x,z);for(int k=0;k<8;k++){static const float C8[8]={1,.7071f,0,-.7071f,-1,-.7071f,0,.7071f};s+=h[k]=hfast(x+C8[k]*r,z+C8[(k+6)&7]*r);}
  if(n){float gx=(h[0]-h[4])+.7071f*(h[1]-h[3]+h[7]-h[5]),gz=(h[2]-h[6])+.7071f*(h[1]-h[7]+h[3]-h[5]);*n=norm(V(-gx/(4*r),1,-gz/(4*r)));}return s*.1f;}
// scrap. Crumbs are too small for the big, a lump too big for the small
int eats(const Ball*b,float v){return v>0&&v<=NEED[b->st+1]*.3f&&v>=LEAST[b->st];}
static void shed(Match*m,V3 p,float R,float v,int n,int c){for(int k=0;k<n;k++){float x=p.x,z=p.z;for(int q=0;q<8;q++){float a=rnd(m)*6.283f,r=R*(.4f+rnd(m));x=wr(p.x+mcos(a)*r);z=wr(p.z+msin(a)*r);if(pitAt(x,z,2)<0)break;R*=1.15f;}Orb*o=m->orb+NWORB+m->od++%(NORB-NWORB);*o=(Orb){x,hfast(x,z),z,v/n,m->t+45,c};}}
static void lay(Match*m,int k){float v=k%2500==0?250:k%400==0?40:k%40==0?6:1;for(int q=0;q<9;q++){float x=(rnd(m)-.5f)*SIZE,z=(rnd(m)-.5f)*SIZE;
    // most crumbs lie where the small are
    const Ball*b=m->b+(int)(rnd(m)*m->np);if(v<2&&k%4&&b->on&&!b->st){float a=rnd(m)*6.283f,r=5+rnd(m)*30;x=wr(b->p.x+mcos(a)*r);z=wr(b->p.z+msin(a)*r);}if(pitAt(x,z,3)<0){m->orb[k]=(Orb){x,hfast(x,z),z,v,0,-1};return;}}}
static void orbs(Match*m){int G=m->gn;if(m->n%4==0){__builtin_memset(m->og,255,G*G*2);for(int k=0;k<NORB;k++){Orb*o=m->orb+k;if(k<m->nw){if(o->v<=0&&m->t>o->t)lay(m,k);}else if(k<NWORB||m->t>o->t)o->v=0;if(o->v<=0)continue;int c=(int)((o->x+HALF)*.1f)%G*G+(int)((o->z+HALF)*.1f)%G;m->onx[k]=m->og[c];m->og[c]=k;}}
  for(int i=0;i<m->np;i++){Ball*b=m->b+i;if(!b->on)continue;
    if(((m->n+i)&1)==0){float R=BR*b->s+1.7f*b->ls;int r=1+(int)(R*.1f),X=(int)((b->p.x+HALF)*.1f)+G,Z=(int)((b->p.z+HALF)*.1f)+G;for(int a=-r;a<=r;a++)for(int c=-r;c<=r;c++)for(int k=m->og[(X+a)%G*G+(Z+c)%G];k>=0;k=m->onx[k]){Orb*o=m->orb+k;if(!eats(b,o->v)||(o->c==i&&m->t<o->t-33)||fab(o->y-b->p.y)>R+2||dxz(o->x,o->z,b->p.x,b->p.z)>R)continue;b->mass+=o->v;b->pct=mx(0,b->pct-40*o->v/(NEED[b->st+1]-NEED[b->st]));ev(m,E_EAT,i,o->c,o->v,V(o->x,o->y,o->z),b->p);o->v=0;o->t=m->t+18+rnd(m)*20;}}
    if(b->st<TOP&&b->mass>=NEED[b->st+1]){b->st++;b->pct*=.5f;b->safeT=m->t+1.5f;ev(m,E_GROW,i,b->st,b->st,b->p,b->p);}
    // the big leak: what falls off feeds those who follow
    if(b->st){float d=b->mass*(b->st>2?.004f:.007f)*DT;static const float LK[4]={0,2,9,60};static const u8 LN[4]={1,1,2,8};if(b->mass-d>NEED[b->st]){b->mass-=d;b->leak+=d;}if(b->leak>LK[b->st]){shed(m,sub(b->p,mul(b->v,.1f)),BR*b->s*1.6f,b->leak,LN[b->st],i);b->leak=0;}}
    float w=sizeOf(b);if(fab(w-b->s)>1e-4f)setS(b,fab(w-b->s)<.002f*w?w:b->s+(w-b->s)*3*DT);}
  if(m->n%30==0)m->gone[(int)(rnd(m)*m->K*m->K*2)]=0;}
static void letGo(Match*m,int i,int snap);
// too much damage: a big one breaks down to the size below
static void crack(Match*m,int i){Ball*b=m->b+i;float k=NEED[b->st-1]+.4f*(NEED[b->st]-NEED[b->st-1]);shed(m,b->p,BR*b->s*1.3f,b->mass-k,b->st>2?60:b->st>1?26:12,i);b->mass=k;b->st--;b->pct=50;b->leak=0;b->safeT=m->t+2;b->pw=0;ev(m,E_BREAK,b->by,i,b->st,b->p,b->v);}
// along a line: the ground, a pit's wall, or something still. 1: hit, *t how far
int rayWorld(V3 o,V3 d,float max,const Match*m,float*T){float best=max,a=0;int hit=0;for(float t=.5f;t<max;t+=t<40?1:2){float x=o.x+d.x*t,z=o.z+d.z*t,y=o.y+d.y*t;if(y>60&&d.y>=0)break;if(y<hfast(x,z)&&(y<LOW||pitAt(x,z,0)<0)){float b=t;for(int k=0;k<7;k++){float c=(a+b)*.5f;V3 q=add(o,mul(d,c));if(q.y<hfast(q.x,q.z)&&pitAt(q.x,q.z,0)<0)b=c;else a=c;}best=b;hit=1;break;}a=t;}
  for(int i=0;i<W_.nst;i++){const Still*s=W_.st+i;float X=tw(s->x-o.x),Z=tw(s->z-o.z),h=d.x*d.x+d.z*d.z;if(h<1e-6f)continue;float k=(X*d.x+Z*d.z)/h,c=(X-d.x*k)*(X-d.x*k)+(Z-d.z*k)*(Z-d.z*k),r=s->r+.15f;if(c>r*r)continue;float t=k-sq((r*r-c)/h);if(t<0||t>=best)continue;float y=o.y+d.y*t-s->y;if(m&&s->t==0&&gone_(m,o.x+X,o.z+Z,i))continue;if(y<-s->r||y>(s->t==1?s->r:s->h))continue;best=t;hit=2;}
  *T=best;return hit;}
int seen(const Match*m,V3 a,V3 b){V3 d=wv(b,a);float l=len(d),t;return l<2||!rayWorld(a,mul(d,1/l),l-1.5f,m,&t);}
// ---- where a player looks from. The picture uses the same camera, so what is under the crosshair is what the rules see
void aimRay(const Ball*b,V3*o,V3*d){float y=b->in.yaw*(2*PI/65536),p=b->in.pit*(PI/65536),pi=cl(.22f-p,-.1f,1.3f),E=eye_(b->s),D=(7+b->speed/b->vs*.045f)*E,hd=D*mcos(pi)*1.02f;*d=look(y,p);*o=add(V(b->p.x+msin(y)*hd,b->p.y+1.7f*E+msin(pi)*D*.85f,b->p.z+mcos(y)*hd),mul(*d,hd+.6f*b->s));}
// ==== hits
static float late(const Match*m){return 1+mx(0,m->t-300)/240;}
static int guarded(const Match*m,const Ball*b){return m->t<b->safeT;}
// a throw. The more damage, the further
static void throw_(Match*m,int by,int i,V3 d){Ball*b=m->b+i;float k=(.55f+b->pct/75)*late(m),l=len(d)*k;if(l>9){b->pw=0;b->sup=-1;b->stunT=m->t+mn(.12f+l/60,1.1f);b->fly=1;b->ground=0;}b->v=V(b->v.x*.4f+d.x*k,mx(b->v.y*.4f,0)+d.y*k,b->v.z*.4f+d.z*k);b->softT=m->t+3;b->softV=8;b->thT=m->t;if(by>=0){b->by=by;b->hitT=m->t;}ev(m,E_HIT,by,i,l,b->p,d);}
static void fling(Match*m,int by,int i,float dmg,V3 dir,float base){if(by>=0){const Ball*A=m->b+by,*B=m->b+i;float r=A->s/B->s;if(r!=1){dmg*=cl(sq(r),.18f,2);base*=r<1?mx(r,.05f):mn(1+.3f*mln(r),2);}if(B->s!=1)base*=B->s<1?1.25f*B->js:B->vs;}m->b[i].pct+=dmg*1.6f;throw_(m,by,i,mul(dir,base));}
static V3 flat(float x,float z){float l=sq(x*x+z*z);return l>0?V(x/l,0,z/l):V(1,0,0);}
// the punch landed
// is b at the back of o: the third of the circle its eyes do not reach, and not under its belly
int behind(const Ball*b,const Ball*o){float x=wr(b->p.x-o->p.x),z=wr(b->p.z-o->p.z),l=sq(x*x+z*z),y=o->yaw;return l>.4f*BR*o->s&&(x*msin(y)+z*mcos(y))>.5f*l;}
static void slug(Match*m,int i,V3 q,float l){Ball*b=m->b+i;float c=b->pc;V3 e=flat(b->v.x,b->v.z);int n=0;i16 L[256];int nl=near_(m,q.x,q.z,6*b->s,L,256);l/=b->js;for(int k=0;k<nl;k++){int j=L[k];Ball*o=m->b+j;float x=(o->s-mn(1,b->s))*BR;if(j==i||!o->on||guarded(m,o)||fab(o->p.y-q.y)>=4*b->s+x||dxz(o->p.x,o->p.z,q.x,q.z)>=5.2f*b->s+x)continue;V3 a=flat(wr(o->p.x-b->p.x),wr(o->p.z-b->p.z));float y=cl(b->pd.y,-.2f,.95f),h=sq(1-y*y);int bh=behind(b,o);if(m->grow&&bh&&c>=.5f&&o->st&&o->s>1.3f*b->s){/* from behind size does not count: they fall a whole one, you eat */o->pct=mx(o->pct,BREAK(o->st));o->by=i;o->hitT=m->t;b->mass+=.4f*(NEED[b->st+1]-NEED[b->st]);b->kos++;n++;continue;}fling(m,i,j,7+16*c+l*.12f,V((e.x*.8f+a.x*.4f)*h,mx(.3f,.42f+y*.9f),(e.z*.8f+a.z*.4f)*h),(9+13*c+l*.12f)*(m->grow&&bh?1.8f:1));n++;}
  if(n){b->v.x*=.35f;b->v.z*=.35f;b->v.y=mx(b->v.y,2);}ev(m,E_SLAM,i,n,l,q,b->pd);}
// ==== the hook. In the world it pulls you, on a rival it pulls them and you stay. That one snaps
static const struct{float reach,time,far,cool,world;}TETH={42,1.6f,56,1.8f,95};
int hooker(const Match*m,int i){if(m->b[i].hkby<0)return -1;for(int j=0;j<m->np;j++)if(m->b[j].r.k==ROPE_BALL&&m->b[j].r.o==i)return j;return -1;}
int hookAim(Match*m,int i,int*ball,V3*P){Ball*b=m->b+i;V3 o,d;aimRay(b,&o,&d);float M=1;int f=0;*ball=-1;
  static TLS_ i16 L[4096];float Q=b->ls,back=7*(b->s-1);int nl=near_(m,o.x+d.x*(20*Q+back*0),o.z+d.z*20*Q,30*Q,L,4096);for(int k=0;k<nl;k++){int j=L[k];Ball*q=m->b+j;if(j==i||!q->on||guarded(m,q))continue;V3 e=wv(q->p,o);float R=(q->s-mn(1,b->s))*BR,l=len(e),c=dot(e,d);if(c<2||len(wv(q->p,b->p))>(q->s>2.5f*b->s?TETH.world:TETH.reach)*Q+R)continue;float w=sq(mx(0,l*l-c*c))/(2.2f*b->s+mx(R,-b->s*BR)+c*.045f);if(w<M&&seen(m,o,q->p)){M=w;*ball=j;*P=q->p;f=1;if(q->s>2.5f*b->s){float h=(BR*q->s)*(BR*q->s)-(l*l-c*c);if(h>0)*P=wrap(add(o,mul(d,c-sq(h))));}}}if(f)return 1;
  float yw=matan2(d.x,d.z),pt=masin(d.y),t;for(int k=0;k<W_.nring;k++){V3 X=twv(W_.ring[k],o);float h=sq(X.x*X.x+X.z*X.z),l=len(twv(W_.ring[k],b->p));if(l<11*mn(1,b->s)||l>TETH.world*Q||b->s>3)continue;float A=ang(matan2(X.x,X.z)-yw),B=matan2(X.y,h)-pt,E=sq(A*A+B*B)/(.05f+1.5f/h);if(E<M&&!rayWorld(o,norm(X),len(X)-3,m,&t)){M=E;*P=wrap(add(o,X));f=1;}}if(f)return 1;
  if(b->s<TINY&&m->grow){int X=ifl((b->p.x+160)*.2f),Z=ifl((b->p.z+160)*.2f);for(int a=-8;a<=8;a++)for(int c=-8;c<=8;c++){int k=(X+a&63)*64+(Z+c&63);if(W_.det[k].t<T_SHROOM)continue;V3 e=twv(V(W_.det[k].x,W_.det[k].y+W_.det[k].h*.93f,W_.det[k].z),o);float l=len(e),q=dot(e,d),w;if(q<2||l>40)continue;w=sq(mx(0,l*l-q*q))/(.5f+q*.03f);if(w<M){M=w;*P=wrap(add(o,e));f=1;}}if(f)return 1;}
  int hit=rayWorld(o,d,TETH.world*Q+15*b->s,m,&t);float h=mx(.01f,sq(d.x*d.x+d.z*d.z)),x=d.x/h,z=d.z/h;for(int k=0;k<W_.nst;k++){const Still*s=W_.st+k;if(s->t!=0)continue;float X=tw(s->x-o.x),Z=tw(s->z-o.z),a=X*x+Z*z;if(a<4||a>TETH.world*Q||b->s>3||(hit&&a>t+6))continue;float q=fab(X*z-Z*x)/(1+a*.03f),y=o.y+d.y/h*a-s->y,l=dxz(o.x+X,o.z+Z,b->p.x,b->p.z);if(q<M&&y>-1&&y<s->h+1+a*.02f&&l>6*mn(1,b->s)&&l<TETH.world*Q-5*Q&&!gone_(m,o.x+X,o.z+Z,k)){M=q;*P=wrap(V(o.x+X,s->y+2.5f,o.z+Z));f=1;}}if(f)return 1;
  if(!hit)return 0;*P=wrap(add(o,mul(d,t)));float D=len(wv(*P,b->p));return D<TETH.world*Q&&D>7*b->s;}
// on somebody much bigger the hook holds like on a hill, and the hill moves
void hookAt(Match*m,int i,int ball,V3 p){Ball*b=m->b+i;int big=-1;V3 off=V(0,0,0);if(ball>=0&&m->b[ball].s>2.5f*b->s){big=ball;Ball*o=m->b+ball;float R=BR*o->s;off=wv(p,o->p);if(len(off)<R*.5f)off=wv(b->p,o->p);off=mul(norm(off),R);p=wrap(add(o->p,off));o->hitT=m->t;ball=-1;}b->r=(Rope){.big=big,.off=off,.k=ball>=0?ROPE_BALL:ROPE_WORLD,.o=ball>=0?ball:0,.p=p};b->r.L=len(wv(p,b->p));b->safeT=mn(b->safeT,m->t);if(ball<0&&b->ground&&p.y-b->p.y>7)b->v.y+=5.5f;if(ball>=0)m->b[ball].hkby=i;ev(m,E_HOOK,i,ball,0,p,b->p);}
static void letGo(Match*m,int i,int snap){Ball*b=m->b+i;if(!b->r.k)return;if(b->r.hop&&b->ground)b->v.y=mx(b->v.y,6);b->grT=m->t+(b->r.k==ROPE_BALL?TETH.cool:.4f);b->r.k=0;ev(m,snap?E_SNAP:E_UNHOOK,i,-1,0,b->p,b->p);}
// hooked, and you punch: the rope is yours now and they fly to you
static void slip(Match*m,int i){int j;while((j=hooker(m,i))>=0){Ball*b=m->b+i,*h=m->b+j;h->r.k=0;V3 d=wv(b->p,h->p),f=flat(d.x,d.z);float l=sq(d.x*d.x+d.z*d.z),k=mn(40,20+l*.7f);h->grT=m->t+4;h->by=i;h->hitT=m->t;h->v=V(f.x*k,7+cl(d.y*.8f,-5,14),f.z*k);h->ground=0;h->pw=0;h->softT=m->t+3;h->softV=8;ev(m,E_YANK,i,j,k,b->p,h->p);}if(m->b[i].s>2)for(j=0;j<m->np;j++)if(m->b[j].r.k==ROPE_WORLD&&m->b[j].r.big==i)letGo(m,j,1);}
static void ropeBall(Match*m,int i){Ball*b=m->b+i,*o=m->b+b->r.o;Rope*r=&b->r;if(!o->on||guarded(m,o)){letGo(m,i,1);return;}r->p=o->p;if(r->t<.1f)return;V3 d=wv(o->p,b->p);float D=mx(.01f,len(d)),q=b->ls,near=.7f*mn(1,b->s)+(b->s+o->s)*BR;V3 n=mul(d,1/D);float out=dot(o->v,n);r->hd+=DT*(out>7?1.9f:1);if(r->hd>TETH.time||D>TETH.far*q+near){letGo(m,i,1);return;}
  o->by=i;o->hitT=m->t;if(D<near)r->in=1;if(!r->in){o->sup=-1;o->v=sub(o->v,mul(n,cl((34*b->js+out)*.1f,0,1)*70*b->js*DT));if(n.y<-.05f)o->ground=0;}{float cs=-dot(sub(o->v,b->v),n);if(D<near+2*mn(1,b->s)&&cs>5*mn(1,b->js))o->v=add(o->v,mul(n,(cs-5*mn(1,b->js))*.35f));}r->L=mx(near,mn(r->L,D));if(D>r->L&&out>0)o->v=sub(o->v,mul(n,out));o->softT=m->t+2;o->softV=6;}
// taut from the first moment: it never gets longer, turns your speed around the anchor, and winds in to ROPE metres. A low anchor is a post, under a high one you swing
#define ROPE 10.f
static void turnV(Ball*b,V3 t,float M){V3 u=b->v;float th=cl(matan2(u.z*t.x-u.x*t.z,u.x*t.x+u.z*t.z),-M,M),c=mcos(th),s=msin(th);b->v=V(u.x*c+u.z*s,u.y,-u.x*s+u.z*c);b->yaw=ang(b->yaw+th);}
static void ropeWorld(Match*m,int i){Ball*b=m->b+i;Rope*r=&b->r;const float q_=b->ls,v_=b->js;if(r->big>=0){Ball*o=m->b+r->big;if(!o->on||o->s<1.4f*b->s){letGo(m,i,1);return;}r->p=wrap(add(o->p,mul(norm(r->off),BR*o->s)));}if(r->t<.1f)return;int k_=b->in.k,kl=(k_&K_L)!=0,kr=(k_&K_R)!=0;V3 cam=look(b->in.yaw*(2*PI/65536),b->in.pit*(PI/65536)),d=wv(r->p,b->p);float cap=m->t<b->punT?mx(46*v_,b->pcap):46*v_,D0=mx(.01f,len(d)),H=mx(.01f,sq(d.x*d.x+d.z*d.z));V3 n0=mul(d,1/D0);
  if(!r->set){r->set=1;r->low=d.y<mx(7,H*.2f);for(int k=0;k<W_.nring;k++)if(len(twv(W_.ring[k],r->p))<1.5f)r->nd=1;}
  int low=r->low;float D=low?H:D0;V3 n=low?V(d.x/H,0,d.z/H):n0;float k=dot(b->v,n),sp=len(b->v);if(k>6)r->go=1;if(!r->in&&D<ROPE*q_&&!(low&&D0>ROPE*q_+4*q_&&!b->ground))r->in=1;int inn=r->in;r->L=mx(8*q_,mn(r->L,D));V3 g=V(0,0,0);
  if(!inn&&dot(b->v,n0)<44*v_){V3 p=n0;if(low&&D>1){V3 Q=V(-n.z,0,n.x);float ms=k>1?-dot(b->v,Q)*D/k:0;if(kl!=kr&&fab(ms)<6)r->sd=kl?1:-1;else if(!r->sd)r->sd=(ms!=0?ms:-dot(b->v,Q))>0?-1:1;p=norm(add(d,mul(Q,r->sd*(ROPE-1)*q_)));if(k>1&&sp>8&&(fab(ms)<(ROPE-2)*q_||ms*r->sd>0))turnV(b,p,5*DT);}
    else if(!low&&r->nd){V3 Q=sub(b->v,mul(n,k));if(len(Q)<6)Q=add(V(0,-1,0),mul(n,n.y));p=norm(add(d,mul(norm(Q),(ROPE-1)*q_)));}
    g=mul(p,(low?mx(60*v_,1.7f*(sp*sp-k*k)/D):60*v_)*DT);if(low&&k<0)g=add(g,mul(n,-k*2.5f*DT));}
  if(!b->ground){if(!low||!inn)g.y+=G_*(inn?.3f:.6f)*DT;if(!low){g.x+=cam.x*12*DT;g.z+=cam.z*12*DT;}}
  V3 w=add(b->v,g);float l=len(w),c=mx(cap,len(b->v)-20*DT);if(l>c)w=mul(w,c/l);if(len(sub(w,b->v))>1e-4f){b->v=w;b->sup=-1;if(w.y>b->v.y+.05f)b->ground=0;}
  V3 u=b->v;float o=-dot(u,n),rv=r->rv=inn?0:o>-r->rv-1.5f?mn(16,r->rv+45*DT):r->rv;b->softT=m->t+2;b->softV=6;
  if(D>=r->L-.05f&&o>-rv){if(low){float q0=mx(0,-o),lh=sq(mx(0,u.x*u.x+u.z*u.z-q0*q0));if(lh>.5f){u.x-=n.x*q0;u.z-=n.z*q0;float tx=u.x+n.x*mx(0,o),tz=u.z+n.z*mx(0,o),t=sq(tx*tx+tz*tz);if(t<lh*.12f){V3 Q=V(-n.z,0,n.x);float q=kl!=kr?kl?-1:1:dot(cam,Q)<0?-1:1;tx=Q.x*q;tz=Q.z*q;t=1;}tx/=t;tz/=t;
        // turned, at most so fast; what is left over the rope pays out
        float full=matan2(u.z*tx-u.x*tz,u.x*tx+u.z*tz),M=mx(7,lh/r->L*1.3f)*DT,th=cl(full,-M,M),co=mcos(th),s=msin(th),l2=lh>cap?mx(cap,lh-20*DT)/lh:1,x=(u.x*co+u.z*s)*l2,z=(-u.x*s+u.z*co)*l2;if(fab(full)>M)r->L=mx(r->L,mn(D,40*q_));else{float e=mx(rv,cl((D-r->L)*4,0,6));x+=n.x*e;z+=n.z*e;}float lq=sq(x*x+z*z),cq=mx(cap,lh-20*DT);if(lq>cq){x*=cq/lq;z*=cq/lq;}b->v=V(x,u.y,z);b->yaw=ang(b->yaw+th);r->hop=1;}}
    else{V3 t=add(u,mul(n,o));float lt=len(t),ex=o<0?0:mx(0,o-G_*1.5f*DT),e=mx(rv,cl((D-r->L)*4,0,6)),cq=mx(cap,len(u)-20*DT),want=mn(sq(lt*lt+ex*ex),cq);V3 q=add(mul(t,lt>.5f?want/lt:1),mul(n,e));float lq=len(q);if(lq>cq)q=mul(q,cq/lq);b->v=q;}}
  else if(low&&!inn&&k>10)r->hop=1;}
static void ropes(Match*m,int i){Ball*b=m->b+i;int held=b->in.k&K_HOOK&&m->t>=b->stunT;if(b->r.k&&!held)letGo(m,i,0);if(!b->r.k){if(held&&!b->latJ)b->hkP=m->t+.25f;if(held&&m->t<=b->hkP&&m->t>=b->grT){int o;V3 p;if(hookAim(m,i,&o,&p)&&!(o>=0&&dot(wv(p,b->p),wv(p,b->p))<16*mn(1,b->s)))b->hkP=0,hookAt(m,i,o,p);}if(!b->r.k)return;}b->r.t+=DT;if(b->r.k==ROPE_BALL)ropeBall(m,i);else ropeWorld(m,i);}
// ==== the punch: hold to charge, let go to fly
static const float WIND=.08f,HIT=.2f,BACK=.45f;
// blows are collected first and dealt together
static TLS_ struct{int i;V3 q;float l;}SL[NP];static TLS_ int nsl;
static void fist(Match*m,int i){Ball*b=m->b+i;int held=(b->in.k&K_PUNCH)!=0;V3 d=look(b->in.yaw*(2*PI/65536),b->in.pit*(PI/65536)),u=b->v;if(m->t<b->stunT){b->pw=0;return;}if(!b->pw&&held&&m->t>=b->puT){b->pw=1;b->ph=b->pc=0;b->safeT=mn(b->safeT,m->t);}
  if(b->pw==1){float c=mn(b->ph,1);if((int)(b->pc*8)<(int)(c*8))ev(m,E_CHARGE,i,-1,c,b->p,d);b->pc=c;b->pe=d;b->ph+=DT*b->tp;if(!held){b->pw=2;b->pt=b->ps=0;b->pset=0;slip(m,i);b->puD=lerp(1.5f,4,c);b->puD/=mx(b->tp,.5f);b->puT=m->t+b->puD;b->sup=-1;b->softT=m->t+2;b->softV=6;}}
  else if(b->pw==2){b->pt+=DT*b->tp;float c=b->pc,k=cl((b->pt-WIND)/HIT,0,1);if(b->pt<WIND)b->pe=norm(b->ground?V(d.x,mx(d.y,.12f),d.z):d);else if(b->ps<1){V3 e=b->pe;if(!b->pset){int T;V3 P;/* who is under the crosshair is who it flies at, with the fall and their flight counted in */if(hookAim(m,i,&T,&P)&&T>=0){Ball*o=m->b+T;V3 w=wv(o->p,b->p);float D=len(w),h=D/(lerp(50,80,c)*b->js);if(D<58*b->ls){w=add(w,mul(o->v,h));w.y+=G_*.5f*h*h;w=norm(w);if(dot(w,e)>.8f)b->pe=e=w;}}float q=dot(u,e),l=len(u);b->pw_=add(mul(e,mx(q,mn(lerp(46,72,c)*b->js,mx(q,l*(.3f+.5f*c))+lerp(7,38,c)*b->js))),mul(sub(u,mul(e,q)),1-.75f*c));b->punT=m->t+(HIT+.4f+c)/b->tp;b->pd=e;b->pcap=mx(46*b->js,len(b->pw_));b->pset=1;}
      float s=k*k*(3-2*k);V3 q=add(u,mul(sub(b->pw_,u),(s-b->ps)/(1-b->ps)));if(b->ps<.5f&&s>=.5f)ev(m,E_PUNCH,i,-1,c,b->p,e);b->ps=s;b->v=q;if(b->pd.y>.05f)b->ground=0;}if(b->pt>WIND+HIT+BACK)b->pw=0;}
  if(m->t<b->punT){float l=len(u);if(m->grow&&l<=20&&b->pw==2&&b->ps>.4f){u=b->pd;l=1;}if(l>5||l==1){V3 q=add(b->p,mul(u,2.5f*b->s/l));l=mx(l,20);int hit=0;i16 L[128];int nl=near_(m,q.x,q.z,5*b->s,L,128);for(int k=0;k<nl;k++){int j=L[k];Ball*o=m->b+j;float x=(o->s-mn(1,b->s))*BR;if(j!=i&&o->on&&!guarded(m,o)&&dxz(o->p.x,o->p.z,q.x,q.z)<4.3f*b->s+x&&fab(o->p.y-q.y)<4*b->s+x)hit=1;}if(hit){b->punT=0;SL[nsl].i=i;SL[nsl].q=q;SL[nsl++].l=l;}}}}
// ==== driving: half a step at a time
static const struct{float top,boost,max,push,kick,turn,dig,brake,roll,bounce,up,down;}BL={28,37,56,15,27,42,58,24,.45f,.62f,.65f,.35f};
static TLS_ V3 WISH[NP]; // where the keys point, once a step
static void wish(Match*m,int i){Ball*b=m->b+i;int kk=m->t<b->stunT?0:b->in.k;float lk=b->in.yaw*(2*PI/65536);if(!(kk&15)){WISH[i]=V(0,0,0);return;}V3 F=look(lk,0),W=add(mul(F,!!(kk&K_F)-!!(kk&K_B)),mul(V(-F.z,0,F.x),!!(kk&K_R)-!!(kk&K_L)));float l=len(W);WISH[i]=l>.05f?mul(W,1/l):V(0,0,0);}
static void face(Match*m,int i){Ball*b=m->b+i;V3 u=b->v;float lk=b->in.yaw*(2*PI/65536),mv=u.x*u.x+u.z*u.z>9*b->vs*b->vs?matan2(-u.x,-u.z):lk,ty=fab(ang(mv-lk))<2.1f?mv:lk;b->yaw=ang(b->yaw+(b->s<.5f?cl(ang(ty-b->yaw)*16,-11,11):cl(ang(ty-b->yaw)*11,-7,7))*b->tp*DT);}
static void drive(Match*m,int i){Ball*b=m->b+i;const float h=HH,g=G_;int kk=m->t<b->stunT?0:b->in.k;V3 p=b->p,u=b->v,n=V(0,1,0),W=WISH[i];int k=W.x!=0||W.z!=0,hb=!!(kk&K_BRAKE),pit=pitB(b,p.x,p.z,0),ride=m->t<b->rideT;const float vs=b->vs,S_=b->s;V3 car=V(0,0,0);if(ride){car=b->rv;u=sub(u,car);}
  // super jumps: they pull you up to speed and throw everybody the same way
  u32 sm=b->ground&&S_<2&&b->speed>8&&b->speed<36?W_.supc[(int)((tw(p.x)+160)*.1f)%GN*GN+(int)((tw(p.z)+160)*.1f)%GN]:0;if(sm){V3 f=flat(u.x,u.z);float vf=sq(u.x*u.x+u.z*u.z);for(;sm;sm&=sm-1){int q=__builtin_ctz(sm);const Super*S=W_.sup+q;float X=tw(p.x-S->x);float Z=tw(p.z-S->z),s=X*S->ux+Z*S->uz+S->l;if(s>0&&s<S->l&&fab(Z*S->ux-X*S->uz)<S->w&&f.x*S->ux+f.z*S->uz>.7f){u=add(u,mul(f,mn(50*h,36-vf)));b->sup=q;}}}
  if(b->sup>=0){const Super*S=W_.sup+b->sup;if(tw(p.x-S->x)*S->ux+tw(p.z-S->z)*S->uz>-.5f){b->sup=-1;if(sq(u.x*u.x+u.z*u.z)>22){u=V(S->ux*S->vh,S->vy,S->uz*S->vh);b->offT=m->t+.15f;b->softT=m->t+7;b->softV=S->soft;ev(m,E_JUMP,i,-1,0,p,u);}}}
  V3 gn=V(0,1,0);float gy=hfast(p.x,p.z);int low=p.y-gy<4.5f*S_+(S_>2?8:0);if(low)gy=under(b,p.x,p.z,&gn);if(m->t<b->softT&&u.y<-b->softV&&pit<0&&p.y-gy<4)u.y=-b->softV;
  int sw=b->r.k==ROPE_WORLD&&b->r.in,bn=m->t<b->bnT,bo=kk&K_BOOST&&b->boost>.02f&&k;b->boosting=bo;b->boost=cl(b->boost+(bo?-h/2.6f:h/11+(b->air>.4f?h/3:0)),0,1);float top=(bo?BL.boost:BL.top)*vs;
  float gap=9;if(low&&pit<0&&m->t>=b->offT){n=gn;gap=(p.y-gy)*n.y-BR*S_;if(gap>1.85f*S_){gap=9;n=V(0,1,0);}}if(ride&&gap>.5f*mn(1,S_)){n=b->rn;gap=0;}float vn=dot(u,n);int was=b->ground;const float S1=mn(1,S_);b->ground=gap<.08f*S1||(was&&(m->grow&&!b->fly&&m->t>=b->punT?gap<1.4f*S1&&vn<9:gap<.5f*S1&&vn<3.5f));
  if(b->ground){u=add(u,mul(n,(cl(-gap*230*(S_<1?1/S_:1)-vn*(S_<1?27/sq(S_):27),-1.3f*g,S_<1?150/S_:150)+g*n.y)*h));if(!was&&b->air>.25f)ev(m,E_LAND,i,-1,-vn,p,n);b->air=0;b->n=n;
    // on legs: it goes where it wants at once, stands when it wants to stand, and holds on to the ground and to slopes. Only what threw it makes it slide
    if(m->grow&&!b->fly&&b->pw!=2&&!sw&&!bn){static const float RATE[4]={15,6,2.4f,1.2f};V3 T=k?norm(sub(W,mul(n,dot(W,n)))):V(0,0,0),q=sub(u,mul(n,dot(u,n)));float s=len(q);
      if(m->t>=b->stunT&&(gap>0||vn>0))u=sub(u,mul(n,mn(mx(0,vn+gap*14)*24,9*g)*h));u=sub(u,mul(sub(V(0,1,0),mul(n,n.y)),-g*h));
      q=sub(u,mul(n,dot(u,n)));if(s>1.3f*top){float d=mn(s-top,(hb?70:42)*b->js*h);q=mul(q,1-d/s);if(k)q=add(q,mul(T,20*b->js*h));}
      else{V3 D=sub(mul(T,hb?0:top),q);float l=len(D),A=RATE[b->st]*mx(top,8*vs)*(k?1:1.3f)*h;q=l>A?add(q,mul(D,A/l)):add(q,D);}
      u=add(q,mul(n,dot(u,n)));goto done;}
    V3 T=k?norm(sub(W,mul(n,dot(W,n)))):V(0,0,0),q=sub(u,mul(n,dot(u,n)));float s=len(q);V3 f=s>.3f?mul(q,1/s):T;float al=k?dot(T,f):0,st=dot(q,T),a=0;
    if(k){if(al>-.5f&&s>2.5f&&!bn&&!sw){float an=matan2(dot(cross(f,T),n),al),e=mn((hb?BL.dig:BL.turn)*vs/mx(s,5),4)*h,th=cl(an,-e,e),si=msin(th);q=add(mul(q,sq(1-si*si)),mul(cross(n,q),si));a-=fab(th)/h*s*.05f;if(hb)a-=5;}
      float x=mx(0,st)/top,A=al<-.2f&&s>2?BL.brake*.85f*vs:(bo?BL.kick:BL.push)*vs*mx(b->tp,.4f)*mx(0,1-x*x);if(!(hb&&al>.3f))q=add(q,mul(T,A*(bn?.4f:1)*(sw&&al<0?0:1)*h));}
    else if(hb)a-=BL.brake*vs;
    a-=mn(1,S_>1?vs:1)*BL.roll+(W_.sf[((int)((tw(p.z)+160)*.4f)&127)*N_+((int)((tw(p.x)+160)*.4f)&127)]%4==3?.35f:0);float G=-g*f.y;if(s>1&&fab(G)>.3f)a+=G<0?k&&al>0?-G*BL.up:0:G*BL.down;
    s=len(q);if(s>.01f)q=mul(q,mx(0,s+mx(a*h,-s))/s);u=add(q,mul(n,dot(u,n)));}
  else{b->air+=h;if(k&&dot(u,W)<(bo?BL.boost:24)*vs)u=add(u,mul(W,(bo?13:5)*b->tp*h));if(hb){float e=mexp(-1.7f*h);u.x*=e;u.z*=e;}}b->braking=hb;
  done:u=add(u,car);float l=len(u);u=mul(u,1-.0006f*l*h);if(l>BL.max*vs&&(S_>=1||b->ground)&&!b->fly&&m->t>=b->punT)u=mul(u,BL.max*vs/l);
  b->v=u;b->speed=l;}
// what it ran into: low things it rolls over, walls throw it back. n: out of the wall, D: how deep
static void bump(Match*m,int i,V3 n,float D,float e){Ball*b=m->b+i;b->p=add(b->p,mul(n,D));float l=-dot(b->v,n);if(l<=0)return;b->v=add(b->v,mul(n,l));if(n.y>.3f||l<4||(m->grow&&!b->fly&&m->t>=b->punT))return;b->v=add(b->v,mul(n,l*e));b->bnT=m->t+.3f;ev(m,E_CLANG,i,-1,l,add(b->p,mul(n,-BR*b->s)),n);}
// pebbles stop you, mushrooms throw you up
static void details(Match*m,int i){Ball*b=m->b+i;float R=BR*b->s,x=tw(b->p.x)+160,z=tw(b->p.z)+160;int X=(int)(x*.2f-.5f+1)-1,Z=(int)(z*.2f-.5f+1)-1;for(int a=0;a<2;a++)for(int c=0;c<2;c++){__typeof__(W_.det[0])*D=W_.det+((X+a&63)*64+(Z+c&63));if(!D->t||D->t==T_FLOWER)continue;float dx=tw(b->p.x-D->x),dz=tw(b->p.z-D->z),dy=b->p.y-D->y;
    if(D->t==T_PEBBLE){float d=sq(dx*dx+dy*dy+dz*dz);if(d<D->r+R&&d>.01f)bump(m,i,V(dx/d,dy/d,dz/d),D->r+R-d,.3f);continue;}
    float d=sq(dx*dx+dz*dz),cap=D->h*.8f;if(d<D->r&&dy>cap&&dy<D->h+R&&b->v.y<2){b->p.y=D->y+D->h+R;b->v.y=mx(9,-b->v.y*.9f+3);b->ground=0;b->offT=m->t+.15f;b->softT=m->t+4;b->softV=9;ev(m,E_JUMP,i,-1,0,b->p,b->v);}
    else if(d<D->r*.25f+R&&dy<cap&&d>.01f)bump(m,i,V(dx/d,0,dz/d),D->r*.25f+R-d,.4f);}}
static void move(Match*m,int i){Ball*b=m->b+i;const float R0=BR*b->s;b->v.y-=G_*HH;b->p=add(b->p,mul(b->v,HH));V3 p=b->p,n;int pit=pitB(b,p.x,p.z,R0+.3f);
  if(pit>=0){const Pit*P=W_.pit+pit;float X=tw(p.x-P->x),Z=tw(p.z-P->z),d=mx(.01f,sq(X*X+Z*Z)),R=pitR(pit,X/d,Z/d);if(d>R-R0&&p.y<hfast(p.x,p.z)+.2f&&(d<R+.3f||p.y<hfast(p.x,p.z)-1.5f))bump(m,i,V(-X/d,0,-Z/d),d-R+R0,BL.bounce);}
  if(b->p.y-hfast(b->p.x,b->p.z)<R0+.4f+(b->s>2?8:0)&&pitB(b,b->p.x,b->p.z,0)<0){float gap=(b->p.y-under(b,b->p.x,b->p.z,&n))*n.y-R0;float g0=.12f*mn(1,b->s);if(gap<-g0)bump(m,i,n,-g0-gap,0);}
  int cr=b->s>2?1+(int)(R0*.1f):0,cx=(int)((tw(p.x)+160)*.1f)+GN,cz=(int)((tw(p.z)+160)*.1f)+GN;for(int ca=-cr;ca<=cr;ca++)for(int cb=-cr;cb<=cr;cb++){int c=(cx+ca)%GN*GN+(cz+cb)%GN;for(int q=W_.sg[c];q<W_.sg[c+1];q++){int k=W_.sn[q];const Still*s=W_.st+k;if(b->s>5&&s->t!=0)continue;float X=tw(b->p.x-s->x),Z=tw(b->p.z-s->z),Y=b->p.y-s->y,d;
    if(s->t==1){d=sq(X*X+Y*Y+Z*Z);if(d<s->r+R0&&d>.01f)bump(m,i,V(X/d,Y/d,Z/d),s->r+R0-d,BL.bounce);continue;}
    d=sq(X*X+Z*Z);if(d>s->r+R0||d<.01f||Y>s->h+R0||Y<-2)continue;if(s->t==0&&gone_(m,b->p.x-X,b->p.z-Z,k))continue;n=V(X/d,0,Z/d);float l=-dot(b->v,n);if(s->t==0&&(l>13||b->s>2)){int G=k+tile(m,b->p.x-X,b->p.z-Z);m->gone[G>>5]|=1u<<(G&31);if(b->s<2)b->v=mul(b->v,.9f);ev(m,E_TREE,i,k,l,wrap(V(b->p.x-X,s->y,b->p.z-Z)),b->v);continue;}
    if(Y>s->h){bump(m,i,V(0,1,0),s->h+R0-Y,0);b->ground=1;continue;}bump(m,i,n,s->r+R0-d,BL.bounce);}}if(m->grow&&b->s<TINY)details(m,i);}
// ==== everybody against everybody near: one list a step
static TLS_ struct{u16 a,b;}PR[MAXPAIR];static TLS_ int npr; // scratch, rebuilt every step
static void into(Match*m,int i){V3 p=m->b[i].p;int G=m->gn,k=(int)((p.x+HALF)*.1f)%G*G+(int)((p.z+HALF)*.1f)%G;m->nx[i]=m->g[k];m->g[k]=i;}
static void big_(Match*m,int i){V3 p=m->b[i].p;int n=m->gn/8,k=(int)((p.x+HALF)*.0125f)%n*n+(int)((p.z+HALF)*.0125f)%n;m->bg[m->nb++]=i;if(m->b[i].s>=HUGE_&&m->nh<64){m->hg[m->nh++]=i;return;}m->bx[i]=m->bc[k];m->bc[k]=i;}
static void grid(Match*m){for(int i=0;i<m->np;i++)m->b[i].hkby=-1;for(int i=0;i<m->np;i++)if(m->b[i].on&&m->b[i].r.k==ROPE_BALL)m->b[m->b[i].r.o].hkby=i;__builtin_memset(m->g,255,m->gn*m->gn*2);m->nb=m->nh=0;__builtin_memset(m->bc,255,sizeof m->bc);for(int i=m->np;i--;)if(m->b[i].on){into(m,i);if(m->b[i].s>=2)big_(m,i);}}
static void pair(int i,int j){if(npr<MAXPAIR){PR[npr].a=mn(i,j);PR[npr++].b=mx(i,j);}}
static void pairs(Match*m){npr=0;for(int k=0;k<m->nb;k++){int i=m->bg[k];const Ball*A=m->b+i;float R=BR*A->s+3+A->speed*DT*2;FORNEAR(m,A->p.x,A->p.z,R,j){const Ball*B=m->b+j;if(B->s<2){V3 d=wv(A->p,B->p);float D=R+2+B->speed*DT*2;if(dot(d,d)<D*D)pair(i,j);}}FORBIG(m,A->p.x,A->p.z,R,q){if(q<=i)continue;const Ball*B=m->b+q;float x=wr(A->p.x-B->p.x),z=wr(A->p.z-B->p.z),D=R+B->s*BR+B->speed*DT*2;if(x*x+z*z<D*D)pair(i,q);}FORHUGE(m,q)if(q!=i&&(A->s<HUGE_||q>i)){const Ball*B=m->b+q;if(dxz(A->p.x,A->p.z,B->p.x,B->p.z)<R+B->s*BR+B->speed*DT*2)pair(i,q);}}static const i8 D[5][2]={{0,0},{0,1},{1,-1},{1,0},{1,1}};int G=m->gn;for(int c=0;c<G*G;c++)for(int i=m->g[c];i>=0;i=m->nx[i]){const Ball*A=m->b+i;if(A->s>=2)continue;for(int k=0;k<5;k++)for(int j=k?m->g[(c/G+D[k][0])%G*G+(c%G+D[k][1]+G)%G]:m->nx[i];j>=0;j=m->nx[j]){const Ball*B=m->b+j;float x=wr(A->p.x-B->p.x),y=A->p.y-B->p.y,z=wr(A->p.z-B->p.z),R=.3f+BR*(A->s+B->s)+(A->speed+B->speed)*DT;if(B->s<2&&x*x+y*y+z*z<R*R&&npr<MAXPAIR){PR[npr].a=mn(i,j);PR[npr++].b=mx(i,j);}}}}
static void touch(Match*m){for(int q=0;q<npr;q++){Ball*A=m->b+PR[q].a,*B=m->b+PR[q].b;if(!A->on||!B->on)continue;V3 d=wv(A->p,B->p);float l=len(d);const float R=BR*(A->s+B->s)-.24f*mn(1,(A->s+B->s)*.5f);if(l>=R||l<.01f)continue;V3 n=mul(d,1/l);float o=(R-l)*.5f,wa=1,wb=1;if(A->s!=B->s){float a=A->s*A->s,b=B->s*B->s;wa=2*b/(a+b);wb=2-wa;
    // beside a much bigger one you are pushed aside, not under it. On top of it you roll
    if(A->s>2*B->s||B->s>2*A->s){Ball*S=A->s<B->s?A:B,*G=S==A?B:A;V3 e=S==A?d:mul(d,-1);if(e.y<R*.35f){float f=sq(e.x*e.x+e.z*e.z),w=sq(mx(0,R*R-e.y*e.y));if(f<.01f)continue;n=V(d.x/f,0,d.z/f);o=(w-f)*.5f;}else{S->rideT=m->t+.05f;S->rn=mul(e,1/l);S->rv=G->v;}}}
    float c=dot(sub(B->v,A->v),n);A->p=add(A->p,mul(n,o*wa));B->p=sub(B->p,mul(n,o*wb));if(c<=0)continue;float e=c*.5f>=4?.625f:.5f;A->v=add(A->v,mul(n,c*e*wa));B->v=sub(B->v,mul(n,c*e*wb));}}
// who was hit by whom less than half a second ago
static int fresh(Match*m,int a,int b){int k=(a*211+b*7)%NHIT;if(m->lastA[k]==a&&m->lastB[k]==b&&m->t<m->last[k])return 0;m->last[k]=m->t+.5f;m->lastA[k]=a;m->lastB[k]=b;return 1;}
// asked for both sides before anybody is thrown: nobody wins because of a number
static int may(Match*m,int a,int b,float ca,float clo){const Ball*A=m->b+a;return !(ca<6*mn(1,A->vs)||ca<clo*.35f||m->t<A->punT||m->t<A->stunT||A->pw==2||(A->hkby==b&&A->by==b&&m->t<A->hitT+.5f)||!fresh(m,a,b));}
static void strike(Match*m,int a,int b,V3 n,float ca,int recoil){Ball*A=m->b+a,*B=m->b+b;float s=mx(1,len(A->pv));V3 d=flat(n.x*.8f+A->pv.x/s*.4f,n.z*.8f+A->pv.z/s*.4f);d.y=.3f;float w=1.2f*B->s*B->s/(A->s*A->s+B->s*B->s);if(recoil)A->v=V(A->pv.x-n.x*ca*w,mx(A->pv.y,0),A->pv.z-n.z*ca*w);ca/=A->vs;fling(m,a,b,1+ca*.16f,d,5+ca*.34f);ev(m,E_CRUNCH,a,b,ca*.5f,add(A->p,mul(wv(B->p,A->p),.5f)),n);}
static void meets(Match*m){for(int q=0;q<npr;q++){int a=PR[q].a,b=PR[q].b;Ball*A=m->b+a,*B=m->b+b;if(!A->on||!B->on||guarded(m,A)||guarded(m,B)||fab(A->p.y-B->p.y)>(A->s+B->s>4?BR*(A->s+B->s)+1:1.2f*(A->s+B->s)))continue;float X=wr(B->p.x-A->p.x),Z=wr(B->p.z-A->p.z),l=sq(X*X+Z*Z);if(l<.01f)continue;V3 n=V(X/l,0,Z/l);float ca=dot(A->pv,n),cb=-dot(B->pv,n),c=ca+cb;if(c<7*mn(1,mn(A->vs,B->vs))||l>.4f*mn(1,A->s+B->s)+BR*(A->s+B->s-2)+2.5f+c*DT)continue;if(0&&l>2.9f+(A->s+B->s-2)*BR+c*DT)continue;if(A->s+B->s>4){float y=A->p.y-B->p.y,R=BR*(A->s+B->s)+.6f+c*DT;if(l*l+y*y>R*R||m->t<A->rideT||m->t<B->rideT)continue;}{int x=may(m,a,b,ca,c),y=may(m,b,a,cb,c);if(x)strike(m,a,b,n,ca,!y);if(y)strike(m,b,a,mul(n,-1),cb,!x);}}}
// ==== in and out
static void spawn(Match*m,int i,int first){Ball*b=m->b+i;float x=0,z=0,yaw=0;for(int k=0;k<80;k++){float cx,cz,r,a=rnd(m)*6.283f;int q=rnd(m)*m->np;if(b->wet==2&&k<60&&W_.npond){/* something huge sits on this one: out of another */if(k%6==5){V3 P=W_.pond[(int)(rnd(m)*W_.npond)];b->hp=V(wr(b->hp.x+tw(P.x-b->hp.x)+(int)(rnd(m)*3-1)*TS),P.y,wr(b->hp.z+tw(P.z-b->hp.z)+(int)(rnd(m)*3-1)*TS));}cx=b->hp.x;cz=b->hp.z;r=6+rnd(m)*6;}else if(m->grow&&k<50){
      // the small live in swarms, or they would never meet
      int st=b->st;if(first)q=i>40&&!st?i-1-i%25:-1;if(first?q>0&&q<i&&!m->b[q].st:m->b[q].on&&(!st)==(!m->b[q].st)){cx=m->b[q].p.x;cz=m->b[q].p.z;r=(first?5:14)+rnd(m)*24;}else{cx=rnd(m)*SIZE;cz=rnd(m)*SIZE;r=0;}}
      else if(first&&m->np>200){cx=rnd(m)*SIZE;cz=rnd(m)*SIZE;r=0;}else{int h=first?(i+k)%W_.npit:(int)(rnd(m)*W_.npit);cx=W_.pit[h].x+TS*(int)(rnd(m)*m->K);cz=W_.pit[h].z+TS*(int)(rnd(m)*m->K);r=W_.pit[h].r*1.2f+12+rnd(m)*(first?30:22);
      // back in: beside the pit nearest to somebody
      if(!first&&m->b[q].on&&k<61){V3 Q=m->b[q].p;float D=1e9f;for(int j=0;j<W_.npit;j++){float X=tw(W_.pit[j].x-Q.x),Z=tw(W_.pit[j].z-Q.z),d=sq(X*X+Z*Z)-W_.pit[j].r;if(d<D){D=d;h=j;cx=Q.x+X;cz=Q.z+Z;}}r=W_.pit[h].r*1.2f+14+rnd(m)*22;}}
    x=wr(cx+mcos(a)*r);z=wr(cz+msin(a)*r);V3 n;ground(x,z,&n);if(pitAt(x,z,8)>=0||n.y<.9f)continue;int ok=1;for(int q=0;q<W_.nst&&ok;q++){float X=tw(W_.st[q].x-x),Z=tw(W_.st[q].z-z);ok=X*X+Z*Z>16;}float R=(k<40?16:k<65?9:4)*(m->grow?mn(1,mx(.2f,b->st*.5f)):1);FORNEAR(m,x,z,R,q)if(ok&&m->b[q].on)ok=dxz(m->b[q].p.x,m->b[q].p.z,x,z)>R;if(m->nb)FORBIG(m,x,z,60,q){Ball*o=m->b+q;ok&=!o->on||dxz(o->p.x,o->p.z,x,z)>(o->s+m->b[i].s)*BR+22;}FORHUGE(m,q){Ball*o=m->b+q;ok&=dxz(o->p.x,o->p.z,x,z)>(o->s*1.5f+m->b[i].s)*BR+22;}if(ok)break;}
  // look where the way is free for longest. Out of the drop: away from it, or you run straight back in
  if(b->wet==2)yaw=matan2(-wr(x-b->hp.x),-wr(z-b->hp.z));else{float best=-1;for(int q=0;q<12;q++){float y=q*.5236f+rnd(m)*.5f,l=6;while(l<120&&pitAt(x-msin(y)*l,z-mcos(y)*l,4)<0)l+=4;if(l>best){best=l;yaw=y;}}}
  Ball o=*b;zero(b,sizeof*b);b->st=o.st;b->mass=o.mass;setS(b,m->grow?sizeOf(b):1);b->lives=o.lives;b->kos=o.kos;b->bot=o.bot;b->b=o.b;b->in=o.in;b->hp=o.hp;b->p=V(x,ground(x,z,0)+BR*b->s+(first?0:mn(4,b->s*8)),z);b->yaw=b->yaw0=yaw;b->on=1;WISH[i]=V(0,0,0);b->boost=1;b->n=V(0,1,0);b->sup=b->hkby=-1;b->by=-1;b->hitT=b->thT=-99;b->safeT=m->t+3;b->in.yaw=(int)(yaw*(65536/(2*PI)))&65535;b->in.pit=0;b->b.ay=yaw;b->b.tgt=b->b.ptgt=-1;b->b.stuck=b->b.rev=0;b->b.fiT=m->t+1+rnd(m)*3;b->b.hkT=m->t+2+rnd(m)*6;ev(m,E_SPAWN,i,-1,0,b->p,b->p);}
static void out(Match*m,int i,int sky){Ball*b=m->b+i;int by=m->t-b->hitT<10?b->by:-1;b->r.k=0;b->on=0;b->pw=0;b->backT=m->t+3.5f;for(int j=0;j<m->np;j++)if(m->b[j].r.k==ROPE_BALL&&m->b[j].r.o==i)letGo(m,j,1);if(by>=0)m->b[by].kos++;ev(m,E_KO,by,i,sky,b->p,b->v);if(m->grow){if(!b->st){b->wet=1;d_home(m,b,b->p);}float w=b->mass+4;int s=b->st?b->st-1:0;float k=b->st?NEED[s]+.4f*(NEED[s+1]-NEED[s]):b->mass*.5f;V3 q=b->p;shed(m,q,9+BR*b->s,w-k,b->st>2?60:b->st>1?26:b->st?12:4,i);b->st=s;b->mass=k;b->leak=0;return;}if(m->phase)return;if(--b->lives)return;b->out=1;b->outT=m->t;m->alive--;ev(m,E_OUT,i,-1,m->alive+1,b->p,b->p);if(m->alive<=1){m->phase=1;for(int k=0;k<m->np;k++)if(!m->b[k].out)m->win=k;ev(m,E_WIN,m->win,-1,0,b->p,b->p);}}
// tiles: how often the map may repeat each way. 1: all in one, however many
void m_init(Match*m,u32 seed,int np,int tiles,int grow){zero(m,sizeof*m);m->grow=grow;m->rs=seed*7919+1;m->np=m->alive=np;m->win=-1;m->K=1;while(m->K<tiles&&m->K*m->K*256<np)m->K++;if(grow)m->K=KMAX;m->gn=GN*m->K;size_(m);__builtin_memset(m->g,255,sizeof m->g);__builtin_memset(m->og,255,sizeof m->og);__builtin_memset(m->bc,255,sizeof m->bc);if(grow){m->nw=NWORB;}// a match in progress: the mix bots settle at after five minutes
  int huge=mn(1+np*.0025f,5),big=huge+mn(1+np*.02f,44),mid=big+mn(1+np*.16f,900);
  for(int i=0;i<np;i++){m->b[i].lives=3;m->b[i].bot=1;if(grow){int st=i<1?0:i<=huge?3:i<=big?2:i<=mid?1:0;float r=rnd(m);m->b[i].st=st;m->b[i].mass=i?NEED[st]*1.05f+(NEED[st+1]-NEED[st])*.55f*r*r*(st?r:1):0;}spawn(m,i,1);into(m,i);if(m->b[i].s>=2)big_(m,i);
    if(grow&&i){Ball*b=m->b+i;float r=rnd(m);b->pct=r*r*(b->st?170:120);b->v=mul(look(b->yaw,0),14*b->vs);b->safeT=rnd(m)*1.5f;b->boost=rnd(m);if(i%3==0){V3 p=V((rnd(m)-.5f)*SIZE,0,(rnd(m)-.5f)*SIZE);shed(m,p,10,3+rnd(m)*12,5,i);}}}if(grow){for(int k=0;k<m->nw;k++)lay(m,k);d_init_(m);for(int i=0,n=0;i<np&&n<260;i++)if(!m->b[i].st&&(!i||i%5<2)){Ball*b=m->b+i;d_home(m,b,b->p);if(d_join(m,i,i?1+9*sq(rnd(m))*rnd(m):1))n++;}}}
// out of the water at once
void m_land(Match*m,int i){if(!m->b[i].cell)return;d_leave(m,i);m->b[i].wet=2;spawn(m,i,0);}
// the world folds: fewer tiles, everyone stays where they are in theirs, and those from other tiles are suddenly here
static void fold(Match*m){m->K--;m->foldT=0;m->gn=GN*m->K;size_(m);zero(m->gone,sizeof m->gone);for(int i=0;i<m->np;i++){Ball*b=m->b+i;b->p=wrap(b->p);b->r.p=wrap(b->r.p);if(b->on)b->safeT=mx(b->safeT,m->t+1);}for(int i=0;i<m->np;i++){Ball*b=m->b+i;if(b->r.k&&len(wv(b->r.k==ROPE_BALL?m->b[b->r.o].p:b->r.p,b->p))>110)letGo(m,i,1);}ev(m,E_FOLD,-1,-1,m->K,V(0,0,0),V(0,0,0));}
void m_in(Match*m,int i,In in){m->b[i].in=in;}
void m_step(Match*m){int np=m->np;size_(m);m->n++;m->t=m->n*DT;if(m->foldT>0){if(m->t>m->foldT)fold(m);}else if(!m->grow&&m->K>1&&m->alive<=160*(m->K-1)*(m->K-1))m->foldT=m->t+3;grid(m);
  for(int i=0;i<np;i++){Ball*b=m->b+i;if(!b->on){if(b->cell||b->out||m->t<=b->backT||m->phase)continue;if(b->wet==1&&d_join(m,i,1))continue;spawn(m,i,0);continue;}if(b->bot)bot_think(m,i);b->yaw0=b->yaw;wish(m,i);}
  if(m->grow){orbs(m);d_step(m);}pairs(m);for(int s=0;s<SUB;s++){for(int i=0;i<np;i++)if(m->b[i].on){drive(m,i);move(m,i);}touch(m);}meets(m);if(m->grow)p_step(m);
  nsl=0;for(int i=0;i<np;i++)if(m->b[i].on){face(m,i);fist(m,i);}for(int k=0;k<nsl;k++)slug(m,SL[k].i,SL[k].q,SL[k].l);
  for(int i=0;i<np;i++){Ball*b=m->b+i;if(!b->on)continue;ropes(m,i);b->latJ=(b->in.k&K_HOOK)!=0;if(b->fly){if(m->t-b->thT>.25f&&b->ground)b->fly=0;float k=1-1.3f*DT;b->v.x*=k;b->v.z*=k;}b->p=wrap(b->p);b->pv=b->v;
    if(b->st&&b->pct>=BREAK(b->st))crack(m,i);if(b->p.y<LOW)out(m,i,0);else if(b->p.y>(b->s<1?mn(W_.roof,hfast(b->p.x,b->p.z)+42):W_.roof+(b->s-1)*BR*1.5f)&&m->t-b->thT<5&&b->v.y>0)out(m,i,1);}}
