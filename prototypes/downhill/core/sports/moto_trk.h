// ---- the track: heights on a strip of 39 points across, half a metre apart, and as long as the lap. It lives in the memory of B, behind it six numbers for each row: where the middle line lies in the plane (x, z), its heading, how sharply it bends, how fast a wheel can go there, and in whoops how far it is up to the line from top to top
#define NI static __attribute__((noinline))
#define MC 39
#define MA(i) (B+2240*MC+(i)*2300)
static int mN,nMJ;static F mD,mL,mCx,mCz,mRx,mRz;static struct{F s,d;char k;}MJ[32];static const F mRX[]={-4.6,-3,-1.5,1.6,3.1};
NI F mWr(F d){return d-mL*rnd0(d/mL);}
NI F mV(int t,F s){F g=md(s,mL)/mD;int i=(int)g;f32*a=MA(t);return lerp(a[i%mN],a[(i+1)%mN]+(t==2&&i+1>=mN?TAU:0),g-i);}
NI F mKap(F s){return mV(3,s);}NI F mVc(F s){return mV(4,s);}
// a point of the strip in the plane; gives back the heading there
NI F mPlan(F s,F x,F*o){F g=md(s,mL)/mD;int i=(int)g,j=(i+1)%mN;F f=g-i,h=mV(2,s);o[0]=lerp(MA(0)[i%mN],MA(0)[j],f)+x*cos(h);o[1]=lerp(MA(1)[i%mN],MA(1)[j],f)+x*sin(h);return h;}
NI F mBil(F x,F s){F f=clamp((x+9.5)*2,0,MC-1.001),g=md(s,mL)/mD;int i=(int)f,j=(int)g;F u=f-i,v=g-j;const f32*a=B+j%mN*MC+i,*b=B+(j+1)%mN*MC+i;return(a[0]*(1-u)+a[1]*u)*(1-v)+(b[0]*(1-u)+b[1]*u)*v;}
// the land the track lies on: hills by day, the floor of a stadium at night
NI F mLand(F x,F z){if(NITE)return 0;F y=3.4*sin(x*.021+1)*cos(z*.024)+1.5*sin(x*.047-z*.029),a=(x-mCx)/mRx,b=(z-mCz)/mRz,r=a*a+b*b;return r>1.7?y+26*ss(1.7,6,r)*(.65+.35*sin(x*.013+z*.017)):y;}
// a mound at u metres from its foot: the way up is hollow and ends in a sharp lip, the way down is straight with a soft foot
static F mUp(F t){return t*(.4+.6*t);}
NI F mMound(F u,F f,F top,F d,F h){if(u<=0||u>=f+top+d)return 0;return h*(u<f?mUp(u/f):u<f+top?1:pow(1-(u-f-top)/d,1.3));}
static F mShape(char k,F u,F l,F h){F q;switch(k){
  case'A':return mMound(u,7,l-7-h*2.6,h*2.6,h);
  case'D':return mx(mMound(u,7,.5,3.4,h),mMound(u-(l-h*2.6-4.5),4,.5,h*2.6,h*.95));
  case'H':return mx(mx(mMound(u,8,.5,3.6,h),mMound(u-(l-h*2.6+3)/2,4,.6,4,h*.62)),mMound(u-(l-h*2.6-4.7),4.2,.5,h*2.6,h*.95));
  case'U':return u<8?h*.52*mUp(u/8):u<9.5?h*.52*(1-ss(0,1,(u-8)/1.5)*.5):u<16?h*lerp(.26,1,ss(11,16,u)):u<20?h:h*pow(1-(u-20)/(l-20),1.2);
  case'W':q=u/l*rnd0(l/3.8);return h*ss(0,8,mn(u,l-u)+3)*pow(.5-.5*cos(TAU*q),.8);
  case'R':q=u/l*rnd0(l/8);return h*((int)q&1?.82:1)*pow(.5-.5*cos(TAU*q),1.25);
  case'L':q=u/l*rnd0(l/10);return h*(.5-.5*cos(TAU*q));}return 0;}
