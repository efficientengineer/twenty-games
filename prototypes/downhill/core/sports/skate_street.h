// ---- the street. A lap is 1120 m of a straight street down a hill, in ten blocks of 112 m: flat crossings that end in a lip, steep blocks to land on, stairs, roofs, a drained canal, a pier. A row of numbers says how the ground of a block runs;
// everything on it is an object with its height over that ground: wheels roll over its top, bump into its sides, and its edges can be ground. The same calls that lay a thing down build its picture
#define NOIN __attribute__((noinline))
#define NB 10
#define SKB 112.
#define SLAP 1120.
enum{M_PLAIN,M_ROAD,M_WALK,M_PLAZA,M_CONC,M_WALL,M_SHOP,M_WOOD,M_METAL,M_SEA,M_NEON,M_LEAF,M_SHADE=128};
// the ground of a block: metres along, decimetres down; twice the same place is a drop
enum{Z_CAR,Z_STEP,Z_GAP,Z_ST2,Z_ST1,Z_CAN,Z_ALY,Z_RF2,Z_RF1,Z_PARK,Z_PIER};
static const u8 ZT[][22]={{0,0,44,0,94,120,112,120},{0,0,44,0,64,50,72,50,94,110,112,110},{0,0,44,0,44,45,62,45,94,120,112,120},{0,0,26,0,34,38,56,38,64,76,94,110,112,110},{0,0,30,0,41,55,72,55,94,110,112,110},{0,0,8,0,15,30,96,118,112,118},{0,0,12,0,98,135,112,135},
 {0,0,34,0,34,80,42,80,47,55,78,65,78,145,86,145,91,120,112,120},{0,0,50,0,50,88,60,88,66,58,112,70},{0,0,12,0,38,55,52,55,78,110,112,110},{0,0,30,0,30,60,38,60,43,35,72,35,72,95,80,95,85,70,112,70}};
static f32 Zk[NB*10+1][2];static int zA[NB+1],ob[NB+1],zK[NB];static F zD,zG;
// its height within the lap; zG: how steep it is
static NOIN F zp(F s){int b=(int)clamp(s/SKB,0,NB-1),i=zA[b];while(i<zA[b+1]-2&&Zk[i+1][0]<=s)i++;f32*a=Zk[i],*c=a+2;zG=(c[1]-a[1])/(c[0]-a[0]);return a[1]+zG*(s-a[0]);}
// a top that runs from h0 to h1 along the street; a quarter pipe that rises to the side a; a hump with banks a long and b wide
enum{K_BOX,K_QP,K_HUMP};
typedef struct{f32 x0,x1,s0,s1,h0,h1,a,b;int k;}Blok;static Blok bk_[360];static int nBk,hB;static F bHw[NB];static Rail SR[200];static int nSR;
#define VERT_ .951
static F bh(const Blok*b,F x,F s){switch(b->k){case K_BOX:return lerp(b->h0,b->h1,(s-b->s0)/(b->s1-b->s0));
    case K_QP:{F u=(b->a>0?x-b->x0:b->x1-x)/(b->x1-b->x0)*VERT_;return b->h1*(1-sqrt(1-u*u))/.691*ss(0,4,mn(s-b->s0,b->s1-s));}
    default:return b->h1*clamp(mn(mn(s-b->s0,b->s1-s)/b->a,mn(x-b->x0,b->x1-x)/b->b),0,1);}}
