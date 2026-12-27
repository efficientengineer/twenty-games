// ---- the mountain: one heightmap, W points across and R points down, that joins up with itself. s: metres downhill, x: metres to the side. The steady slope SL is not in the map
#define C_ 1.25
#define W 129
#define R 1200
#define LOOP 1500.
#define HW 80.
#define SL .32
#define TQ 3
static inline F wr(F d){return d-LOOP*rnd0(d/LOOP);}
// T2 is the track in the snow. While the mountain is being made it is empty, so the paint, then the slopes for the chip, then the points of all shapes are worked out in it, one after the other; RQ keeps the paint in bytes
static f32 B[W*R];static u8 RQ[W*R];static u8 T2[W*TQ*R*TQ]__attribute__((aligned(16)));
#define RM ((f32*)T2)
#define NX_ ((unsigned short*)T2)
#define SC_ ((f32*)T2)
#define IX ((unsigned short*)(T2+1100000))
static unsigned short hf(F x){union{f32 f;unsigned u;}v={.f=(f32)x};unsigned s=v.u>>16&0x8000,m=v.u&0x7fffffff;return m<0x38800000?s:s|((m+0x1000-0x38000000)>>13);}
static F rq(int k){return RQ[k]*(1.6/240)-.6;}
static F ramp(F x,F s){int i=(int)clamp((x+HW)/C_+.5,0,W-1),j=(int)(md(s,LOOP)/C_+.5)%R;return rq(j*W+i);}
static F perm[4096];static long long sd=11;static F gen(void){sd=sd*16807%2147483647;return sd/2147483647.;}
static F vn(F x,F s,F l,int k){int n=(int)rnd0(LOOP/l);x=x/l+50;s=md(s,LOOP)/LOOP*n;int a=(int)floor(x),b=(int)floor(s);F f=x-a,g=s-b;
#define PM_(i,j) perm[((i)*73+((j)%n)*911+k*157)%4096]
  F u=f*f*(3-2*f),v=g*g*(3-2*g);return lerp(lerp(PM_(a,b),PM_(a+1,b),u),lerp(PM_(a,b+1),PM_(a+1,b+1),u),v)*2-1;}
