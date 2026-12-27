// ---- score, combo, tricks. ride.h moves the rider, this file says what it was worth
static const F STALE[]={1,.75,.5,.25,.1},SPIN[]={0,100,250,450,750,1100,1500,2000},FLIP[]={0,350,900,1800,3000},RPTS[]={100,150,150,150,220};
static const char*GRAB[]={"Indy","Melon","Nose grab","Tail grab","Method"},*GSPC[]={"Skank air","Rude boy","Brass knuckle","Dub drop","Two tone"},*RNAME[]={"50-50","Boardslide","Nose slide","Tail slide","Blunt"};
static void hurt(const char*why);
static void comboClear(void){memset(&CB,0,(char*)CB.names-(char*)&CB);}
static void fuel(F x){SC.special=clamp(SC.special+x*(SC.on?.35:1),0,1);if(SC.special>=1&&!SC.on){SC.on=1;F l=spd();if(!l)l=1;F k=1+6/l;push(k);ev(E_SPECIAL,1,0,0,0);}}
static int isHoop(int n){const char*s=NM[n];return s[0]=='H'&&s[1]=='o'&&s[2]=='o';}
// repeats of a trick in one run are worth less; the multiplier always grows. Gives back 1 when it counted, the factor is in lastF
static int addTrick(int n,F pts,int mult,int sp,int fresh){lastF=0;if(P.fall)return 0;int k=(int)ST[n];F f=fresh?1:STALE[k<4?k:4];ST[n]=k+1;pts=rnd0(pts*f);if(!CB.live)CB.d0=P.d;CB.live=1;CB.base+=pts;int c=0;FOR(i,CB.nn)c+=CB.names[i]==n;CB.mult+=!fresh&&CB.mult&&c>2?0:mult;
  if(CB.nn&&isHoop(n)&&isHoop(CB.names[CB.nn-1]))CB.names[CB.nn-1]=n;else if(CB.nn<MAXN)CB.names[CB.nn++]=n;CB.hold=mx(CB.hold,HOLD);SC.count++;fuel(.035+pts/7000);ev(E_TRICK,n,pts,CB.mult,sp);lastF=f;return 1;}
static F trick(const char*s,F pts,int mult,int sp){addTrick(nm(s),pts,mult,sp,0);return lastF;}
static F trickSw(const char*s,F pts,int mult){char b[28];cat(cat(b,P.sw?"Switch ":""),s);return trick(b,pts,mult,0);}
static void grow(F x){CB.base+=x;fuel(x/9000);}
static void bankCombo(void){if(!CB.live)return;F base=rnd0(CB.base),pts=base*CB.mult;int n=CB.nn,m=CB.mult;SC.score+=pts;if(pts>SC.top){SC.top=pts;lineKeep(CB.d0,P.d);memcpy(bestN,CB.names,n*2);SC.nbest=n;}SC.tc=mx(SC.tc,n);memcpy(lastN,CB.names,n*2);SC.nlast=n;int first=!SC.b1st;SC.b1st=1;comboClear();if(rLen)bst=mn(5,bst+clamp(pts/1000,.7,4));ev(E_BANK,pts,m,n,first);}
static void bustCombo(void){SC.special=0;if(SC.on){SC.on=0;ev(E_SPECIAL,0,0,0,0);}if(!CB.live)return;F pts=rnd0(CB.base)*CB.mult;SC.drop=mx(SC.drop,pts);comboClear();ev(E_BUST,pts,0,0,0);}
static void trickReset(void){comboClear();memset(ST,0,sizeof ST);memset(GS,0,sizeof GS);SC.score=SC.special=SC.on=SC.letters=SC.top=SC.count=SC.gd=SC.own=SC.od=SC.cl=SC.far=SC.f0=SC.hoops=SC.thread=SC.tc=SC.drop=SC.nbest=SC.nlast=0;SC.left=RUN;SC.sec=0;FOR(i,3)LT3[i].got=0;P.grab=-1;}
// ---- balance: a pole that wants to tip over, faster with a bigger k
static int tip(F dt,F x,F k){F w=.5*sin(t*1.9+P.ph)+.4*sin(t*3.7+P.ph*2);k*=1-.5*mx(0,1-SC.rr/16);P.balV+=(P.bal*k+x*(3.4+k*.7)+w*(.5+k*.12))*dt;P.balV*=1-1.6*dt;P.bal+=P.balV*dt;return fabs(P.bal)>=1;}
static void nudge(F v){SC.rr++;P.ph=rnd()*6;F s=rnd()<.5?-1:1;P.bal=clamp(v,-.3,.3)+s*(.06+rnd()*.08);P.balV=0;}
static void pressOn(F y){P.press=y>.4?-1:1;P.pT=0;P.pF=0;nudge(P.lean*.15);CB.hold-=.1;CB.pT+=.6;ev(E_PRESS,1,0,0,0);}
static void pressOff(void){if(!P.press)return;if(P.pF){if(!P.kept)CB.hold=HOLD;P.kept=1;}P.press=0;P.bal=0;ev(E_PRESS,0,0,0,0);}
static void grabOff(void){P.grab=-1;P.grabT=0;P.grabF=0;P.spc=0;}
static int pick(F x,F y){return fabs(x)<.35&&fabs(y)<.35?4:fabs(x)>fabs(y)?(x>0?0:1):y>0?2:3;}
// what the air was worth so far: called on landing and when a rail catches the rider
static void airTricks(void){int S=(int)floor((fabs(P.spin)+.6)/PI),f=(int)floor((fabs(P.flip)+.75)/TAU),on=SC.on;F a=P.air,z=P.fl?.5:1;char b[28];if(P.grab>=0||P.spc)grabOff();
  if(f){cat(cat(b,f>2?"Triple ":f>1?"Double ":""),on?(P.flip>0?"Misty flip":"Rodeo flip"):P.flip>0?"Front flip":"Backflip");trick(b,FLIP[f<4?f:4]*(on?2:1)*z,f,on);}
  if(S){num(cat(cat(b,P.sw?"Switch ":""),P.spin>0?"Frontside ":"Backside "),S*180);trick(b,SPIN[S<7?S:7]*(on&&S>2?1.5:1)*z,1,on&&S>2);}
  if(a>1.7&&(S||f||CB.live))trick("Big air",rnd0(a*100),1,0);if(!SC.b1st&&!CB.live&&a>.4&&P.d>90)trick("First air",500,1,0);P.spin-=PI*__builtin_trunc(P.spin/PI);if(S%2)P.sw^=1;}
