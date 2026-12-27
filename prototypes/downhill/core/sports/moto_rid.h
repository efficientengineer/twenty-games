// ---- the bike and how the rider moves on it. The bike lies over, he does not: in a bend his body stays more upright, sits forward, and the inside foot comes off
static F mSus[2],mStr;
static void mBody(const Player*p,const F*q,F rq,F*BM){F r=p==&P?M.roll:p->lean,h=p->a+rq,R0[]={cos(h),0,sin(h)},c=cos(r),s=sin(r);FOR(i,3){F up=i==1;BM[i]=R0[i]*c-up*s;BM[4+i]=up*c+R0[i]*s;BM[12+i]=q[i]+(i==1?.02:0);}BM[8]=-sin(h);BM[9]=0;BM[10]=cos(h);BM[3]=BM[7]=BM[11]=0;BM[15]=1;}
static void mPose(const void*m,F now){const Player*p=m;int me=p==&P,air=p->air>.08,gr=p->grab>=0;F r=me?M.roll:p->lean,l=hyp(p->v[0],p->v[2]),k=1-exp(-.2),w=air?0:ss(.40,.68,fabs(r)),up=me&&run?p->sy:0;T_[LEAN]=0;
  FOR(i,2)mSus[i]=me?clamp(M.c[i]-MSAG,-.12,.26):air?-.08:.02;mStr=me?clamp(M.yr*.10-r*.1,-.3,.3):0;if(!run||p->fall)w=0;
  if(!air&&!p->press&&!p->fall&&run){F st=ss(2,8,l)*(1-w);// on the pegs, elbows up; sat down and forward in a bend
    T_[HX]=lerp(.02,-.24,st)-.12*mx(0,up)*st-.10*mx(0,-up);T_[HY]=lerp(1.07,1.17,st)-.20*p->ch;T_[TB]=lerp(.42,.86,st)+.16*mx(0,up)+.12*p->ch;T_[HZ]=-r*.12;T_[TR]=r*.55;T_[HY]-=clamp((mSus[0]+mSus[1])*.5,-.05,.16)*.8;}
  if(air&&!gr&&!p->fall){T_[HX]=-.2+.10*clamp(p->flip,-.6,.6);T_[HY]=1.20;T_[TB]=.72;T_[HZ]=p->spin*.16;T_[TR]=-p->spin*.25;}
  T_[BR]=air&&!gr?p->spin*.62:0;
  FOR(e,2){F s=e?1:-1,q=r*s>0?w:0,to[]={.52*q,-.27*q,s*.36*q};FOR(i,3)mFt[e][i]=me?mFt[e][i]+(to[i]-mFt[e][i])*k:to[i];}}
static void mPart(F x,F y,F z,F a,F b,F c,F r,const F*col,int me){memcpy(M_,Bm,sizeof M_);shift(M_,x,y,z);turn(M_,2,r);FOR(i,3){M_[i]*=a;M_[4+i]*=b;M_[8+i]*=c;}boxM(M_,col,me);}
static void mGear(void){static const F TY_[]={.055,.05,.05,1},RM[]={.10,.10,.12,1},HB_[]={.62,.64,.68,1},AL[]={.66,.68,.72,1},EN[]={.26,.27,.30,1},GD[]={.80,.62,.22,1};F r=mSus[1],f=mSus[0];
  wheel(-.70,.34+r,0,.68,.13,TY_);wheel(-.70,.34+r,0,.46,.135,RM);
  FOR(e,2){F z=e?.10:-.10;bar(-.02,.47,z,-.70,.34+r,z,.055,AL,2);}
  mPart(.06,.50,0,.38,.34,.25,0,EN,1);mPart(.15,.72,0,.18,.26,.19,-.25,AL,1);mPart(.27,.88,0,.44,.27,.33,-.42,BD,1);mPart(-.30,.99,0,.92,.09,.19,.05,BK,1);
  mPart(-.42,.80,0,.42,.24,.25,.22,WH,0);mPart(-.86,1.03,0,.52,.035,.19,-.24,BD,0);mPart(.33,.52,0,.06,.52,.10,.32,AL,0);
  bar(.10,.36,.15,-.22,.66,.17,.05,GD,2);bar(-.22,.68,.17,-.74,.90,.17,.105,AL,2);mPart(-.05,.38,0,.07,.035,.52,0,HB_,0);
  // the front end turns with the bars
  M4 k;memcpy(k,Bm,sizeof k);shift(Bm,.44,0,0);turn(Bm,1,-mStr);shift(Bm,-.44,0,0);wheel(.75,.35+f,0,.70,.10,TY_);wheel(.75,.35+f,0,.52,.105,RM);FOR(e,2){F z=e?.095:-.095;bar(.45,1.06,z,.75,.35+f,z,.06,e?GD:GD,2);}
  mPart(.80,.80,0,.66,.035,.16,-.06,BD,0);mPart(.585,.99,0,.035,.25,.23,.38,WH,0);mPart(.604,1.0,0,.03,.13,.07,.38,BK,0);bar(.42,1.12,-.40,.42,1.12,.40,.036,BK,2);mPart(.43,1.15,0,.07,.07,.24,0,BD,0);memcpy(Bm,k,sizeof Bm);}
