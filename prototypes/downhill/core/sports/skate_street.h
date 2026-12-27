// ---- the street. A lap is 672 m of straight avenue in six blocks of 112 m, each with a crossing at its end; the world repeats every lap. Everything finer than the height map is an object: a box with an exact top, wheels roll over its top, bump into its sides, and its edges can be ground. The same calls that lay a thing down build its picture
#define NOIN __attribute__((noinline))
#define NB 6
#define SKB 112.
#define SLAP 672.
enum{M_PLAIN,M_ROAD,M_WALK,M_PLAZA,M_CONC,M_WALL,M_SHOP,M_WOOD,M_METAL,M_SEA,M_NEON,M_LEAF,M_SHADE=128};
// a top that runs from h0 to h1 along the street; stairs, a steps; a quarter pipe that rises to the side a; a hump with banks a long and b wide; a pool h1 deep
enum{K_BOX,K_STAIR,K_QP,K_HUMP,K_POOL};
typedef struct{f32 x0,x1,s0,s1,h0,h1,a,b;int k;}Blok;static Blok bk_[250];static int nBk,hB;static F bHw[NB];static Rail SR[150];static int nSR;
#define VERT_ .951
static F bh(const Blok*b,F x,F s){F t=(s-b->s0)/(b->s1-b->s0);switch(b->k){case K_BOX:return lerp(b->h0,b->h1,t);case K_STAIR:return lerp(b->h0,b->h1,mn(1,ceil(t*b->a)/b->a));
    case K_QP:{F u=(b->a>0?x-b->x0:b->x1-x)/(b->x1-b->x0)*VERT_;return b->h1*(1-sqrt(1-u*u))/.691*ss(0,4,mn(s-b->s0,b->s1-s));}
    case K_HUMP:return b->h1*clamp(mn(mn(s-b->s0,b->s1-s)/b->a,mn(x-b->x0,b->x1-x)/b->b),0,1);
    default:{F d=mn(x-b->x0,b->x1-x),r=b->h1/.691,l=r*VERT_,u=d<l?(l-d)/r:0;return-b->h1*ss(0,1,mn(s-b->s0,b->s1-s)/b->a)*(1-(1-sqrt(1-u*u))/.691);}}}