// the height of the street at a place, hB: which object that is, -1 the bare ground
static NOIN F H(F x,F s){F n=floor(s/SLAP),h=0;s-=n*SLAP;int q=(int)mn(s/SKB,NB-1);hB=-1;for(int i=ob[q];i<ob[q+1];i++){const Blok*b=bk_+i;if(s<b->s0||s>b->s1||x<b->x0||x>b->x1)continue;F v=bh(b,x,s);if(v>=h){h=v;hB=i;}}return h+zp(s)-n*zD;}
// how steep the object i is there, across and along
static NOIN void lead(int i,F x,F s,F*g){s=md(s,SLAP);zp(s);g[0]=0;g[1]=zG;if(i<0)return;const Blok*b=bk_+i;F e=.04,a=mx(b->x0,x-e),c=mn(b->x1,x+e),p=mx(b->s0,s-e),q=mn(b->s1,s+e);if(b->k&&c>a)g[0]=(bh(b,c,s)-bh(b,a,s))/(c-a);if(q>p)g[1]+=(bh(b,x,q)-bh(b,x,p))/(q-p);}
// how far to the side one can go: the fronts of the houses, drawn in over the crossing where the next block is narrower
static F skRm(F s){s=md(s,SLAP)/SKB;int i=(int)s;return lerp(bHw[i],bHw[(i+1)%NB],ss(.86,.99,s-i));}
// ---- edges to grind, in place of the round rails
static NOIN void edge(F x0,F s0,F y0,F x1,F s1,F y1,int kind){if(nSR<NEL(SR)){y0+=zp(s0+.01);y1+=zp(s1-.01);SR[nSR++]=(Rail){.kind=kind,.n=1,.len=hyp3(x1-x0,s1-s0,y1-y0),.x0=x0,.s0=s0,.up=y0,.x1=x1,.s1=s1,.t=y1};}}
static Hit sAt(Rail*r,F u){F f=u/r->len,z=lerp(r->s0,r->s1,f),n=rnd0((P.s-z)/SLAP);return(Hit){r,0,f,u,lerp(r->x0,r->x1,f),z+SLAP*n,lerp(r->up,r->t,f)-n*zD,(r->x1-r->x0)/r->len,(r->s1-r->s0)/r->len,(r->t-r->up)/r->len};}
static Hit sNear(F x,F s,F y,F rx,F dn,F up){Rail*b=0;F bf=0,bd=9,n=floor(s/SLAP);y+=n*zD;s-=n*SLAP;FOR(i,nSR){Rail*r=SR+i;if(s<r->s0-1||s>r->s1-1||(r==P.rail0&&P.off<.6))continue;F f=clamp((s-r->s0)/(r->s1-r->s0),0,1),d=fabs(x-lerp(r->x0,r->x1,f)),v=y-lerp(r->up,r->t,f);if(d>rx||v<-dn||v>up)continue;d+=fabs(v)*.5;if(d<bd){bd=d;b=r;bf=f;}}return b?sAt(b,bf*b->len):(Hit){0};}
// ---- building the picture: 20 bytes a corner, two triangles a face; the way they face is worked out from a hint. Heights are over the ground at that very place, so all things lean with the hill by themselves; gA: over the fixed height gB instead (houses)
typedef struct{f32 p[3];u8 n[4],c[4];}SV;static int nV,vAt[NB+1],sSd,hsB,gA;static F gB;
#define VB_ ((SV*)SB)
#define VMAX 18000
// the scratch area is sent off whenever it is full; nF: corners sent so far
static int nF;static void flush(void){gsub(OWN(0),nF*20,SB,nV*20);nF+=nV;nV=0;}
static F bS,gY;static int gM;static u32 gC;
static void sv(const F*p,const F*n,int m,u32 c){if(nV>=VMAX)flush();SV*v=VB_+nV++;v->p[0]=p[0];v->p[1]=p[1];v->p[2]=p[2];FOR(i,3)v->n[i]=(u8)(n[i]*127+128);if(m==M_WALL||m==M_SHOP)v->n[1]=hsB;v->n[3]=m;v->c[0]=c>>16;v->c[1]=c>>8;v->c[2]=c;v->c[3]=sSd;}
static NOIN void quad4(const F*a_,const F*b_,const F*c_,const F*d_,F hx,F hy,F hs,int m,u32 k){const F*A[]={a_,b_,c_,d_};F P4[4][3],*a=P4[0],*b=P4[1],*c=P4[2],*d=P4[3],z=(a_[2]+b_[2]+c_[2]+d_[2])/4;FOR(i,4){memcpy(P4[i],A[i],sizeof*P4);P4[i][1]+=gA?gB:zp(P4[i][2]+(z>P4[i][2]?.004:-.004));}F u[3],w[3],n[3];FOR(i,3){u[i]=c[i]-a[i];w[i]=d[i]-b[i];}u[2]*=-1;w[2]*=-1;crs(u,w,n);norm(n);const F*q[]={a,b,c,a,c,d};if(n[0]*hx+n[1]*hy-n[2]*hs<0){FOR(i,3)n[i]*=-1;q[1]=c;q[2]=b;q[4]=d;q[5]=c;}FOR(i,6)sv(q[i],n,m,k);}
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
static void kick(F x,F s,F l,F w,F h){dusk(x-w/2,x+w/2,s+l*.4,s+l,h*.7);slab(x-w/2,x+w/2,s,s+l,gY,gY+.01,gY+h,M_WOOD,M_PLAIN,0xc98f55);solid(x-w/2,x+w/2,s,s+l,gY,gY+h,0,0,K_BOX);if(nRamp<32)ramps[nRamp++]=(Ramp){x,s+l+bS,l,w/2,h,0};}
// stairs of the whole width, where the ground of the block falls away: a picture on a steep slope, with rails and ledges beside them
static void stairs(F hw,F s,F l,F h,u32 c){int n=(int)(h/.17+.5);F y=zp(bS+s-.1);gA=1;gB=y;FOR(i,n){F a=s+l*i/n+bS,b=a+l/n,t=-h*i/n,p[6][3]={{-hw,t,a},{hw,t,a},{hw,t,b},{-hw,t,b},{hw,t-h/n,b},{-hw,t-h/n,b}};quad4(p[0],p[1],p[2],p[3],0,1,0,M_CONC,c);quad4(p[3],p[2],p[4],p[5],0,0,1,M_PLAIN,c-0x2a2a2a);}gA=0;slab(-hw,hw,s-.7,s-.02,0,.006,.006,M_PLAIN,M_PLAIN,0xe5b52a);
  FOR(e,2){int d=e?1:-1;for(F x=3.6;x<11;x+=6.6){F X=d*x;barS(X,s-1,.75,X,s+l+1.2,.75,.055,x>9?0xe8b83a:0xd8dce4);FOR(k,4)lump(X,s-.9+(l+2)*k/3,0,.07,.07,.75,M_METAL,0x9aa3ad);edge(X,s-1+bS,.8,X,s+l+1.2+bS,.8,RAIL);}
    F X=d*6.9;slab(X-.35,X+.35,s-1.5,s,0,.45,.45,M_PLAZA,M_CONC,GRAN);slab(X-.35,X+.35,s,s+l+.2,-.2,.45,.45,M_PLAZA,M_CONC,GRAN);box_(X-.35,X+.35,s-1.5,s+l,.45,.45);edge(X,s-1.5+bS,.45,X,s+l+bS,.45,LOG);}}
static void quart(int sd,F x,F s0,F s1,F h){F l=h/.691*VERT_,a=sd>0?x-l:x,b=sd>0?x:x+l;solid(a,b,s0,s1,0,h,sd,0,K_QP);const Blok*q=bk_+nBk-1;int n=(int)((s1-s0)/4+.5);
  FOR(j,n)FOR(i,7){F u=i/7.,v=(i+1)/7.,p[4][3];u=u*(1.4-.4*u);v=v*(1.4-.4*v);FOR(k,4){F X=k==1||k==2?v:u,S=s0+(s1-s0)*(j+(k>1))/n;X=x-sd*l*(1-X);S=clamp(S,s0+1e-4,s1-1e-4)+bS;p[k][0]=X;p[k][1]=bh(q,X,S)+.005;p[k][2]=S;}quad4(p[0],p[1],p[2],p[3],-sd*.3,1,0,i==6?M_PLAIN:M_CONC,i==6?0xe8483a:0xa9b4bd);}
  barS(x,s0+4,h+.02,x,s1-4,h+.02,.06,0xd8dde4);slab(sd>0?x:x-.9,sd>0?x+.9:x,s0+4,s1-4,0,h,h,M_WOOD,M_PLAIN,0x4a5260);if(nRamp<32)ramps[nRamp++]=(Ramp){sd*17.,(s0+s1)/2+bS,3,3,h,0};}
