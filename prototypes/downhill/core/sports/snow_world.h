// ---- the mountains of the snowboard. One side of the run climbs to the ridge, the other falls away into the sky, and they change about. On it lies a piste, GW_ metres to each side of GM_, combed hard and fast; beside it powder, then the trees.
// The recipe has letters of its own: L lips on the edge of the piste, G a gully that winds like a half pipe nobody built, depth in dm | K a step of rock right across with a way round it in the middle, dm | X a cornice, dm | F trees to weave through | J P T C W S as in the common world | R boxes and rails, 1 logs
static f32 GW_[R+1],GM_[R+1];static Many RK_,LM_,BN_,BO_,FE_,CW_M;
#define COURSE_ (int)(CR-C_SNOW)
// metres inside the piste, less than 0 out in the powder
static F groom(F x,F s){F g=md(s,LOOP)/C_;int i=(int)g;g-=i;return clamp(lerp(GW_[i],GW_[i+1],g)-fabs(x-lerp(GM_[i],GM_[i+1],g)),-12,30);}
// 1: this side climbs, -1: it falls away
static __attribute__((noinline))F side(int e,F s){F a=TAU*s/LOOP,u,p=0;int c=COURSE_;u=c==0?(e>0?.75+.25*sin(a*3):-.15-1.1*sin(a*2+.6)):c==1?(e>0?1.3*sin(a*3-.5):-1.3*sin(a*3+.6)):(e>0?.55+.5*sin(a*3):.05+sin(a*2+2.2));FOR(i,nNDL){F d=wr(s-NDL[i]);p=mx(p,ss(-300,-130,d)*(1-ss(80,190,d)));}return lerp(clamp(u,-1,1),1,p);}
static void snWorld(void){layW();int co=COURSE_;static const F PW[]={16,11,8};
  // the piste: it cuts the corner in a bend; none in the gullies and among the trees, wide where something is built on it
  for(int j=0,i=0;j<=R;j++){F s=j*C_;while(i<nSec-1&&SC2[i+1].s<=s)i++;Sec*q=SC2+i;char c=q->k;F u=(s-q->s)/q->l,g=c=='G'||c=='F'||(co==1&&(c=='K'||c=='X'))?-9:PW[co]+(c=='J'||c=='P'||c=='R'?5:0),z=0;if(c=='T'){z=sin(PI*u);z*=z*(q->a>0?6:-6);}GW_[j]=g+2*vn(0,s,70,7);GM_[j]=z;}
  FOR(n,5){F p=GW_[R-1];FOR(e,2)FOR(j,R+1)GW_[j]=p=lerp(p,GW_[j],.16);for(int j=R;j>=0;j--)GW_[j]=p=lerp(p,GW_[j],.16);}
  FOR(j,R){F s=j*C_,z=prof(s),w=half(s),pn=pinch(s),kb=kap(s)*11,U[]={side(-1,s),side(1,s)},sp[]={.75+.45*vn(-60,s,150,3),.75+.45*vn(60,s,150,3)},gw=GW_[j],gm=GM_[j];FOR(i,W){F x=i*C_-HW,d=fabs(x)-w,h=z-kb*clamp(x,-w-4,w+4)+vn(x,s,60,0)*1.5,p=ss(-2,7,fabs(x-gm)-gw);
    // dunes the wind left, off the piste
    if(p>0)h+=p*((.62*vn(x,s,17,1)+.35)*(1-pn));
    F q=d+6;if(q>0){int e=x>0;F u=(U[e]+1)/2,r=1-fabs(vn(x,s,42,6)),up,dn;
      // up on the glacier the sides are cliffs: walls in steps, or nothing at all
      if(co==1){F g=q+vn(x,s,27,8)*5;up=q*.4+17*ss(9,14,g)+20*ss(20,27,g)+20*ss(34,41,g);dn=q*.5+32*ss(11,20,q)-2.6*ss(0,6,q)*(1-ss(7,11,q));}
      else{up=q<22?q*q*.02:9.7+(q-22)*(1.1*sp[e]);dn=q<22?q*q*.016-1.1*ss(0,5,q)*(1-ss(5,13,q)):7.7+(q-22)*.85;up+=r*r*r*11*ss(12,36,q);}
      h+=u*u*(3-2*u)*up-(1-u)*(1-u)*(1+2*u)*dn+vn(x,s,9,2)*ss(8,20,q)*1.3;}
    if(pn>0){F e=fabs(x);h+=pn*((co==1?42*ss(4,12+3*vn(x,s,20,8),e):24*ss(4,17,e))+vn(x,s,8,5)*3*ss(6,16,e));}B[j*W+i]=h;}}
  FOR(i,nSec){Sec*q=SC2+i;F a=q->s,l=q->l,m=a+l/2;int z=q->a;switch(q->k){
    case'J':if(q->b&4)jump(a+LIP,0,z,0,0,9);else FOR(e,3)jump(a+LIP-(e?21-7*e:0),e?e*27-40.5:0,e&&z?z-1:z,0,0,0);if(q->b&8&&l>150)rollers(a+l-24,0,2,9);break;
    case'P':pipe(m,0,l-16,11.25,5.6);break;
    case'W':waves(m,l-6,z*.1,q->b);break;
    // lips where the groomer threw up the snow: they point a little back to the run
    case'L':for(int n=0;n<l/42-.7;n++){F e=n+z&1?1:-1,s=a+26+n*42;kicker(s,e*(PW[co]-1),9,1.7,3,-e*.1,0);}break;
    case'G':PUT(0,m,34,l/2)F e=ss(0,26,l/2-fabs(v)),c=7*sin((v+l/2)/l*TAU*1.5)*e,r=fabs(u-c)/15;B[k]+=e*z*.1*(r<1?r*r-.55:.45*(1-ss(1,2.1,r)));END_ break;
    case'K':PUT(0,m,HW,60)F y=fabs(u+2*sin(v*.3))-8,e=1-ss(4,16,fabs(u)-half(s_)),c=ss(-1.5,1.5,y);B[k]+=z*.1*e*(v<0?ss(-60,-3,v):lerp(1-ss(0,30,v),1-ss(0,1.4,v),c)+c*.25*(1-ss(4,40,v))*ss(0,1.4,v));END_ break;
    case'X':PUT(0,m,HW,60)F e=1-ss(4,16,fabs(u)-half(s_));B[k]+=z*.1*e*(v<0?.85*ss(-60,-3,v)+.15*ss(-9,-1,v):.6*(1-ss(0,2.4,v))+.4*(1-ss(0,46,v)));END_ break;}}
  // crevasses: three slots across the glacier, from beside the line to its edge, so short that a board shoots over them
  if(co==1)FOR(i,nSec)if(SC2[i].k!='J'&&SC2[i].k!='C')FOR(n,6){F e=(i+n/3)&1?1:-1,s=SC2[i].s+SC2[i].l*(n<3?.22:.72)+n%3*10;PUT(e*(half(s)+14),s,11.5,5)F y=fabs(v-u*e*.25-2*sin(u*.4+n));B[k]-=13*(1-ss(.9,2.2,y+mx(0,fabs(u)-8)*.5));END_}
  cuts();
  // among the trees: one every 13 m, set out of line, and a lane that winds through
  FOR(i,nSec)if(SC2[i].k=='F'){Sec*q=SC2+i;int n=0;for(F s=q->s+12;s<q->s+q->l-10;s+=11,n++)for(F x=(n&1?-26:-32.5);x<30;x+=13){F X=x+gen()*5,S=s+gen()*5;if(fabs(X-9*sin(S*.045))>4&&nTree<90)trees[nTree++]=(Tree){X,S,.8+gen()*.5,0};}}
  // small stands of trees beside the piste, now on this side, now on that
  if(co!=1)for(F s=70;s<LOOP-40;s+=62){F e=((int)(s/62))&1?1:-1;if(pinch(s)<.01)FOR(n,3)trees[nTree++]=(Tree){e*(24+n*2.6+gen()*2),s+gen()*9,.6+gen()*.7,0};}
  int N=co==1?60:490;for(int i=0;i<6000&&nTree<N;i++){F s=gen()*LOOP,x=(gen()-.5)*2*(HW-1),d=fabs(x)-half(s);if(d>1.5&&vn(x,s,34,4)>(co==1?.25:co?-.5:-.2)&&pinch(s)<.05&&(co==1||x<0||fabs(d-7)>3))trees[nTree++]=(Tree){x,s,.8+gen()*.8,0};}
  rows();
  // the long blue shadows are painted into the snow once: the sun stands still, the run turns under it. A wall's shadow is a height that sinks as it runs up the slope away from the sun, row after row
  static f32 H[2][W];memset(H,0,sizeof H);for(int j=R+60;j>=0;j--){F h=head(j*C_),c=cos(h),e=sin(h),dx=.62*c+.5*e,ds=mx(.25,.5*c-.62*e),k=dx/ds,fall=C_*(SL+hyp(k,1)*(co==1?.42:co?.55:.72));f32*a=H[j&1],*b=H[~j&1];FOR(i,W){F f=clamp(i-k,0,W-1.01);int z=(int)f,q=imod(j,R)*W+i;f-=z;F y=lerp(b[z],b[z+1],f)-fall,g=B[q];a[i]=mx(y,g);if(j<R&&RQ[q]==255)RQ[q]=(u8)(90-90*clamp((y-g)*.4,0,.95));}}
  FOR(i,nTree){Tree*q=trees+i;F h=head(q->s),c=cos(h),e=sin(h),dx=.62*c+.5*e,ds=.62*e-.5*c;FOR(n,6){F f=n/5.,r=lerp(2.1,.7,f)*q->k;PUT(q->x+dx*f*11*q->k,q->s+ds*f*11*q->k,r+.9,r+.9)F g=clamp(r+.9-hyp(u,v),0,1)*(1-f*.4);int b=(int)(90*(1-g));if(RQ[k]<=90&&RQ[k]>b)RQ[k]=b;END_}}}
