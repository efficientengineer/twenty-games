// ---- the ice track: a chute nine metres wide between boards, down through a town. It is no heightmap: a lap is ILAP rows of one height each, and the shape across follows from the bend. The map B only gets a copy of it, for shadows and letters
#define ILAP 896
// called from many places: one copy keeps the file small
#define SM __attribute__((noinline))
// IH height in the middle, IK bend (1/radius, right +), IL how far there is room behind the boards, left and right, before the next piece of track begins
static f32 IH[ILAP+1],IK[ILAP+1],IL[ILAP+1][2];
static SM F irow(const f32*a,F s){F g=md(s,ILAP*C_)/C_;int i=(int)g;return lerp(a[i],a[i+1],g-i);}
// half the width: a little more in the bends
static SM F ihw(F k){return CR->hw+mn(1.2,fabs(k)*20);}
// across: the outside of a bend is higher, and at the foot of the boards the ice curves up
static SM F across(F k,F x){F w=ihw(k),q=mx(0,fabs(x)-w+1.3)/1.3;x=clamp(x,-w,w);return clamp(-k*3.6,-.3,.3)*x+.32*mn(1,q*q);}
static SM F iG(F x,F s){return irow(IH,s)+across(irow(IK,s),x);}
// ---- the recipe: letter, metres, degrees of bend (right +), size. How far a piece has fallen after u of its l metres
// L plain, size: metres down in 1000 | S start gate and the first plunge | D drop, dm: a sharp lip, a steep face, a run-out | J jump, dm, U step-up, dm: a ramp onto a table, short or long, and down from it | R rollers, dm
static SM F face(F x,F h){if(x<0)return 0;F g=.42+.05*h,b=.5*h/g,c=h/g;return x<b?g*x:x<b+c?.5*h+g*(x-b)*(1-(x-b)/(2*c)):h;}
static SM F lipAt(const Sec*q){return q->k=='D'?q->l*.3:q->k=='S'?23:16;}
static F fell(const Sec*q,F u){F h=q->b*.1,l=q->l,p=lipAt(q);switch(q->k){case'S':return u*.02+face(u-p,9);case'D':return.05*u-.3*ss(p-6,p,u)*(u<=p)+face(u-p,h)-.3*(u>p)*(1-ss(p,p+9,u));
  case'J':case'U':{F r=clamp((u-p+9)/9,0,1),T=q->k=='J'?6:17;return.07*u-h*r*r+face(u-p-T,h);}
  case'R':{F n=floor(l/12)*12;return.11*u-(u<n?h*(.5-.5*cos(u/12*TAU)):0);}}return u*q->b*.001;}