static void tree(F x,F s,int palm){F y=gY;dusk(x-.7,x+.7,s-.7,s+.7,.5);lump(x,s,y,1.5,1.5,.45,M_CONC,GRAN);box_(x-.75,x+.75,s-.75,s+.75,y+.45,y+.45);F k=.85+gen()*.4;
  if(palm){tub(x,s,y+.4,y+6.4*k,.17,.11,5,M_PLAIN,0x8a6a48);FOR(i,8){F a=i*TAU/8+k,c=cos(a),d=sin(a),h=y+6.4*k,p[4][3]={{x-d*.3,h,s+bS+c*.3},{x+d*.3,h,s+bS-c*.3},{x+c*1.5+d*.4,h+.35,s+bS+d*1.5-c*.4},{x+c*1.5-d*.4,h+.35,s+bS+d*1.5+c*.4}},q[2][3]={{x+c*2.7+d*.05,h-.9,s+bS+d*2.7},{x+c*2.7-d*.05,h-.9,s+bS+d*2.7}};FOR(e,2){quad4(p[0],p[1],p[2],p[3],0,e?-1:1,0,M_LEAF,0x3f8a3c);quad4(p[3],p[2],q[0],q[1],0,e?-1:1,0,M_LEAF,0x4f9a40);}}return;}
  prop(P_TREE,x,s,k,gen()<.5?0x4f8f3e:0x5fa044);}
// a long bed of green in a stone frame
static void hedge(F x,F s,F l,int st){tree(x,s+l/2,st);ledge(x,s,l,2,.5,st?0xf0e6d4:0xb0a89c);lump(x,s+l/2,gY+.5,1.5,l-.5,.38,M_LEAF,st?0x5a9a48:0x47803a);FOR(i,(int)(l*.6))lump(x+(gen()-.5)*1.1,s+.5+gen()*(l-1),gY+.84,.34,.34,.16,M_PLAIN,PAINT[(int)(gen()*8)]);solid(x-.75,x+.75,s+.25,s+l-.25,gY+.85,gY+.85,0,0,K_BOX);}
static void car(F x,F s){u32 c=PAINT[(int)(gen()*8)],g=0x1b222c;int van=gen()<.22;F w=.92,y=gY,L=van?5:4.4,r=van?2.1:1.42;dusk(x-w,x+w,s,s+L,1);slab(x-w,x+w,s,s+L,y+.28,y+.82,y+.76,M_METAL,M_METAL,c);
  F a=van?.1:.75,b=van?4:3.35,p[8][3];FOR(i,8){F t=i&4?.14:0;p[i][0]=x+(i&1?1:-1)*(w-.05-t);p[i][1]=y+(i&4?r:.78);p[i][2]=bS+s+(i&2?b-(i&4?van?.5:.75:0):a+(i&4?van?.05:.4:0));}quad4(p[4],p[5],p[7],p[6],0,1,0,M_METAL,c);quad4(p[0],p[1],p[5],p[4],0,0,-1,M_METAL,g);quad4(p[2],p[3],p[7],p[6],0,0,1,M_METAL,g);quad4(p[0],p[2],p[6],p[4],-1,0,0,M_METAL,van?c:g);quad4(p[1],p[3],p[7],p[5],1,0,0,M_METAL,van?c:g);
  prop(P_TAIL,x,s,1,0);prop(P_NOSE,x,s+L,1,0);
  // bonnet, roof and boot: he rolls over it
  solid(x-w-.2,x+w+.2,s-1,s+L+.6,0,r,van?1.6:2.4,.45,K_HUMP);}
