// ---- surf, the way the water racers of the N64 and PS2 did it: you steer freely over a wide sea. The big wave stands on the left all the way: up its wall for speed and airs, through its tunnels. On the right the open water: swells that throw you, floating ramps, docks to grind, islands that split the way, boosts where it is hard to get to
#include "surf_wave.h"
// O open water | W the big wave, B its lip comes over: a tunnel; what floats beside it: 1 docks with rails 2 an island and a lagoon 3 ramps | S swells, height in dm | J ramps, size, 2 a hoop | T bend, degrees, then what floats there | C the rocks close in to a gate
static const Course C_SURF_[2]={
 {SURF,T_SEA,34,0,1,.62,0,LOOP,"O90 W150,3 S180,20 B150,2 T170,40,1 J140,1,2 W140,1 C300 S190,24 T160,-35,2 B160,3 J130,2 W140,2 O90"},
 {SURF,T_SEA,34,0,.34,-.02,0,LOOP,"W130,3 B170,1 S200,26 T160,-45,2 C300 B150,3 J140,2,2 T170,50,1 S220,32 W150,1 B190,3 J130,2 W120,2 O70"}};
typedef struct{F x,s,y;int got;}Bst;static Bst BO[24];static int nBO;static struct{F tb,q;int in;}SF;
static F seaH(F x,F s){return surfH(x,s);}
static void boost(F x,F s,F y){if(nBO<24)BO[nBO++]=(Bst){x,md(s,LOOP),y,0};}
// a ramp that floats: it stands out of the water by its own height, sides straight down
static void raft(F s,F x,F l,F h,F w,F flat){s=rnd0(s/C_)*C_;ramps[nRamp++]=(Ramp){x,s,l,w,h,0};PUT(x,s-l/2+flat/2,w+1.3,(l+flat)/2+.1)F t=(v+(l+flat)/2)/l,q=fabs(u);if(t<0||q>w+1.2)continue;t=mn(t,1);F e=q>w?.55:1;B[k]=mx(B[k],-.35+(h+.35)*(flat?ss(0,1,t):t*t*(1.6-.6*t))*e);paint(k,mn((w+1.2-q)*.4,t*2+.1));END_}
static void isle(F s,F x,F l,F w,F h){PUT(x,s,w,l/2)F q=u*u/(w*w)+v*v/(l*l/4);if(q<1)B[k]=mx(B[k],-3+(h+3)*(1-q)*(1-q*q*.4)*(1+.10*vn(u,s+v,9,2)));END_
  FOR(i,7){F a=gen()*TAU,r=.42*sqrt(gen());F px=x+cos(a)*w*r,ps=s+sin(a)*l*.5*r;if(nTree<500)trees[nTree++]=(Tree){px,ps,.75+gen()*.4,0};}}
static void sline(F x,F s,F l,F y,F dx,F dy,int c){F q[4][3];FOR(i,4){F u=i/3.;q[i][0]=x+dx*u*u;q[i][1]=s+l*u;q[i][2]=y+dy*u;}railAdd(q,4,RAIL,0,c);}
// what floats beside the wave, from a, l metres long
static void beside(int z,F a,F l,int rails){int f=(int)a%2;
  if(z==1){F s=a+26,L=mn(l-46,95);if(!rails){raft(s,4,12,1.5,3,L*.55);raft(s+18,22,12,1.5,3,L*.55);boost(22,s+L*.8,2.9);}else FOR(e,2){F x=e?22:4,z0=s+e*18;sline(x-3,z0-6,L*.6,2.3,0,0,0);sline(x+3,z0+6,L*.62,2.3,f?3:-3,.8,2);}}
  if(z==2){F m=a+l/2;if(!rails){isle(m,5,l*.62,8.5,2.6);raft(m-l*.12,25,12,2.3,4,0);boost(25,m+20,3.6);boost(-15,m-12,1);}else sline(16,m-l*.2,l*.34,1.4,3,0,1);}
  if(z==3){if(!rails){raft(a+l*.30,-6,11,1.9,4,0);raft(a+l*.46,12,13,2.6,4.5,0);raft(a+l*.62,28,11,1.9,4,0);boost(28,a+l*.62+24,3.4);}else{sline(-6,a+l*.30+9,l*.32,2.6,2,0,3);sline(12,a+l*.46+14,l*.36,3,-2,.6,0);}}}