// a box to slide on: a rail of 3 m pieces, and snMesh hangs the box on it
static void box(F s,F o,int n){F c[2][3]={{o,s,bil(B,o,s)+.55},{o,s+n,bil(B,o,s+n)+.55}};if(railAdd(c,2,RAIL,0,0))RL[nRL-1].name=-2;}
static void snPark(void){static const char*GN[]={"Lift line","First chair","Tree well","Avalanche","Black ice","Last call","Cold beer","Yard sale"};rCol=1+crI%6;nRL=rlN=rpN=nGap=0;int lt=0;
  FOR(i,nSec){Sec*q=SC2+i;F a=q->s,l=q->l;int z=q->a;
    if(q->k=='J'){if(lt<3&&i>1){LT3[lt].x=q->b&4?0:lt&1?13.5:-13.5;LT3[lt].s=a+LIP+18;LT3[lt].h=3.6+(q->b&4?z:z?z-1:0)*1.1;lt++;}if(q->b&1)FOR(e,2){F s0=a+LIP+(e?-7:-14),s=s0+44,o=e?13.5:-13.5;rail(COURSE_?LOG:RAIL,s,o,mn(30,a+l-s-4),0,0);if(nGap<10){GAPS[nGap]=(Gap){GN[(nGap+crI*3)%8],400,s0,o,5,s+4,o,8};nGap++;}}}
    if(q->k=='P'){F w=12.6;FOR(e,2){F s=a+(e?l*.42:l*.2),x=e?w:-w,c[2][3]={{x,s,0},{x,s+l*.34,0}};FOR(n,2)c[n][2]=bil(B,x,c[n][1])+.9;railAdd(c,2,RAIL,0,e*3);}}
    if(q->k=='R'){int k=z?LOG:RAIL;F h=a+l*.52;if(z)rail(k,a+14,0,30,2,0);else box(a+14,0,24);rail(k,a+24,-8.5,34,0,0);rail(k,a+18,8.5,30,2.5,.6);if(z)rail(k,h+6,-4,34,-3,0);else box(h+8,-5,30);rail(k,h+14,5,36,0,0);}}
  while(lt<3){LT3[lt].x=0;LT3[lt].s=300+lt*600;LT3[lt++].h=3;}}
