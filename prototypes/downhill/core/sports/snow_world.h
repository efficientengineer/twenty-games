// ---- the mountains of the snowboard. One side of the run climbs to the ridge, the other falls away into the sky, and they change about. On it lies a piste, GW_ metres to each side of GM_, combed hard and fast; beside it powder, then the trees.
// The recipe has letters of its own: L lips on the edge of the piste, G a gully that winds like a half pipe nobody built, depth in dm | K a step of rock right across with a way round it in the middle, dm | X a cornice, dm | F trees to weave through | J P T C W S as in the common world | R boxes and rails, 1 logs
static f32 GW_[R+1],GM_[R+1];static f32 BOX_[24][4];static int nBox;static Many RK_,LM_,BN_,BO_;
#define COURSE_ (int)(CR-C_SNOW)
// metres inside the piste, less than 0 out in the powder
static F groom(F x,F s){F g=md(s,LOOP)/C_;int i=(int)g;g-=i;return clamp(lerp(GW_[i],GW_[i+1],g)-fabs(x-lerp(GM_[i],GM_[i+1],g)),-12,30);}
// 1: this side climbs, -1: it falls away
static __attribute__((noinline))F side(int e,F s){F a=TAU*s/LOOP,u,p=0;int c=COURSE_;u=c==0?(e>0?.75+.25*sin(a*3):-.15-1.1*sin(a*2+.6)):c==1?(e>0?1.3*sin(a*3-.5):-1.3*sin(a*3+.6)):(e>0?.55+.5*sin(a*3):.05+sin(a*2+2.2));FOR(i,nNDL){F d=wr(s-NDL[i]);p=mx(p,ss(-300,-130,d)*(1-ss(80,190,d)));}return lerp(clamp(u,-1,1),1,p);}
// a kicker cut out of snow, and its landing hill right behind the lip: numbers as in jump(). Only the last of it is dyed; the paint runs up to 1 at the lip
static __attribute__((noinline))void kick_(F s,F o,F l,F h,F w,F sh,int dye){s=rnd0(s/C_)*C_;ramps[nRamp++]=(Ramp){o,s,l,w,h,sh};PUT(o,s-l/2,w+3+fabs(sh)*l,l/2+.1)F t=(v+l/2)/l;if(t<0||t>1.001)continue;F q=fabs(u-sh*(v-l/2));B[k]+=h*t*t*(1.6-.6*t)*(1-ss(w-.8,w+1.7,q));if(dye)paint(k,mn((w+1.4-q)*.5,t));END_}
static __attribute__((noinline))void hump(F x,F s,F a,F b,F w,F h){PUT(x,s+(a+b)/2,w+9,(a+b)/2)v+=(b-a)/2;F t=v<0?1+v/a:1-v/b;B[k]+=h*(v<0?ss(0,1,t):t*t*(1.8-.8*t))*(1-ss(w-2,w+7,fabs(u)));END_}
static void sjump(F s,F o,int z,F wide){static const F J[4][6]={{11,1.7,4.5,24,42,2.2},{13,2.5,5.5,27,50,3.1},{18,4.3,7,31,58,4.8},{26,6.6,8.5,34,70,7}};const F*j=J[z];F w=wide?wide:j[2];kick_(s,o,j[0],j[1],w,0,1);hump(o,ramps[nRamp-1].s,j[3],j[4],w+1,j[5]);}
static void snWorld(void){sd=11+crI*37;nRamp=nTree=nWall=nNDL=nBend=NPF=0;memset(RQ,255,sizeof RQ);sections();int co=COURSE_;static const F PW[]={16,11,8};
  FOR(i,nSec){Sec*q=SC2+i;F a=q->s,l=q->l,m=a+l/2;knot(a,0);if(q->k=='J'){F z=q->a+1;knot(a+LIP,1+z*.5);if(l>120)knot(a+LIP+48+z*8,-1-z*.6);}if(q->k=='T'){F*b=BENDS[nBend++];b[0]=a;b[1]=a+l;b[2]=q->a;}if(q->k=='P')knot(m,-1.5);if(q->k=='C'){NDL[nNDL++]=a+185;knot(a+150,1);knot(a+185,1.5);knot(a+255,-1);}if(q->k=='X'||q->k=='K'){knot(m-4,1.4);knot(m+38,-2);}}
  FOR(i,R)HE[i+1]=HE[i]+kap((i+.5)*C_)*C_;FOR(i,4096)perm[i]=gen();FOR(i,NPF){F a=pfD(i-1),b=pfD(i);PM0[i]=a*b<=0?0:2*a*b/(a+b);}
  // the piste: it cuts the corner in a bend; none in the gullies and among the trees, wide where something is built on it
  for(int j=0,i=0;j<=R;j++){F s=j*C_;while(i<nSec-1&&SC2[i+1].s<=s)i++;Sec*q=SC2+i;char c=q->k;F u=(s-q->s)/q->l,g=c=='G'||c=='F'||(co==1&&(c=='K'||c=='X'))?-9:PW[co]+(c=='J'||c=='P'||c=='R'?5:0),z=0;if(c=='T'){z=sin(PI*u);z*=z*(q->a>0?6:-6);}GW_[j]=g+2*vn(0,s,70,7);GM_[j]=z;}
  FOR(n,5){F p=GW_[R-1];FOR(e,2)FOR(j,R+1)GW_[j]=p=lerp(p,GW_[j],.16);for(int j=R;j>=0;j--)GW_[j]=p=lerp(p,GW_[j],.16);}
  FOR(j,R){F s=j*C_,z=prof(s),w=half(s),pn=pinch(s),kb=kap(s)*11,U[]={side(-1,s),side(1,s)},sp[]={.75+.45*vn(-60,s,150,3),.75+.45*vn(60,s,150,3)},gw=GW_[j],gm=GM_[j];FOR(i,W){F x=i*C_-HW,d=fabs(x)-w,h=z-kb*clamp(x,-w-4,w+4)+vn(x,s,60,0)*1.5,p=ss(-2,7,fabs(x-gm)-gw);
    // dunes the wind left, off the piste
    if(p>0)h+=p*((.62*vn(x,s,17,1)+.35)*(1-pn));
    F q=d+6;if(q>0){int e=x>0;F u=(U[e]+1)/2,r=1-fabs(vn(x,s,42,6)),up=q<22?q*q*.02:9.7+(q-22)*(1.1*sp[e]),dn=q<22?q*q*.016-1.1*ss(0,5,q)*(1-ss(5,13,q)):7.7+(q-22)*.85;h+=u*u*(3-2*u)*(up+r*r*r*11*ss(12,36,q))-(1-u)*(1-u)*(1+2*u)*dn+vn(x,s,9,2)*ss(8,20,q)*1.3;}
    if(pn>0){F e=fabs(x);h+=pn*(24*ss(4,17,e)+vn(x,s,8,5)*3*ss(6,16,e));}B[j*W+i]=h;}}
  FOR(i,nSec){Sec*q=SC2+i;F a=q->s,l=q->l,m=a+l/2;int z=q->a;switch(q->k){
    case'J':if(q->b&4)sjump(a+LIP,0,z,CR->hw*.3);else{sjump(a+LIP-14,-13.5,z?z-1:0,0);sjump(a+LIP,0,z,0);sjump(a+LIP-7,13.5,z?z-1:0,0);}if(q->b&8&&l>150)rollers(a+l-24,0,2,9);break;
    case'P':pipe(m,0,l-16,11.25,5.6);break;
    case'W':waves(m,l-6,z*.1,q->b);break;
    // lips where the groomer threw up the snow: they point a little back to the run
    case'L':for(int n=0;n<l/42-.7;n++){F e=n+z&1?1:-1,s=a+26+n*42;kick_(s,e*(PW[co]-1),9,1.7,3,-e*.1,0);hump(e*(PW[co]-4),s,14,26,3,1);}break;
    case'G':PUT(0,m,34,l/2)F e=ss(0,26,l/2-fabs(v)),c=7*sin((v+l/2)/l*TAU*1.5)*e,r=fabs(u-c)/15;B[k]+=e*z*.1*(r<1?r*r-.55:.45*(1-ss(1,2.1,r)));END_ break;
    case'K':PUT(0,m,HW,60)F y=fabs(u+2*sin(v*.3))-8,e=1-ss(4,16,fabs(u)-half(s_)),c=ss(-1.5,1.5,y);B[k]+=z*.1*e*(v<0?ss(-60,-3,v):lerp(1-ss(0,30,v),1-ss(0,1.4,v),c)+c*.25*(1-ss(4,40,v))*ss(0,1.4,v));END_ break;
    case'X':PUT(0,m,HW,60)F e=1-ss(4,16,fabs(u)-half(s_));B[k]+=z*.1*e*(v<0?.85*ss(-60,-3,v)+.15*ss(-9,-1,v):.6*(1-ss(0,2.4,v))+.4*(1-ss(0,46,v)));END_ break;}}
  FOR(z,nNDL){F l=rnd0(NDL[z]/C_)*C_;NDL[z]=l;PUT(0,l-9,HW,9.1)F t=(v+9)/18;if(t>1.001)continue;F e=1-ss(5,10,fabs(u));B[k]+=2.2*t*t*e;paint(k,mn((6.2-fabs(u))*.36,t));END_ PUT(0,l+CHL/2,HW,CHL/2-.7){F e=mn(v+CHL/2,CHL/2-v);B[k]=mn(B[k],prof(l))-(34+vn(u,l+v,14,6)*5)*(.8+.2*ss(0,12,e));}END_}
  // among the trees: one every 13 m, set out of line, and a lane that winds through
  FOR(i,nSec)if(SC2[i].k=='F'){Sec*q=SC2+i;int n=0;for(F s=q->s+12;s<q->s+q->l-10;s+=11,n++)for(F x=(n&1?-26:-32.5);x<30;x+=13){F X=x+gen()*5,S=s+gen()*5;if(fabs(X-9*sin(S*.045))>4&&nTree<90)trees[nTree++]=(Tree){X,S,.8+gen()*.5,0};}}
  int N=co==1?90:500;for(int i=0;i<6000&&nTree<N;i++){F s=gen()*LOOP,x=(gen()-.5)*2*(HW-1),d=fabs(x)-half(s);if(d>1.5&&vn(x,s,34,4)>(co==1?.25:co?-.5:-.2)&&pinch(s)<.05&&(co==1||x<0||fabs(d-7+halfB(s)*0)>3))trees[nTree++]=(Tree){x,s,.8+gen()*.8,0};}
  FOR(i,nTree){trees[i].s=md(trees[i].s,LOOP);trees[i].y=bil(B,trees[i].x,trees[i].s);}
  for(int i=1;i<nTree;i++){Tree q=trees[i];int j=i;while(j&&trees[j-1].s>q.s){trees[j]=trees[j-1];j--;}trees[j]=q;}
  // the long blue shadows of the trees are painted into the snow; the sun stands still, the run turns under it
  FOR(i,nTree){Tree*q=trees+i;F h=head(q->s),c=cos(h),e=sin(h),dx=.62*c+.5*e,ds=.62*e-.5*c;FOR(n,6){F f=n/5.,X=q->x+dx*f*11*q->k,S=q->s+ds*f*11*q->k,r=lerp(2.1,.7,f)*q->k;PUT(X,S,r+.9,r+.9)F g=clamp(r+.9-hyp(u,v),0,1)*(1-f*.4);int b=(int)(90*(1-g));if(RQ[k]==255||RQ[k]<=90)RQ[k]=RQ[k]<b?RQ[k]:b;END_}}
  FOR(k,W*R)if(RQ[k]==255)RQ[k]=90;}