static void mWorld(void){nRamp=nTree=nWall=nNDL=nBend=NPF=nSec=nMJ=0;sd=11;const char*p=MREC[NITE];mL=CR->lap;mN=NITE?1472:2240;mD=mL/mN;memset(MA(0),0,2300*24);
  struct{char k;F s,l,h;}Q[48];int n=0;F T=0,sm=0;while(*p){while(*p==' ')p++;char k=*p++;F a=pInt(&p),b=0;if(*p==','){p++;b=pInt(&p);}Q[n].k=k;Q[n].s=T;Q[n].l=k=='T'?fabs(a)*PI/180*b:a;Q[n].h=k=='T'?sgn(a)/b:b*.1;T+=Q[n++].l;}
  F f=mL/T;f32*X=MA(0),*Z=MA(1),*H=MA(2),*K=MA(3),*V=MA(4);
  // bends begin and end softly: the sharpness is spread over a few metres. The last crumbs of the way home are shared out over the whole lap
  FOR(i,n)if(Q[i].k=='T'){int a=(int)(Q[i].s*f/mD),b=(int)((Q[i].s+Q[i].l)*f/mD);for(int j=a-5;j<=b+5;j++)K[imod(j,mN)]+=Q[i].h/f*(ss(a-5,a+5,j)-ss(b-5,b+5,j));}
  FOR(i,mN)sm+=K[i]*mD;FOR(i,mN)K[i]*=TAU/sm;F x=0,z=0,h=0;FOR(i,mN){X[i]=x;Z[i]=z;H[i]=h;F m=h+K[i]*mD/2;x+=mD*sin(m);z-=mD*cos(m);h+=K[i]*mD;}
  F x0=1e9,x1=-1e9,z0=1e9,z1=-1e9;FOR(i,mN){X[i]-=x*i/mN;Z[i]-=z*i/mN;x0=mn(x0,X[i]);x1=mx(x1,X[i]);z0=mn(z0,Z[i]);z1=mx(z1,Z[i]);V[i]=mn(NITE?19.5:24,sqrt((NITE?11.6:23)/mx(.01,fabs(K[i]))));}mCx=(x0+x1)/2;mCz=(z0+z1)/2;mRx=(x1-x0)/2+20;mRz=(z1-z0)/2+20;
  for(int i=2*mN;i--;){int j=i%mN;V[j]=mn(V[j],sqrt(V[(j+1)%mN]*V[(j+1)%mN]+13*mD));}
  FOR(i,R+1){F s=i*C_;HE[i]=mV(2,s)+TAU*floor(s/mL);}FOR(i,4096)perm[i]=gen();
  int q=0;FOR(i,mN){F s=i*mD/f,sg=-sgn(K[i]),bk=ss(.012,.055,fabs(K[i]));while(q<n-1&&s>=Q[q+1].s)q++;F e=mShape(Q[q].k,s-Q[q].s,Q[q].l,Q[q].h);if(Q[q].k=='W')MA(5)[i]=mx(.01,Q[q].h*.8*ss(0,7,mn(s-Q[q].s,Q[q].s+Q[q].l-s))-e);
    FOR(c,MC){F o=c*.5-9.5,a=fabs(o),P_[2];mPlan(i*mD,o,P_);F y=mLand(P_[0],P_[1]);y+=e*(1-ss(5.3,8,a))+.05*vn(o,i*mD,4,1)*(1-ss(7,9,a));
      // the berm: dirt thrown to the outside of a bend, a wall to lean on
      F t=clamp((o*sg+1.5)/7.6,0,1);y+=bk*2.5*(t*t+.45*ss(6.1,7.6,o*sg))*(1-ss(8.2,9.4,o*sg));y+=.16*ss(5.2,6.1,a)*(1-ss(6.3,7.2,a));B[i*MC+c]=c==0||c==MC-1?y-1.2:y;}}
  // where they jump: the lip, and how far it is to the slope behind
  FOR(i,n){F s=Q[i].s,l=Q[i].l,h=Q[i].h;
#define J_(a,b) {MJ[nMJ].k=Q[i].k;MJ[nMJ].s=(s+(a))*f;MJ[nMJ++].d=(b)*f;}
    switch(Q[i].k){case'A':J_(7,l-7-h*1.9)break;case'D':J_(7.3,l-7.3-h*2)break;case'H':J_(8.3,l-8.3-h*2)break;case'U':J_(8,13.5)break;case'R':{F w=l/rnd0(l/8);for(F c=w/2;c+w*2<l;c+=w*2)J_(c,w*2+1.2)}}}
  // each lap of the world has its own ramps for the hand that shows when to press
  int m=(int)rnd0(LOOP/mL);FOR(j,m)FOR(i,nMJ)if(nRamp<32)ramps[nRamp++]=(Ramp){0,MJ[i].s+j*mL,7,6,2,0};}