static void iceWorld(void){sd=11+crI*37;nRamp=nTree=nWall=nNDL=nBend=NPF=0;knot(0,0);sections();FOR(i,nSec){SC2[i].s*=.5;SC2[i].l*=.5;}
  FOR(e,2)FOR(i,nSec){Sec*q=SC2+i;if(!q->a||q->k=='R')continue;F*b=BENDS[nBend++];b[0]=q->s+e*ILAP*C_;b[1]=b[0]+q->l;b[2]=q->a;}FOR(i,R)HE[i+1]=HE[i]+kap((i+.5)*C_)*C_;
  F y=0;FOR(i,nSec){Sec*q=SC2+i;for(int j=(int)ceil(q->s/C_);j<=ILAP&&j*C_<=q->s+q->l;j++)IH[j]=-y-fell(q,j*C_-q->s);y+=fell(q,q->l);}
  // the steady slope is whatever the pieces add up to
  SL=y/(ILAP*C_);FOR(j,ILAP)IH[j]+=SL*j*C_;FOR(j,ILAP+1)IK[j]=kap(j*C_);IH[ILAP]=IH[0];
  // the plan from above: at every other row, how far to each side is nearer to here than to any other part of the lap
  {f32*X=SC_,*Z=X+1300;F x=0,z=0;FOR(j,1300){X[j]=x;Z[j]=z;F a=HE[j]+kap(j*C_)*.6;x+=sin(a)*C_;z+=cos(a)*C_;}F lx=X[ILAP]-X[0],lz=Z[ILAP]-Z[0];
    FOR(j,ILAP)FOR(e,2){if(j&1){IL[j][e]=IL[j-1][e];continue;}F c=cos(HE[j]),s=sin(HE[j]),k=IK[j],g=0;static const F L[]={2.2,3.7,5,7,10,14,18,23,30,40};FOR(n,10){F o=(ihw(k)+L[n])*(e?1:-1),r=inX(o,k),px=X[j]+r*c,pz=Z[j]-r*s,b=1e9;for(int i=j-160;i<j+160;i+=3){if(i>j-14&&i<j+14)continue;int h=i<0?i+ILAP:i;F dx=X[h]-(i<0?lx:0)-px,dz=Z[h]-(i<0?lz:0)-pz;b=mn(b,dx*dx+dz*dz);}if(b<o*o)break;g=L[n];}IL[j][e]=g;}
    // no jumps in it
    FOR(t,2)for(int j=ILAP*2;j-->0;)FOR(e,2){int a=imod(t?-j:j,ILAP),b=imod(t?a-1:a+1,ILAP);IL[a][e]=mn(IL[a][e],IL[b][e]+.8);}FOR(e,2)IL[ILAP][e]=IL[0][e];}
  FOR(j,R){F k=IK[j%ILAP],h=IH[j%ILAP];FOR(i,W)B[j*W+i]=h+across(k,i*C_-HW);}memset(RQ,90,sizeof RQ);
  // where one takes off: for the coach, and so that a jump from there counts in full
  FOR(e,2)FOR(i,nSec){Sec*q=SC2+i;if(q->k=='L'||q->k=='R'||q->k=='S')continue;F s=rnd0((q->s+lipAt(q))/C_)*C_+e*ILAP*C_;ramps[nRamp++]=(Ramp){0,s,8,CR->hw+1,1,0};for(int j=-6;j<2;j++)memset(RQ+imod((int)(s/C_)+j,R)*W+50,200,29);}}
// ---- the tops of the boards are rails, where there is no glass on them; three letters; one hoop a lap over the biggest drop
static void icePark(void){rCol=1;nRL=rlN=rpN=nGap=0;int n=crI,lt=0;FOR(e,2)FOR(i,nSec){Sec*q=SC2+i;F a=q->s+e*ILAP*C_,l=q->l;if(q->k=='R'||q->k=='U'||(q->k=='L'&&!q->a)){F c[6][3],d=++n&1?1:-1,s0=q->k=='U'?a+22:a+5,L=mn(44,a+l-3-s0);FOR(z,6){F s=s0+L*z/5,k=irow(IK,s);c[z][0]=d*(ihw(k)+.07);c[z][1]=s;c[z][2]=iG(c[z][0],s)+1.25;}railAdd(c,6,RAIL,0,n%4);}
    if(q->k=='J'||q->k=='U'||(q->k=='D'&&q->b>40))if(lt<3&&(e||i>5)){LT3[lt].x=lt%2?-1.5:1.5;LT3[lt].s=a+lipAt(q)+7;LT3[lt++].h=q->k=='D'?.6:2.4;}}}