// a box to slide on, 8 m a piece
static void box(F s,F o,int n){F c[2][3]={{o,s,bil(B,o,s)+.55},{o,s+n*8,bil(B,o,s+n*8)+.55}};if(!railAdd(c,2,RAIL,0,0))return;Rail*r=RL+nRL-1;FOR(i,n)if(nBox<24){F u=(F)i/n*r->n,y0,y1;int a=(int)u;F*p=RP[r->p0+a],*q=RP[r->p0+a+1];y0=lerp(p[2],q[2],u-a);u=(F)(i+1)/n*r->n;a=(int)mn(u,r->n-1);p=RP[r->p0+a];q=RP[r->p0+a+1];y1=lerp(p[2],q[2],u-a);f32*b=BOX_[nBox++];b[0]=o;b[1]=s+i*8;b[2]=y0;b[3]=(y1-y0)/8-SL;}}
static void snPark(void){static const char*GN[]={"Lift line","First chair","Tree well","Avalanche","Black ice","Last call","Cold beer","Yard sale"};rCol=1+crI%6;nRL=rlN=rpN=nGap=nBox=0;int lt=0;
  FOR(i,nSec){Sec*q=SC2+i;F a=q->s,l=q->l;int z=q->a;
    if(q->k=='J'){if(lt<3&&i>1){LT3[lt].x=q->b&4?0:lt&1?13.5:-13.5;LT3[lt].s=a+LIP+18;LT3[lt].h=3.6+(q->b&4?z:z?z-1:0)*1.1;lt++;}if(q->b&1)FOR(e,2){F s0=a+LIP+(e?-7:-14),s=s0+44,o=e?13.5:-13.5;rail(COURSE_?LOG:RAIL,s,o,mn(30,a+l-s-4),0,0);if(nGap<10){GAPS[nGap]=(Gap){GN[(nGap+crI*3)%8],400,s0,o,5,s+4,o,8};nGap++;}}}
    if(q->k=='P'){F w=12.6;FOR(e,2){F s=a+(e?l*.42:l*.2),x=e?w:-w,c[2][3]={{x,s,0},{x,s+l*.34,0}};FOR(n,2)c[n][2]=bil(B,x,c[n][1])+.9;railAdd(c,2,RAIL,0,e*3);}}
    if(q->k=='R'){int k=z?LOG:RAIL;F h=a+l*.52;if(z)rail(k,a+14,0,30,2,0);else box(a+14,0,3);rail(k,a+24,-8.5,34,0,0);rail(k,a+18,8.5,30,2.5,.6);if(z)rail(k,h+6,-4,34,-3,0);else box(h+8,-5,4);rail(k,h+14,5,36,0,0);}}
  while(lt<3){LT3[lt].x=0;LT3[lt].s=300+lt*600;LT3[lt++].h=3;}}