static void surfAll(int rails){FOR(i,nSec){Sec*q=SC2+i;F a=q->s,l=q->l;char k=q->k;if(k=='W'||k=='B')beside(q->a,a,l,rails);if(k=='T')beside(q->b,a,l,rails);
    if(k=='J'){F h=2.3+q->a*.7;if(!rails){raft(a+LIP,0,14+q->a*2,h,6,0);raft(a+LIP-14,-16,11,1.8,4,0);raft(a+LIP-7,18,12,h-.4,4.5,0);boost(-16,a+LIP+16,3.4);}else{sline(18,a+LIP+13,mn(44,l-80),h+.8,0,0,2);}}
    if(k=='O'&&!rails){boost(14,a+l*.6,1);raft(a+l*.55,-4,12,2,5,0);}
    if(k=='S'&&!rails)boost(i%2?24:-4,a+l*.5,2.6);}}
static void surfWorld(void){SE.H=CR->day0<.5?9.6:8;layW();nBO=0;
  // the sea floor, the beach on the right, and the rocks of the gates, which come out of the water on both sides
  FOR(j,R){F s=j*C_,pn=pinch(s),cv=6*vn(3,s,150,6);FOR(i,W){F x=i*C_-HW,e=x-50-cv,h=e<0?-3+2.6*ss(-9,0,e):mn(2.4,-.4+e*.12)+ss(12,24,e)*(4.4+2.6*vn(x,s,22,1))+.14*vn(x,s,5,2);
    if(pn>0){F q=fabs(x),r=fabs(x-1)*.9;h=mx(h,-3+pn*(27*ss(4.5,15,q)*(1-.45*ss(24,70,r))+4*vn(x,s,9,5)*ss(6,14,q)));}B[j*W+i]=h;}}
  surfAll(0);FOR(z,nNDL){F l=rnd0(NDL[z]/C_)*C_;NDL[z]=l;raft(l,0,18,2.4,6.5,0);boost(0,l-60,1);}
  rows();{int c=0;FOR(i,nTree)if(trees[i].y>.3)trees[c++]=trees[i];nTree=c;}
  // over the crest of the wave the air carries you back to its face
  FOR(i,nSec){char k=SC2[i].k;if((k=='W'||k=='B'||k=='T')&&nWall<50)walls[nWall++]=(Wall){0,SC2[i].s,SC2[i].s+SC2[i].l,-XC,-1,0};}
  FOR(k,W*R)if(RQ[k]==255)RQ[k]=0;}
static void surfPark(void){nRL=rlN=rpN=nGap=0;surfAll(1);int lt=0;FOR(i,nSec){Sec*q=SC2+i;if(lt<3&&i>1&&(q->k=='W'||q->k=='S'||q->k=='B')&&i>lt*5){int k=q->k;LT3[lt].x=k=='B'?XC+6:k=='W'?XC+4:8;LT3[lt].s=q->s+q->l*.5;LT3[lt].h=(k==66?1.6:k==87?SE.H+1:3.6)-bil(B,LT3[lt].x,LT3[lt].s);lt++;}}
  while(lt<3){LT3[lt].x=0;LT3[lt].s=400+lt*600;LT3[lt++].h=6;}}