static void hydrant(F x,F s){prop(P_HYD,x,s,1,0);dusk(x-.13,x+.13,s-.1,s+.1,.7);box_(x-.2,x+.2,s-.15,s+.15,gY+.7,gY+.7);}
static void can(F x,F s){prop(P_CAN,x,s,1,0);dusk(x-.28,x+.28,s-.2,s+.2,1);}
// someone who watches from the wall of a house
static void fan(F x,F s){prop(P_FAN,x,s,1,PAINT[(int)(gen()*8)]);dusk(x-.18,x+.18,s-.12,s+.12,1.6);}
static void lamps(F hw,int lo){FOR(i,3)FOR(e,2){F s=14+28*i,x=(e?1:-1)*hw;gY=lo?H(x,s+bS):0;prop(P_LAMP,x,s,e?-1:1,0);}}
// ---- the houses along one side, from a to b in the block: shops at the street, floors above; each stands level on its own piece of the hill. st: 0 town, 1 low and bright at the water, 2 no shops: what stands around roofs and canals. up: how much higher than the street they start
static void houses(int sd,F hw,F a,F b,int st,F up){static const u32 WC[2][8]={{0x9c5a42,0xb8a58a,0x7d8794,0x8c4a3a,0xc9bda6,0x5d6c80,0xa87c58,0x6f7a78},{0xe8d5b0,0xe89a78,0x9ccac4,0xf0ead8,0xe8b85a,0xc87a6a,0xa8c0d8,0xf2dcc0}};static const u32 NC[]={0xff3a78,0x2ad8ff,0xffb020,0x7dff5a,0xb060ff,0xff5a30};
  F s=a;while(s<b-1){F w=8+gen()*8;if(b-s-w<7)w=b-s;F h=st==1?7.5+gen()*8:st?8+gen()*14:12+gen()*gen()*40,x0=sd>0?hw:-hw-34,x1=sd>0?hw+34:-hw,g=st==2?-13:4.1,X=sd>0?x0:x1,o=-sd;u32 c=WC[st==1][(int)(gen()*8)];sSd=(int)(gen()*255);hsB=(int)rnd0(-(zp(bS+s+w/2)+up)/.6);hsB=(int)clamp(hsB,0,255);gA=1;gB=hsB*-.6;
    F p[6][3]={{X,0,s+bS},{X,0,s+w+bS},{X,4.1,s+w+bS},{X,4.1,s+bS},{X,-4,s+w+bS},{X,-4,s+bS}};if(st<2){quad4(p[0],p[1],p[2],p[3],o,0,0,M_SHOP,c);quad4(p[0],p[1],p[4],p[5],o,0,0,M_CONC,0x8f8a84);}FOR(e,2){F S=e?s+w:s,q[4][3]={{x0,-4,S+bS},{x1,-4,S+bS},{x1,h,S+bS},{x0,h,S+bS}};quad4(q[0],q[1],q[2],q[3],0,0,e?1:-1,M_WALL,c);}
    F r[4][3]={{X,g,s+bS},{X,g,s+w+bS},{X,h,s+w+bS},{X,h,s+bS}};quad4(r[0],r[1],r[2],r[3],o,0,0,M_WALL,c);
#define OUT_(d0,d1) o>0?X+(d0):X-(d1),o>0?X+(d1):X-(d0)
    slab(OUT_(-.5,.35),s,s+w,h-.5,h+.25,h+.25,M_PLAIN,M_PLAIN,c-0x202020);if(h>16&&!st)slab(OUT_(-14,-2.5),s+2,s+w-2,h,h+5,h+5,M_PLAIN,M_WALL,c);
    // awnings and signs over the pavement
    if(st<2)slab(OUT_(0,.28),s+.05,s+w-.05,4,4.28,4.28,M_PLAIN,M_PLAIN,0xd8d2c4);
    for(F z=s+2.1;z<s+w-2;z+=4.2){F q=gen();if(q<.5&&st<2){u32 k=PAINT[(int)(gen()*8)];F y=3.05,A[]={X,y+.55,z-1.9+bS},B_[]={X,y+.55,z+1.9+bS},C[]={X+o*1.25,y,z+1.9+bS},D[]={X+o*1.25,y,z-1.9+bS},E[]={C[0],y-.28,C[2]},F_[]={D[0],y-.28,D[2]};quad4(A,B_,C,D,0,1,0,M_WOOD,k);quad4(C,D,F_,E,o,0,0,M_WOOD,k);}
      else if(q<(crI==6?.95:.7))slab(OUT_(.15,1.05),z-.09,z+.09,4.4,6.6+q*2,6.6+q*2,M_NEON,M_NEON,NC[(int)(gen()*6)]);if(st<2&&gen()<.16){gA=0;fan(X+o*.3,z);gA=1;}}
    gA=0;s+=w;}
  sSd=77;hsB=(int)clamp(rnd0(-zp(bS+104)/.6),0,255);gA=1;gB=hsB*-.6;slab(sd>0?hw+34:-hw-60,sd>0?hw+60:-hw-34,90,118,-4,18,18,M_PLAIN,M_WALL,WC[0][3]);gA=0;}
// the ground from s0 to s1 between x0 and x1, y over it; d: 1 seen from above, -1 from below
static void floor_(F x0,F x1,F s0,F s1,int m,u32 c,F y,int d){int b=(int)(bS/SKB+.5);for(int i=zA[b];i<zA[b+1]-1;i++){F a=mx(s0+bS,Zk[i][0]),e=mn(s1+bS,Zk[i+1][0]);if(e-a<.1)continue;F p[4][3]={{x0,y,a},{x1,y,a},{x1,y,e},{x0,y,e}};quad4(p[0],p[1],p[2],p[3],0,d,0,m,c);}}
// a long wall beside the ground
static void wall_(F x,F s0,F s1,F y0,F y1,int o,int m,u32 c){F z=s0;FOR(i,(int)((s1-s0)/8+.5)){F p[4][3]={{x,y0,z+bS},{x,y1,z+bS},{x,y1,z+8+bS},{x,y0,z+8+bS}};quad4(p[0],p[1],p[2],p[3],o,0,0,m,c);z+=8;}}
// a bus or a cable car, along the street (l by w) or across it: its roof is a landing, its edges are rails
static void bus(F x,F s,F w,F l,F h,u32 c){dusk(x-w/2,x+w/2,s,s+l,2.6);slab(x-w/2,x+w/2,s,s+l,.4,h,h,M_METAL,M_PLAIN,c);slab(x-w/2-.03,x+w/2+.03,s-.03,s+l+.03,h*.48,h*.8,h*.8,M_PLAIN,M_METAL,0x18222c);FOR(i,8)lump(i&1?x+w/2:x-w/2,s+l*(i/2)/3,h*.46,.12,.12,h*.36,M_PLAIN,c);slab(x-w/2-.05,x+w/2+.05,s-.05,s+l+.05,.75,.95,.95,M_PLAIN,M_PLAIN,0xf4ecd8);
  FOR(i,4){F X=x+(i&1?1:-1)*(w/2-.6*(w>l?2:0)-.15),S=s+(i&2?l-(w>l?.2:1.7):w>l?.2:1.7);lump(X,S,0,w>l?.95:.3,w>l?.3:.95,.95,M_PLAIN,0x15161a);}box_(x-w/2,x+w/2,s,s+l,h,h);if(l>w)rim(x-w/2,x+w/2,s,s+l,h,h,RAIL);}