// 0 crash, 1 sketchy, 2 fine, 3 clean
static int trickLand(F v){F S=P.spin/PI,f=P.flip/TAU,a=fabs(S-rnd0(S))*PI,b=fabs(f-rnd0(f))*TAU,g=P.grab>=0?P.grabT:0;if(((a>1.12||b>1)&&P.air>.7)||b>1.6||g>.4)return 0;int s0=P.sw;F b0=P.airB;airTricks();
  if(a>.6||b>.55||g>.12){if(CB.live)CB.base*=.5;return 1;}
  if(v<clamp(6+5*P.air,10,16)&&a<.25&&b<.3){if(CB.base>b0+90){SC.cl++;grow((CB.base-b0)*.25);if(P.sw&&!s0)trick("Switch landing",60,1,0);return 3;}
    // a plain jump, with no combo on: a few points for its time in the air
    if(!CB.live&&P.air>(P.fl?.7:.5)){char s[28];int d=(int)rnd0(P.air*10);char*e=num(cat(s,"Air "),d/10);*e++='.';e=num(e,d%10);cat(e," s");trick(s,P.air*(P.fl?15:30),1,0);}}return 2;}
static int grindOn(Hit q,F x,F y){F rel=fabs(md(P.a+P.spin-atan2(q.dx,q.ds)+PI/2,PI)-PI/2);if(P.air>.12){if(fabs(P.flip/TAU-rnd0(P.flip/TAU))*TAU>1.3)return 0;airTricks();}pressOff();
  int st=y<-.4?(rel>.4||fabs(x)>.5?4:3):y>.4?2:rel>.4||fabs(x)>.6?1:0;Rail*from=P.rail0;P.g.r=q.r;P.g.u=(q.i+q.f)/q.r->n*q.r->len;P.g.style=st;P.g.t=P.g.f=0;P.g.n=P.g.hv=0;if(from&&from!=q.r)trick("Transfer",200,1,0);P.spin=P.flip=P.sv=P.fv=0;nudge((P.v[0]*q.ds-P.v[2]*q.dx)*.03);P.balV=0;P.g.f=trickSw(RNAME[st],RPTS[st],1);if(q.r->kind==ICE){SC.own++;trick("Own line",250,1,0);}ev(E_GRIND,1,q.r->kind,0,0);return 1;}