static void mPark(void){nRL=rlN=rpN=nGap=0;for(int i=0;i<nMJ;i++)for(F o=0;o<LOOP-9;o+=mL){char k=MJ[i].k;if(k!='A'&&k!='R'&&nGap<10)GAPS[nGap++]=(Gap){k=='D'?"The double":k=='H'?"The triple":"The step-up",k=='H'?400:250,MJ[i].s+o,0,7,MJ[i].s+o+MJ[i].d+1,0,8};}FOR(i,3){int j=NITE?i==0?0:i==1?nMJ-2:nMJ-1:i==0?0:i==1?3:nMJ-1;LT3[i].x=i&1?1.5:-1.5;LT3[i].s=MJ[j].s+MJ[j].d*.45+(i==1?mL:0);LT3[i].h=mBil(0,MJ[j].s)-mBil(0,LT3[i].s)+2.3;}}
static void mHoop(void){nHO=0;}
// ---- drawing it. All of it lies still in the plane of the track; the shader only turns that plane under the eye
static F mS0,mC0,mSn,mO[2];
static void mCourse(F S0){mS0=S0;F h=mPlan(S0,0,mO);mC0=cos(h);mSn=sin(h);F h0=h;FOR(i,128){F p[2],q=mPlan(S0+(i-8)*4,0,p),dx=p[0]-mO[0],dz=p[1]-mO[1];while(q<h0-PI)q+=TAU;while(q>h0+PI)q-=TAU;h0=q;f32*c=LI.cv[i];c[0]=dx*mC0+dz*mSn;c[1]=dx*mSn-dz*mC0;c[2]=q-h;c[3]=0;}
  // eight behind the eye were unrolled from the wrong end: once more, backwards
  h0=h;for(int i=8;i>=0;i--){f32*c=LI.cv[i];F q=c[2]+h;while(q<h0-PI)q+=TAU;while(q>h0+PI)q-=TAU;h0=q;c[2]=q-h;}h0=h;for(int i=8;i<128;i++){f32*c=LI.cv[i];F q=c[2]+h;while(q<h0-PI)q+=TAU;while(q>h0+PI)q-=TAU;h0=q;c[2]=q-h;}LI.ex=eye[0];}