// How the run is laid out: it only turns in the bends below, and between them it goes straight down. A jump has 40 m of straight before its foot and lands before the next bend begins, so the way ahead is always in sight; one canyon a round, at the end of the longest straight
static F mid(F s){return 0;}
static F halfB(F s){return 42+5*sin(TAU*3*s/LOOP);}
// the needles: the sides of the mountain close in to a slot, and out of it goes a jump over a chasm. s of the lip; the chasm is CHL metres long
static const F NDL[]={735};
#define CHL 66.
static F pinch(F s){F p=0;FOR(i,NEL(NDL)){F d=wr(s-NDL[i]);p=mx(p,ss(-150,-24,d)*(1-ss(14,64,d)));}return p;}
static F half(F s){return lerp(halfB(s),6.5,pinch(s));}
// how far into a chasm, 0..1, or -1
static F chasm(F s){FOR(i,NEL(NDL)){F d=wr(s-NDL[i]);if(d>.1&&d<CHL)return d/CHL;}return-1;}
// the bends: from, to, how far round in degrees, right is plus. All of the game lives along the middle of the run, s and x; only the picture, the bank of the snow and a light pull to the outside know that it turns
static const F BENDS[][3]={{185,298,50},{425,552,-40},{938,1020,-32},{1148,1264,60},{1394,1456,-22}};static F HE[R+1];
static F kap(F s){s=md(s,LOOP);F k=0;FOR(i,NEL(BENDS)){const F*b=BENDS[i];F l=b[1]-b[0],u=(s-b[0])/l;if(u>0&&u<1)k+=b[2]*PI/180/l/.6*ss(0,.4,mn(u,1-u));}return k;}
static F head(F s){F g=md(s,LOOP)/C_;int i=(int)g;return lerp(HE[i],HE[i+1],g-i);}
static F at(F s,F o){return mid(s)+o;}
// the long shape of the slope: flatter where you ride up to a jump, steeper where you land. A smooth curve through these [s, height] points
static const F PF[][2]={{0,2},{60,2.5},{125,3.5},{190,-1.5},{290,.5},{325,2},{352,1},{424,-8},{552,-4},{600,-1},{690,.5},{735,1},{800,-1},{860,-12},{905,-7},{985,1},{1060,2.5},{1125,0},{1186,-11},{1240,-6},{1300,-3},{1345,1},{1370,.3},{1430,-4},{1465,-1}};
#define NPF NEL(PF)
static F PM0[NPF];static F pfX(int i){return PF[imod(i,NPF)][0]+(i<0?-1:i/NPF)*LOOP;}static F pfY(int i){return PF[imod(i,NPF)][1];}static F pfD(int i){return(pfY(i+1)-pfY(i))/(pfX(i+1)-pfX(i));}
static F prof(F s){s=md(s,LOOP);int i=NPF-1;while(pfX(i)>s)i--;F h=pfX(i+1)-pfX(i),t=(s-pfX(i))/h,q=t*t,c=q*t;return pfY(i)*(2*c-3*q+1)+pfY(i+1)*(3*q-2*c)+h*(PM0[i]*(c-2*q+t)+PM0[(i+1)%NPF]*(c-q));}
static F bil(const f32*A,F x,F s){F f=clamp((x+HW)/C_,0,W-1.001),g=md(s,LOOP)/C_;int i=(int)f,j=((int)g)%R;F u=f-i,v=g-(int)g;int a=j*W+i,b=(j+1)%R*W+i;return(A[a]*(1-u)+A[a+1]*u)*(1-v)+(A[b]*(1-u)+A[b+1]*u)*v;}
// ---- stamps: every feature is a small shape added to the map. PUT runs its body over the points near x,s: k the point, u and v metres from the middle
#define PUT(X0,S0,RX,RS) {F x_=X0,s_=S0,rx_=RX,rs_=RS;int i0=(int)mx(0,ceil((x_-rx_+HW)/C_)),i1=(int)mn(W-1,floor((x_+rx_+HW)/C_)),j0=(int)ceil((s_-rs_)/C_),j1=(int)floor((s_+rs_)/C_);for(int j=j0;j<=j1;j++)for(int i=i0;i<=i1;i++){int k=imod(j,R)*W+i;F u=i*C_-HW-x_,v=j*C_-s_;
#define END_ }}
// the paint of a ramp: the numbers go on below 0 outside it, so that its edge comes out straight between the coarse points
static void paint(int k,F v){v=clamp(v,-.6,1);RM[k]=RM[k]!=0?mx(RM[k],v):v;}
typedef struct{F x,s,l,w,h,sh;}Ramp;typedef struct{F x,s,k,y;}Tree;typedef struct{F x,s0,s1,w;int ice;}Keep;typedef struct{F x,a,b,w;int k,edge;}Wall;
static Ramp ramps[32];static int nRamp;static Tree trees[520];static int nTree;static Keep keep[96];static int nKeep;static Wall walls[30];static int nWall;
#define KEEP(...) keep[nKeep++]=(Keep){__VA_ARGS__}
// o: metres to the side of the middle. s: the lip, always on a grid row so that it stays sharp; sh: the ramp leans to that side as it goes, which points you there
static F autoSh(F s){return(mid(s+20)-mid(s-20))/40;}
static void kicker(F s,F o,F l,F h,F w,F sh,F far){s=rnd0(s/C_)*C_;F x=at(s,o);ramps[nRamp++]=(Ramp){x,s,l,w,h,sh};KEEP(x,s-l-14,s+4,w+5,0);KEEP(x+sh*far,s+far*.45,s+far,w+1,1);
  PUT(x,s-l/2,w+4+fabs(sh)*l,l/2+.1)F t=(v+l/2)/l;if(t<0||t>1.001)continue;F q=fabs(u-sh*(v-l/2)),m=1-ss(w-1.4,w+2.2,q);B[k]+=h*t*t*(1.6-.6*t)*m;paint(k,mn((w+1.6-q)*.36,t*5));END_}
