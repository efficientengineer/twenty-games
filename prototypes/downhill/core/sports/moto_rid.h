// ---- the bike and how the rider moves on it. The bike lies over, he does not: in a bend his body stays more upright, sits forward, and the inside foot comes off
static F mSus[2],mStr;
static void mBody(const Player*p,const F*q,F rq,F*BM){F r=p==&P?M.roll:p->lean,h=p->a+rq,R0[]={cos(h),0,sin(h)},c=cos(r),s=sin(r);FOR(i,3){F up=i==1;BM[i]=R0[i]*c-up*s;BM[4+i]=up*c+R0[i]*s;BM[12+i]=q[i]+(i==1?.02:0);}BM[8]=-sin(h);BM[9]=0;BM[10]=cos(h);BM[3]=BM[7]=BM[11]=0;BM[15]=1;}
static void mPose(const void*m,F now){const Player*p=m;int me=p==&P,air=p->air>.08,gr=p->grab>=0;F r=me?M.roll:p->lean,l=hyp(p->v[0],p->v[2]),k=1-exp(-.2),w=air?0:ss(.40,.68,fabs(r)),up=me&&run?p->sy:0;T_[LEAN]=0;
  // the others are drawn with fewer corners, far off as plain boxes (list 3 is the snowboard's, free here)
  rLow=me?1:p->s-P.s<28?3:0;
  FOR(i,2)mSus[i]=me?clamp(M.c[i]-MSAG,-.12,.26):air?-.08:.02;mStr=me?clamp(M.yr*.10-r*.1,-.3,.3):0;if(!run||p->fall)w=0;
  if(!air&&!p->press&&!p->fall&&run){F st=ss(2,8,l)*(1-w);// on the pegs, elbows up; sat down and forward in a bend
    T_[HX]=lerp(.02,-.24,st)-.12*mx(0,up)*st-.10*mx(0,-up);T_[HY]=lerp(1.07,1.17,st)-.20*mx(p->ch,p->dk*1.9);T_[TB]=lerp(.42,.86,st)+.16*mx(0,up)+.12*mx(p->ch,p->dk*1.9);T_[HZ]=-r*.12;T_[TR]=r*.55;T_[HY]-=clamp((mSus[0]+mSus[1])*.5,-.05,.16)*.8;}
  if(air&&!gr&&!p->fall){T_[HX]=-.2+.10*clamp(p->flip,-.6,.6);T_[HY]=1.20;T_[TB]=.72;T_[HZ]=p->spin*.16;T_[TR]=-p->spin*.25;}
  T_[BR]=air&&!gr?p->spin*.62:0;
  FOR(e,2){F s=e?1:-1,q=r*s>0?w:0,to[]={.52*q,-.27*q,s*.36*q};FOR(i,3)mFt[e][i]=me?mFt[e][i]+(to[i]-mFt[e][i])*k:to[i];}}
static void mPart(F x,F y,F z,F a,F b,F c,F r,const F*col,int me){memcpy(M_,Bm,sizeof M_);shift(M_,x,y,z);turn(M_,2,r);FOR(i,3){M_[i]*=a;M_[4+i]*=b;M_[8+i]*=c;}boxM(M_,col,me);}
// boxes of the bike in cm: middle, size, tilt (rad/100), colour, whether light plays on it. The last ones belong to the front end
static const signed char MPT[][9]={{6,50,0,38,34,25,0,0,1},{15,72,0,18,26,19,-25,1,1},{27,88,0,44,27,33,-42,2,1},{-30,99,0,92,9,19,5,3,1},{-42,80,0,42,24,25,22,4,0},{-86,103,0,52,4,19,-24,2,0},{33,52,0,6,52,10,32,1,0},{-5,38,0,7,4,52,0,5,0},{80,80,0,66,4,16,-6,2,0},{58,99,0,4,25,23,38,4,0},{60,100,0,3,13,7,38,3,0},{43,115,0,7,7,24,0,2,0}};
static void mParts(int a,int b){static const F EN[]={.26,.27,.30,1},AL[]={.66,.68,.72,1},HB_[]={.62,.64,.68,1};const F*C[]={EN,AL,BD,BK,WH,HB_};for(;a<b;a++){const signed char*q=MPT[a];mPart(q[0]*.01,q[1]*.01,q[2]*.01,q[3]*.01,q[4]*.01,q[5]*.01,q[6]*.01,C[q[7]],q[8]);}}
static void mGear(void){static const F TY_[]={.055,.05,.05,1},RM[]={.10,.10,.12,1},HB_[]={.62,.64,.68,1},AL[]={.66,.68,.72,1},EN[]={.26,.27,.30,1},GD[]={.80,.62,.22,1};F r=mSus[1],f=mSus[0];
  wheel(-.70,.34+r,0,.68,.13,TY_);wheel(-.70,.34+r,0,.46,.135,RM);
  FOR(e,2){F z=e?.10:-.10;bar(-.02,.47,z,-.70,.34+r,z,.055,AL,2);}
  mParts(0,8);
  bar(.10,.36,.15,-.22,.66,.17,.05,GD,2);bar(-.22,.68,.17,-.74,.90,.17,.105,AL,2);
  // the front end turns with the bars
  M4 k;memcpy(k,Bm,sizeof k);shift(Bm,.44,0,0);turn(Bm,1,-mStr);shift(Bm,-.44,0,0);wheel(.75,.35+f,0,.70,.10,TY_);wheel(.75,.35+f,0,.52,.105,RM);FOR(e,2){F z=e?.095:-.095;bar(.45,1.06,z,.75,.35+f,z,.06,e?GD:GD,2);}
  bar(.42,1.12,-.40,.42,1.12,.40,.036,BK,2);mParts(8,12);memcpy(Bm,k,sizeof Bm);}