static F mBend(F x,F y,F ds,F*o){F p[2],h=mPlan(mS0+ds,x,p),dx=p[0]-mO[0],dz=p[1]-mO[1];o[0]=dx*mC0+dz*mSn-LI.ex;o[1]=y;o[2]=dz*mC0-dx*mSn;return h-atan2(mSn,mC0);}
typedef struct{f32 p[3];signed char n[4];u8 m[4];}MVx;
enum{MB_G,MB_T,MB_P};static int mPn,mGt,mPt;
static u8 mb(F v){return(u8)(clamp(v,0,1)*255);}
static void mVert(MVx*o,F x,F y,F z,F nx,F nz,F h,F a,F b){F l=sqrt(nx*nx+nz*nz+1);o->p[0]=x;o->p[1]=y;o->p[2]=z;u8*q=(u8*)o->n;q[0]=mb(nx/l*.5+.5);q[1]=mb(nz/l*.5+.5);q[2]=mb(a);q[3]=mb(b);o->m[0]=mb(cos(h)*.5+.5);o->m[1]=mb(sin(h)*.5+.5);o->m[2]=o->m[3]=0;}
#define TG 65
static F mTx(int i){F u=i/32.-1,q=fabs(u);return u*(NITE?95:185)+(NITE?0:sgn(u)*760*pow(q,7));}
// how far it is to the middle line
NI F mDist(F x,F z){F b=1e9;f32*X=MA(0),*Z=MA(1);for(int i=0;i<mN;i+=8){F a=X[i]-x,c=Z[i]-z,d=a*a+c*c;if(d<b)b=d;}return sqrt(b);}
// things built by hand: n0 is where the piece began in the scratch; it is turned to the heading h and set down
static void mSet(int n0,F x,F y,F z,F h){F c=cos(h),s=sin(h);for(int i=n0;i<sN;i+=9)FOR(j,2){f32*q=SC_+i+j*3;F a=q[0],b=q[2];q[0]=a*c-b*s+(j?0:x);q[1]+=j?0:y;q[2]=a*s+b*c+(j?0:z);}}
static void mAt(int n0,F s,F x,F y){F p[2],h=mPlan(s,x,p);mSet(n0,p[0],y,p[1],h);}
static void mFlush(void){if(mPn+sN/9>32000)sN=(32000-mPn)*9;if(sN>0)gsub(OWN(MB_P),mPn*36,SC_,sN*4);mPn+=sN/9;sN=0;}
static void mRoom(void){if(sN>60000)mFlush();}
static void quadc(const F*a,const F*b,const F*c,const F*d,const F*k0,const F*k1){int n=sN;tri(a,b,c,k0);tri(a,c,d,k0);static const u8 T[]={2,4,5};if(k1)FOR(i,3)FOR(e,3)SC_[n+T[i]*9+6+e]=k1[e];}
static const F mW[]={.93,.92,.88},mR[]={.86,.12,.08},mY[]={.95,.74,.14},mKk[]={.05,.05,.06},mBl[]={.08,.26,.72},mSt[]={.36,.38,.42},mHb[]={.92,.72,.28},mGr[]={.34,.55,.14};
// a stand: row on row of people, drawn by the shader: colour 4 says so, then how high in the row, then which row
static void mBowl(void){F hx=48,hz=112;
#define RP_(j,o,q) {F A_=(j)*TAU/28,X_=cos(A_),Z_=sin(A_);q[0]=mCx+(hx+(o))*sgn(X_)*pow(fabs(X_),.45);q[2]=mCz+(hz+(o))*sgn(Z_)*pow(fabs(Z_),.45);}
  FOR(j,28){mRoom();F a[3],b[3],c[3],d[3];
#define WALL(o,y0,o1,y1,k0,k1) {RP_(j,o,a)RP_(j+1,o,b)RP_(j+1,o1,c)RP_(j,o1,d)a[1]=b[1]=y0;c[1]=d[1]=y1;quadc(a,b,c,d,k0,k1);}
    const F*ad[]={mBl,mR,mW,mKk,mY};WALL(0,-.5,0,2.4,j%2?mKk:ad[j/2%5],0)
    FOR(r,25){F up=r>12?5.5:0,o=r*1.25+(r>12?2:0),y=2.3+r*.66+up;F k0[]={4,0,r},k1[]={4,1,r};WALL(o+.2,y,o+.2,y+1.02,k0,k1)}
    // between the tiers a bright band, and the roof with its lamps
    static const F lb[]={.25,.9,1.9},lo[]={2.2,.75,.2},rf[]={.05,.055,.07},lp[]={3.2,3.2,3.0};WALL(15.2,11.9,15.2,14.6,rf,0)WALL(15.1,12.5,15.1,13.7,j%4<2?lb:lo,0)WALL(20,27.5,60,29,rf,0)WALL(20,27.4,20,29.2,rf,0)if(j%2){WALL(20.4,25.6,20.2,27.6,lp,0)}WALL(34,22,34,29,rf,0)}
  // a screen over each end
  FOR(e,2){F o=mCx*(e?-1:1),k[]={5,0,o},k1[]={5,1,o};F w=e?-13:13,z=mCz-w/13*(hz+17),a[]={mCx-w,17,z},b[]={mCx+w,17,z},c[]={mCx+w,26,z},d[]={mCx-w,26,z};quadc(a,b,c,d,k,k1);}}