// the height of the street at a place, hB: which object that is, -1 the bare ground
static NOIN F H(F x,F s){s=md(s,SLAP);F h=0;hB=-1;FOR(i,nBk){const Blok*b=bk_+i;if(s<b->s0||s>b->s1||x<b->x0||x>b->x1)continue;F v=bh(b,x,s);if(v>=h||b->k==K_POOL){h=v;hB=i;}}return h;}
// how steep the object i is there, across and along
static NOIN void lead(int i,F x,F s,F*g){g[0]=g[1]=0;if(i<0)return;const Blok*b=bk_+i;if(b->k==K_STAIR)return;s=md(s,SLAP);F e=.04,a=mx(b->x0,x-e),c=mn(b->x1,x+e),p=mx(b->s0,s-e),q=mn(b->s1,s+e);if(b->k>K_STAIR&&c>a)g[0]=(bh(b,c,s)-bh(b,a,s))/(c-a);if(q>p)g[1]=(bh(b,x,q)-bh(b,x,p))/(q-p);}
// how far to the side one can go: the fronts of the houses, drawn in over the crossing where the next block is narrower
static F skRm(F s){s=md(s,SLAP)/SKB;int i=(int)s;return lerp(bHw[i],bHw[(i+1)%NB],ss(.86,.99,s-i));}
// ---- edges to grind, in place of the round rails
static NOIN void edge(F x0,F s0,F y0,F x1,F s1,F y1,int kind){if(nSR<NEL(SR))SR[nSR++]=(Rail){.kind=kind,.n=1,.len=hyp3(x1-x0,s1-s0,y1-y0),.x0=x0,.s0=s0,.up=y0,.x1=x1,.s1=s1,.t=y1};}
static Hit sAt(Rail*r,F u){F f=u/r->len,z=lerp(r->s0,r->s1,f);return(Hit){r,0,f,u,lerp(r->x0,r->x1,f),z+SLAP*rnd0((P.s-z)/SLAP),lerp(r->up,r->t,f),(r->x1-r->x0)/r->len,(r->s1-r->s0)/r->len,(r->t-r->up)/r->len};}
static Hit sNear(F x,F s,F y,F rx,F dn,F up){Rail*b=0;F bf=0,bd=9;s=md(s,SLAP);FOR(i,nSR){Rail*r=SR+i;if(s<r->s0-1.3||s>r->s1-.8||(r==P.rail0&&P.off<.6))continue;F f=clamp((s-r->s0)/(r->s1-r->s0),0,1),d=fabs(x-lerp(r->x0,r->x1,f)),v=y-lerp(r->up,r->t,f);if(d>rx||v<-dn||v>up)continue;d+=fabs(v)*.5;if(d<bd){bd=d;b=r;bf=f;}}return b?sAt(b,bf*b->len):(Hit){0};}
// ---- building the picture: 20 bytes a corner, two triangles a face; the way they face is worked out from a hint
typedef struct{f32 p[3];u8 n[4],c[4];}SV;static int nV,vAt[NB+1],sSd;
#define VB_ ((SV*)SB)
#define VMAX 18000
// the scratch area is sent off whenever it is full; nF: corners sent so far
static int nF;static void flush(void){gsub(OWN(0),nF*20,SB,nV*20);nF+=nV;nV=0;}
static F bS,gY;static int gM;static u32 gC;
static void sv(const F*p,const F*n,int m,u32 c){if(nV>=VMAX)flush();SV*v=VB_+nV++;v->p[0]=p[0];v->p[1]=p[1];v->p[2]=p[2];FOR(i,3)v->n[i]=(u8)(n[i]*127+128);v->n[3]=m;v->c[0]=c>>16;v->c[1]=c>>8;v->c[2]=c;v->c[3]=sSd;}
static NOIN void quad4(const F*a,const F*b,const F*c,const F*d,F hx,F hy,F hs,int m,u32 k){F u[3],w[3],n[3];FOR(i,3){u[i]=c[i]-a[i];w[i]=d[i]-b[i];}u[2]*=-1;w[2]*=-1;crs(u,w,n);norm(n);const F*q[]={a,b,c,a,c,d};if(n[0]*hx+n[1]*hy-n[2]*hs<0){FOR(i,3)n[i]*=-1;q[1]=c;q[2]=b;q[4]=d;q[5]=c;}FOR(i,6)sv(q[i],n,m,k);}
// a box: its top may slope along the street; mt: the top, ms: the sides
static NOIN void slab(F x0,F x1,F s0,F s1,F y,F y0,F y1,int mt,int ms,u32 c){s0+=bS;s1+=bS;F p[8][3];FOR(i,8){p[i][0]=i&1?x1:x0;p[i][2]=i&2?s1:s0;p[i][1]=i&4?i&2?y1:y0:y;}quad4(p[4],p[5],p[7],p[6],0,1,0,mt,c);quad4(p[0],p[1],p[5],p[4],0,0,-1,ms,c);quad4(p[2],p[3],p[7],p[6],0,0,1,ms,c);quad4(p[0],p[2],p[6],p[4],-1,0,0,ms,c);quad4(p[1],p[3],p[7],p[5],1,0,0,ms,c);}
static NOIN void lump(F x,F s,F y,F w,F d,F h,int m,u32 c){slab(x-w/2,x+w/2,s-d/2,s+d/2,y,y+h,y+h,m,m,c);}
// a round thing standing up; a ball is three of them
static NOIN void tub(F x,F s,F y0,F y1,F r0,F r1,int n,int m,u32 c){s+=bS;FOR(i,n){F a=i*TAU/n,b=(i+1)*TAU/n,A[]={x+cos(a)*r0,y0,s+sin(a)*r0},B_[]={x+cos(b)*r0,y0,s+sin(b)*r0},C[]={x+cos(b)*r1,y1,s+sin(b)*r1},D[]={x+cos(a)*r1,y1,s+sin(a)*r1},e=(a+b)/2;quad4(A,B_,C,D,cos(e),0,sin(e),m,c);}}
// the shadow of a box on the ground it stands on; the sun is ahead on the left
static NOIN void dusk(F x0,F x1,F s0,F s1,F h){s0+=bS;s1+=bS;F a=mn(h,4)*.8,b=mn(h,4)*.62,y=gY+.012,p[6][3]={{x0,y,s1},{x0,y,s0},{x0+a,y,s0-b},{x1+a,y,s0-b},{x1+a,y,s1-b},{x1,y,s1}};quad4(p[0],p[1],p[2],p[3],0,1,0,gM|M_SHADE,gC);quad4(p[0],p[3],p[4],p[5],0,1,0,gM|M_SHADE,gC);}
// a bar between two points, square on the glass it is round enough
static NOIN void barS(F x0,F s0,F y0,F x1,F s1,F y1,F r,u32 c){s0+=bS;s1+=bS;static const F Q[5][2]={{-1,0},{0,1},{1,0},{0,-1},{-1,0}};FOR(i,4){F a=Q[i][0],b=Q[i][1],d=Q[i+1][0],e=Q[i+1][1],A[]={x0+a*r,y0+b*r,s0},B_[]={x0+d*r,y0+e*r,s0},C[]={x1+d*r,y1+e*r,s1},D[]={x1+a*r,y1+b*r,s1};quad4(A,B_,C,D,a+d,b+e,0,M_METAL,c);}}
static NOIN void solid(F x0,F x1,F s0,F s1,F h0,F h1,F a,F b,int k){if(nBk<NEL(bk_))bk_[nBk++]=(Blok){x0,x1,s0+bS,s1+bS,h0,h1,a,b,k};}
static NOIN void box_(F x0,F x1,F s0,F s1,F h0,F h1){solid(x0,x1,s0,s1,h0,h1,0,0,K_BOX);}
static const u32 PAINT[]={0xd8402c,0x2f6fb0,0xe8e4da,0x2b2f38,0xe5a92a,0x3b8f7a,0x9aa3ad,0xf2c22e};
// ---- small things are sets of rows in steps of 4 cm: sides (0: a box), stuff, x, s, y, width, depth, height, colour (0: the caller's); a round one has its width at the foot and its depth at the top
#define PR(n,m,x,s,y,w,d,h,c) {n<<4|m,(int)((x)*25+128.5),(int)((s)*25+128.5),(int)((y)*25+.5),(int)((w)*25+.5),(int)((d)*25+.5),(int)((h)*25+.5),c}
enum{P_BENCH,P_HYD,P_CAN,P_FAN,P_LAMP,P_TAIL,P_NOSE,P_TREE,P_FENCE,P_BOAT};
static const u32 CO4[]={0,0x8a5a34,0x2a2d34,0xd6301f,0xe8b33a,0x2e5a48,0xc68a62,0x3a2618,0xffe2a8,0x15161a,0xff3020,0xfff0c8,0x5a4030,0xff6a20,0xf4f0e6,0x2f6fb0};
static const u8 PR_[][8]={
 PR(0,M_PLAIN,-.17,1.2,.38,.14,2.4,.08,1),PR(0,M_PLAIN,0,1.2,.38,.14,2.4,.08,1),PR(0,M_PLAIN,.17,1.2,.38,.14,2.4,.08,1),PR(0,M_METAL,0,.35,0,.4,.1,.38,2),PR(0,M_METAL,0,2.05,0,.4,.1,.38,2),{255},
 PR(6,M_PLAIN,0,0,0,.15,.13,.6,3),PR(6,M_PLAIN,0,0,.6,.17,.04,.14,3),PR(0,M_PLAIN,0,0,.38,.42,.12,.12,4),{255},
 PR(7,M_PLAIN,0,0,0,.3,.33,.95,5),PR(7,M_PLAIN,0,0,.95,.36,.2,.1,2),{255},
 PR(5,M_PLAIN,0,0,0,.13,.16,.8,2),PR(6,M_PLAIN,0,0,.78,.17,.23,.64,0),PR(6,M_PLAIN,0,0,1.42,.23,.08,.08,0),PR(6,M_PLAIN,0,0,1.5,.08,.12,.12,6),PR(6,M_PLAIN,0,0,1.62,.12,.06,.18,7),{255},
 PR(5,M_PLAIN,0,0,0,.09,.06,6,2),PR(6,M_PLAIN,0,0,0,.16,.12,.5,2),PR(0,M_PLAIN,.75,0,5.9,1.5,.1,.1,2),PR(0,M_NEON,1.4,0,5.78,.7,.28,.14,8),{255},
 PR(0,M_PLAIN,-.81,.85,0,.22,.62,.6,9),PR(0,M_PLAIN,.81,.85,0,.22,.62,.6,9),PR(0,M_NEON,-.66,0,.55,.32,.05,.14,10),PR(0,M_NEON,.66,0,.55,.32,.05,.14,10),PR(0,M_PLAIN,0,0,.3,1.7,.12,.16,2),{255},
 PR(0,M_PLAIN,-.81,-.9,0,.22,.62,.6,9),PR(0,M_PLAIN,.81,-.9,0,.22,.62,.6,9),PR(0,M_NEON,-.62,0,.52,.34,.05,.14,11),PR(0,M_NEON,.62,0,.52,.34,.05,.14,11),{255},
 PR(5,M_PLAIN,0,0,.4,.13,.09,2.2,12),PR(7,M_LEAF,0,0,2,.5,1.35,.7,0),PR(7,M_LEAF,0,0,2.7,1.35,1.1,.9,0),PR(7,M_LEAF,0,0,3.6,1.1,0,.8,0),{255},
 PR(0,M_WOOD,0,1.8,.55,.1,3.6,.4,13),PR(0,M_PLAIN,0,.35,0,.6,.1,.95,14),PR(0,M_PLAIN,0,3.25,0,.6,.1,.95,14),{255},
 PR(0,M_PLAIN,0,4,0,2.8,8,1.3,14),PR(0,M_PLAIN,0,4.5,1.2,1.8,3,1.1,15),PR(0,M_PLAIN,0,4,1.2,.12,.12,9,14),{255}};