static int put_(int c,F x,F s,F k,F dy){if(c<560){MI[c][0]=x;MI[c][1]=s;MI[c][2]=bil(B,x,s)+dy;MI[c][3]=k;c++;}return c;}
// a list of props goes to the chip in the order of s; what is long follows the slope
static void byS(Many*q,int n,int sl,int c){for(int i=1;i<c;i++)for(int j=i;j&&MI[j-1][1]>MI[j][1];j--)FOR(e,4)SW_(MI[j][e],MI[j-1][e])
  if(sl)FOR(i,c){ME_[i][0]=0;ME_[i][1]=(bil(B,MI[i][0],MI[i][1]+3)-bil(B,MI[i][0],MI[i][1]))/3-SL;}int o=OWN(n*3);many(q,o,o+1,o+2,sl?OWN(14+n):-1,c);}
// a stone: a lump with flat faces, snow on its head
static void stone(F x,F z,F r,F h,const F*k){static const F w[]={.96,.97,1};F A[7][3],D[7][3],T[]={x+r*.12,h,z};FOR(i,7){F a=i*TAU/7,e=.8+.35*sin(i*2.7+x),c=cos(a)*r*e,s=sin(a)*r*e;A[i][0]=x+c;A[i][1]=-3;A[i][2]=z+s;D[i][0]=x+c*.72+r*.08;D[i][1]=h*(.7+.16*sin(i*1.9+z));D[i][2]=z+s*.72;}FOR(i,7){int j=(i+1)%7;tri(A[j],A[i],D[i],k);tri(A[j],D[i],D[j],k);tri(D[j],D[i],T,w);}}
// props out of boxes: middle, size, in steps of 10 cm, and a colour
static const f32 PAL[][3]={{1,.36,.05},{.96,.97,1},{.10,.10,.14},{3,2.1,.95},{1,.80,.10},{.05,.62,.62},{.95,.20,.42},{.24,.30,.62},{.90,.66,.48}};
typedef signed char s8;static void cubes(const s8(*b)[7],int n){sN=0;FOR(i,n){const s8*q=b[i];F k[3];FOR(e,3)k[e]=PAL[q[6]][e];cube(q[0]*.1,q[1]*.1,q[2]*.1,(u8)q[3]*.1,q[4]*.1,q[5]*.1,k);}}
static const s8 K_DISC[][7]={{0,9,0,1,26,1,0},{0,22,0,5,5,1,0},{0,17,0,2,3,2,1}},K_LAMP[][7]={{0,9,0,1,26,1,2},{0,23,0,4,5,4,3},{0,27,0,6,1,6,2}},K_FLAG[][7]={{0,22,0,1,54,1,2},{6,21,0,10,8,1,1},{5,29,0,9,7,1,6},{5,36,0,7,7,1,1},{3,43,0,5,7,1,6}},
 SN_BOX[][7]={{0,-2,-15,8,4,31,5},{0,0,-15,6,1,31,1},{-4,0,-15,1,1,31,4},{4,0,-15,1,1,31,4},{0,-7,-15,6,8,2,2}},K_NET[][7]={{0,6,0,1,24,1,2},{0,14,-30,1,2,60,0},{0,9,-30,1,5,60,6},{0,4,-30,1,2,60,0}},
 K_ARCH[][7]={{-110,6,0,17,15,15,0},{-110,21,0,17,15,15,1},{-110,36,0,17,15,15,0},{-110,51,0,17,15,15,1},{-110,66,0,17,15,15,0},{110,6,0,17,15,15,0},{110,21,0,17,15,15,1},{110,36,0,17,15,15,0},{110,51,0,17,15,15,1},{110,66,0,17,15,15,0},{-85,81,0,68,18,14,0},{0,81,0,102,18,14,1},{85,81,0,68,18,14,0},{0,81,-7,90,11,2,2},{0,81,7,90,11,2,2}},
 K_FOLK[][7]={{-30,6,0,4,9,3,2},{-30,14,0,6,8,4,0},{-30,21,0,3,4,3,8},{-18,6,4,4,9,3,7},{-18,14,4,6,8,4,4},{-18,21,4,3,4,3,8},{-14,24,4,2,8,2,4},{-5,5,0,4,8,3,2},{-5,12,0,6,7,4,5},{-5,18,0,3,4,3,8},{8,6,3,4,9,3,2},{8,14,3,6,8,4,6},{8,21,3,3,4,3,8},{4,24,3,2,8,2,6},{12,24,3,2,8,2,6},{22,6,-2,4,9,3,7},{22,14,-2,6,8,4,1},{22,21,-2,3,4,3,8}};