static void iceHoop(void){nHO=0;Sec*b=SC2;FOR(i,nSec)if(SC2[i].k=='D'&&(b->k!='D'||SC2[i].b>b->b))b=SC2+i;FOR(e,2){F s=b->s+lipAt(b);hoop(0,s+e*ILAP*C_,iG(0,s),0,3.5,18,.45,0,2.3);}}
// ---- what one sees. The track is a ribbon of 41 points to a row, made once a course: the ice, boards, cap, the ground behind; then what has holes: the glass, three rows of people
#define ICOL 41
static void iv(F x,F y,F s,F g,F m,F v,F k){f32*o=SC_+sN;sN+=7;o[0]=x;o[1]=y;o[2]=s;o[3]=g;o[4]=m;o[5]=v;o[6]=k;}
static void ribbon(void){static int once;vao(OWN(0));if(!once){once=1;u8 q[26][2];int n=0;FOR(i,8){q[n][0]=i;q[n++][1]=i+1;}static const u8 T[]={0,2,4,5,6,8,10,12,14};
    FOR(e,2)FOR(i,5){q[n][0]=9+e*16+T[i];q[n++][1]=10+e*16+T[i];}FOR(e,2)FOR(i,4){q[n][0]=9+e*16+T[5+i];q[n++][1]=10+e*16+T[5+i];}
    unsigned short*o=NX_;int c=0;FOR(z,2)FOR(j,ILAP)for(int i=z?18:0;i<(z?26:18);i++){int a=j*ICOL+q[i][0],b=j*ICOL+q[i][1],t_[]={a,b,a+ICOL,b,b+ICOL,a+ICOL};FOR(k,6)o[c++]=t_[k];}gidx(o,c*2);gdata(OWN(0),0,(ILAP+1)*ICOL*28,1);attr(OWN(0),0,4,28,0,0);attr(OWN(0),1,3,28,16,0);}
  sN=0;int o=0;FOR(j,ILAP+1){F s=j*C_,k=IK[j],w=ihw(k),h=IH[j],g=(IH[j<ILAP?j+1:1]-IH[j?j-1:ILAP-1])/(2*C_);static const F U_[]={-1,-.9,-.76,-.4,0,.4,.76,.9,1};FOR(i,9)iv(U_[i]*w,h+across(k,U_[i]*w),s,g,0,U_[i],k);
    FOR(e,2){F d=e?1:-1,y=h+across(k,w*d),L=IL[j][e],z=mn(3.9,L),t=y+1.15;
      iv(d*w,y,s,g,1,0,k);iv(d*w,t,s,g,1,1.15,k);iv(d*w,t,s,g,2,0,k);iv(d*(w+.14),t,s,g,2,1,k);iv(d*(w+.14),y,s,g,3,0,k);iv(d*(w+z),y,s,g,3,z,k);iv(d*(w+L),y,s,g,3,L,k);iv(d*(w+L),y-14,s,g,4,14,k);
      F q=railBy(d*(w+.07),s,.6,1)?0:1.1;iv(d*(w+.07),t,s,g,5,0,k);iv(d*(w+.07),t+q,s,g,5,q,k);FOR(r,3){F c=d*(w+.9+r*.95),b=r*.5+.15,q=L>1.6+r?2.1:-b;iv(c,y,s,g,6+r,-b,k);iv(c,y+b+q,s,g,6+r,q,k);}}
    if(j%128==127||j==ILAP){gsub(OWN(0),o,SC_,sN*4);o+=sN*4;sN=0;}}}