static void surfStart(void){SE.ps=P.s;SF.tb=0;SF.in=0;trW=3;FOR(i,nBO)BO[i].got=0;}
static void sprayR(int n,F up,F wd){FOR(i,n)puff(P.x+(rnd()-.5)*wd,P.y+.1+rnd()*.3,P.s-rnd()*.6,P.v[0]*.4+(rnd()-.5)*wd*2.4,up*(.4+rnd()*.8),P.v[2]*.62);}
// the water moves under the board: the common ride goes on in a frame that rises and sinks with it
static void surfMove(F dt){F*v=P.v;hy_=P.y;SE.ps=P.s;F a=surfH(P.x,P.s);SE.ck+=dt;F b=surfH(P.x,P.s),w=clamp((b-a)/dt,-7,7);int on=!P.g.r&&P.gap<.35&&!P.air,air0=P.air>.12;if(on){P.y+=w*dt;v[1]-=w;}ride_(dt);if(on)v[1]+=w;
  hy_=P.y;F th,h=surfH(P.x,P.s),rf=wRoof,H=wvK(P.s,&th),wv=waveH(P.x,P.s);int wet=!P.g.r&&!P.air&&P.gap<.35&&!P.fall;
  // on the face: the wave drives the board, and its water, drawn up the wall, helps it climb
  if(wet&&wv>.12*H&&H>3&&P.x>XC){bst=mx(bst,.2);v[1]+=G*.30*dt*(v[1]>0);v[2]+=3*dt;if(rnd()<.5)sprayR(1,3,1);}
  if(P.x<XC-1.5){v[0]+=34*dt;if(!P.air){P.x=XC-1.5;v[0]=mx(v[0],3);P.a=mx(P.a,.1);}}
  // the wind blows him back from the beach
  if(P.x>44)v[0]-=(P.x-44)*(P.air?2.2:1)*dt;
  // on sand it goes slower
  if(wet&&bil(B,P.x,P.s)>.12&&ramp(P.x,P.s)<.1)push(1-.55*dt);
  if(rf<90&&P.y+1.9>rf&&v[1]>0)v[1]=0;
  // in the tunnel
  int in_=th>.5&&P.x<XC+1.30*SE.H&&P.x>XC-.3*SE.H&&P.y<.5*H&&!P.fall;
  if(in_){SF.q=.25;SF.tb+=dt;P.shk=mx(P.shk,.02);bst=mx(bst,.3);if(P.x<XC+.5){v[0]=mx(v[0],1);P.a=mx(P.a,0);}if(SF.tb>.25){if(!SF.in){SF.in=1;trick("Tube",300,1,0);}grow(dt*420);fuel(dt*.08);CB.hold=mx(CB.hold,1.2);}}
  else if((SF.q-=dt)<0){if(SF.in&&!P.fall){trick("Spat out",SF.tb>2.5?900:450,1,0);bst=mx(bst,1.6);P.shk=.2;sprayR(50,5,4);}SF.in=0;SF.tb=0;}
  FOR(i,nBO){Bst*o=BO+i;F d=wr(o->s-P.s);if(o->got){if(fabs(d)>300)o->got=0;}else if(fabs(d)<1.6&&fabs(o->x-P.x)<2.6&&fabs(o->y+swellH(o->x,o->s)-P.y-.8)<3){o->got=1;bst=mx(bst,2.4);v[2]+=4;trick("Boost",150,0,0);P.shk=.15;ev(E_HOOP,1,0,0,0);FOR(z,24)puff(o->x+(rnd()-.5)*2,P.y+rnd()*2,P.s,(rnd()-.5)*9,rnd()*6,v[2]*.8);}}
  if(air0&&!P.air&&!P.g.r)sprayR(34,6,3);if(wet&&!in_){F l=spd();if(rnd()<l*.018)sprayR(1,1.5+fabs(P.lean)*4,1+fabs(P.lean));}}
// spray off the lips ahead
static void surfAfter(F dt){Wc c;F o[2];FOR(i,3){F s=P.s+rnd()*rnd()*120;wcol(s,&c);if(c.H<.7*SE.H)continue;wpt(&c,c.th>.4?7:5.2,o);F r=rnd();puff(XC+o[0],o[1],s,c.th>.4?1:-2-r*3,c.th>.4?-2:1.5+rnd()*3,1+rnd()*3);if(c.th>.4)puff(XC+1.36*SE.H+(rnd()-.5)*2,.2,s,(rnd()-.4)*5,2+rnd()*5,rnd()*3);}}
static void surfRivals(F dt){rivals_(dt);FOR(i,NRV)if(rv[i].x<XR-3&&!rv[i].air)rv[i].vx+=14*dt;}
// the camera: behind, over the water, and in a tunnel under its roof
static void surfView(F dt,F sx){if(gate_&&!run){SE.ck+=dt;SE.ps=P.s;hy_=P.y;P.y=P.gy=surfH(P.x,P.s);}view(dt,sx);static F T;T=lerp(T,SF.tb>.05,1-exp(-7*dt));if(T>.02){F s=cam[2],th;F H=wvK(s,&th);cam[0]=lerp(cam[0],clamp(cam[0],XC+.10*SE.H,XC+1.0*SE.H),T);cam[1]=lerp(cam[1],mn(cam[1],.36*H+P.y*.3),T);P.look=lerp(P.look,.5,T);}
  hy_=cam[1];cam[1]=mx(cam[1],surfH(cam[0],cam[2])+1.1);if(wRoof<90)cam[1]=mn(cam[1],wRoof-.6);P.fov=mx(P.fov,(bst>.3?.10:0)*mn(1,bst));}