static void grindOff(void){if(!P.g.r)return;P.rail0=P.g.r;P.railT=.5;P.g.r=0;P.bal=0;ev(E_GRIND,0,P.rail0->kind,0,0);}
static void trickStep(F dt,F x,F y,int tk){int hit=tk&&!P.tp;P.tp=tk;P.tb=hit?.35:P.tb-dt;P.railT-=dt;
  if(SC.left>0){SC.left-=dt;F c=ceil(SC.left);if(c!=SC.sec){SC.sec=c;if(c<=10&&c>=0)ev(E_CLOCK,c,0,0,0);}}
  if(SC.on){SC.special-=dt/15;if(SC.special<=0){SC.special=0;SC.on=0;ev(E_SPECIAL,0,0,0,0);}}else if(!CB.live)SC.special=mx(0,SC.special-dt*.012);
  if(P.fall){SC.f0=P.d;return;}SC.far=mx(SC.far,P.d-SC.f0);
  if(P.g.r){P.g.t+=dt;CB.gT+=dt;grow(dt*(130+60*P.g.t)*P.g.f);F m=(P.g.hv?P.g.v:0)*dt;CB.gD+=m;SC.gd=mx(SC.gd,CB.gD);if(P.g.r->kind==ICE){CB.oD+=m;SC.od=mx(SC.od,CB.oD);}
    // a tap on the rail changes the slide; every change shakes the balance
    if(hit&&P.g.t>.25&&P.g.n<4){int s=y<-.4?(fabs(x)>.5?4:3):y>.4?2:fabs(x)>.5?1:0;if(s==P.g.style)s=s?0:1;P.g.style=s;P.g.n++;P.balV+=(P.bal>0?1:-1)*(.7+.3*P.g.n);P.g.f=trickSw(RNAME[s],RPTS[s],1);}
    if(tip(dt,x*mn(1,.3+P.g.t*1.4),(P.g.t<.3?.6:1.6)+1.3*P.g.t+.12*CB.gT)){hurt("Slipped off");return;}}
  else if(P.air>.06){
    if(P.grab>=0){if(!tk)grabOff();else{P.grabT+=dt;if(!P.grabF&&P.grabT<.14)P.grab=pick(x,y);if(!P.grabF&&P.grabT>.16){int s=SC.on;P.spc=s;P.grabF=trick(s?GSPC[P.grab]:GRAB[P.grab],s?600:120,1,s);}else if(P.grabF)grow(dt*(P.grabT<1?300:100)*P.grabF*(SC.on?2:1));}}
    // pressed just above the snow it is meant for the landing, not for a grab
    else if((hit&&P.air>.1&&P.ttg>.3)||(tk&&P.held&&P.ttg>.7)){P.grab=pick(x,y);P.grabT=0;P.tb=P.held=0;}}
  else if(P.gap<.3&&!P.air){P.rail0=0;
    if(P.press){P.pT+=dt;CB.pT+=dt;if(!P.pF){if(P.pT>.22){P.pF=trickSw(P.press>0?"Tail press":"Nose press",50,P.kept?0:1);if(!P.pF)P.pF=.1;}}else grow(dt*(60+35*P.pT)*P.pF);
      if(!tk)pressOff();else if(tip(dt,x,2.2+1.2*P.pT+.3*CB.pT)){hurt("Tipped over");return;}}
    else if(tk&&(hit||P.tb>0||P.held)){pressOn(y);P.held=0;}
    if(!P.press&&CB.live&&(CB.hold-=dt)<=0)bankCombo();}
  if(!tk)P.held=0;
  // named gaps: from one circle to the other without touching snow between
  int snow=!P.g.r&&P.gap<.1;FOR(i,NEL(GAPS)){Gap*g=GAPS+i;F a=P.x-g->x0,b=wr(P.s-g->s0);if(a*a+b*b<g->r0*g->r0)GS[i]=1;else if(GS[i]){a=P.x-g->x1;b=wr(P.s-g->s1);if(a*a+b*b<g->r1*g->r1){GS[i]=0;trick(g->name,g->pts,1,0);ev(E_GAP,nm(g->name),g->pts,0,0);}else if(snow)GS[i]=0;}}
  FOR(i,3)if(!LT3[i].got&&fabs(LT3[i].x-P.x)<3.6&&fabs(wr(LT3[i].s-P.s))<3.6&&fabs(bil(B,LT3[i].x,LT3[i].s)+LT3[i].h-P.y-SL*P.s)<3.4){LT3[i].got=1;SC.letters++;ev(E_LETTER,i,SC.letters,0,0);fuel(.25);}}