// half pipe, straight so that its lips lie on the grid: steep walls with a sharp lip, behind it a bank that leans back in and brings you home
static void pipe(F s,F o,F l,F w,F d){F X=rnd0(at(s,o)/C_)*C_;w=rnd0(w/C_)*C_;walls[nWall++]=(Wall){X,s-l/2+14,s+l/2-14,w,0,0};KEEP(X,s-l/2-12,s+l/2,w*.6,1);
  PUT(0,s,HW,l/2)F e=ss(0,22,l/2-fabs(v)),q=fabs(u-X),t=q/w,b=q-w,L=mn(1.1,d*.3);if(b>7+d*2.6)continue;B[k]+=e*(t<1.001?d*(pow(t,2.8)*1.2-1):b<7?d*.2-L*ss(0,2.5,b)+mx(0,b-1.2)*.42:(d*.2-L+2.44)*(1-ss(0,d*2.6,b-7)));if(t>.86&&t<1.001)RM[k]=mx(RM[k],.8*e);END_}
// a quarter wall on the edge of the run. side: 1 right, -1 left
static void quarter(F s,F l,int side,F h){walls[nWall++]=(Wall){0,s-l/2+14,s+l/2-14,-4,side,1};PUT(0,s,HW,l/2)F e=ss(0,20,l/2-fabs(v)),d=(u-mid(s+v))*side-half(s+v)+12;if(d<0||d>28)continue;B[k]+=e*h*(d<8?pow(d/8,2.5):(1-.72*ss(8,10.5,d))*(1-ss(10,28,d)));if(d>2&&d<13)paint(k,(1.5-fabs(d-7.4)*.4)*e-.4);END_}
// in the air behind a lip: the push to the side that brings a rider back over the wall, m/s2; 0 anywhere else
static F pull(F x,F s){FOR(i,nWall){Wall*w=walls+i;F v=md(s-w->a,LOOP);if(v>w->b-w->a)continue;F u=x-(w->edge?mid(s):w->x),o=fabs(u)-(w->edge?half(s)+w->w:w->w);if(o>-.6&&o<15&&(!w->k||u*w->k>0))return-sgn(u)*26;}return 0;}
static void bumps(F s,F o,F l,F w){PUT(at(s,o),s,w,l/2)B[k]+=.8*sin(u*.7)*sin(v*.5)*ss(0,6,l/2-fabs(v))*ss(0,4,w-fabs(u));END_}
static void rollers(F s,F o,int n,F w){F h=1.3,g=15;PUT(at(s,o),s,w+4,n*g/2)F t=(v+n*g/2)/g;B[k]+=h*(.5-.5*cos(t*TAU))*(1-ss(w-3,w+4,fabs(u)));END_}
// a kicker with its landing hill, which starts right behind the lip: small, middle, big, huge. b: how long the way down is
#define AUTO 99.
static void jump(F s,F o,int z,F sh,F b,F wide){static const F J[4][6]={{11,1.7,4.5,25,42,2.2},{13,2.4,5,28,48,3.1},{19,4.4,7,32,54,5},{29,7,8.5,34,68,7.6}};F l=J[z][0],h=J[z][1],w=wide?wide:J[z][2],a=J[z][3],h2=J[z][5];if(!b)b=J[z][4];if(sh==AUTO)sh=autoSh(s);
  kicker(s,o,l,h,w,sh,a+b*.7);Ramp*r=ramps+nRamp-1;PUT(r->x+r->sh*a,r->s+(a+b)/2,w+9+b*fabs(r->sh),(a+b)/2)v+=(b-a)/2;F t=v<0?1+v/a:1-v/b;B[k]+=h2*(v<0?ss(0,1,t):t*t*(1.8-.8*t))*(1-ss(w-2,w+7,fabs(u-r->sh*v)));END_}
