// ---- the mountain: one heightmap, W points across and R points down, that joins up with itself. s: metres downhill, x: metres to the side. The steady slope SL is not in the map. Every course is made in the same memory
#define C_ 1.25
#define W 129
#define R 1792
#define LOOP 2240.
#define HW 80.
static inline F wr(F d){return d-LOOP*rnd0(d/LOOP);}
// T2 is the track behind the rider: a strip of 160 m that goes round, 4 points for one of the map. SB is where shapes and slopes are worked out on their way to the graphics chip. RQ is the paint of the ramps, in bytes
#define TQ 4
#define TW 516
#define TRH 512
static f32 B[W*R];static u8 RQ[W*R],T2[TW*TRH],SB[360000]__attribute__((aligned(16)));
#define NX_ ((unsigned short*)SB)
#define SC_ ((f32*)SB)
#define IX ((unsigned short*)(SB+180000))
static unsigned short hf(F x){union{f32 f;unsigned u;}v={.f=(f32)x};unsigned s=v.u>>16&0x8000,m=v.u&0x7fffffff;return m<0x38800000?s:s|((m+0x1000-0x38000000)>>13);}
static F rq(int k){return RQ[k]*(1.6/240)-.6;}
static F ramp(F x,F s){int i=(int)clamp((x+HW)/C_+.5,0,W-1),j=(int)(md(s,LOOP)/C_+.5)%R;return rq(j*W+i);}
// snow: metres inside the piste (sports/snow_world.h)
static F groom(F x,F s);static F perm[4096];static long long sd=11;static F gen(void){sd=sd*16807%2147483647;return sd/2147483647.;}
static __attribute__((noinline))F vn(F x,F s,F l,int k){int n=(int)rnd0(LOOP/l);x=x/l+50;s=md(s,LOOP)/LOOP*n;int a=(int)floor(x),b=(int)floor(s);F f=x-a,g=s-b;
#define PM_(i,j) perm[((i)*73+((j)%n)*911+k*157)%4096]
  F u=f*f*(3-2*f),v=g*g*(3-2*g);return lerp(lerp(PM_(a,b),PM_(a+1,b),u),lerp(PM_(a,b+1),PM_(a+1,b+1),u),v)*2-1;}