// k: size, below 0 also turned round
static NOIN void prop(int n,F x,F s,F k,u32 c){const u8*q=PR_[0];for(;n;q+=8)n-=*q==255;F a=fabs(k)/25;for(;*q!=255;q+=8){int m=*q&15,e=*q>>4;F X=x+(q[1]-128)*k/25,S=s+(q[2]-128)*a,y=gY+q[3]*a,w=q[4]*a,d=q[5]*a,h=q[6]*a;u32 o=q[7]?CO4[q[7]]:c;if(e)tub(X,S,y,y+h,w,d,e,m,o);else lump(X,S,y,w,d,h,m,o);}}
// ---- the furniture. x, s: middle, start in the block; all of it stands on the height gY
#define GRAN 0xb9b2a6
static void rim(F x0,F x1,F s0,F s1,F h0,F h1,int kind){if(x1-x0<1)edge((x0+x1)/2,s0+bS,h0,(x0+x1)/2,s1+bS,h1,kind);else{edge(x0+.05,s0+bS,h0,x0+.05,s1+bS,h1,kind);edge(x1-.05,s0+bS,h0,x1-.05,s1+bS,h1,kind);}}
// ledge, wall, pad: a block with a steel edge on both sides
static NOIN void ledge(F x,F s,F l,F w,F h,u32 c){F y=gY+h;dusk(x-w/2,x+w/2,s,s+l,h);slab(x-w/2,x+w/2,s,s+l,gY,y,y,M_PLAZA,M_CONC,c);FOR(e,2)barS(x+(e?w/2:-w/2),s,y-.03,x+(e?w/2:-w/2),s+l,y-.03,.045,0x5a5f6a);box_(x-w/2,x+w/2,s,s+l,y,y);rim(x-w/2,x+w/2,s,s+l,y,y,LOG);}
static void fbar(F x,F s,F l,F h,u32 c){F y=gY+h;dusk(x-.05,x+.05,s,s+l,h);barS(x,s,y,x,s+l,y,.055,c);int n=(int)(l/3)+1;FOR(i,n+1){F z=s+.2+(l-.4)*i/n;lump(x,z,gY,.07,.07,h,M_METAL,c);lump(x,z,gY,.5,.12,.02,M_METAL,0x30333a);}edge(x,s+bS,y+.05,x,s+l+bS,y+.05,RAIL);}
static void bench(F x,F s){dusk(x-.25,x+.25,s,s+2.4,.45);prop(P_BENCH,x,s,1,0);box_(x-.25,x+.25,s,s+2.4,gY+.45,gY+.45);rim(x-.25,x+.25,s,s+2.4,gY+.45,gY+.45,LOG);}
static void kick(F x,F s,F l,F w,F h){dusk(x-w/2,x+w/2,s+l*.4,s+l,h*.7);slab(x-w/2,x+w/2,s,s+l,gY,gY+.01,gY+h,M_WOOD,M_PLAIN,0xc98f55);solid(x-w/2,x+w/2,s,s+l,gY,gY+h,0,0,K_BOX);if(nRamp<8)ramps[nRamp++]=(Ramp){x,s+l+bS,l,w/2,h,0};}
static void slope(F x0,F x1,F s0,F s1,F h0,F h1,int m,u32 c){slab(x0,x1,s0,s1,-.1,h0,h1,m,M_CONC,c);box_(x0,x1,s0,s1,h0,h1);}
// stairs down from h to 0, with rails and sloping ledges beside them
static void steps(F x0,F x1,F s,F h,int n,u32 c){F l=n*.34;FOR(i,n-1)slab(x0,x1,s+i*.34,s+i*.34+.34,-.1,h*(n-1-i)/n,h*(n-1-i)/n,M_CONC,M_PLAIN,c-(i&1)*0x0e0e0e);solid(x0,x1,s,s+l,h,0,n,0,K_STAIR);if(nRamp<8)ramps[nRamp++]=(Ramp){(x0+x1)/2,s+bS,3,(x1-x0)/2,h,0};}
static void handrail(F x,F s,F l,F h,u32 c){F a=s-.7,b=s+l+.7,A=h+.72,B_=.72;barS(x,a,A,x,s,A,.05,c);barS(x,s,A,x,s+l,B_,.05,c);barS(x,s+l,B_,x,b,B_,.05,c);lump(x,a+.05,h,.07,.07,.72,M_METAL,c);lump(x,s+l*.5,h*.5-.1,.07,.07,.8,M_METAL,c);lump(x,b-.05,0,.07,.07,.72,M_METAL,c);edge(x,a+bS,A+.05,x,b+bS,B_+.05,RAIL);}
static void hubba(F x,F s,F l,F h,u32 c){F y=.42;slab(x-.32,x+.32,s-1.2,s,h,h+y,h+y,M_PLAZA,M_CONC,c);slab(x-.32,x+.32,s,s+l,-.1,h+y,y,M_PLAZA,M_CONC,c);box_(x-.32,x+.32,s-1.2,s,h+y,h+y);box_(x-.32,x+.32,s,s+l,h+y,y);edge(x,s-1.2+bS,h+y,x,s+bS,h+y,LOG);edge(x,s+bS,h+y,x,s+l+bS,y,LOG);}
static void quart(int sd,F x,F s0,F s1,F h){F l=h/.691*VERT_,a=sd>0?x-l:x,b=sd>0?x:x+l;solid(a,b,s0,s1,0,h,sd,0,K_QP);const Blok*q=bk_+nBk-1;int n=(int)((s1-s0)/4+.5);
  FOR(j,n)FOR(i,7){F u=i/7.,v=(i+1)/7.,p[4][3];u=u*(1.4-.4*u);v=v*(1.4-.4*v);FOR(k,4){F X=k==1||k==2?v:u,S=s0+(s1-s0)*(j+(k>1))/n;X=x-sd*l*(1-X);S=clamp(S,s0+1e-4,s1-1e-4)+bS;p[k][0]=X;p[k][1]=bh(q,X,S)+.005;p[k][2]=S;}quad4(p[0],p[1],p[2],p[3],-sd*.3,1,0,i==6?M_PLAIN:M_CONC,i==6?0xe8483a:0xa9b4bd);}
  barS(x,s0+4,h+.02,x,s1-4,h+.02,.06,0xd8dde4);slab(sd>0?x:x-.9,sd>0?x+.9:x,s0+4,s1-4,0,h,h,M_WOOD,M_PLAIN,0x4a5260);if(nRamp<8)ramps[nRamp++]=(Ramp){sd*17.,(s0+s1)/2+bS,3,3,h,0};}