// boxes in cm: middle, size, colour. 0 leg of the arch, 1 its beam, 2 and 3 van, 6 wheels, 8 flag, 10 gate
static const short MBX[][7]={{0,300,0,90,660,90,4},{0,660,0,1600,150,80,3},{0,170,0,300,270,700,0},{0,100,-440,270,200,180,0},{0,45,-260,320,80,80,3},{0,45,240,320,80,80,3},{0,220,0,8,440,8,0},{42,330,0,80,190,5,0},{0,18,0,116,5,5,0},{0,42,0,116,5,5,1},{0,66,0,116,5,5,0},{-50,40,0,5,80,5,0},{50,40,0,5,80,5,0},{0,33,0,62,80,125,6},{0,28,0,55,62,190,0}};
static const F*const mCo[]={mW,mR,mY,mKk,mBl,mSt,mHb,mGr};
static void mBox(int a,int b,int c){for(;a<b;a++){const short*q=MBX[a];int k=q[6];cube(q[0]*.01,q[1]*.01,q[2]*.01,q[3]*.01,q[4]*.01,q[5]*.01,mCo[k?k:c]);}}
static const u8 mBr[]={1,0,2,4};
// a bit of crowd: a banner on the rail, behind it a grass bank with four rows on it
static void mPeople(F s,F x,F l){F p[2],q[2];mPlan(s,x,p);mPlan(s+l,x,q);if(mDist((p[0]+q[0])/2,(p[1]+q[1])/2)<fabs(x)-1.5)return;mRoom();F d=q[0]-p[0],e=q[1]-p[1],L=hyp(d,e)*sgn(x),X=-e/L,Z=d/L,y0=mLand(p[0],p[1]),y1=mLand(q[0],q[1]);int c=mBr[(int)(s/l)&3];
#define ST_(g,u,v,k0,k1) {F A[]={p[0]+X*(g),y0+(u),p[1]+Z*(g)},D[]={q[0]+X*(g),y1+(u),q[1]+Z*(g)},E[]={D[0]+X*(v[0]),y1+v[1],D[2]+Z*(v[0])},H[]={A[0]+X*(v[0]),y0+v[1],A[2]+Z*(v[0])};quadc(A,D,E,H,k0,k1);}
  {F v[]={0,.98};ST_(0,0,v,mCo[c],0)F w[]={0,.72};ST_(-.03,.5,w,mCo[c?0:1],0)}{F v[]={4.6,2.3};ST_(.5,-.3,v,mGr,0)F w[]={0,-3};ST_(5.1,2.3,w,mGr,0)}
  FOR(r,4){F h=r*.6-.05,g=.9+r*1.1,k0[]={4.5,0,r+rnd0(s)},k1[]={4.5,1,r+rnd0(s)},v[]={0,h+1.8};ST_(g,h,v,k0,k1)}}