// How the run is laid out: it only turns in the bends below, and between them it goes straight down. A jump has 40 m of straight before its foot and lands before the next bend begins, so the way ahead is always in sight; one canyon a round, at the end of the longest straight
// How a run is laid out: it only turns in its bends, and between them it goes straight down. A jump has 40 m of straight before its foot and lands before the next section begins, so the way ahead is always in sight
static F mid(F s){return 0;}
static F halfB(F s){return CR->hw+(CR->hw>30?4*sin(TAU*3*s/LOOP):0);}
// the needles: the sides of the mountain close in to a slot, and out of it goes a jump over a chasm. s of the lip; the chasm is CHL metres long
static F NDL[3];static int nNDL;
#define CHL 66.
static F pinch(F s){F p=0;FOR(i,nNDL){F d=wr(s-NDL[i]);p=mx(p,ss(-150,-24,d)*(1-ss(14,64,d)));}return p;}
static F half(F s){return lerp(halfB(s),6.5,pinch(s));}
// how far into a chasm, 0..1, or -1; the lip nearest to s
static F chasm(F s){FOR(i,nNDL){F d=wr(s-NDL[i]);if(d>.1&&d<CHL)return d/CHL;}return-1;}
static F lipOf(F s){F q=0,b=1e9;FOR(i,nNDL)if(fabs(wr(s-NDL[i]))<b){b=fabs(wr(s-NDL[i]));q=NDL[i];}return q;}
// the bends: from, to, how far round in degrees, right is plus. All of the game lives along the middle of the run, s and x; only the picture, the bank of the snow and a light pull to the outside know that it turns
static F BENDS[14][3];static int nBend;static F HE[R+1];
static F kap(F s){s=md(s,LOOP);F k=0;FOR(i,nBend){const F*b=BENDS[i];F l=b[1]-b[0],u=(s-b[0])/l;if(u>0&&u<1)k+=b[2]*PI/180/l/.6*ss(0,.4,mn(u,1-u));}return k;}
static F head(F s){F g=md(s,LOOP)/C_;int i=(int)g;return lerp(HE[i],HE[i+1],g-i);}
static F at(F s,F o){return mid(s)+o;}
// the long shape of the slope: flatter where you ride up to a jump, steeper where you land. A smooth curve through these [s, height] points, the first one is at 0
static F PF[56][2],PM0[56];static int NPF;static void knot(F s,F y){if(NPF<56&&(!NPF||s>PF[NPF-1][0]+18)){PF[NPF][0]=s;PF[NPF++][1]=y+CR->hill*sin(TAU*2*s/LOOP);}}
static F pfX(int i){return PF[imod(i,NPF)][0]+(i<0?-1:i/NPF)*LOOP;}static F pfY(int i){return PF[imod(i,NPF)][1];}static F pfD(int i){return(pfY(i+1)-pfY(i))/(pfX(i+1)-pfX(i));}
static F prof(F s){s=md(s,LOOP);int i=NPF-1;while(pfX(i)>s)i--;F h=pfX(i+1)-pfX(i),t=(s-pfX(i))/h,q=t*t,c=q*t;return pfY(i)*(2*c-3*q+1)+pfY(i+1)*(3*q-2*c)+h*(PM0[i]*(c-2*q+t)+PM0[(i+1)%NPF]*(c-q));}
static F bil(const f32*A,F x,F s){F f=clamp((x+HW)/C_,0,W-1.001),g=md(s,LOOP)/C_;int i=(int)f,j=((int)g)%R;F u=f-i,v=g-(int)g;int a=j*W+i,b=(j+1)%R*W+i;return(A[a]*(1-u)+A[a+1]*u)*(1-v)+(A[b]*(1-u)+A[b+1]*u)*v;}
// ---- stamps: every feature is a small shape added to the map. PUT runs its body over the points near x,s: k the point, u and v metres from the middle
static struct{int i0,i1,j0,j1;}PB;static __attribute__((noinline))void put4(F x,F s,F rx,F rs){PB.i0=(int)mx(0,ceil((x-rx+HW)/C_));PB.i1=(int)mn(W-1,floor((x+rx+HW)/C_));PB.j0=(int)ceil((s-rs)/C_);PB.j1=(int)floor((s+rs)/C_);}
#define PUT(X0,S0,RX,RS) {F x_=X0,s_=S0;put4(x_,s_,RX,RS);int i0=PB.i0,i1=PB.i1,j0=PB.j0,j1=PB.j1;for(int j=j0;j<=j1;j++)for(int i=i0;i<=i1;i++){int k=imod(j,R)*W+i;F u=i*C_-HW-x_,v=j*C_-s_;
#define END_ }}
// the paint of a ramp: the numbers go on below 0 outside it, so that its edge comes out straight between the coarse points. 255: nothing painted yet
static void paint(int k,F v){int q=(int)rnd0((clamp(v,-.6,1)+.6)*150);RQ[k]=RQ[k]==255||q>RQ[k]?q:RQ[k];}
typedef struct{F x,s,l,w,h,sh;}Ramp;typedef struct{F x,s,k,y;}Tree;typedef struct{F x,a,b,w;int k,edge;}Wall;
static Ramp ramps[32];static int nRamp;static Tree trees[520];static int nTree;static Wall walls[56];static int nWall;
// o: metres to the side of the middle. s: the lip, always on a grid row so that it stays sharp; sh: the ramp leans to that side as it goes, which points you there
static F autoSh(F s){return(mid(s+20)-mid(s-20))/40;}
static void kicker(F s,F o,F l,F h,F w,F sh,F far){int sn=THM==T_SNOW;s=rnd0(s/C_)*C_;F x=at(s,o);ramps[nRamp++]=(Ramp){x,s,l,w,h,sh};
  PUT(x,s-l/2,w+4+fabs(sh)*l,l/2+.1)F t=(v+l/2)/l;if(t<0||t>1.001)continue;F q=fabs(u-sh*(v-l/2)),m=sn?1-ss(w-.8,w+1.7,q):1-ss(w-1.4,w+2.2,q);B[k]+=h*t*t*(1.6-.6*t)*m;if(!sn)paint(k,mn((w+1.6-q)*.36,t*5));else if(l!=9)paint(k,mn((w+1.4-q)*.5,t));END_}