// one row of ground after another from 10 m behind the eye, the lap joined to the next
static void iceGround(int r0){F S0=-eye[2];cap(CULL,0);vao(OWN(0));FOR(z,2){gprog(OWN(z));int a=(int)floor((S0-10)/C_),n=z?160:256,k=z?8:18;while(n>0){int j=imod(a,ILAP),c=(int)mn(n,ILAP-j);u1(OWN(z),(a-j)*C_);de(c*k*6,(z?ILAP*18*12:0)+j*k*12);a+=c;n-=c;}}cap(CULL,1);}
// ---- what stands around it: houses or stacks of containers in rows behind the people (their own program, for the windows), and big things with the common one. Mesh of a house: x away from the track, z along it, y up to 1 is wall, more is roof
static Many IM_[2];
static SM void put(F x,F s){int c=(int)MI[719][0];if(c>=700)return;MI[c][0]=x;MI[c][1]=md(s,LOOP);MI[c][2]=iG(x,s);MI[c][3]=1;MI[719][0]=c+1;}
#define PUTS MI[719][0]=0;
static SM void order(void){int c=(int)MI[719][0];for(int i=1;i<c;i++)for(int j=i;j&&MI[j-1][1]>MI[j][1];j--)FOR(k,4)SW_(MI[j][k],MI[j-1][k])}
#define MANY(q,n) order();many(q,OWN(n),OWN(n*2),OWN(n*2+1),-1,(int)MI[719][0])
// the first row from s on with that much room to a side, 2: to both; -1: there is none
static SM F room(F s,int e,F w){int a=(int)(s/C_);FOR(i,ILAP){F*z=0;int j=(a+i)%ILAP;if((e==0||IL[j][1]>=w)&&(e==1||IL[j][0]>=w)&&fabs(IK[j])<.004)return j*C_;}return-1;}
// blocks of the big things: middle and size in steps of 5 cm, colour, +16 the same again on the other side across, +32 along
static const F HUE[][3]={{.10,.11,.15},{.34,.37,.42},{1,.27,.07},{1,.97,.92},{1,.80,.08},{2.4,2.2,1.8},{.80,.14,.10},{.42,.40,.40},{.10,.24,.42},{2.2,1.5,.6},{0,0,0},{1,0,0}};enum{BLK,GRY,ORA,WHI,YEL,LMP,RED,STO,BLU,WRM,WAL,ROF};
typedef short Kit[7];
static const Kit K_MAST[]={{0,110,0,6,220,6,BLK},{0,220,0,8,34,60,BLK},{5,212,7,2,12,12,LMP+48},{5,212,22,2,12,12,LMP+48},{5,228,7,2,12,12,LMP+48},{5,228,22,2,12,12,LMP+48},{0,14,0,18,28,18,ORA}},
 K_GATE[]={{140,58,10,3,140,3,GRY+48},{140,28,0,2,2,20,GRY+16},{140,56,0,2,2,20,GRY+16},{140,84,0,2,2,20,GRY+16},{0,110,0,288,4,24,BLK},{0,148,0,288,4,24,BLK}},
 K_WALL[]={{0,210,0,320,68,68,STO},{0,254,28,20,20,12,STO+32},{40,254,28,20,20,12,STO+48},{80,254,28,20,20,12,STO+48},{120,254,28,20,20,12,STO+48},{0,212,35,14,24,1,WRM+32},{52,212,35,14,24,1,WRM+48},{104,212,35,14,24,1,WRM+48},{152,100,59,16,32,2,WRM+16},{0,178,0,300,2,72,YEL}},
 K_CRANE[]={{208,220,100,20,520,20,BLU+48},{208,488,0,24,28,220,BLU+16},{208,180,0,16,16,200,BLU+16},{120,520,44,880,34,14,BLU+32},{60,536,0,88,44,92,WHI},{40,400,40,2,220,2,BLK+32},{80,400,40,2,220,2,BLK+32},{60,272,0,52,52,240,ORA},{34,272,0,1,30,140,WHI},{480,552,0,60,60,80,YEL}},
 K_CHURCH[]={{0,280,0,160,680,160,STO},{0,520,81,68,68,2,WRM+32},{81,520,0,2,68,68,WRM+16},{0,530,82,6,28,2,BLK+32},{82,530,0,2,28,6,BLK+16},{0,360,81,24,68,2,WRM+32},{81,360,0,2,68,24,WRM+16}},
 K_SHIP[]={{0,40,0,260,180,1160,BLU},{0,-40,0,264,60,1164,RED},{0,136,0,264,12,1164,WHI},{0,240,400,200,220,180,WHI},{0,200,308,172,22,4,BLK},{0,260,308,172,22,4,BLK},{0,320,308,172,22,4,BLK},{0,400,440,68,120,68,ORA},{60,176,-480,100,72,160,YEL},{-60,176,-480,100,72,160,ORA},{60,202,-300,100,124,160,ORA},{-60,202,-300,100,124,160,GRY},{60,176,-120,100,72,160,YEL+16},{60,202,60,100,124,160,ORA+16}};