#define SKIT(K) cubes(K,NEL(K))
static void snMesh(void){int co=COURSE_,c=0;LI.q[2]=co;static const F gy[]={.40,.42,.50},ic[]={.36,.70,.90};if(co==1)LF_.c=BG_.c=0;
  // everything but the arch is a hair smaller than 1: such things duck when they come between the camera and the rider
#define NEAR1 .999
  // marker poles along the piste: discs by day, lanterns at night
  if(co==2)SKIT(K_LAMP);else SKIT(K_DISC);for(F s=12;s<LOOP;s+=24)for(int e=-1;e<2;e+=2){int j=(int)(s/C_);F g=GW_[j];if(chasm(s)<0&&pinch(s)<.3)c=put_(c,GM_[j]+e*(g<4?21:g+.8),s,NEAR1,0);}many(&FL_,V_FL,B_FL,B_FLI,-1,c);
  // rocks; on the glacier towers of ice, some right at the edge of the run
  c=sN=0;{F h=co==1?2.2:1;const F*k=co==1?ic:gy;stone(0,0,2.4,3*h,k);stone(2.6,1.2,1.5,1.8*h,k);stone(-2.2,-1.4,1.2,1.3*h,k);}
  FOR(i,co==1?190:90){F s=gen()*LOOP,e=gen()<.5?-1:1,d=(i&1?1:8)+gen()*(i&1?4:26),k=.5+gen()*(co==1?1.5:1),x=e*(half(s)+d+(co==1?k*1.6:0));if((co==1?pinch(s)<.6&&chasm(s)<0:pinch(s)<.02)&&(co==1||e<0||fabs(d-7)>4)&&(co!=1||i&1||side(e,s)>-.2)&&k!=1)c=put_(c,x,s,k,-.3*k);}
  FOR(i,nSec)if(SC2[i].k=='K')for(int e=-1;e<2;e+=2)FOR(n,2)c=put_(c,e*(10+n*8),SC2[i].s+SC2[i].l/2-1.4,.62,-2.1);byS(&RK_,0,0,c);
  // tall flags at the lip of every built jump, and people who came to look
  c=0;SKIT(K_FLAG);FOR(i,nRamp)if(ramps[i].l!=9)for(int e=-1;e<2;e+=2)c=put_(c,ramps[i].x+e*(ramps[i].w+2.1),ramps[i].s-1.5,NEAR1,0);byS(&BN_,1,0,c);
  c=0;SKIT(K_FOLK);if(co!=1)FOR(i,nSec){char k=SC2[i].k;if(k=='J'||k=='R'||k=='P'||k=='L')FOR(n,4)c=put_(c,(n&1?1:-1)*(23.5+n),SC2[i].s+44+n*(SC2[i].l-50)/4,NEAR1,0);}byS(&CW_M,2,0,c);
  SKIT(K_ARCH);c=put_(0,0,52,1,0);byS(&LM_,3,0,c);
  // boxes, and nets on the outside of the bends
  c=0;SKIT(SN_BOX);FOR(i,nRL)if(RL[i].name==-2)FOR(n,RL[i].n){F*p=RP[RL[i].p0+n];c=put_(c,p[0],p[1],NEAR1,p[2]-bil(B,p[0],p[1]));}byS(&BO_,4,1,c);
  c=0;SKIT(K_NET);if(co!=1)FOR(i,nBend)for(F s=BENDS[i][0]+15;s<BENDS[i][1]-10;s+=6)c=put_(c,-sgn(BENDS[i][2])*(half(s)-.5),s,NEAR1,0);byS(&FE_,5,1,c);}
static void snDraw(void){F S0=-eye[2];Many*q[]={&RK_,&BN_,&LM_,&BO_,&FE_,&CW_M};gprog(G_MANY);FOR(i,6)nearby(q[i],S0);}