static void hump(F x0,F x1,F s0,F s1,F h,F a,F b,int m,u32 c){solid(x0,x1,s0,s1,0,h,a,b,K_HUMP);const Blok*q=bk_+nBk-1;F U[]={x0,x0+b,x1-b,x1},V[]={s0,s0+a,s1-a,s1};FOR(i,3)FOR(j,3){F p[4][3];FOR(k,4){F x=U[i+(k==1||k==2)],s=V[j+(k>1)]+bS;p[k][0]=x;p[k][1]=bh(q,x,s)+.004;p[k][2]=s;}quad4(p[0],p[1],p[2],p[3],0,1,0,m,i==1&&j==1?0xe8b83a:c);}}
// ---- where the furniture goes: sets of rows, each a kind, x, s, length, width, height, colour; a row of 0 ends a set
enum{LG=1,FB,KI,BE,TE_,HY_,CN_,HD_,CA_};enum{c0,cW,cG,cS,cP,cY,cB,cR,cN,cD};static const u32 CO3[]={0,0xd8d4cc,0xa8a298,0xc8c0b0,0xd8a868,0xe8b83a,0x3ab0c8,0xd8402c,0x9aa3ad,0xe8e4da};
#define FR(k,x,s,l,w,h,c) {k,(int)(((x)+16)*8),(int)((s)*2),(int)((l)*2),(int)((w)*20),(int)((h)*100+.5),c}
static const u8 SKL_[][7]={
 // 0: a hill street, the flat before its lip, and what waits at the foot of the hill
 FR(LG,0,4,9,3,.3,cP),FR(FB,4.6,24,13,0,.5,cY),FR(LG,-4.6,24,12,.6,.45,cW),FR(KI,0,39.8,4.2,5.4,1.7,0),FR(KI,-9,41,3,3,1,0),FR(LG,0,97,10,3,.3,cP),FR(FB,-4.6,96,12,0,.45,cR),{0},
 // 1: rails down a steep block, 2: the same with a step in it
 FR(FB,4.2,56,28,0,.5,cR),FR(LG,-4.2,60,24,.6,.45,cW),FR(KI,0,86,4,4.6,1.5,0),{0},
 FR(FB,4.2,48,14,0,.5,cB),FR(LG,-4.2,50,12,.6,.45,cW),FR(KI,0,68,4,5.4,1.6,0),FR(FB,-4.2,76,16,0,.5,cY),FR(LG,4.2,78,14,.6,.45,cG),{0},
 // 3: a pavement
 FR(LG,10,6,12,.6,.42,cG),FR(TE_,8.2,24,0,0,0,0),FR(BE,10,30,0,0,0,0),FR(HY_,8,42,0,0,0,0),FR(CA_,8.4,50,0,0,0,0),FR(FB,11.4,54,16,0,.5,cN),FR(CA_,8.4,64,0,0,0,0),FR(TE_,8.2,76,0,0,0,0),FR(CN_,13.6,80,0,0,0,0),FR(LG,10.6,82,10,.6,.42,cG),{0},
 // 4: a square with stairs, two or one
 FR(LG,-4.4,5,12,.7,.45,cG),FR(LG,4.4,5,12,.7,.45,cG),FR(KI,0,21.8,4.2,5,1.5,0),FR(HD_,-12.6,3,14,0,0,0),FR(HD_,12.6,3,14,0,0,0),FR(LG,0,40,8,3,.3,cP),FR(KI,0,51.8,4.2,5,1.5,0),FR(FB,-10.5,39,10,0,.45,cR),FR(FB,10.5,39,10,0,.45,cB),FR(FB,0,74,14,0,.5,cY),FR(LG,-6,70,16,.7,.45,cG),FR(LG,6,70,16,.7,.45,cG),FR(HD_,-12.6,68,20,0,0,0),FR(HD_,12.6,68,20,0,0,0),FR(LG,0,97,9,3,.3,cP),{0},
 FR(LG,-4.4,5,16,.7,.45,cG),FR(LG,4.4,5,16,.7,.45,cG),FR(KI,0,25.6,4.4,6,1.9,0),FR(HD_,-12.6,3,20,0,0,0),FR(HD_,12.6,3,20,0,0,0),FR(FB,0,54,14,0,.5,cY),FR(LG,-5,50,14,.7,.45,cG),FR(LG,5,50,14,.7,.45,cG),FR(KI,0,70,4.2,5,1.6,0),FR(HD_,-12.6,52,14,0,0,0),FR(HD_,12.6,52,14,0,0,0),FR(FB,-6,78,14,0,.5,cR),FR(FB,6,78,14,0,.5,cB),FR(LG,0,97,9,3,.3,cP),{0},
 // 6: the drained canal, 7: the alley
 FR(FB,-4.4,20,16,0,.5,cY),FR(KI,3,30,4.2,4,1.7,0),FR(KI,-3.4,42,4.2,4,1.7,0),FR(FB,4.4,46,22,0,.55,cR),FR(LG,0,74,10,2.6,.3,cS),FR(KI,-3,84,4.2,4.4,1.6,0),FR(FB,4,84,12,0,.5,cB),{0},
 FR(FB,0,18,16,0,.5,cY),FR(KI,0,39,4.2,4,1.7,0),FR(LG,-2.4,58,14,.6,.45,cW),FR(FB,2.6,60,16,0,.5,cB),FR(KI,0,80,4.2,4,1.7,0),FR(LG,0,99,9,3,.3,cP),{0},
 // 8: roofs, two gaps or one
 FR(LG,0,3,9,3,.3,cN),FR(FB,5,8,20,0,.5,cR),FR(LG,-5.4,10,12,1.4,.5,cS),FR(KI,0,29.8,4.2,6.4,1.5,0),FR(FB,0,54,14,0,.5,cY),FR(LG,6,54,12,1.4,.5,cS),FR(LG,-6.4,52,14,.6,.45,cW),FR(KI,0,73.8,4.2,6.4,1.5,0),FR(LG,0,99,9,3,.3,cN),FR(FB,-5,96,13,0,.5,cB),{0},
 FR(FB,0,6,18,0,.5,cB),FR(LG,-6,14,12,1.4,.5,cS),FR(LG,6,24,14,.6,.45,cW),FR(KI,0,45.4,4.6,7,1.9,0),FR(FB,-4.4,74,18,0,.5,cY),FR(LG,4.4,76,14,1.4,.5,cS),FR(KI,0,88,4.2,5,1.5,0),FR(LG,0,101,8,3,.3,cN),{0},
 // 10: down through a car park
 FR(KI,0,7.8,4.2,5,1.4,0),FR(FB,3.4,18,20,0,.5,cY),FR(LG,-3.4,20,16,.6,.45,cW),FR(LG,0,40,8,3,.3,cP),FR(KI,0,48,4,5,1.4,0),FR(FB,-3.4,58,20,0,.5,cR),FR(LG,3.4,58,18,.6,.45,cW),FR(KI,0,84,4.2,5,1.6,0),FR(LG,0,98,10,3,.3,cP),{0},
 // 11: the pier
 FR(FB,3.6,6,18,0,.5,cR),FR(LG,-3.6,8,14,.7,.45,cW),FR(KI,0,25.8,4.2,6,1.5,0),FR(FB,-3.6,49,16,0,.5,cY),FR(LG,3.6,50,14,.7,.45,cB),FR(KI,0,67.8,4.2,6,1.5,0),FR(FB,0,90,14,0,.5,cR),FR(BE,-6.4,92,0,0,0,0),FR(BE,6.4,98,0,0,0,0),{0}};