static void palm(F x,F z,F h,F ln,F tw){static const F w[]={.42,.30,.18},g[]={.14,.42,.16},g2[]={.24,.54,.18};F px=x,pz=z;FOR(i,5){F u=(i+1)/5.,qx=x+ln*u*u,qz=z+ln*.3*u,y0=h*i/5,y1=h*(i+1)/5;FOR(k,4){F a=k*TAU/4,b=a+TAU/4,r=.24-.03*i,A[]={px+cos(a)*r,y0,pz+sin(a)*r},Bb[]={px+cos(b)*r,y0,pz+sin(b)*r},C[]={qx+cos(b)*r*.85,y1,qz+sin(b)*r*.85},Dd[]={qx+cos(a)*r*.85,y1,qz+sin(a)*r*.85};tri(Bb,A,Dd,w);tri(Bb,Dd,C,w);}px=qx;pz=qz;}
  FOR(k,9){F a=k*TAU/9+tw,c=cos(a),s=sin(a),L=2.5+.6*(k%3),d=.3+.5*(k%2);const F*col=k%2?g:g2;F A[]={px-s*.12,h,pz+c*.12},Bb[]={px+s*.12,h,pz-c*.12},C[]={px+c*L*.55+s*.42,h+.75-d*.2,pz+s*L*.55-c*.42},Dd[]={px+c*L*.55-s*.42,h+.75-d*.2,pz+s*L*.55+c*.42},E[]={px+c*L,h-.4-d,pz+s*L};tri(A,Dd,C,col);tri(A,C,Bb,col);tri(Dd,E,C,col);tri(A,C,Dd,col);tri(A,Bb,C,col);tri(Dd,C,E,col);}}
static int mi_;static void sfPut(F x,F s,F y,F k){f32*m=MI[mi_++];m[0]=x;m[1]=md(s,LOOP);m[2]=y;m[3]=k;}
static void sortMI(void){for(int i=1;i<mi_;i++){f32 v[4];memcpy(v,MI[i],16);int j=i;while(j&&MI[j-1][1]>v[1]){memcpy(MI[j],MI[j-1],16);j--;}memcpy(MI[j],v,16);}}
// a rock: rings that wander in and out
static void rock(F x,F z,F w,F h,const F*k,const F*k2){F p[8][3],q[8][3];FOR(j,5){F u=j/4.,r=w*(1-u*u*.75)*(j==4?.25:1);FOR(i,8){F a=i*TAU/8,m=r*(.75+.5*vn(i*7+x,j*9+z,5,3)*.8+.2);q[i][0]=x+cos(a)*m;q[i][1]=h*u-(j?0:1.5);q[i][2]=z+sin(a)*m*1.3;}if(j)FOR(i,8){int n=(i+1)%8;const F*c=j>3?k2:k;tri(p[n],p[i],q[i],c);tri(p[n],q[i],q[n],c);}FOR(i,8)FOR(e,3)p[i][e]=q[i][e];}FOR(i,6)tri(q[0],q[i+2],q[i+1],k2);}
static void surfThings(void){static const F rk[]={.30,.27,.27},gr[]={.20,.38,.18},rk2[]={.40,.35,.33};F Z;
  // palms, on the islands and on the beach
  sN=0;palm(0,0,7.5,1.8,0);palm(1.6,2.4,6,-1.5,.4);mi_=0;FOR(i,nTree)sfPut(trees[i].x,trees[i].s,trees[i].y-.2,trees[i].k*.999);for(F s=6;s<LOOP-4;s+=15+gen()*16){F x=66+gen()*11;if(pinch(s)<.05)sfPut(x,s,bil(B,x,s)-.2,.8+gen()*.45);}sortMI();many(&TR_,V_TR,B_TR,B_TRI,-1,mi_);
  // islands far out behind the wave
  sN=0;Z=0;rock(0,Z,26,34,rk,gr);rock(-20,Z+34,17,20,rk2,gr);rock(14,Z-30,11,9,rk,rk2);FOR(i,4)palm(-8+i*6,Z-6+i*5,30-(i%2)*2+7,2,i);mi_=0;FOR(i,9)sfPut(-175-gen()*70,i*LOOP/9+gen()*80,0,.8+gen()*.7);sortMI();many(&BG_,V_BG,B_BG,B_BGI,-1,mi_);
  // the boosts: a bright drum in a ring
  {static const F o[]={1.24,.95,.06},w[]={1.2,.34,.05},l[]={1.2,1.15,1.05};sN=0;cone(-.9,1.8,.85,.85,10,o);cone(.9,.45,.85,.3,10,w);cone(-1.35,.45,.3,.85,10,w);cube(0,0,0,1.8,.4,1.8,l);mi_=0;FOR(i,nBO)sfPut(BO[i].x,BO[i].s,BO[i].y+.5,1);sortMI();many(&LF_,OWN(3),OWN(2),OWN(3),-1,mi_);}
  // the pier over the finish
  {static const F w[]={.42,.31,.22},w2[]={.55,.43,.31},l[]={1.7,1.4,.8};sN=0;static const f32 PX[]={78,63,50,38,-22,-36,-50};FOR(i,7){F x=PX[i];FOR(e,2)cube(x,4,e*5-2.5,.6,16,.6,w);cube(x,11.1,0,.5,.5,6.4,w);cube(x,13.2,-3.1,.12,2,.12,w);cube(x,13.2,3.1,.12,2,.12,w);cube(x,14.4,3.1,.4,.4,.4,l);}cube(14,11.8,0,130,.5,6.8,w2);FOR(e,2)cube(14,12.9,e*6.2-3.1,130,.12,.12,w);static const F rf[]={.95,.27,.10},wl[]={.96,.94,.88};cube(46,14.1,0,9,4.4,6,wl);cube(46,16.7,0,10.4,.8,7.2,rf);mi_=0;sfPut(0,20,0,1);many(&FL_,V_FL,B_FL,B_FLI,-1,mi_);}
  surfMesh();}