static void tree(F x,F s,int palm){F y=gY;dusk(x-.7,x+.7,s-.7,s+.7,.5);lump(x,s,y,1.5,1.5,.45,M_CONC,GRAN);box_(x-.75,x+.75,s-.75,s+.75,y+.45,y+.45);F k=.85+gen()*.4;
  if(palm){tub(x,s,y+.4,y+6.4*k,.17,.11,5,M_PLAIN,0x8a6a48);FOR(i,8){F a=i*TAU/8+k,c=cos(a),d=sin(a),h=y+6.4*k,p[4][3]={{x-d*.3,h,s+bS+c*.3},{x+d*.3,h,s+bS-c*.3},{x+c*1.5+d*.4,h+.35,s+bS+d*1.5-c*.4},{x+c*1.5-d*.4,h+.35,s+bS+d*1.5+c*.4}},q[2][3]={{x+c*2.7+d*.05,h-.9,s+bS+d*2.7},{x+c*2.7-d*.05,h-.9,s+bS+d*2.7}};FOR(e,2){quad4(p[0],p[1],p[2],p[3],0,e?-1:1,0,M_LEAF,0x3f8a3c);quad4(p[3],p[2],q[0],q[1],0,e?-1:1,0,M_LEAF,0x4f9a40);}}return;}
  prop(P_TREE,x,s,k,gen()<.5?0x4f8f3e:0x5fa044);}
// a long bed of green in a stone frame
static void hedge(F x,F s,F l,int st){tree(x,s+l/2,st);ledge(x,s,l,2,.5,st?0xf0e6d4:0xb0a89c);lump(x,s+l/2,gY+.5,1.5,l-.5,.38,M_LEAF,st?0x5a9a48:0x47803a);FOR(i,(int)(l*.6))lump(x+(gen()-.5)*1.1,s+.5+gen()*(l-1),gY+.84,.34,.34,.16,M_PLAIN,PAINT[(int)(gen()*8)]);solid(x-.75,x+.75,s+.25,s+l-.25,gY+.85,gY+.85,0,0,K_BOX);}
static void car(F x,F s){u32 c=PAINT[(int)(gen()*8)],g=0x1b222c;int van=gen()<.22;F w=.92,y=gY,L=van?5:4.4,r=van?2.1:1.42;dusk(x-w,x+w,s,s+L,1);slab(x-w,x+w,s,s+L,y+.28,y+.82,y+.76,M_METAL,M_METAL,c);
  F a=van?.1:.75,b=van?4:3.35,p[8][3];FOR(i,8){F t=i&4?.14:0;p[i][0]=x+(i&1?1:-1)*(w-.05-t);p[i][1]=y+(i&4?r:.78);p[i][2]=bS+s+(i&2?b-(i&4?van?.5:.75:0):a+(i&4?van?.05:.4:0));}quad4(p[4],p[5],p[7],p[6],0,1,0,M_METAL,c);quad4(p[0],p[1],p[5],p[4],0,0,-1,M_METAL,g);quad4(p[2],p[3],p[7],p[6],0,0,1,M_METAL,g);quad4(p[0],p[2],p[6],p[4],-1,0,0,M_METAL,van?c:g);quad4(p[1],p[3],p[7],p[5],1,0,0,M_METAL,van?c:g);
  prop(P_TAIL,x,s,1,0);prop(P_NOSE,x,s+L,1,0);
  box_(x-w,x+w,s,s+L,y+.8,y+.8);box_(x-w+.1,x+w-.1,s+a+.3,s+b-.5,y+r,y+r);}
