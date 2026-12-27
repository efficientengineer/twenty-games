// ---- the coach: a hand shows what to do at the moment it is due, no words. One thing at a time; each picture goes for good once it has worked twice, or after ten showings in a run
// 0 steer, 1 hold Jump on the way to a ramp, 2 let go at its edge, 3 push the stick in the air, 4 let go of it, then land, 5 bring the needle back, 6 hold Trick in the air, 7 hold Trick as you land (only for good players), 8 on a skateboard: kick with taps up, until he has done it four times
static int kicks_;static struct{int N[7],S[9],cur,tk,shut;F st,pow,gt,up,rd,al,x,y,hx,hy,hs,hr;}CO={.cur=-1};static const int CWI[]={0,1,1,2,3,4,5,6,0};enum{A_SL,A_DN,A_UP,A_LT,A_RT};
EX(learnt)void learnt(int i,int v){CO.N[i]=v;}
static void won_(int i,int n){int v=(int)clamp(CO.N[i]+n,0,2);if(v!=CO.N[i]){CO.N[i]=v;ev(E_COACH,i,v,0,0);}}
static int has(const char*s,const char*w){for(;*s;s++){const char*a=s,*b=w;while(*b&&*a==*b)a++,b++;if(!*b)return 1;}return 0;}
static void coachEv(int k,F a,F b,F c,F d){if(k==E_KICK)kicks_++;else if(k==E_JUMP)CO.pow=a;else if(k==E_LAND){if(CO.pow>.3&&a>.75)won_(1,1);CO.pow=0;}else if(k==E_GRIND){if(a)CO.gt=t;else if(t-CO.gt>.9)won_(4,1);}else if(k==E_FALL){if(has(NM[(int)a],"Slip")||has(NM[(int)a],"Tip"))won_(4,-1);}
  else if(k==E_TRICK){const char*n=NM[(int)a];int dg=0;for(const char*p=n;*p;p++){dg=*p>='0'&&*p<='9'?dg+1:0;if(dg>2)break;}if(dg>2||has(n,"flip")){won_(2,1);won_(3,1);}else if(same(n,SP->press[0])||same(n,SP->press[1]))won_(6,1);else{int g=0;FOR(i,5)g|=same(n,GRAB[i])|same(n,GSPC[i]);if(g)won_(5,1);}}
  else if(k==E_START){memset(CO.S,0,sizeof CO.S);CO.up=-9;CO.cur=-1;}else if(k==E_END)CO.cur=-1;}
// seconds to the edge of the ramp ahead, 9 when there is none
static F seaRamp(void);static int seaHint(void),pump_;static F rampT(void){if(CR->sport==SURF)return seaRamp();F l=spd();if(l>.1)FOR(i,nRamp){Ramp*r=ramps+i;F d=wr(r->s-P.s);if(d>-1&&d<l*2.3&&fabs(P.x+tan(P.a)*d-r->x)<r->w+3)return d/l;}return 9;}
static int need(void){Player*p=&P;F a=fabs(p->spin)+fabs(p->flip);if(!run)return 0;if(p->fall||SC.left<4)return-1;if(p->g.r||p->press)return 5;if(CR->sport==SKATEB&&kicks_<4&&!p->air&&t<14)return 8;
  if(p->air>.05){if(a>1&&p->ttg<.6&&(fabs(p->sx)>.2||fabs(p->sy)>.3))return 4;if(CO.N[2]<2)return p->air>.3&&p->ttg>.3&&a<.7?3:-1;if(CO.N[5]<2)return(p->ttg>.6&&p->grab<0)||p->grab>=0?6:-1;return CB.live&&best>15e4&&p->ttg<.7?7:-1;}
  if(CB.live&&best>15e4)return 7;CO.rd=rampT();return CO.rd<.35?p->ch?2:-1:CO.rd<2.3?1:CR->sport==SURF?seaHint()?0:-1:t<9?0:-1;}