// ---- the picture: what stands out of the water, then sea and wave
static void surfGround(int r0){if(mode!=1){SE.ck+=1/60.;SE.ps=-eye[2];}
  gprog(G_WORLD+THM);ui(U_ROW0+THM*4,r0);Grid*G_[]={&G1_,&G2_};FOR(e,2){vao(G_[e]->v);FOR(i,G_[e]->nk){Blk*k=G_[e]->k+i;F hi=-9;for(int j=(int)floor((k->a+r0)/16.);j*16<k->b+r0;j++)hi=mx(hi,HB[(imod(j,R/16)*8+k->q)*2+1]-7);if(hi>-.4&&seen(k,r0))de(k->n,k->o*2);}}surfSea();}
static void surfPose(const void*me,F now){const Player*p=me;if(p->air>.12||p->fall>0||p->press||!run)return;F a=p->lean*.8;static const F SF_[]={-.12,.60,.04,.55,.10,.35,.46,.92,-.62,-.30,1.12,.62,0,0,0,0};pose(.7,SF_);T_[HY]-=.10*fabs(a);T_[AY]+=a*.35;T_[BY]-=a*.30;T_[TY]+=a*.5;if(p->ch||p->dk>.05)pose(mx(p->ch,p->dk)*.8,CH);
  if(p==&P&&SF.tb>.1){static const F TU[]={-.20,.40,.06,.95,.25,.20,.62,.62,-.55,-.10,.95,.60,0,0,0,0};pose(mn(1,SF.tb*3),TU);}}
static const Game GM_SURF_={.sp={3.1,3.4,6,15,29,.0058,8.4,8.0,5.1,6,TAU,0,{"Indy","Mute","Nose grab","Stalefish","Method"},{"50-50","Board slide","Nose slide","Tail slide","Layback"},{"Tail stall","Hang ten"}},.world=surfWorld,.park=surfPark,.mesh=surfThings,.start=surfStart,.move=surfMove,.after=surfAfter,.view=surfView,.rivals=surfRivals,.ground=surfGround,.pose=surfPose,.ht=seaH};
// for the bots in tools/test: metres in the tunnel's time, height of the wave, boost left, height of the water
EX(sea)F*seaAt(void){static F o[4];F th;o[0]=SF.tb;o[1]=wvK(P.s,&th);o[2]=bst;o[3]=P.gy;return o;}