static void hydrant(F x,F s){prop(P_HYD,x,s,1,0);dusk(x-.13,x+.13,s-.1,s+.1,.7);box_(x-.2,x+.2,s-.15,s+.15,gY+.7,gY+.7);}
static void can(F x,F s){prop(P_CAN,x,s,1,0);dusk(x-.28,x+.28,s-.2,s+.2,1);}
// someone who watches from the wall of a house
static void fan(F x,F s){prop(P_FAN,x,s,1,PAINT[(int)(gen()*8)]);dusk(x-.18,x+.18,s-.12,s+.12,1.6);}
static void lamps(F hw,int lo){FOR(i,3)FOR(e,2){F s=14+28*i,x=(e?1:-1)*hw;gY=lo?H(x,s+bS):0;prop(P_LAMP,x,s,e?-1:1,0);}}
// ---- the houses along one side, from a to b in the block: shops at the street, floors above. st: 0 town, 1 low and bright at the water
static void houses(int sd,F hw,F a,F b,int st){static const u32 WC[2][8]={{0x9c5a42,0xb8a58a,0x7d8794,0x8c4a3a,0xc9bda6,0x5d6c80,0xa87c58,0x6f7a78},{0xe8d5b0,0xe89a78,0x9ccac4,0xf0ead8,0xe8b85a,0xc87a6a,0xa8c0d8,0xf2dcc0}};static const u32 NC[]={0xff3a78,0x2ad8ff,0xffb020,0x7dff5a,0xb060ff,0xff5a30};
  F s=a;while(s<b-1){F w=11+gen()*11;if(b-s-w<9)w=b-s;F h=st?7.5+gen()*8:13+gen()*gen()*46,x0=sd>0?hw:-hw-34,x1=sd>0?hw+34:-hw,g=4.1,X=sd>0?x0:x1,o=-sd;u32 c=WC[st][(int)(gen()*8)];sSd=(int)(gen()*255);
    F p[4][3]={{X,0,s+bS},{X,0,s+w+bS},{X,g,s+w+bS},{X,g,s+bS}};quad4(p[0],p[1],p[2],p[3],o,0,0,M_SHOP,c);FOR(e,2){F S=e?s+w:s,q[4][3]={{x0,0,S+bS},{x1,0,S+bS},{x1,h,S+bS},{x0,h,S+bS}};quad4(q[0],q[1],q[2],q[3],0,0,e?1:-1,M_WALL,c);}
    F r[4][3]={{X,g,s+bS},{X,g,s+w+bS},{X,h,s+w+bS},{X,h,s+bS}};quad4(r[0],r[1],r[2],r[3],o,0,0,M_WALL,c);
#define OUT_(d0,d1) o>0?X+(d0):X-(d1),o>0?X+(d1):X-(d0)
    slab(OUT_(0,.28),s+.05,s+w-.05,g-.1,g+.18,g+.18,M_PLAIN,M_PLAIN,0xd8d2c4);slab(OUT_(-.5,.35),s,s+w,h-.5,h+.25,h+.25,M_PLAIN,M_PLAIN,c-0x202020);if(h>16&&!st)slab(OUT_(-14,-2.5),s+2,s+w-2,h,h+5,h+5,M_PLAIN,M_WALL,c);
    // awnings and signs over the pavement
    for(F z=s+2.1;z<s+w-2.5;z+=4.2){F q=gen();if(q<.5){u32 k=PAINT[(int)(gen()*8)];F y=3.05,A[]={X,y+.55,z-1.9+bS},B_[]={X,y+.55,z+1.9+bS},C[]={X+o*1.25,y,z+1.9+bS},D[]={X+o*1.25,y,z-1.9+bS},E[]={C[0],y-.28,C[2]},F_[]={D[0],y-.28,D[2]};quad4(A,B_,C,D,0,1,0,M_WOOD,k);quad4(A,B_,C,D,0,-1,0,M_PLAIN,k-0x000000);quad4(C,D,F_,E,o,0,0,M_WOOD,k);}
      else if(q<.72)slab(OUT_(.15,1.05),z-.09,z+.09,4.4,6.6+q*2,6.6+q*2,M_NEON,M_NEON,NC[(int)(gen()*6)]);if(gen()<.16)fan(X+o*.3,z);}
    s+=w;}
  // the end of the side street
  sSd=77;slab(sd>0?hw+34:-hw-60,sd>0?hw+60:-hw-34,90,118,0,18,18,M_PLAIN,M_WALL,WC[st][3]);}