static int palms;static void lay(int n,int d){const u8*q=SKL_[0];while(n)if(!*q){n--;q+=7;}else q+=7;for(;*q;q+=7){F x=(q[1]/8.-16)*d,s=q[2]/2.,l=q[3]/2.,w=q[4]/20.,h=q[5]/100.;u32 c=CO3[q[6]];switch(*q){case LG:ledge(x,s,l,w,h,c);break;case FB:fbar(x,s,l,h,c);break;case KI:kick(x,s,l,w,h);break;case BE:bench(x,s);break;case TE_:tree(x,s,palms);break;case HY_:hydrant(x,s);break;case CN_:can(x,s);break;case CA_:car(x,s);break;default:hedge(x,s,l,palms);}}}
enum{ASPH=0x4a4d55,PAVE=0xb4aea4};
static void on_(int m,u32 c){gY=0;gM=m;gC=c;}
// ---- the blocks
// the crossing at the end, with the side streets running off between the houses
static void cross(F hw){floor_(-hw-60,hw+60,94,SKB,M_ROAD,ASPH,0,1);FOR(e,2){F x=e?hw+5:-hw-5;gY=0;FOR(i,3){F s=96+i*5;dusk(x-.06,x+.06,s,s+3.6,1);prop(P_FENCE,x,s,1,0);}}}
static void bHill(int z){F hw=14.8;floor_(-6.5,6.5,0,94,M_ROAD,ASPH,0,1);cross(hw);FOR(e,2){floor_(e?6.5:-hw-1,e?hw+1:-6.5,0,94,M_WALK,PAVE,0,1);floor_(e?6.35:-6.6,e?6.6:-6.35,0,94,M_CONC,0xd8d2c8,.02,1);}
  on_(M_ROAD,ASPH);lay(0,1);if(z==Z_CAR)bus(0,51,2.7,9,3,0x9c2f24);if(z==Z_GAP){// the street below the lip: the traffic stands still
    floor_(-hw-60,hw+60,45,61,M_ROAD,ASPH,.004,1);bus(-5,47,11,2.7,3,0x2f6fb0);bus(6.6,48,8,2.5,2.4,0xe8a02a);bus(3,56,7,2.2,1.7,0x3b8f7a);}lay(z==Z_STEP?2:1,1);
  on_(M_WALK,PAVE);int d=(int)(bS/SKB)&1?1:-1;lay(3,d);if(z!=Z_GAP)lay(3,-d);else quart(-d,-d*(hw-.9),6,38,2.6);
  FOR(e,2){int q=e?1:-1;houses(q,hw,0,z==Z_GAP?43:94,palms,0);if(z==Z_GAP)houses(q,hw,62,94,palms,0);}FOR(i,3)FOR(e,2)prop(P_LAMP,e?7.2:-7.2,14+28*i,e?-1:1,0);}
static void bSquare(int z){F hw=16.4;u32 c=0xb0aba2;floor_(-hw-1,hw+1,0,94,M_PLAZA,c,0,1);cross(hw);on_(M_PLAZA,c);if(z==Z_ST2){stairs(hw,26,8,3.8,0xd2ccc2);stairs(hw,56,8,3.8,0xd2ccc2);}else stairs(hw,30,11,5.5,0xd2ccc2);lay(z==Z_ST2?4:5,1);
  FOR(e,2){houses(e?1:-1,hw,0,94,palms,0);F y=z==Z_ST2?0:0;FOR(i,6)tub(e?hw-.3:.3-hw,2+i*4,y,6.4,.5,.42,8,M_PLAIN,0xe4ded0);slab(e?hw-1:-hw-.2,e?hw+.2:1-hw,1,23,6.4,7.6,7.6,M_PLAIN,M_PLAIN,0xe4ded0);FOR(i,2)prop(P_LAMP,e?hw-2.4:2.4-hw,48+34*i,e?-1:1,0);}}
// a canal without water, or an alley: banks on both sides from end to end
static void bDitch(int z){int k=z==Z_CAN;F hw=k?14:9.6,q=hw-.9;u32 c=k?0xb8b4a6:0x9a9690;floor_(-hw-1,hw+1,0,94,k?M_CONC:M_PLAZA,c,0,1);cross(hw);on_(M_CONC,c);F a=k?16:12;quart(1,q,a,96,k?3.3:2.7);quart(-1,-q,a,96,k?3.3:2.7);lay(k?6:7,1);
  if(k){floor_(-1,1.2,15,94,M_SEA,0x206080,.012,1);hump(-2.6,2.6,56,68,1.3,4,1.6,M_CONC,0xd86a4a);
    // bridges over it
    FOR(i,2){F s=36+i*36;slab(-hw-30,hw+30,s,s+6,9,10,10,M_ROAD,M_CONC,0xa8a298);FOR(e,2){slab(e?hw-.6:-hw-1,e?hw+1:.6-hw,s,s+6,3,9,9,M_CONC,M_CONC,0x98928a);slab(-hw-30,hw+30,s+e*5.8,s+e*5.8+.2,10,10.9,10.9,M_METAL,M_METAL,0x3b8f7a);}}}
  else FOR(i,5){F s=20+i*17;barS(-hw,s,8,hw,s+2,8.6,.03,0x30333a);FOR(j,7)lump(-7.5+j*2.5,s+1,7.6,.14,.14,.2,M_NEON,0xffd890);}
  FOR(e,2){houses(e?1:-1,hw,0,94,k?palms:2,k?3.3:0);FOR(i,3)fan((e?1:-1)*(hw-.35),20+i*24+e*9);}}