static void kit(const Kit*t,int n){FOR(i,n){const short*q=t[i];FOR(e,4)if(!(e&1&&!(q[6]&16))&&!(e&2&&!(q[6]&32)))cube((e&1?-q[0]:q[0])*.05,q[1]*.05,(e&2?-q[2]:q[2])*.05,q[3]*.05,q[4]*.05,q[5]*.05,HUE[q[6]&15]);}}
#define KIT(k) kit(k,NEL(k))
// a thin sheet seen from both sides
static void leaf(F x,F y,F w,F h,const F*c){F A[]={x-w,y-h,0},D[]={x+w,y-h,0},E[]={x+w,y+h,0},H[]={x-w,y+h,0};tri(A,D,E,c);tri(A,E,H,c);tri(A,E,D,c);tri(A,H,E,c);}
static void iceMesh(void){TR_.c=BG_.c=FL_.c=LF_.c=0;int tw=CR->day0<0;ribbon();const F*w2=HUE[ROF];
  // houses, the length of one apart
  sN=0;PUTS F hl=tw?8.2:12.4;{F d=tw?9:2.5,z=hl/2;cube(d/2,0,0,d,2,hl,HUE[WAL]);if(tw){F A[]={0,1,-z},D[]={0,1,z},E[]={0,5.4,0};tri(A,D,E,HUE[WAL]);FOR(e,2){F g=(z+.3)*(e?1:-1),A2[]={-.4,.96,g},E2[]={-.4,5.6,0},A3[]={d,.96,g},E3[]={d,5.6,0};tri(A2,E2,E3,w2);tri(A2,E3,A3,w2);}cube(d*.4,4.2,z*.5,1,3.4,.9,w2);}}
  for(F s=2;s<LOOP-hl/2;s+=hl)FOR(e,2){F q=1e9;for(int i=-3;i<4;i++)q=mn(q,IL[(int)(md(s+i*hl/6,ILAP*C_)/C_)][e]);if(q<(tw?10:7)||(!tw&&gen()<.3))continue;put((e?1:-1)*(ihw(irow(IK,s))+4.9+gen()*.8),s);}MANY(IM_,1);
  // light masts
  sN=0;PUTS KIT(K_MAST);for(F s=17,e=1;s<LOOP;s+=ILAP*C_/32,e=-e){F k=irow(IK,s);if(k*e<.02)put(e*(ihw(k)+4.3),s);}MANY(&BG_,2);
  // gates of steel tube over the start and the lips, with a banner
  sN=0;PUTS KIT(K_GATE);FOR(e,2)FOR(i,14){F x=i-6.5,z=e?.55:-.55;int m=i>3&&i<10;cube(x,6.45,z,1,1.7,.1,HUE[m?BLK:i&1?ORA:WHI]);if(m)cube(x,6.45,z*1.12,.62,.9-(i&1)*.3,.05,HUE[YEL]);if(i%2)cube(x,5.32,z,.3,.14,.3,HUE[LMP]);}
  FOR(e,2){put(0,20+e*ILAP*C_);FOR(i,nSec){Sec*q=SC2+i;if(q->k!='L'&&q->k!='S'&&q->k!='R')put(0,q->s+lipAt(q)-1.5+e*ILAP*C_);}}MANY(&FL_,3);
  // lights on wires over the street; by day flags
  sN=0;PUTS FOR(i,24){F x=(i-11.5)*.86,q=x/10,y=7.6-1.5*(1-q*q);leaf(x,y+.2,.44,.02,HUE[BLK]);if(tw)leaf(x,y+.06,.09,.1,HUE[WRM]);else{F A[]={x-.3,y+.2,0},D[]={x+.3,y+.2,0},E[]={x,y-.5,0};const F*c=HUE[i%4==3?BLU:ORA+i%4*(i%4>1?1:2)];tri(A,D,E,c);tri(A,E,D,c);}}if(!tw)FOR(e,2)cube(e?10:-10,3.6,0,.2,8,.2,HUE[GRY]);
  for(F s=34;s<LOOP;s+=ILAP*C_/36){f32*q=IL[(int)(md(s,ILAP*C_)/C_)];if(fabs(irow(IK,s))<.03&&q[0]>6&&q[1]>6)put(0,s);}MANY(&TR_,4);
  // the big thing: a gate of the old town wall over the track, or a harbour crane that carries a container across it
  sN=0;PUTS if(tw){FOR(e,2){int a=sN;cone(-2,14,3.2,3,10,HUE[STO]);cone(12,6,3.7,0,10,HUE[RED]);for(int i=a;i<sN;i+=9)SC_[i]+=e?10.6:-10.6;}KIT(K_WALL);}else KIT(K_CRANE);
  FOR(i,3){F s=room(150+i*340,2,14);if(s>0)FOR(e,2)put(0,s+e*ILAP*C_);}MANY(&LF_,5);
  // far bigger than the rest, one or two a lap: a church with a clock, a ship in the ice
  sN=0;PUTS if(tw){KIT(K_CHURCH);cone(31,20,6,0,4,HUE[BLU]);}else KIT(K_SHIP);
  FOR(i,2)FOR(e,2){F s=room(260+i*430,e,tw?23:30);if(s>0){FOR(n,2)put((e?1:-1)*21,s+n*ILAP*C_);break;}}MANY(IM_+1,6);}
static void iceDraw(void){F S0=-eye[2];nearby(IM_+1,S0);cap(CULL,0);gprog(OWN(2));nearby(IM_,S0);cap(CULL,1);}