// a barrier across a side street
static void fence(F hw){FOR(e,2){F x=e?hw-.5:.5-hw;FOR(i,3){F s=98+i*4.4;gY=0;dusk(x-.06,x+.06,s,s+3.6,1);prop(P_FENCE,x,s,1,0);}edge(x,98+bS,1,x,110.4+bS,1,LOG);}}
// the ground of a block: s0..s1 between x0 and x1
static void floor_(F x0,F x1,F s0,F s1,int m,u32 c){F p[4][3]={{x0,0,s0+bS},{x1,0,s0+bS},{x1,0,s1+bS},{x0,0,s1+bS}};quad4(p[0],p[1],p[2],p[3],0,1,0,m,c);}
static void walk(F a,F b){u32 c=0xb4aea4;FOR(e,3){F s0=e==0?1:e==1?2.6:92.4,s1=e==0?2.6:e==1?92.4:94,h0=e==0?0:.15,h1=e==2?0:.15;slab(a,b,s0,s1,0,h0+.002,h1+.002,M_WALK,M_CONC,c);box_(a,b,s0,s1,h0,h1);}}
// ---- where the furniture goes: sets of rows, each a kind, x, s, length, width, height, colour; a row of 0 ends a set
enum{LG=1,FB,KI,BE,TE_,HY_,CN_,HD_};enum{c0,cW,cG,cS,cP,cY,cB,cR,cN,cD};static const u32 CO3[]={0,0xd8d4cc,0xa8a298,0xc8c0b0,0xd8a868,0xe8b83a,0x3ab0c8,0xd8402c,0x9aa3ad,0xe8e4da};
#define FR(k,x,s,l,w,h,c) {k,(int)(((x)+16)*8),(int)((s)*2),(int)((l)*2),(int)((w)*20),(int)((h)*100+.5),c}
static const u8 SKL_[][7]={
 // 0-2: along the middle of the road
 FR(KI,0,34,2.5,2.6,.62,0),FR(FB,0,41,10,0,.5,cY),FR(LG,0,62,7,3,.3,cP),FR(LG,0,79,9,.6,.45,cW),{0},
 FR(LG,0,30,9,.6,.45,cW),FR(KI,-1.6,47,2.5,2.4,.62,0),FR(KI,1.6,47,2.5,2.4,.62,0),FR(FB,1.6,54,9,0,.55,cB),FR(FB,-1.6,54,9,0,.55,cY),FR(LG,0,72,8,3.2,.3,cP),FR(FB,0,85,7,0,.4,cR),{0},
 FR(FB,0,33,11,0,.42,cR),FR(LG,0,52,6,3,.3,cP),FR(KI,0,68,2.5,3,.62,0),FR(LG,0,74.5,9,.6,.5,cW),{0},
 // 3: a pavement with a loading dock, 4: one without
 FR(BE,9,16,0,0,0,0),FR(BE,9,20.5,0,0,0,0),FR(HY_,8.2,29,0,0,0,0),FR(CN_,8,44,0,0,0,0),FR(LG,9.6,62,12,.6,.42,cG),FR(LG,10.4,80,8,2.6,.3,cG),{0},
 FR(LG,10,12,9,.6,.42,cG),FR(TE_,8,31,0,0,0,0),FR(LG,11,30,8,2.4,.3,cG),FR(BE,10,46,0,0,0,0),FR(BE,10,50.5,0,0,0,0),FR(BE,10,55,0,0,0,0),FR(HY_,8.4,64,0,0,0,0),FR(TE_,8,75,0,0,0,0),FR(FB,11,70,12,0,.45,cN),FR(CN_,13.6,60,0,0,0,0),{0},
 // 5: the quay
 FR(LG,-13.6,8,24,.7,.45,cG),FR(LG,-13.6,37,24,.7,.45,cG),FR(LG,-13.6,66,24,.7,.45,cG),FR(TE_,-8.4,12,0,0,0,0),FR(TE_,-8.4,30,0,0,0,0),FR(TE_,-8.4,48,0,0,0,0),FR(TE_,-8.4,66,0,0,0,0),FR(TE_,-8.4,84,0,0,0,0),FR(BE,-10.9,30,0,0,0,0),FR(BE,-10.9,72,0,0,0,0),FR(KI,-11,46,2.5,2.2,.55,0),FR(FB,-11,52,8,0,.5,cB),{0},
 // 6: the terrace of a square, 7 and 8: below its stairs
 FR(LG,-4.6,1,10,.7,.45,cG),FR(LG,4.6,6,10,.7,.45,cG),FR(LG,0,9,8,2.8,.3,cP),FR(HD_,-9.5,6,9,0,0,0),FR(HD_,9.5,1,9,0,0,0),FR(FB,-12.6,4,10,0,.45,cR),FR(LG,12.4,13,10,.7,.45,cG),FR(BE,-7.4,18,0,0,0,0),FR(BE,7.4,18,0,0,0,0),{0},
 FR(LG,-3.4,0,12,.7,.45,cG),FR(KI,3.4,1,2.5,2.6,.62,0),FR(FB,3.4,8,9,0,.5,cY),FR(LG,-1,18,7,3.2,.3,cP),FR(LG,9,3,12,.7,.42,cG),FR(BE,-8.6,3,0,0,0,0),FR(BE,-8.6,8,0,0,0,0),FR(HD_,9.6,20,7,0,0,0),FR(HD_,-9.4,15,9,0,0,0),{0},
 FR(KI,0,4,2.5,3,.7,0),FR(LG,0,11.5,9,.6,.55,cW),FR(LG,-5,0,13,.7,.42,cG),FR(FB,5,2,13,0,.45,cB),FR(HD_,-10,6,12,0,0,0),FR(LG,10,16,9,2.6,.45,cG),FR(BE,9.6,0,0,0,0,0),FR(BE,9.6,5,0,0,0,0),{0},
 // 9: the skatepark
 FR(FB,-9,22,13,0,.45,cY),FR(LG,9,20,14,.7,.42,cD),FR(FB,-12.5,60,14,0,.45,cR),FR(LG,12.5,58,13,.7,.42,cD),FR(KI,0,85,2.5,3.4,.55,0),{0}};