// from roof to roof: he may fall into the alley between them, a ramp of planks leads out of it
static void bRoof(int z){F hw=14;u32 c=0x8c8f96;const u8*p=ZT[z];int n=0;for(;!n||p[n*2];n++){F s0=p[n*2],s1=p[n*2+2];if(s1<=s0)continue;int up=p[n*2+3]<p[n*2+1],pit=!up&&n&&p[n*2+1]-p[n*2-1]>50;floor_(-hw-1,hw+1,s0,s1,up?M_WOOD:pit?M_ROAD:M_CONC,up?0xc98f55:pit?ASPH:c,0,1);if(s1>111)break;if(p[n*2+4]==s1)slab(-hw,hw,s1-.4,s1,0,.02,.02,M_PLAIN,M_PLAIN,0xe5b52a);}
  on_(M_CONC,c);lay(z==Z_RF2?8:9,1);static const u32 NE[]={0xff3a78,0x2ad8ff,0xffb020,0xb060ff};
  FOR(e,2){int d=e?1:-1;houses(d,hw,0,SKB,2,0);F x=d*(hw-2);
    // a water tank, air conditioning, a sign as big as a house
    F s=z==Z_RF2?14:30;FOR(i,4)lump(x+(i&1?.9:-.9),s+(i&2?1.8:0),0,.14,.14,2.6,M_METAL,0x4a5260);tub(x,s+.9,2.6,5.4,1.5,1.5,9,M_WOOD,0x9a6a40);tub(x,s+.9,5.4,6.4,1.65,.1,9,M_PLAIN,0x5a4030);
    FOR(i,3){F t=(z==Z_RF2?56:70)+i*7+e*3;lump(x,t,0,2.2,2.4,1.3,M_METAL,0xb8bec6);tub(x,t,1.3,1.36,.8,.8,8,M_PLAIN,0x30333a);box_(x-1.1,x+1.1,t-1.2,t+1.2,1.3,1.3);}
    F q=z==Z_RF2?48:36,X=d*(hw-.4);slab(X-.12,X+.12,q,q+9,3,8,8,M_NEON,M_NEON,NE[(int)(gen()*4)]);slab(X-.2,X+.2,q-.3,q+9.3,2.6,8.4,8.4,M_PLAIN,M_PLAIN,0x15161a);FOR(i,3)lump(X,q+4.5*i,0,.2,.2,2.8,M_METAL,0x30333a);FOR(i,3)slab(x-d*.9-.1,x-d*.9+.1,q+1+i*2.6,q+2.9+i*2.6,4.2,6.8,6.8,M_NEON,M_NEON,0xfff0c8);}}
static void bPark(void){F hw=12.4;u32 c=0x9b9c9e;floor_(-hw,hw,0,94,M_CONC,c,0,1);cross(hw);floor_(-hw,hw,6,92,M_CONC,0xc8c4bc,7,-1);on_(M_CONC,c);lay(10,1);gA=0;
  FOR(e,2){int d=e?1:-1;wall_(d*(hw-.05),0,96,-1,7.6,-d,M_CONC,0xa8a49c);wall_(d*(hw-.1),0,96,1,1.5,-d,M_PLAIN,0xe5b52a);houses(d,hw+.5,0,94,2,0);FOR(i,7){F s=8+i*13;slab(d*6.4-.3,d*6.4+.3,s,s+.6,0,7,7,M_CONC,M_CONC,0xb8b4ac);slab(d*6.4-.33,d*6.4+.33,s-.03,s+.63,0,1.1,1.1,M_PLAIN,M_PLAIN,i&1?0xe5b52a:0xd8402c);box_(d*6.4-.3,d*6.4+.3,s,s+.6,3,3);if(gen()<.75)car(d*9.4,s+4);}}
  FOR(i,12)FOR(e,2)slab(e?3:-3.2,e?3.2:-3,8+i*7,11.5+i*7,6.8,6.95,6.95,M_NEON,M_NEON,0xf4f8ff);FOR(e,2){slab(-hw,hw,e?92:5.6,e?92.4:6,5.6,7.8,7.8,M_PLAIN,M_PLAIN,0x2b2f38);slab(-4,4,e?92.4:5.5,e?92.5:5.6,6,7.4,7.4,M_NEON,M_NEON,e?0x2ad8ff:0xffb020);}}