static void mFlag(F s,F x,int c){F p[2],h=mPlan(s,x,p);if(mDist(p[0],p[1])<8)return;int n=sN;mBox(6,8,c);mSet(n,p[0],mLand(p[0],p[1]),p[1],h);}
static void mThings(void){sN=0;mPn=0;F y0=mBil(0,20);
  // over the line: the arch, and the gate that drops as the race begins
  FOR(e,2){int n=sN;F x=e?7.4:-7.4;mBox(0,1,0);mAt(n,20,x,mBil(x,20));}{int n=sN;mBox(1,2,0);FOR(i,16)FOR(j,2)if((i+j)&1)cube(i-7.5,6.25+j*.7,0,1,.7,.86,mW);mAt(n,20,0,y0);}
  // bends: boards with arrows stand behind the bank. Straights: bales by day, foam blocks at night
  int c=0;for(F s=0;s<mL;s+=NITE?3.4:2.2,c++){mRoom();F k=mKap(s);int e0=fabs(k)>.03;
    if(NITE||(!e0&&c%9<2))FOR(e,2){F sd=e?1:-1,x=NITE?sd*(e0&&k*sd<0?8.1:6.7):sd*6.9;int n=sN;mBox(NITE?14:13,NITE?15:14,(c+e)%3?0:(c/3)%2?1:4);mAt(n,s,x,mBil(x,s));}
    if(e0&&c%2){F x=-sgn(k)*9.4;int n=sN;F q=sgn(k);cube(0,1.1,0,.12,1.0,NITE?4.4:3.2,mKk);FOR(i,2){F u=i*1.5-.75,A[]={-q*.08,1.1,-u-.55},D[]={-q*.08,1.55,-u+.25},E[]={-q*.08,.65,-u+.25};tri(A,D,E,mY);}mAt(n,s,x,mBil(-sgn(k)*9,s)-.2);}}
  if(NITE)mBowl();else{
    c=0;for(F s=0;s<mL;s+=5.4,c++){if(fabs(mKap(s+2.7))>.02)continue;F z=vn(3,s,60,3);FOR(e,2){F sd=e?1:-1;if(z*sd>-.02||s<70||s>mL-24)mPeople(s,sd*10.8,5.3);if(c%4==e*2)mFlag(s,sd*9.6,mBr[c/4&3]);}}
    // the paddock: tents and vans by the start
    FOR(i,16){int n=sN,k=mBr[i&3];F s=2+i*6.5,x=-23-i%3*7.5,p[2];mPlan(s,x,p);if(mDist(p[0],p[1])<18)continue;if(i%4==2)mBox(2,6,k);else{FOR(q,4){F u=q*PI/2,g=3.6,A[]={g*cos(u+PI/4),2.3,g*sin(u+PI/4)},D[]={g*cos(u-PI/4),2.3,g*sin(u-PI/4)},E[]={0,4.2,0};tri(A,E,D,mCo[q&1?0:k?k:4]);cube(A[0],1.2,A[2],.09,2.4,.09,mSt);}}mSet(n,p[0],mLand(p[0],p[1]),p[1],mV(2,s));}
    // woods: a few by the track with a shadow under them, thick on the hills around
    FOR(i,2600){mRoom();F x=mCx+(gen()-.5)*2*(mRx+150),z=mCz+(gen()-.5)*2*(mRz+150),d=mDist(x,z);if(d<24||sN/9+mPn>29000||sin(x*.03+2)*cos(z*.027)+gen()*.5<(d<60?.5:-.05))continue;int n=sN;F g=(d<60?.8:1.2)+gen()*.8,q=.85+gen()*.4,a[]={.10*q,.25*q,.09*q},b[]={.17*q,.36*q,.11*q},w[]={.30*q,.46*q,.13*q};
      if(i%3)cone(.4*g,3.2*g,1.9*g,0,6,a),cone(2.4*g,3.4*g,1.35*g,0,5,b);else cone(.7*g,1.8*g,1.1*g,2.1*g,5,b),cone(2.5*g,1.9*g,2.1*g,0,5,w);
      if(d<75){static const F sh[]={.10,.19,.05};FOR(j,5){F u=j*TAU/5,v=u+TAU/5,k=2.5*g,A[]={k*.5,0,k*.3},D[3],E[3];FOR(e,2){F*o=e?E:D,r=e?v:u;o[0]=A[0]+k*cos(r);o[2]=A[2]+k*sin(r);o[1]=mLand(x+o[0],z+o[2])-mLand(x,z)+.5;}A[1]=.6;tri(A,D,E,sh);}mSet(n,x,mLand(x,z)-.4,z,0);}else mSet(n,x,mLand(x,z)-.4,z,i);}}
  mFlush();mGt=mPn;for(F x=-5.2;x<5.3;x+=1.3){int n=sN;mBox(8,13,0);mAt(n,21.4,x,mBil(x,21.4));}mFlush();mPt=mPn;
  // light from the roof: each beam two sheets that are brightest where they meet
  if(NITE)FOR(i,14){F hx=48,hz=112,A[3],q[3];int j=i*2+1;RP_(j,20.3,A)RP_(j+(i&1?1.6:-1.6),-16,q)F X=q[0]-A[0],Z=q[2]-A[2],l=hyp(X,Z);FOR(e,2){F w=e?1:-1,k0[]={6,0,0},k1[]={6,1,0},a[]={A[0]+w*Z/l*1.6,26,A[2]-w*X/l*1.6},b[]={q[0]+w*Z/l*8,0,q[2]-w*X/l*8},c[]={q[0],0,q[2]},d[]={A[0],26,A[2]};quadc(a,b,c,d,k0,k1);}}mFlush();}