// half pipe, straight so that its lips lie on the grid: steep walls with a sharp lip, behind it a bank that leans back in and brings you home
static void pipe(F s,F o,F l,F w,F d){F X=rnd0(at(s,o)/C_)*C_;w=rnd0(w/C_)*C_;walls[nWall++]=(Wall){X,s-l/2+14,s+l/2-14,w,0,0};
  PUT(0,s,HW,l/2)F e=ss(0,22,l/2-fabs(v)),q=fabs(u-X),t=q/w,b=q-w,L=mn(1.1,d*.3);if(b>7+d*2.6)continue;B[k]+=e*(t<1.001?d*(pow(t,2.8)*1.2-1):b<7?d*.2-L*ss(0,2.5,b)+mx(0,b-1.2)*.42:(d*.2-L+2.44)*(1-ss(0,d*2.6,b-7)));if(t>.86&&t<1.001)paint(k,mx(0,.8*e));END_}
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
// a drop right across: up to it the run stays high, then it falls away
static void drop(F s,F h){PUT(0,s-22,HW,42)F t=v-22;B[k]+=h*(t<0?ss(-62,-4,t):1-ss(0,16,t))*(1-ss(4,14,fabs(u)-half(s)));END_}
static void waves(F s,F l,F h,F g){PUT(0,s,HW,l/2)B[k]+=h*(.5-.5*cos(v/g*TAU))*ss(0,14,l/2-fabs(v))*(1-ss(-9,3,fabs(u)-half(s)));END_}
// both sides of the run are a half pipe over long stretches
static void sides(F a,F b,F h){quarter((a+b)/2,b-a,1,h);quarter((a+b)/2,b-a,-1,h);}
static F lane(void){return CR->hw*.57;}
#define LIP 60
static int wide(const Sec*q){return CR->hw<28||q->b&4;}
static void sections(void){const char*p=CR->s;nSec=0;F s=0;while(*p){while(*p==' ')p++;Sec*q=SC2+nSec++;q->k=*p++;q->l=pInt(&p);q->a=q->b=0;if(*p==','){p++;q->a=pInt(&p);}if(*p==','){p++;q->b=pInt(&p);}q->s=s;s+=q->l;}secSum=s;F f=LOOP/s;FOR(i,nSec){SC2[i].s*=f;SC2[i].l*=f;}}
// what every course starts with: an empty map, its sections, bends, needles and the long shape of the slope
static void lay(void){sd=11+crI*37;nRamp=nTree=nWall=nNDL=nBend=NPF=0;memset(RQ,255,sizeof RQ);sections();
  FOR(i,nSec){Sec*q=SC2+i;F a=q->s,l=q->l,m=a+l/2;knot(a,0);if(q->k=='J'){F z=q->a+1;knot(a+LIP,1+z*.5);if(l>120)knot(a+LIP+48+z*8,-1-z*.6);}if(q->k=='T'){F*b=BENDS[nBend++];b[0]=a;b[1]=a+l;b[2]=q->a;}if(q->k=='P')knot(m,-1.5);if(THM==T_SNOW&&(q->k=='X'||q->k=='K')){knot(m-4,1.4);knot(m+38,-2);}if(q->k=='C'){NDL[nNDL++]=a+185;knot(a+150,1);knot(a+185,1.5);knot(a+255,-1);}}
  FOR(i,R)HE[i+1]=HE[i]+kap((i+.5)*C_)*C_;FOR(i,4096)perm[i]=gen();FOR(i,NPF){F a=pfD(i-1),b=pfD(i);PM0[i]=a*b<=0?0:2*a*b/(a+b);}}
static void cuts(void){
  // the chasms go right across, with a lip at the front and a far side a little lower
  FOR(z,nNDL){F l=rnd0(NDL[z]/C_)*C_;NDL[z]=l;PUT(0,l-9,HW,9.1)F t=(v+9)/18;if(t>1.001)continue;F e=1-ss(5,10,fabs(u));B[k]+=2.2*t*t*e;paint(k,mn((6.2-fabs(u))*.36,THM==T_SNOW?t:t*5));END_ PUT(0,l+CHL/2,HW,CHL/2-.7){F e=mn(v+CHL/2,CHL/2-v);B[k]=mn(B[k],prof(l))-(34+vn(u,l+v,14,6)*5)*(.8+.2*ss(0,12,e));}END_}}