static void bPier(void){F hw=9;u32 c=0xb98a5a;const F S[]={0,30,43,72,85,112};FOR(i,3)floor_(-hw,hw,S[i*2],S[i*2+1],M_WOOD,c,0,1);FOR(i,2){F s=S[i*2+1];floor_(-hw,hw,s,s+8,M_WOOD,0x7d6a58,0,1);floor_(-3.4,3.4,s+8,s+13,M_WOOD,0xc98f55,.01,1);floor_(-hw,hw,s+8,s+13,M_WOOD,0x8a6a48,0,1);}
  on_(M_WOOD,c);lay(11,1);FOR(e,2){int d=e?1:-1;FOR(i,3){F a=S[i*2],b=S[i*2+1],x=d*(hw-.15);barS(x,a+.2,1,x,b-.2,1,.07,0xf4f0e6);barS(x,a+.2,.55,x,b-.2,.55,.04,0xf4f0e6);for(F s=a+.2;s<b;s+=3.2){lump(x,s,0,.12,.12,1,M_PLAIN,0xf4f0e6);lump(x,s,-11,.35,.35,11,M_PLAIN,0x5a4030);}edge(x,a+.2+bS,1.05,x,b-.2+bS,1.05,RAIL);for(F s=a+6;s<b;s+=12)prop(P_LAMP,x,s,-d,0);}
    gA=1;gB=zp(bS)-10.4;F q[4][3]={{0,0,bS},{d*420.,0,bS},{d*420.,0,bS+SKB},{0,0,bS+SKB}};quad4(q[0],q[1],q[2],q[3],0,1,0,M_SEA,0x206080);FOR(i,3){F x=d*(26+gen()*60),s=10+i*34+gen()*12;prop(P_BOAT,x,s,1,0);F A[]={x,2.4,bS+s+3.8},B_[]={x,9.8,bS+s+3.9},C[]={x,2.4,bS+s};FOR(k,2)quad4(A,B_,C,C,k?1:-1,0,0,M_PLAIN,0xfffaf0);}gA=0;}
  // the wall of the harbour under the next block, and the big wheel
  {F q[4][3]={{-60,-13,bS+SKB},{60,-13,bS+SKB},{60,.02,bS+SKB},{-60,.02,bS+SKB}};quad4(q[0],q[1],q[2],q[3],0,0,-1,M_CONC,0x98928a);}
  gA=1;gB=zp(bS+58);FOR(i,14){F a=i*TAU/14,b=a+TAU/14,x=20,s=64,r=12,y=13;FOR(e,2)barS(x+e*1.6,s+cos(a)*r,y+sin(a)*r,x+e*1.6,s+cos(b)*r,y+sin(b)*r,.12,0xf4f0e6);barS(x+.8,s,y,x+.8,s+cos(a)*r,y+sin(a)*r,.07,0xe8e4da);lump(x+.8,s+cos(a)*r,y+sin(a)*r-1.5,1.7,1.5,1.4,M_PLAIN,PAINT[i%8]);lump(x+.8,s+cos(a)*r*.98,y+sin(a)*r*.98,1.9,.2,.2,M_NEON,0xffd890);}FOR(e,2)barS(20.8,64+(e?5:-5),-7,20.8,64,13,.3,0xd8402c);lump(20.8,64,-9,14,14,2.2,M_WOOD,0x8a6a48);gA=0;}
static void sWorld(void){memset(RQ,90,sizeof RQ);memset(HE,0,sizeof HE);sd=11+crI*37;nRamp=nTree=nWall=nNDL=nBend=NPF=nRL=rlN=rpN=nBk=nSR=nGap=0;knot(0,0);knot(1000,0);PM0[0]=PM0[1]=0;sections();
  // the hill, from the rows of the blocks; the common map gets only its height, for the letters and the cameras
  int n=0;F y=0;FOR(b,NB){zK[b]=SC2[b].a;const u8*q=ZT[zK[b]];zA[b]=n;for(int i=0;;i++){Zk[n][0]=b*SKB+q[i*2];Zk[n++][1]=y-q[i*2+1]*.1;if(q[i*2]==112)break;}y=Zk[n-1][1];}zA[NB]=n;zD=-y;SL=zD/SLAP;
  FOR(j,R){F s=j*C_,k=floor(s/SLAP),h=zp(s-k*SLAP)-k*zD+SL*s;FOR(i,W)B[j*W+i]=h;}}
// letters over the lips, named gaps from lip to landing
static void sPark(void){static const char*GN[]={"Cable car gap","Two step hill","Traffic jam","City hall steps","The big eleven","Ditch drop","Alley hop","Roof to roof","Leap of faith","Level minus two","Off the pier"};static const u8 LP[]={44,44,44,26,30,46,43,34,50,12,30};
  FOR(l,3){int b=1+l*5,q=b%NB;LT3[l].x=zK[q]==Z_CAN?-3.4:0;LT3[l].s=b*SKB+LP[zK[q]]+9;LT3[l].h=zK[q]<Z_ST2?5:4;}
  FOR(b,NB){F a=b*SKB+LP[zK[b]];int k=nGap;FOR(i,k)if(GAPS[i].name==GN[zK[b]])k=0;if(b&&k==nGap&&nGap<9)GAPS[nGap++]=(Gap){GN[zK[b]],zK[b]==Z_RF1||zK[b]==Z_ST1?500:300,a,0,6,a+17,0,8};}}
static void sHoop(void){nHO=0;}
static void sMesh(void){TR_.c=BG_.c=FL_.c=LF_.c=0;nV=nF=0;palms=crI==10;gdata(OWN(0),0,120000*20,1);static const F HW_[]={14.8,14.8,14.8,16.4,16.4,14,9.6,14,14,12.4,9};FOR(i,NB)bHw[i]=HW_[zK[i]];
  FOR(i,NB){int z=zK[i];bS=i*SKB;vAt[i]=nF+nV;ob[i]=nBk;gA=0;if(z<Z_ST2)bHill(z);else if(z<Z_CAN)bSquare(z);else if(z<Z_RF2)bDitch(z);else if(z<Z_PARK)bRoof(z);else if(z==Z_PARK)bPark();else bPier();
    // the arch over the line
    if(!i){FOR(e,2)lump(e?6.9:-6.9,20,0,.3,.3,6.4,M_METAL,0xd8dce4);FOR(i,14)FOR(j,2){F x=-7+i,y=5.2+j*.6,p[4][3]={{x,y,19.9},{x+1,y,19.9},{x+1,y+.6,19.9},{x,y+.6,19.9}};quad4(p[0],p[1],p[2],p[3],0,0,-1,M_PLAIN,(i+j)&1?0x14151a:0xfaf6ea);}}}flush();vAt[NB]=nF;ob[NB]=nBk;vao(OWN(0));attr(OWN(0),0,3,20,0,0);attr(OWN(0),1,-4,20,12,0);attr(OWN(0),2,-4,20,16,0);
  // the hints of the coach look at every lap of the map
  int n=nRamp;FOR(i,n){ramps[nRamp]=ramps[i];ramps[nRamp++].s+=SLAP;}}
static void sGround(int r0){F S0=-eye[2];gprog(OWN(0));vao(OWN(0));int k=(int)floor((S0-12)/SKB);FOR(i,5){int b=imod(k+i,NB),n=(k+i-b)/NB;u3(OWN(0),n*SLAP-S0,-n*zD,0);da(TRIS,vAt[b],vAt[b+1]-vAt[b]);}}