static int palms;static void lay(int n,F s0,int d){const u8*q=SKL_[0];while(n)if(!*q){n--;q+=7;}else q+=7;for(;*q;q+=7){F x=(q[1]/8.-16)*d,s=s0+q[2]/2.,l=q[3]/2.,w=q[4]/20.,h=q[5]/100.;u32 c=CO3[q[6]];switch(*q){case LG:ledge(x,s,l,w,h,c);break;case FB:fbar(x,s,l,h,c);break;case KI:kick(x,s,l,w,h);break;case BE:bench(x,s);break;case TE_:tree(x,s,palms);break;case HY_:hydrant(x,s);break;case CN_:can(x,s);break;default:hedge(x,s,l,palms);}}}
enum{ASPH=0x4a4d55};
static void onRoad(void){gY=0;gM=M_ROAD;gC=ASPH;}static void onWalk(void){gY=.15;gM=M_WALK;gC=0xb4aea4;}
// ---- the blocks
static void bStreet(int v,int side,int sea){F hw=15;floor_(sea?-15:-hw-60,hw+60,0,SKB,M_ROAD,ASPH);walk(6.5,hw+.1);walk(-hw-.1,-6.5);
  onRoad();static const u8 CS_[3][8]={{9,16,23,46,52,60,78,85},{12,30,37,44,58,65,72,86},{8,15,40,47,54,68,75,88}};FOR(e,2)FOR(i,8)if(gen()<.72)car(e?5.35:-5.35,CS_[(v+e)%3][i]);
  lay(v,0,1);
  onWalk();FOR(e,2){int d=e?1:-1;if(sea&&!e)continue;if((e+v)&1){
      // a loading dock on the wall: a ramp up, a ledge, stairs down
      F a=hw-4.2;slope(d>0?a:-hw,d>0?hw:-a,26,33,.15,1.05,M_CONC,0x9d9a94);slope(d>0?a:-hw,d>0?hw:-a,33,50,1.05,1.05,M_CONC,0xa8a49c);steps(d>0?a:-hw,d>0?hw:-a,50,1.05,6,0xb2aea6);edge(d*(a+.05),33+bS,1.05,d*(a+.05),50+bS,1.05,LOG);barS(d*a,33,1.02,d*a,50,1.02,.05,0xe8b83a);handrail(d*(a+2),50,2.04,1.05,0xc8ccd4);dusk(d>0?a:-hw,d>0?hw:-a,33,50,.6);
      }lay(3+!((e+v)&1),0,d);}
  if(sea){// the quay: water on the left, one long granite edge
    onWalk();lay(5,0,1);
    FOR(i,8){lump(-14.7,1+i*13.4,.1,.12,.12,1,M_METAL,0xe8ecf0);}barS(-14.7,1,1.1,-14.7,111,1.1,.05,0xe8ecf0);barS(-14.7,1,.65,-14.7,111,.65,.03,0xe8ecf0);slab(-15.4,-14.9,0,SKB,-3,0,0,M_CONC,M_CONC,GRAN);F p[4][3]={{-420,-1.6,bS},{-15.3,-1.6,bS},{-15.3,-1.6,bS+SKB},{-420,-1.6,bS+SKB}};quad4(p[0],p[1],p[2],p[3],0,1,0,M_SEA,0x206080);
    // boats
    FOR(i,2){F x=-36-gen()*50,s=20+i*50+gen()*20;gY=-1.7;prop(P_BOAT,x,s,1,0);F A[]={x,.8,bS+s+3.8},B_[]={x,8.2,bS+s+3.9},C[]={x,.8,bS+s};FOR(k,2)quad4(A,B_,C,C,k?1:-1,0,0,M_PLAIN,0xfffaf0);}}
  else houses(-1,hw,0,96,0);houses(1,hw,0,96,sea);
  // the arch over the line
  if(!bS){FOR(e,2)lump(e?6.9:-6.9,20,0,.3,.3,6.4,M_METAL,0xd8dce4);FOR(i,14)FOR(j,2){F x=-7+i,y=5.2+j*.6,p[4][3]={{x,y,19.9},{x+1,y,19.9},{x+1,y+.6,19.9},{x,y+.6,19.9}};quad4(p[0],p[1],p[2],p[3],0,0,-1,M_PLAIN,(i+j)&1?0x14151a:0xfaf6ea);}}if(!sea)fence(hw);lamps(7.2,1);if(!sea)FOR(i,3){can(-14.2,20+i*24);}}
// a square: a ramp up, a terrace with ledges, stairs down over its whole width. v: another set of things below the stairs
static void bPlaza(int v,F h,F a,F b,int st){F hw=bHw[(int)(bS/SKB+.5)],l;int n=(int)(h/.165+.5);l=n*.34;u32 c=v?0xb8a890:0xaca79e,g=v?0xe4dccb:0x8f8a86;floor_(-hw-60,hw+60,95,SKB,M_ROAD,ASPH);floor_(-hw-60,hw+60,-1,95,M_PLAZA,c);
  slope(-hw,hw,a,a+h*5.2,0,h,M_PLAZA,c);slope(-hw,hw,a+h*5.2,b,h,h,M_PLAZA,c);steps(-hw,hw,b,h,n,0xd2ccc2);F t=a+h*5.2+2;gY=h;gM=M_PLAZA;gC=c;
  // a yellow strip says that the stairs begin
  slab(-hw,hw,b-.7,b-.02,h,h+.006,h+.006,M_PLAIN,M_PLAIN,0xe5b52a);
  lay(6,t,1);
  FOR(e,2){int d=e?1:-1;handrail(d*2.6,b,l,h,0xd8dce4);hubba(d*6,b,l,h,g);handrail(d*10,b,l,h,0xe8b83a);hubba(d*13,b,l,h,g);}
  gY=0;lay(7+v,b+l+8,1);
  houses(-1,hw,0,96,st);houses(1,hw,0,96,st);lamps(hw-3.6,1);
  // a town hall front
  if(h>1.3)FOR(i,7){F x=hw+.1,s=t+i*4.2;tub(x,s,h,h+6.4,.5,.42,8,M_PLAIN,0xe4ded0);if(i==6){slab(hw-.6,hw+.2,t-1.2,s+1.2,h+6.4,h+7.8,h+7.8,M_PLAIN,M_PLAIN,0xe4ded0);}}fence(hw);}