static void mMesh(void){static int once;if(!once){once=1;gdata(OWN(MB_G),0,2241*MC*20,1);gdata(OWN(MB_T),0,TG*TG*20,1);gdata(OWN(MB_P),0,32000*36,1);
    // the same 64 rows of squares at three sizes; a last pattern for the land
    FOR(l,4){iN=0;int sr=l==0?1:l==1?2:l==2?4:1,sc=l==0||l==3?1:2,w=l==3?TG:MC;for(int j=0;j<64;j+=sr)for(int i=0;i<w-1;i+=sc){int a=j*w+i,b=a+sc,c=a+sr*w,d=c+sc,q[]={a,b,c,b,d,c};FOR(z,6)IX[iN++]=q[z];}
      vao(OWN(l));if(l==3){FOR(z,3)attr(OWN(MB_T),z,z?-4:3,20,z?8+z*4:0,0);}gidx(IX,iN*2);}
    vao(OWN(4));FOR(z,3)attr(OWN(MB_P),z,3,36,z*12,0);}
  MVx*o=(MVx*)SB;for(int j0=0;j0<=mN;j0+=64){int n=(int)mn(64,mN+1-j0);FOR(y,n)FOR(c,MC){int j=(j0+y)%mN,u=(j+1)%mN,d=imod(j-1,mN),a=c>1?c-1:c,b=c<MC-2?c+1:c;F h=MA(2)[j],p[2],x=c*.5-9.5,gx=(B[j*MC+b]-B[j*MC+a])/((b-a)*.5),gs=(B[u*MC+c]-B[d*MC+c])/(2*mD*mx(.2,1-MA(3)[j]*x));mPlan(j*mD,x,p);
      mVert(o+y*MC+c,p[0],B[j*MC+c],p[1],-gx*cos(h)-gs*sin(h),-gx*sin(h)+gs*cos(h),h,.5+gs*.7,ss(.012,.05,fabs(MA(3)[j]))*.5*-sgn(MA(3)[j])+.5);}gsub(OWN(MB_G),j0*MC*20,SB,n*MC*20);}
  FOR(j,TG)FOR(i,TG){F x=mCx+mTx(i),z=mCz-mTx(j)*(NITE?1.5:1),d=mDist(x,z);mVert(o+j*TG+i,x,mLand(x,z)-(d<11?.4:0),z,-(mLand(x+1,z)-mLand(x-1,z))/2,-(mLand(x,z+1)-mLand(x,z-1))/2,0,mn(1,d/60),0);}gsub(OWN(MB_T),0,SB,TG*TG*20);
  mThings();}
static void mGround(int r0){F rx=eye[0],sh=0;
  // origin of the plane, seen from the eye
  F cx=mO[0]+rx*mC0,cz=mO[1]+rx*mSn;gprog(OWN(0));u3(OWN(1),mC0,mSn,mL);
  int a0=(int)(md(mS0,mL)/mD),nc=mN/64;FOR(i,nc){int m=(i*64+32)%mN;F dx=MA(0)[m]-cx,dz=MA(1)[m]-cz,f=dx*mSn-dz*mC0,r=dx*mC0+dz*mSn,d=hyp(dx,dz);
    {F X=VM[0]*r-VM[8]*f,w=VM[3]*r-VM[11]*f;if(d>32&&(w<-24||fabs(X)>w+34*hyp(VM[0],VM[8])))continue;}int l=d<44?0:d<95?1:2;vao(OWN(l));attr(OWN(MB_G),0,3,20,i*64*MC*20,0);attr(OWN(MB_G),1,-4,20,i*64*MC*20+12,0);attr(OWN(MB_G),2,-4,20,i*64*MC*20+16,0);u3(OWN(0),cx,cz,1+i*64);static const int nI[]={64*38*6,32*19*6,16*19*6};de(nI[l],0);}
  u3(OWN(0),cx,cz,0);vao(OWN(3));de(64*64*6,0);
  gprog(OWN(1));u3(OWN(3),mC0,mSn,SC.place);u3(OWN(2),cx,cz,0);cap(CULL,0);vao(OWN(4));da(TRIS,0,mGt);if(t<.6){u3(OWN(2),cx,cz,-3.2*t);da(TRIS,mGt,mPt-mGt);}if(NITE){u3(OWN(2),cx,cz,0);cap(BLEND,1);dmask(0);da(TRIS,mPt,mPn-mPt);dmask(1);cap(BLEND,0);}cap(CULL,1);}
// floodlights: white from above, no sun, a dark sky
static void mLight(F*zen,F*dc){if(!NITE){// high summer
    static const F s[]={2.0,1.80,1.50},k[]={.92,1.02,1.18},h[]={.92,1.02,1.12};FOR(i,3){LI.sunC[i]*=s[i];LI.skyC[i]*=k[i];LI.hzC[i]*=h[i];}zen[0]=.07;zen[1]=.34;zen[2]=.82;return;}static const F s[]={1.02,1.04,1.10},k[]={.50,.53,.62},h[]={.05,.06,.09};FOR(i,3){LI.sunC[i]=s[i];LI.skyC[i]=k[i];LI.hzC[i]=h[i];zen[i]=.01;dc[i]=0;}F u[]={-.35,.85,-.4};norm(u);LI.sun[0]=u[0]*mC0+u[2]*mSn;LI.sun[1]=u[1];LI.sun[2]=u[2]*mC0-u[0]*mSn;LI.lamp=0;LI.q[1]=-CR->hw;}