static void cone(F y,F h,F r,F r1,int n,const F*k);
static int put_(int c,F x,F s,F y,F k){if(c<600){MI[c][0]=x;MI[c][1]=s;MI[c][2]=y;MI[c][3]=k;}return c<600?c+1:c;}
static void byS(int c){for(int i=1;i<c;i++){f32 v[4],e[2];memcpy(v,MI[i],16);if(i<60)memcpy(e,ME_[i],8);int j=i;while(j&&MI[j-1][1]>v[1]){memcpy(MI[j],MI[j-1],16);if(j<60)memcpy(ME_[j],ME_[j-1],8);j--;}memcpy(MI[j],v,16);if(j<60)memcpy(ME_[j],e,8);}}
// a stone: a lump with flat faces, snow on its head
static void stone(F x,F z,F r,F h,int n,const F*k,const F*w){F A[9][3],D[9][3],T[]={x+r*.12,h,z};FOR(i,n){F a=i*TAU/n,e=.8+.35*sin(i*2.7+x);F c=cos(a)*r*e,s=sin(a)*r*e;A[i][0]=x+c;A[i][1]=-1.5;A[i][2]=z+s;D[i][0]=x+c*.72+r*.08;D[i][1]=h*(.7+.16*sin(i*1.9+z));D[i][2]=z+s*.72;}FOR(i,n){int j=(i+1)%n;tri(A[j],A[i],D[i],k);tri(A[j],D[i],D[j],k);tri(D[j],D[i],T,w);}}
static void snMesh(void){int co=COURSE_,c=0;LI.q[2]=co;static const F or[]={1,.36,.05},wh[]={.96,.97,1},bk[]={.10,.10,.14},gy[]={.42,.44,.52},g2[]={.33,.34,.42},ic[]={.42,.74,.90},gl_[]={3,2.1,.95},yl[]={1,.80,.10},tl[]={.05,.62,.62},pk[]={.95,.20,.42};
  if(co==1)LF_.c=BG_.c=0;
  // marker poles along the piste: discs by day, lanterns at night
  sN=0;cube(0,.9,0,.09,2.6,.09,co==2?bk:or);if(co==2){cube(0,2.35,0,.42,.5,.42,gl_);cube(0,2.68,0,.56,.12,.56,bk);}else{cube(0,2.25,0,.44,.44,.07,or);cube(0,1.7,0,.12,.3,.12,wh);}
  for(F s=12;s<LOOP;s+=24)for(int e=-1;e<2;e+=2){F g=GW_[(int)(s/C_)];int f=g<4;if(chasm(s)>=0||pinch(s)>.3)continue;F x=GM_[(int)(s/C_)]+e*(f?21:g+.8);c=put_(c,x,s,bil(B,x,s),1);}many(&FL_,V_FL,B_FL,B_FLI,-1,c);
  // rocks, or towers of ice up on the glacier
  sN=0;stone(0,0,2.4,3,7,co==1?ic:gy,wh);stone(2.6,1.2,1.5,1.7,6,co==1?ic:g2,wh);stone(-2.2,-1.4,1.2,1.2,5,co==1?ic:g2,wh);c=0;
  FOR(i,900){F s=gen()*LOOP,e=gen()<.5?-1:1,d=3+gen()*30,x=e*(half(s)+d),k=.5+gen()*gen()*(co==1?2.6:1.4);if(fabs(x)>HW-3||pinch(s)>.02||(co!=1&&e>0&&fabs(d-7)<4)||c>=(co==1?110:55))continue;F y=bil(B,x,s);if(vn(x,s,40,3)<.1)continue;c=put_(c,x,s,y-.2*k,k==1?.99:k);}
  FOR(i,nSec)if(SC2[i].k=='K')for(int e=-1;e<2;e+=2)FOR(n,3){F s=SC2[i].s+SC2[i].l/2-1.4,x=e*(9.5+n*8);c=put_(c,x,s,bil(B,x,s)-2.1,.62);}byS(c);many(&RK_,OWN(0),OWN(1),OWN(2),-1,c);
  // tall flags at the lip of every built jump
  sN=0;cube(0,2.2,0,.08,5.4,.08,bk);{const F*h=co==0?pk:co==1?tl:yl;FOR(i,4){F w=.95-.16*i*i*.4;cube(.08+w/2,2.1+i*.75,0,w,.75,.05,i&1?wh:h);}}c=0;FOR(i,nRamp)if(ramps[i].l!=9)for(int e=-1;e<2;e+=2){F x=ramps[i].x+e*(ramps[i].w+2.1),s=ramps[i].s-1.5;c=put_(c,x,s,bil(B,x,s),1);}byS(c);many(&BN_,OWN(3),OWN(4),OWN(5),-1,c);
  // the start arch
  sN=0;for(int e=-1;e<2;e+=2)FOR(i,5)cube(e*11,.6+i*1.5,0,1.7,1.5,1.5,i&1?wh:or);FOR(i,13)cube(-10.2+i*1.7,8.1,0,1.7,1.8,1.4,i&1?wh:or);cube(0,8.1,-.75,12,1.1,.12,bk);cube(0,8.1,.75,12,1.1,.12,bk);FOR(i,14)FOR(j,2)if(i+j&1){cube(-5.2+i*.8,7.83+j*.54,.8,.8,.54,.1,wh);cube(-5.2+i*.8,7.83+j*.54,-.8,.8,.54,.1,wh);}
  c=put_(0,0,52,bil(B,0,52),1);many(&LM_,OWN(6),OWN(7),OWN(8),-1,c);
  // boxes
  sN=0;cube(0,-.20,-4,.8,.42,8,tl);cube(0,.02,-4,.62,.05,8,wh);cube(-.38,.02,-4,.1,.09,8,yl);cube(.38,.02,-4,.1,.09,8,yl);FOR(i,2)cube(0,-.7,-1.5-i*5,.6,.8,.2,bk);FOR(i,nBox){FOR(e,4)MI[i][e]=e<3?BOX_[i][e]:1;ME_[i][0]=0;ME_[i][1]=BOX_[i][3];}byS(nBox);many(&BO_,OWN(9),OWN(10),OWN(11),OWN(12),nBox);}
static void snDraw(void){F S0=-eye[2];gprog(G_MANY);nearby(&RK_,S0);nearby(&BN_,S0);nearby(&LM_,S0);nearby(&BO_,S0);}