// a skatepark: quarter pipes on both sides, a hump with a rail, a pool
static void bPark(int v){F hw=20,q=hw-.9;u32 c=0xb2b6ba;floor_(-hw-60,hw+60,95,SKB,M_ROAD,ASPH);F p0=52,p1=80,pw=8;floor_(-hw-60,hw+60,0,p0,M_CONC,c);floor_(-hw-60,-pw,p0,p1,M_CONC,c);floor_(pw,hw+60,p0,p1,M_CONC,c);floor_(-hw-60,hw+60,p1,95,M_CONC,c);gY=0;gM=M_CONC;gC=c;
  quart(1,q,6,44,1.9);quart(-1,-q,6,44,1.9);quart(1,q,52,92,2.2);quart(-1,-q,52,92,2.2);
  solid(-4,4,24,40,0,1.1,4.6,2.4,K_HUMP);{const Blok*b=bk_+nBk-1;static const F U[]={0,2.4,5.6,8},V[]={0,4.6,11.4,16};FOR(i,3)FOR(j,3){F p[4][3];FOR(k,4){F x=-4+U[i+(k==1||k==2)],s=24+bS+V[j+(k>1)];p[k][0]=x;p[k][1]=bh(b,x,s)+.004;p[k][2]=s;}quad4(p[0],p[1],p[2],p[3],0,1,0,i==1&&j==1?M_WOOD:M_CONC,i==1&&j==1?0xd8a868:0xd86a4a);}}
  gY=1.1;ledge(v?-1:1,28.8,6.4,.5,.4,0xe8e4da);gY=0;lay(9,0,1);
  solid(-pw,pw,p0,p1,0,1.7,6,0,K_POOL);{const Blok*b=bk_+nBk-1;FOR(i,14)FOR(j,10){F p[4][3];FOR(k,4){static const F D[]={0,.05,.17,.38,.7,1.2,1.9,2.6};int a=i+(k==1||k==2);F x=a<7?-pw+D[a]:a==7?0:pw-D[14-a],s=p0+(j+(k>1))*2.8;x=clamp(x,-pw+1e-3,pw-1e-3);if(a==0||a==14)x=x<0?-pw:pw;s=clamp(s,p0,p1)+bS;p[k][0]=x;p[k][1]=bh(b,x,s);p[k][2]=s;}int e=i==0||i==13;quad4(p[0],p[1],p[2],p[3],0,1,0,e?M_PLAIN:M_CONC,e?0x2f6fb0:0x7cc4d8);}
    FOR(e,2)barS(e?pw:-pw,p0,.02,e?pw:-pw,p1,.02,.09,0xf0ece0);}
  houses(-1,hw,0,96,0);houses(1,hw,0,96,0);lamps(hw-.4,0);FOR(e,2)FOR(i,4)fan((e?1:-1)*(hw-.4),10+i*19+e*5);fence(hw);}
static void sWorld(void){memset(B,0,sizeof B);memset(RQ,90,sizeof RQ);memset(HE,0,sizeof HE);sd=11+crI*37;nRamp=nTree=nWall=nNDL=nBend=NPF=nRL=rlN=rpN=nBk=nSR=nGap=0;knot(0,0);knot(1000,0);PM0[0]=PM0[1]=0;sections();}
// letters over the jumps, one a lap; named gaps over the stairs
static void sPark(void){static const char*GN[]={"City hall steps","Plaza six","Curb cutter","Over the hump"};FOR(l,3){Sec*q=SC2+l+1;F s=(l*NB+l+1)*SKB;int k=q->k;LT3[l].x=0;LT3[l].s=s+(k=='C'?40.5:k=='A'||k=='W'?q->a==0?39:q->a==1?51:73:52);LT3[l].h=k=='D'?3:2.4;int n=0;
    FOR(i,NB){int g=SC2[i].k,z=g=='D'?0:g=='B'?1:g=='C'?3:SC2[i].a==0?2:-1;if(z<0||n>2)continue;n++;F a=(l*NB+i)*SKB+(z<2?50:z==2?36.4:37),b=z<2?a+(z?2:3.4):z==2?a+4:a+4;GAPS[nGap++]=(Gap){GN[z],(F)(z==0?500:300),a-6.5,0,7,b+6.5,0,7};}}}
static void sHoop(void){nHO=0;}
static void sMesh(void){TR_.c=BG_.c=FL_.c=LF_.c=0;nV=nF=0;palms=crI==10;gdata(OWN(0),0,76000*20,1);FOR(i,NB)bHw[i]=SC2[i].k=='C'?20:SC2[i].k=='B'?17:SC2[i].k=='D'?16.5:14.8;
  FOR(i,NB){Sec*q=SC2+i;bS=i*SKB;vAt[i]=nF+nV;int sea=q->k=='W',v=q->a;if(q->k=='A'||sea)bStreet(v,0,sea);else if(q->k=='B')bPlaza(v,.99,10,50,palms);else if(q->k=='D')bPlaza(v,1.65,8,50,palms);else bPark(v);}flush();vAt[NB]=nF;vao(OWN(0));attr(OWN(0),0,3,20,0,0);attr(OWN(0),1,-4,20,12,0);attr(OWN(0),2,-4,20,16,0);
  // the hints of the coach look at every lap of the map
  int n=nRamp;for(int k=1;k<4;k++)FOR(i,n){ramps[nRamp]=ramps[i];ramps[nRamp++].s+=k*SLAP;}}
static void sGround(int r0){F S0=-eye[2];gprog(OWN(0));vao(OWN(0));int k=(int)floor((S0-12)/SKB);FOR(i,5){int b=imod(k+i,NB);u1(OWN(0),(k+i-b)*SKB-S0);da(TRIS,vAt[b],vAt[b+1]-vAt[b]);}}