static void rows(void){FOR(i,nTree){trees[i].s=md(trees[i].s,LOOP);trees[i].y=bil(B,trees[i].x,trees[i].s);}
  for(int i=1;i<nTree;i++){Tree q=trees[i];int j=i;while(j&&trees[j-1].s>q.s){trees[j]=trees[j-1];j--;}trees[j]=q;}}
static void world(void){lay();
  // the ground between the features. Snow and sand rise at the sides, the town stands on the banks of a channel, a wave runs along both sides on the sea, the ice has walls
  FOR(j,R){F s=j*C_,z=prof(s),w=half(s),pn=pinch(s),kb=kap(s)*11;FOR(i,W){F x=i*C_-HW,d=fabs(x)-w,h=z-kb*clamp(x,-w-4,w+4);F n=vn(x,s,60,0)*1.5+vn(x,s,19,1)*.28,q=mx(0,d+10),rise=q<30?q*q*.022:19.8+(q-30)*1.3;
    if(THM==T_CITY){h+=n*.35;rise=mn(rise*1.3,9+q*.06);}else if(THM==T_SEA){h+=n;F big=x*sgn(sin(TAU*3*s/LOOP)+.2)>0?1:.62,e=(q-24)/13;rise=17*big*(q<24?exp(-e*e*1.6)-.0077:exp(-e*e*.8))+vn(x,s,13,2)*ss(6,26,q)*1.1;}
    else{h+=THM==T_ICE?n*.4:n;rise+=vn(x,s,9,2)*ss(8,20,q)*1.8;}h+=rise;
    if(pn>0){F e=fabs(x);h+=pn*(24*ss(4,17,e)+vn(x,s,8,5)*3*ss(6,16,e));}B[j*W+i]=h;}}
  F o=lane();FOR(i,nSec){Sec*q=SC2+i;F a=q->s,l=q->l,m=a+l/2,e=a+l;int z=q->a;switch(q->k){
    case'S':if(z)rollers(47,0,z,9);break;
    case'J':if(wide(q))jump(a+LIP,0,z,0,0,mn(15,CR->hw*.4));else{jump(a+LIP-14,-o,z>0?z-1+(i&1):0,0,0,0);jump(a+LIP,0,z,0,0,z<2?12:0);jump(a+LIP-7,o,z>0?z-(i&1):0,0,0,0);}if(q->b&8&&l>150)rollers(e-24,0,2,9);break;
    case'T':if(q->b&1)quarter(m,l*.96,z>0?-1:1,4.6);if(q->b&4)waves(m,l*.7,1.1,16);break;
    case'P':pipe(m,z*(CR->hw-20),l-20,q->b?q->b:12.5,CR->hw>30?4.2:3.2);break;
    case'H':sides(a+4,e-4,4.4);if(z==1)bumps(m,0,l*.7,22);else if(z==3)spine(m,0,l*.7,9,4.2);else if(z==4)waves(m,l*.7,1.3,17);break;
    case'W':waves(m,l-6,z*.1,q->b);break;case'X':drop(a+l*.55,z*.1);break;case'M':bumps(m,0,l*.8,CR->hw*.6);break;}}
  if(THM==T_ICE)FOR(i,14){F a=i*LOOP/14,b=a+LOOP/14+14;if(pinch(a)<.02&&pinch(b)<.02&&pinch(a+LOOP/28)<.02)sides(a,b,3.6);}
  cuts();
  int N=THM==T_SEA?90:THM==T_DIRT||THM==T_ICE?300:THM==T_CITY?150:520;F lo=THM==T_SEA?6:THM==T_ICE?12:THM==T_CITY?5:1;
  for(int i=0;i<4000&&nTree<N;i++){F s=gen()*LOOP,x=(gen()-.5)*2*(HW-1),d=fabs(x)-half(s);if(d>lo&&(THM==T_SEA||THM==T_CITY||vn(x,s,30,4)>-.35)&&pinch(s)<.05){F k=.8+gen()*.8;trees[nTree++]=(Tree){x,s,k,0};}}
  rows();FOR(k,W*R)if(RQ[k]==255)RQ[k]=90;}