static void spine(F s,F o,F l,F w,F h){PUT(at(s,o),s,w+6,l/2)F q=(u-(mid(s+v)-mid(s)))/w;if(q*q<1)B[k]+=h*(1-q*q)*(1-q*q)*ss(0,l*.3,l/2-fabs(v));END_}
static int inKeep(F x,F s,F r,int rail){FOR(i,nKeep){Keep*q=keep+i;if(!(rail&&q->ice)&&fabs(x-q->x)<q->w+r&&md(s-q->s0,LOOP)<q->s1-q->s0)return 1;}return 0;}
static void normals(void){FOR(k,W*R)RQ[k]=(u8)rnd0((RM[k]+.6)*150);FOR(j,R){int a=j*W,u=imod(j-1,R)*W,d=imod(j+1,R)*W;FOR(i,W){int l=i?i-1:0,r=i<W-1?i+1:i,k=(a+i)*4;NX_[k]=hf((B[a+r]-B[a+l])/((r-l)*C_));NX_[k+1]=hf((B[d+i]-B[u+i])/(2*C_));NX_[k+2]=hf(0);NX_[k+3]=hf(rq(a+i));}}}
// the run: a park. Jumps across all lanes, then rails across all lanes, and again. The rails are in rails.h
// both sides of the run are a half pipe over long stretches
static void sides(F a,F b,F h){quarter((a+b)/2,b-a,1,h);quarter((a+b)/2,b-a,-1,h);}
static void world(void){memset(T2,0,sizeof T2);FOR(i,R)HE[i+1]=HE[i]+kap((i+.5)*C_)*C_;FOR(i,4096)perm[i]=gen();FOR(i,NPF){F a=pfD(i-1),b=pfD(i);PM0[i]=a*b<=0?0:2*a*b/(a+b);}
  FOR(j,R){F s=j*C_,z=prof(s),m=mid(s),w=half(s),pn=pinch(s),kb=kap(s)*11;FOR(i,W){F x=i*C_-HW,d=fabs(x-m)-w,h=z+vn(x,s,60,0)*1.5+vn(x,s,19,1)*.28-kb*clamp(x,-w-4,w+4);if(d>-10){F q=d+10;h+=q<30?q*q*.022:19.8+(q-30)*1.3;h+=vn(x,s,9,2)*ss(8,20,q)*1.8;}if(pn>0){F e=fabs(x-m);h+=pn*(24*ss(4,17,e)+vn(x,s,8,5)*3*ss(6,16,e));}B[j*W+i]=h;}}
  // a bend leans inwards like a track: its outside is higher
  rollers(47,0,2,9);jump(112,-24,0,AUTO,0,0);jump(130,0,0,AUTO,0,17);jump(121,23,1,AUTO,0,0);
  sides(178,304,4.2);sides(346,416,4.2);bumps(268,25,46,9);jump(312,-23,1,AUTO,0,0);jump(327,0,2,AUTO,52,0);jump(320,24,1,AUTO,0,0);
  pipe(488,0,140,12.5,4.2);spine(612,-24,86,9,4.2);sides(556,628,4.2);sides(828,1024,4.2);
  jump(1070,0,3,AUTO,0,17);jump(1058,-27,1,AUTO,0,0);jump(1062,27,1,AUTO,0,0);
  jump(886,-22,0,AUTO,0,0);jump(894,23,1,AUTO,0,0);
  pipe(1240,-21,106,8.75,3.2);quarter(1206,130,1,4.2);sides(1364,1492,4.2);jump(1285,6,0,AUTO,0,0);
  jump(1347,-20,2,AUTO,0,0);jump(1340,24,0,AUTO,0,0);bumps(1412,2,40,10);jump(1466,1,0,AUTO,0,0);
  // the chasms go right across, with a lip at the front and a far side a little lower
  FOR(z,NEL(NDL)){F l=rnd0(NDL[z]/C_)*C_,x=mid(l);KEEP(x,l-90,l+CHL+4,HW,0);PUT(0,l-9,HW,9.1)F t=(v+9)/18;if(t>1.001)continue;F e=1-ss(5,10,fabs(u-x));B[k]+=2.2*t*t*e;paint(k,mn((6.2-fabs(u-x))*.36,t*5));END_ PUT(0,l+CHL/2,HW,CHL/2-.7){F e=mn(v+CHL/2,CHL/2-v);B[k]=mn(B[k],prof(l))-(34+vn(u,l+v,14,6)*5)*(.8+.2*ss(0,12,e));}END_}
  for(int i=0;i<2600&&nTree<520;i++){F s=gen()*LOOP,x=(gen()-.5)*2*(HW-1),d=fabs(x-mid(s))-half(s);if(d>1&&vn(x,s,30,4)>-.35&&pinch(s)<.05){F k=.8+gen()*.8;trees[nTree++]=(Tree){x,s,k,0};}}
  FOR(i,nTree){trees[i].s=md(trees[i].s,LOOP);trees[i].y=bil(B,trees[i].x,trees[i].s);}
  for(int i=1;i<nTree;i++){Tree q=trees[i];int j=i;while(j&&trees[j-1].s>q.s){trees[j]=trees[j-1];j--;}trees[j]=q;}normals();}