static int act(int i){return i==0?A_SL:i==1||i==7?A_DN:i==3?A_RT:i==5?P.bal>0?A_LT:A_RT:i==6?P.ttg>.45?A_DN:A_UP:A_UP;}
static void coach(F dT,F now){if((!run&&CO.cur<0)||(CO.tk=(CO.tk+1)%6)==0){if(run){if(fabs(P.sx)>.25&&CR->sport!=BLADES&&(CO.st+=.1)>.6)won_(0,2);if(touch&&runs<2){if(!jOn&&(CO.N[0]>1||t>2||CO.cur==1)){jOn=1;jP=.32;}if(!tOn&&((CO.N[2]>0&&t>9)||t>25)){tOn=1;tP=.32;}}}
    int i=need();if(i>=0&&i<8&&!(CO.N[CWI[i]]<2&&CO.S[i]<10)&&(i||CR->sport!=SURF||pump_>2))i=-1;if(i<0&&!P.fall&&t-CO.up<.7)i=CO.cur;if(nSQ&&i!=5)i=-1;if(i!=CO.cur){CO.cur=i;CO.up=t;if(i>=0){CO.S[i]++;CO.shut=i;}}}
  int i=CO.cur;CO.al=clamp(CO.al+(i>=0?dT:-dT)/.15,0,1);if(!run&&i==0)P.lean=sin(now*3.6)*.8;if(CO.al<=0)return;if(i<0)i=CO.shut;int a=act(i),kk=i==8,g=i==0||kk||(i>2&&i<6)?0:i<3?1:2;F x=vw/2,y=vh-(i==5&&vh<560?38:96),wob=sin(now*(CR->sport==BLADES?6.8:3.6));
  if(touch){if(g){x=LAY[g*3-3];y=LAY[g*3-2];}else if(ST_.on){x=ST_.x;y=ST_.y-(i==5?0:118);}else{x=vw*(vw>vh?.15:.25);y=vh-(vw>vh?118:170);}}
  oA=CO.al;F e=1-exp(-18*dT),tx=kk?0:a==A_SL?wob*36:a==A_LT?-36:a==A_RT?36:a==A_UP?20:0,ty=kk?-38*mx(0,sin(now*13)):a==A_UP?34:0,ts=a==A_DN?.93+.07*cos(now*9):a==A_UP?1.18:1,tr=a==A_UP?-.14:0;if(a==A_SL)e=1;CO.hx+=(tx-CO.hx)*e;CO.hy+=(ty-CO.hy)*e;CO.hs+=(ts-CO.hs)*(a==A_DN?1:e);CO.hr+=(tr-CO.hr)*e;
  if(touch){if(g){F s=1+mn(1.5,(i==1||i==2)&&CO.rd<9?CO.rd*1.1:0);sprC(S_CIRC,x,y,s,WH_);}else{sprC(S_RING,x,y,1,WH_);sprC(S_KNOB,x+CO.hx,kk?y+CO.hy:y,1,WH_);}
    if(a==A_SL||a==A_LT){at_T(x,y,1,PI);sprC(S_ARR,x+73,y,1,WH_);}if(a==A_SL||a==A_RT){at_T(x,y,1,0);sprC(S_ARR,x+73,y,1,WH_);}if(a==A_UP){at_T(x,y,1,-PI/2);sprC(S_ARR,x+83,y,1,WH_);}
    at_T(x,y,CO.hs?CO.hs:1,CO.hr);dX=CO.hx;dY=CO.hy;spr(S_HAND,x-20,y-14,80,104,WH_);noT();}
  else{static const char*KN[]={"A","D","SPACE","J","W"};int k0=kk?4:g==0?0:g==1?2:3,n=g==0&&!kk?2:1;FOR(j,n){int on=kk?sin(now*13)>0:a==A_DN?cos(now*9)>0:a==A_SL?(wob<0)==(j==0):a==A_LT?j==0:a==A_RT?j==1:0;F X=n==2?(j?x+36:x-36):x,Y=y+(on?6:0);int s=g==1?S_SPACE:S_KEY;if(!on)sprC(s,X,Y+6,1,CK_);sprC(s,X,Y,1,on?CY_:g==0?CW_:g==1?CO_:CY_);txt(KN[k0+j],X-2,Y,32,1,g==1&&!on?CW_:CK_,0);}}noT();}
// ---- the numbers of a run
static void hudDraw(F dT){nH=0;noT();if(mode==1){F x=big?20:8+sL,y=big?18:8+sT,k=big?1.35:1;char b[64];
    // the red flash of a fall
    if(P.red>0&&run)rect(0,0,vw,vh,0,0x102aff|(u32)(clamp(P.red,0,1)*255)<<24);
    // score, letters, special
    if(HD.wait>0)HD.wait-=dT;else if(HD.shown<SC.score){HD.shown=mn(SC.score,HD.shown+mx(7,(SC.score-HD.shown)*.12));if(SC.score-HD.shown<8)HD.shown=SC.score;}
    spr(S_PLATE,x,y,130*k,40*k,WH_);comma(b,rnd0(HD.shown));txt(b,x+11*k,y+20*k,26*k,0,CW_,0);HD.hot=clamp(HD.hot+(SC.on?dT:-dT)/.25,0,1);
    if(!first_){F Y=y+68*k;if(HD.hot>0){HD.flame+=dT;FOR(e,2){f32*s=AS[S_FLAME1+e];F u=(s[2]-s[0])/3,f=e?1-md(HD.flame/.37,1):md(HD.flame/.5,1),X=x+3*k;oA=HD.hot;quad(X,Y-18*k,X+128*k,Y+12*k,0,s[0]+u*f,s[1],s[0]+u*(f+2),s[3],WH_);}oA=1;}
      FOR(i,3){F X=x+(3+31*i+13.5)*k,Yl=y+59.5*k,q=HD.lt[i]=mx(0,HD.lt[i]-dT);int on=LT3[i].got;at_T(X,Yl,1+q/.45*.5,i==1?.052:-.07);rect(X-13.5*k,Yl-14.5*k,27*k,29*k,0,on?CY_:SC.on?0xe0171313:0xa6171313);char l[2]={"SKA"[i],0};txt(l,X-k,Yl,20*k,1,on?CK_:0x8cf0faff,0);}noT();
      Y=y+81*k;F X=x+3*k;rect(X-1.9*k,Y,128*k,15*k,3.7*k,SC.on?CO_:CK_);rect(X+1.8*k,Y+3*k,122*k*SC.special,9*k,2.2*k,CY_);if(SC.on)txt("Special",X+8*k,Y+7.5*k,11*k,0,CK_,0);}
    // the clock
    {F z=big?1.4:1,Y=big?18:8+sT;int c=rLen?(int)(rDone?SC.rt:t):(int)mx(0,ceil(SC.left)),end=c<=10&&run&&!rLen;HD.ck=mx(0,HD.ck-dT);if(end)at_T(vw/2,Y,1.3+.7*(HD.ck/.42)*(HD.ck/.42),-.087*HD.ck/.42);spr(S_CLOCK,vw/2-44*z,Y,88*z,46*z,end?CO_:CW_);char*e=num(b,c/60);*e++=':';*e++='0'+c%60/10;*e++='0'+c%60%10;*e=0;txt(b,vw/2-z,Y+23*z,32*z,1,end?CW_:CK_,0);noT();
      // the combo: one small line under the clock
      F nar=vw<=500?1:0,cx=nar?(138+vw-6)/2:vw/2,cy=(big?end?108:90:flat&&end?76+sT:57+sT)+14,A;HD.pop=mx(0,HD.pop-dT);
      if(CB.live&&HD.fT<=0){comma(b,rnd0(CB.base));char m[12];num(m,CB.mult);const char*nme=NM[CB.names[CB.nn-1]];F g=nar?6:9,z2=nar?12:14,w1=txw(b,21),wx=txw("\x01",15),w2=txw(m,25),w3=txw(nme,z2),X=cx-(w1+wx+w2+w3+8+g)/2;
        txt(b,X,cy,21,0,CW_,CK_);X+=w1+4;txt("\x01",X,cy,15,0,CW_,CK_);X+=wx+4;at_T(X+w2/2,cy,1+HD.pop/.2*.25,0);txt(m,X,cy-1,25,0,CY_,CK_);noT();X+=w2+g;txt(nme,X,cy+1.5,z2,0,CW_,CK_);
        if(!P.air&&!P.g.r&&!P.press&&CB.hold>0){rect(cx-35,cy+20,70,4,0,CK_);rect(cx-35,cy+20,70*clamp(CB.hold/HOLD,0,1),4,0,CW_);}}
      if(HD.fT>0){HD.fT-=dT;oA=clamp(HD.fT/.36,0,1);txt(HD.f,cx,cy,23,1,HD.fNo?CO_:CY_,CK_);oA=1;}
      if(HD.cn>0){HD.cn-=dT;F q=1-HD.cn/.39;b[0]='0'+HD.n;b[1]=0;oA=q<.4?1:1-(q-.4)/.6;txt(HD.n?b:"Go",vw/2,cy+vh*.24,23*(q<.4?3.4-2*q:2.6),1,CY_,CK_);oA=1;}
      if(HD.cT>0){HD.cT-=dT;oA=clamp(HD.cT/.26,0,1);txt(HD.why,cx,cy+25,15,1,CW_,CK_);oA=1;}}
    // the race: place, how far to go, and who is that ahead
    if(rLen){static const char*TH[]={"st","nd","rd","th","th","th"};int pl=(int)SC.place;F X=x+3*k,Y=(big?142:104)+sT+25*k,z=36*k;FOR(i,NRV){int hid=0;FOR(j,NRV)hid|=j!=i&&rTag[j][2]>4&&rTag[j][2]<rTag[i][2]&&fabs(rTag[j][0]-rTag[i][0])<62&&fabs(rTag[j][1]-rTag[i][1])<13;if(!hid&&rTag[i][2]>4&&rTag[i][2]<75&&run){oA=clamp((75-rTag[i][2])/25,0,1)*.95;txt(rName[i],rTag[i][0],rTag[i][1],big?15:12,1,CW_,CK_);}}oA=1;
      num(b,pl);at_T(X+12*k,Y,1+rPop/.3*.35,0);F w=txt(b,X,Y,z,0,pl<4?CY_:CW_,CK_);txt(TH[pl-1],X+w+2,Y-7*k,16*k,0,pl<4?CY_:CW_,CK_);noT();txt("/6",X+w+22*k,Y+5*k,17*k,0,CW_,CK_);char*e=num(b,(int)SC.togo);cat(e," m to go");if(!rDone)txt(b,X,Y+31*k,14*k,0,CW_,CK_);if(rDone)txt("Finish",vw/2,vh*.3,big?64:44,1,CY_,CK_);}
    if(gate_&&!run){at_T(vw/2,vh*.82,1+.04*sin(DR.T*5),-.05);txt(touch?"Tap to ride":"Press a key to ride",vw/2,vh*.82,big?60:38,1,CY_,CK_);noT();}
    // goals: the list as the run starts, then one slip at a time
    F gx=big?24:8+sL,gy=big?160:104+sT;if(ghT>0){if(!GL_[0][0])ghT=0;ghT-=dT*(tall&&CB.live?6:1);F q=clamp(mn((4.3-ghT)/.2,ghT/.3),0,1),w=0;oA=q;dX=-40*(1-q);FOR(i,3)w=mx(w,txw(GL_[i],15));rect(gx,gy,w+40,82,0,CW_);FOR(i,3){F Y=gy+19+i*22;spr(S_BOXO,gx+12,Y-8,15,15,gDone[i]?CY_:WH_);if(gDone[i])spr(S_TICK,gx+13,Y-14,18,20,WH_);txt(GL_[i],gx+39-7,Y,15,0,CK_,0);}noT();}
    if(nSQ&&(ghT<=0||tall)){F ms=SQ[0].ms/1000*(nSQ>1?.6:1);sqT+=dT;if(sqT>=ms){sqT=0;nSQ--;memmove(SQ,SQ+1,nSQ*sizeof*SQ);}else{oA=clamp(mn(sqT/.12,(ms-sqT)/.15),0,1);F Y=116+sT+(big?34:0),X=big?20:8+sL,z=big?15:12;
        // long goals go over two lines
        char l1[64];const char*s=SQ[0].a;int cut=0;if(txw(s,z)>(big?210:152)){F h=0;int i=0;while(s[i]){h+=AG[gi(s[i])][1]*z/64;if(h>(big?210:152))break;if(s[i]==' ')cut=i;i++;}}
        cpy(l1,s,64);if(cut)l1[cut]=0;F w=mx(txw(l1,z),mx(cut?txw(s+cut+1,z):0,txw(SQ[0].b,z*.83)));rect(X,Y,w+18,z*(cut?3.7:2.5),0,0xcc171313);txt(SQ[0].b,X+8,Y+z*.72,z*.83,0,CY_,0);txt(l1,X+8,Y+z*1.75,z,0,CW_,0);if(cut)txt(s+cut+1,X+8,Y+z*2.95,z,0,CW_,0);noT();}}
    // thumbs
    if(run||1){if(ST_.on){sprC(S_RING,ST_.x,ST_.y,1,WH_);sprC(S_KNOB,ST_.x+ST_.dx*30,ST_.y-ST_.dy*30,1,WH_);}
      FOR(i,2){int on=i?tOn:jOn;F*q=i?&tP:&jP;*q=mx(0,*q-dT);if(!on||!touch||!run)continue;F X=LAY[i*3],Y=LAY[i*3+1],D=LAY[i*3+2],e=1-*q/.32,hit=i?in.t:in.j,s=(e<.7?e/.7*1.15:1.15-.15*(e-.7)/.3)*(hit?.93:1);oA=hit?1:.86;at_T(X,Y,s,0);sprC(i?S_TRICK:S_JUMP,X,Y,D/(i?86:108),WH_);if(!i&&P.ch>0)sprC(S_DISC,X,Y,(D-8)/100*P.ch,CK_);txt(i?"Trick":"Jump",X-1,Y,i?D*.256:D*.25,1,i?CK_:CW_,0);noT();}}
    if(run){F s=LAY[8];spr(S_PAUSE,LAY[6],LAY[7],s,s,WH_);}spr(muted?S_MUTE:S_SND,LAY[9],LAY[10],LAY[11],LAY[11],WH_);
    coach(dT,DR.T);}
  if(!nH)return;gprog(G_HUD);u3(U_SZ,2/vw,-2/vh,0);cap(BLEND,1);gsub(B_HUD,0,HQ,nH*80);vao(V_HUD);de(nH*6,0);cap(BLEND,0);}
