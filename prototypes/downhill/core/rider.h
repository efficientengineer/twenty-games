// ---- the rider: 24 pieces hung on a skeleton that is worked out every frame. A pose is a row of numbers; each frame they move a bit towards the pose the moment asks for, so nothing ever snaps.
// Body space: board along z with the nose at -z, chest towards +x, y up, metres
enum{HX,HY,HZ,TB,TR,TY,AX,AY,AZ,BXX,BY,BZ,LIFT,BP,BW,BR,RW,GW,LEAN,NOD,FZ,NP};
typedef F M4[16];typedef F V3[3];
static F S_[NP],T_[NP];static M4 Rr_,M_,Bm;static F sq,sv_,fist,rlt,fm=1,fseed,look=1.5,rls,rsp,rlf,rfp;static int grabI=-1,first=1;
static F OR[4]={1,.27,.06,1},DN[4]={.17,.19,.27,1},BD[4]={1,.80,.08,2.13};static const F BK[]={.075,.075,.10,1},WH[]={1,.97,.92,1},YE[]={1,.80,.08,1},SK[]={.93,.66,.48,1},CK[]={1,1,1,1.105},CS[]={1,1,1,1.075};
static const f32 LK[8][3][3]={{{1,.27,.06},{.17,.19,.27},{1,.80,.08}},{{.10,.72,.52},{.16,.17,.24},{1,.45,.10}},{{.42,.13,.62},{.80,.78,.74},{.95,.78,.10}},{{.09,.09,.11},{.09,.09,.11},{1,.97,.92}},{{.95,.33,.52},{.20,.22,.40},{.25,.80,.90}},{{.55,.80,.10},{.14,.15,.18},{.95,.25,.50}},{{.93,.95,.98},{.30,.42,.62},{.95,.20,.10}},{{.98,.68,.10},{.30,.10,.08},{.98,.80,.30}}};
EX(wear)void wear(int i){FOR(k,3){OR[k]=LK[i][0][k];DN[k]=LK[i][1][k];BD[k]=LK[i][2][k];}}
// the pieces of a frame, by mesh: 0 box, 1 rounded box, 2 limb, 3 snowboard, 4 round slab. A piece is a matrix and a colour
static f32 PC[5][110][20],PCa[400*20];static int nPC[5];
static void boxM(const F*m,const F*c,int q){if(nPC[q]>=110)return;f32*o=PC[q][nPC[q]++];FOR(i,4)FOR(j,4)o[i*4+j]=Rr_[j]*m[i*4]+Rr_[4+j]*m[i*4+1]+Rr_[8+j]*m[i*4+2]+Rr_[12+j]*m[i*4+3];FOR(i,4)o[16+i]=c[i];}
static void ap(const F*m,F x,F y,F z,F*o){FOR(i,3)o[i]=m[i]*x+m[4+i]*y+m[8+i]*z+m[12+i];}
static void ident(F*m,F x,F y,F z){FOR(i,16)m[i]=i%5==0;m[12]=x;m[13]=y;m[14]=z;}
static void turn(F*m,int ax,F a){F c=cos(a),s=sin(a);int i=(ax+1)%3*4,j=(ax+2)%3*4;FOR(q,3){F u=m[i+q],w=m[j+q];m[i+q]=u*c+w*s;m[j+q]=w*c-u*s;}}
static void shift(F*m,F x,F y,F z){FOR(q,3)m[12+q]+=m[q]*x+m[4+q]*y+m[8+q]*z;}
// a piece with its y axis from b up to a, x axis as near as can be to h
static void bone(const F*a,const F*b,F w,F e,F ex,const F*c,int mesh,F hx,F hy,F hz){F d[3],X[3],Z[3],l=0;FOR(i,3){d[i]=a[i]-b[i];l+=d[i]*d[i];}l=sqrt(l);if(!l)l=1e-3;FOR(i,3)d[i]/=l;F q=hx*d[0]+hy*d[1]+hz*d[2];X[0]=hx-q*d[0];X[1]=hy-q*d[1];X[2]=hz-q*d[2];norm(X);Z[0]=X[1]*d[2]-X[2]*d[1];Z[1]=X[2]*d[0]-X[0]*d[2];Z[2]=X[0]*d[1]-X[1]*d[0];
  FOR(i,3){M_[i]=X[i]*w;M_[4+i]=d[i]*(l+ex);M_[8+i]=Z[i]*e;M_[12+i]=(a[i]+b[i])/2;}M_[3]=M_[7]=M_[11]=0;M_[15]=1;boxM(M_,c,mesh);}
// elbow or knee k between a and b; b is pulled in when it is out of reach
static V3 kn;static void joint(const F*a,F*b,F l1,F l2,F px,F py,F pz){F d[3],l=0;FOR(i,3){d[i]=b[i]-a[i];l+=d[i]*d[i];}l=sqrt(l);if(!l)l=1e-3;F m=mn(l,(l1+l2)*.995);FOR(i,3){d[i]/=l;b[i]=a[i]+d[i]*m;}F c=(l1*l1+m*m-l2*l2)/(2*m),h=sqrt(mx(0,l1*l1-c*c)),q=px*d[0]+py*d[1]+pz*d[2];px-=q*d[0];py-=q*d[1];pz-=q*d[2];F z=hyp3(px,py,pz),r=h/(z?z:1);kn[0]=a[0]+d[0]*c+px*r;kn[1]=a[1]+d[1]*c+py*r;kn[2]=a[2]+d[2]*c+pz*r;}
// hip, bend, lean to the nose, open shoulders, front hand, back hand, board lift, nose up, board yaw, board roll
static void pose(F w,const F*a){FOR(i,16)T_[i]+=(a[i]-T_[i])*w;}
static const F P0[]={-.05,.75,.03,.36,.05,.45,.42,.98,-.52,-.34,1.02,.46,0,0,0,0},TUCK[]={-.10,.60,.02,.80,.12,.50,.50,.66,-.40,-.24,.80,.44,0,0,0,0},CH[]={-.17,.47,.05,.88,.02,.30,.42,.42,-.36,-.22,.62,.62,0,0,0,0},AIR[]={-.05,.76,.02,.42,.02,.35,.50,1.28,-.58,-.46,1.36,.52,.16,.06,0,0},
 SPL[]={-.02,.74,0,.30,.02,.75,-.30,1.05,-.36,.42,1.02,.24,.20,.04,-.12,0},SPR[]={-.02,.74,0,.30,.02,-.45,.46,1.04,-.22,-.24,1.06,.44,.20,.04,.12,0},FLIP_[]={-.14,.70,0,1.12,0,.12,.36,.52,-.30,.36,.52,.30,.34,0,0,0},PRESS[]={-.06,.70,0,.30,0,.45,.54,1.16,-.56,-.50,1.22,.52,0,0,0,0},
 GRIND[]={-.09,.64,0,.42,0,.40,.56,1.06,-.56,-.52,1.18,.52,0,0,0,0},WIN[]={-.02,.82,.02,.10,.02,.55,-.02,2.02,-.26,.10,.95,.50,0,0,0,0},IDLE[]={-.02,.83,.03,.12,.02,.5,.20,.86,-.40,.14,.88,.40,0,0,0,0};
// Indy, melon, nose, tail, method: pose, then where the hand goes on the board (x across, z along), f: front hand does it, the free hand is flung out
static const struct{F p[16],x,z;int f;}GR[]={{{-.10,.72,.02,1.02,.10,.10,-.42,1.42,-.62,0,0,0,.40,.10,.10,-.25},.15,.10,0},{{-.02,.70,0,.92,.06,-.20,0,0,0,.10,1.52,.66,.42,.16,-.18,.42},-.15,-.08,1},{{-.06,.74,-.12,.95,.40,.10,0,0,0,-.25,1.50,.78,.40,-.42,.10,0},.03,-.76,1},{{-.06,.74,.12,.95,-.40,.10,-.25,1.50,-.78,0,0,0,.40,.42,-.10,0},.03,.76,0},{{.14,.82,0,-.12,.05,-.35,0,0,0,.30,1.62,.62,.40,.10,.35,.95},-.15,-.12,1}};
// the bike and the skates face ahead: poses of their own. Hips and hands as above, then where the feet go when a trick takes them off the pegs
static const F BK0[]={-.24,1.06,0,.72,0,0,.42,1.12,-.34,.42,1.12,.34,0,0,0,0},BKT[]={-.34,1.02,0,.98,0,0,.42,1.12,-.34,.42,1.12,.34,0,0,0,0},BKA[]={-.14,1.20,0,.55,0,0,.42,1.12,-.34,.42,1.12,.34,0,.10,0,0},
 SK0[]={-.08,.74,0,.62,0,0,.30,.72,-.42,.05,.72,.42,0,0,0,0},SKT[]={-.16,.60,0,1.12,0,0,.42,.52,-.24,-.42,.98,.30,0,0,0,0},SKC[]={-.18,.48,0,.95,0,0,.40,.36,-.36,.40,.36,.36,0,0,0,0},SKA_[]={-.04,.74,0,.35,0,0,.12,1.25,-.62,.12,1.25,.62,.22,0,0,0};
static const struct{F p[16];F f[2][3];}BT[]={{{-.22,1.18,.10,.40,0,0,.42,1.12,-.34,.42,1.12,.34,0,.05,0,-.35},{{.25,1.22,.62},{-.05,.42,.2}}},{{-.30,1.25,-.12,.60,0,0,.42,1.12,-.34,.42,1.12,.34,0,.05,0,.35},{{-.05,.42,-.2},{-1.0,1.25,-.62}}},{{-.62,1.72,0,1.42,0,0,.42,1.14,-.34,.42,1.14,.34,0,.10,0,0},{{-1.42,1.80,-.16},{-1.42,1.80,.16}}},
 {{.10,1.72,0,-.12,0,0,.05,2.75,-.42,.05,2.75,.42,0,.35,0,0},{{.40,1.05,-.26},{.40,1.05,.26}}},{{-.34,1.20,0,.12,0,0,.42,1.14,-.40,.42,1.14,.40,0,.12,0,0},{{.42,1.42,-.05},{.42,1.42,.05}}}};
static F bRoll,bYaw;
// ice skates: each foot goes its own way: ahead, up, out, toes out. Set by the pose hook
static F FT_[2][4];
static void bx(F x,F y,F z,F a,F b,F c,const F*col,int me){memcpy(M_,Bm,sizeof M_);shift(M_,x,y,z);FOR(i,3){M_[i]*=a;M_[4+i]*=b;M_[8+i]*=c;}boxM(M_,col,me);}
static void bar(F x,F y,F z,F a,F b,F c,F w,const F*col,int me){F p[3],q[3];ap(Bm,a,b,c,p);ap(Bm,x,y,z,q);bone(p,q,w,w,0,col,me,Bm[8],Bm[9],Bm[10]);}
static void wheel(F x,F y,F z,F d,F w,const F*c){memcpy(M_,Bm,sizeof M_);shift(M_,x,y,z);turn(M_,0,PI/2);FOR(i,3){M_[i]*=d;M_[4+i]*=w;M_[8+i]*=d;}boxM(M_,c,4);}
// what he rides, in place of the snowboard
static void gear(int sp){static const F TY_[]={.05,.05,.06,1},GY[]={.42,.44,.50,1},ST[]={.82,.86,.92,1};
  if(sp==MOTO){FOR(i,2){F x=i?.72:-.66;wheel(x,.34,0,.68,.13,TY_);wheel(x,.34,0,.36,.15,GY);}bx(.10,.86,0,.52,.26,.24,BD,1);bx(.34,.72,0,.34,.34,.34,BD,1);bx(-.36,.93,0,.78,.10,.21,BK,1);bx(.04,.50,0,.40,.38,.26,GY,1);bx(.70,.78,0,.56,.04,.17,BD,0);bx(-.86,.95,0,.36,.05,.17,BD,0);bx(.53,1.02,0,.05,.24,.24,WH,0);
    FOR(e,2){F z=e?.09:-.09;bar(.46,1.02,z,.72,.34,z,.055,ST,2);bar(-.05,.44,z,-.66,.34,z,.06,GY,2);}bar(.42,1.12,-.38,.42,1.12,.38,.035,BK,2);bar(.10,.36,.16,-.62,.62,.16,.08,ST,2);bx(-.05,.38,0,.07,.04,.52,GY,0);return;}
  if(sp==SURF){memcpy(M_,Bm,sizeof M_);FOR(i,3){M_[i]*=1.75;M_[4+i]*=1.5;M_[8+i]*=1.22;}F c[]={1,.97,.92,2.13};boxM(M_,c,3);bx(0,.034,-.1,.05,.012,1.6,BD,0);FOR(e,3)bx((e-1)*.13,-.10,.72+(e==1)*.10,.02,.16,.14,BD,0);return;}
  if(sp==SKATEB){memcpy(M_,Bm,sizeof M_);turn(M_,1,bYaw);turn(M_,2,bRoll);M4 k;memcpy(k,Bm,sizeof k);memcpy(Bm,M_,sizeof Bm);shift(M_,0,.05,0);FOR(i,3){M_[i]*=.78;M_[4+i]*=.9;M_[8+i]*=.60;}boxM(M_,BD,3);bx(0,.075,0,.20,.006,.80,BK,0);FOR(e,2){F z=e?.27:-.27;bx(0,.01,z,.20,.03,.05,ST,0);FOR(q,2){memcpy(M_,Bm,sizeof M_);shift(M_,q?.10:-.10,-.01,z);turn(M_,2,PI/2);FOR(i,3){M_[i]*=.075;M_[4+i]*=.05;M_[8+i]*=.075;}boxM(M_,WH,4);}}memcpy(Bm,k,sizeof Bm);return;}
  if(sp==SNOWB)boxM(Bm,BD,3);}
static void riderDraw(const F*BM,F now,const Player*me){Player p;if(run)p=*me;else{memset(&p,0,sizeof p);p.grab=-1;p.v[2]=3;p.sw=P.sw;p.lean=P.lean;}F dt=t-rlt;rlt=t;if(dt<=0||dt>.2)dt=1/60.;int air=p.air>.12,gr=p.g.r!=0,pr=p.press;F l=hyp3(p.v[0],p.v[1],p.v[2]),bal=p.bal;
  rsp+=(clamp((p.spin-rls)/dt/5,-1,1)-rsp)*(1-exp(-14*dt));rls=p.spin;rfp+=(clamp((p.flip-rlf)/dt/5,-1,1)-rfp)*(1-exp(-14*dt));rlf=p.flip;
  int gi=air&&!p.fall&&p.grab>=0?p.grab:-1;
  // rail stances: 0 50-50, 1 board, 2 nose, 3 tail, 4 blunt
  int st=gr?p.g.style:0,sp=CR->sport,fw_=SP->fwd,bk=sp==MOTO;F yaw=-p.spin+(p.sw?PI:0),face=cos(yaw)>=0?1:-1,fall=p.fall;memset(T_,0,sizeof T_);pose(1,P0);
  if(!fw_){  if(!air&&!gr){pose(ss(24,40,l)*.75,TUCK);F c=p.lean*face,a=fabs(c);T_[HX]-=c*.10;T_[TB]-=c*.22;T_[HY]-=a*.12;T_[TY]+=c*.25;T_[AY]+=a*.16;T_[BY]+=a*.24;T_[BXX]-=c*.2;T_[LEAN]=p.lean*.5;T_[HY]+=.012*sin(t*9)*mn(1,l/20);if(p.ch)pose(ss(0,.5,p.ch)*.98,CH);}
  if(air){pose(1,AIR);T_[AY]+=.10*sin(t*7);T_[BY]+=.10*sin(t*7+2);T_[LEAN]=p.lean*.12;F a=rsp;if(a>.08)pose(ss(.08,.6,a),SPL);if(a<-.08)pose(ss(.08,.6,-a),SPR);F b=fabs(rfp);if(b>.08)pose(ss(.08,.6,b),FLIP_);}
  if(gi>=0){grabI=gi;if(sp==SKATEB){T_[LIFT]=.34;T_[HY]=.82;T_[TB]=.35;}else{pose(1,GR[gi].p);T_[GW]=1;}T_[BR]*=1+.12*(.5+.5*sin(t*5));}
  if(gr){pose(1,GRIND);if(st==1||st==4){T_[RW]=face*-1.35;T_[TY]=.1+.55*face;T_[AX]=.06;T_[BXX]=0;T_[AZ]=-.8;T_[BZ]=.8;if(st==4){T_[BP]=.26*face;T_[HY]-=.06;}}else if(st==2)T_[BP]=-.30*face;else if(st==3)T_[BP]=.30*face;T_[HZ]+=T_[BP]*.5;}
  if(pr&&!air&&!gr){pose(1,PRESS);F e=pr*face;T_[BP]=.42*e;T_[HZ]=.24*e;T_[TR]=-.16*e;T_[LIFT]=0;}
  if(gr||pr){F b=bal,k=gr?face:1;T_[LEAN]=gr?b*.8:b*.2;if(!gr)T_[BP]*=1+b*.5*pr;T_[AY]+=b*.42*k+.10*sin(t*13)*fabs(b);T_[BY]-=b*.42*k-.10*cos(t*13)*fabs(b);T_[HX]+=b*.1;}
  }else{F q=ss(16,40,l),c=p.lean;if(!air){pose(1,bk?BK0:SK0);pose(q*.8,bk?BKT:SKT);T_[LEAN]=c*(bk?.62:.72);if(bk){T_[HZ]-=c*.10;T_[HY]+=.02*sin(t*31)*q;}else{T_[HZ]-=c*.06;T_[AY]+=c*.2;T_[BY]-=c*.2;T_[BXX]+=.25*sin(t*6)*(1-q);T_[AX]-=.25*sin(t*6)*(1-q);}if(p.ch){if(bk){T_[HY]-=.16*p.ch;T_[TB]+=.2*p.ch;}else pose(ss(0,.5,p.ch),SKC);}}
    else{pose(1,bk?BKA:SKA_);T_[LEAN]=p.lean*.15;if(!bk){T_[AY]+=.12*sin(t*7);T_[BY]+=.12*sin(t*7+2);}F b=fabs(rfp)*.8;T_[TB]+=b*.5;if(!bk)T_[HY]-=b*.1;}
    if(gi>=0){grabI=gi;if(bk)pose(1,BT[gi].p);else{T_[TB]=.9;T_[LIFT]=.42;T_[TY]=gi==0?.4:gi==1?-.4:0;T_[BR]=gi==4?.2:0;T_[BP]=gi==2?.5:gi==3?-.6:0;}T_[GW]=1;}
    if(gr){pose(.8,bk?BK0:SKC);T_[LEAN]=p.g.style*.04;if(st==1||st==4)T_[RW]=bk?.6:-1.2;if(st==2)T_[BP]=-.3;if(st==3)T_[BP]=.3;}
    if(pr&&!air&&!gr){T_[BP]=pr*(bk?.62:.3);T_[HX]-=bk&&pr>0?.18:0;T_[TB]-=bk?pr*.35:0;T_[LEAN]=bal*.3;}}
  if(sp==SURF&&!air&&!gr)T_[LEAN]*=1.7;
  if(me==&P){if(gi>=0&&sp==SKATEB&&!p.grabF)bRoll=bYaw=0;if(gi>=0&&sp==SKATEB){F w=17*dt;bRoll+=gi==0?w:gi==1?-w:gi==2?0:gi==4?w:0;bYaw+=gi==3||gi==4?w*.8:0;if(gi==2)bRoll+=w*.7;}else{F k=1-exp(-20*dt);bRoll+=(rnd0(bRoll/TAU)*TAU-bRoll)*k;bYaw+=(rnd0(bYaw/TAU)*TAU-bYaw)*k;}}
  if(fist>0&&!p.fall&&!bk){fist-=dt;if(!(air&&gi>=0)&&!gr){F w=ss(0,.25,fist);pose(w,WIN);T_[AY]+=.12*w*sin(t*17);}}
  if(!run){pose(1,fw_?bk?BK0:SK0:IDLE);T_[HY]+=.01*sin(now*2.38);}
  // a fall: over and over with loose arms, back on the board as it ends
  F tum=0;if(fall>0){if(!fseed){fm=mx(fall,.5);fseed=1+md(P.s*7.3,50);}F f=clamp(1-fall/fm,0,1),w=(bk?.35:1)*(1-ss(.72,1,f)),q=t*14+fseed,a[16]={-.1,.52,0,1.0,.3*sin(q*.5),.5*sin(q*.7),.3+.4*sin(q),.8+.5*sin(q*1.3),-.5,.2+.4*sin(q*1.1+2),.8+.5*cos(q*.9),.5,.10,.4*sin(q*.8),.3*sin(q*.6),.3};pose(w,a);F z=1-mn(1,f/.86);tum=TAU*(l>16?2:1)*(1-z*z);}else fseed=0;
  if(GM->pose)GM->pose(me,now);
  F qk=1-exp(-(gr||gi>=0||fall?17:12)*dt);if(first){memcpy(S_,T_,sizeof S_);first=0;sq=sv_=0;}else FOR(i,NP)S_[i]+=(T_[i]-S_[i])*qk;
  FOR(i,2){F h=dt/2;sv_+=(-150*sq-15*sv_)*h;sq+=sv_*h;}sq=clamp(sq,-.30,.14);
  // root: tumble and flips about the middle of the body, carving about the board's edge
  memcpy(Rr_,BM,sizeof Rr_);F cy=bk?.85:.62;shift(Rr_,0,cy,0);if(tum){turn(Rr_,1,.5);turn(Rr_,0,-tum);turn(Rr_,1,-.5);}turn(Rr_,0,-p.flip);shift(Rr_,0,-cy,0);turn(Rr_,2,-S_[LEAN]);turn(Rr_,1,yaw+S_[RW]+(fw_?PI/2:0));if(!fw_&&sp==SKATEB)shift(Rr_,0,.05,0);
  F pb=S_[BP];if(bk){F x=!air?pb>0?-.66:.72:0,y=air?.6:.3;shift(Rr_,x,y,0);turn(Rr_,2,pb);shift(Rr_,-x,-y,0);ident(Bm,0,0,0);turn(Bm,0,S_[BR]);}else if(fw_){ident(Bm,0,S_[LIFT]+.06,0);turn(Bm,2,pb);turn(Bm,0,S_[BR]);}else{ident(Bm,0,S_[LIFT]+fabs(sin(pb))*(sp==SKATEB?.3:.62)*(air?0:1)+.045,0);turn(Bm,1,S_[BW]);turn(Bm,0,pb);turn(Bm,2,S_[BR]);}gear(sp);
  F sqz=air?sq*.4:sq;V3 hip={S_[HX],mx(.34,S_[HY]+S_[LIFT]*.45+sqz)+(sp==SKATEB?.06:0),S_[HZ]},up,nk,sh,f1,o1,o2,s1,h1,g,hd,fw;F tb=clamp(S_[TB]-sqz*1.6,-.3,1.35),ct=cos(tb),tr=S_[TR];up[0]=sin(tb);up[1]=ct*cos(tr);up[2]=-ct*sin(tr);
  FOR(i,3)nk[i]=hip[i]+up[i]*.50;F ty=S_[TY];sh[0]=-sin(ty);sh[1]=0;sh[2]=-cos(ty);F q=sh[0]*up[0]+sh[2]*up[2];FOR(i,3)sh[i]-=q*up[i];norm(sh);
  // legs
  F gw_=S_[GW],stp=!air&&!gr&&!p.fall?sin(t*(5+l*.06))*.24*(1-ss(24,44,l)*.7)*(1-mn(1,p.ch*3)):0;int g0=grabI<0?0:grabI;const F*LG=sp==SURF?SK:DN;
  for(int e=-1;e<2;e+=2){F fz=sp==SKATEB?.21:.29,q[3]={0,.115,e*fz};if(bk){q[0]=-.05;q[1]=.44;q[2]=e*.2;const F*f=BT[g0].f[e>0];FOR(i,3)q[i]=lerp(q[i],f[i],gw_);}else if(fw_){q[0]=e*stp;q[1]=.115+mx(0,e*stp)*.3;q[2]=e*(.17+fabs(p.lean)*.05);if(air&&gi==4)q[0]=.45;}if(sp==BLADES){FOR(i,3)q[i]+=FT_[e>0][i];q[0]-=e*stp;}if(sp==SKATEB&&gi>=0)q[1]=.36;
    ap(Bm,q[0],q[1],q[2],f1);o1[0]=hip[0];o1[1]=hip[1]-.03;o1[2]=hip[2]+e*.10;joint(o1,f1,.40,.40,1,.12,e*(fw_?.16:.42));{F tk=sp==BLADES?.29:.225;bone(o1,kn,tk,tk,.05,DN,2,1,0,0);}bone(kn,f1,sp==SURF?.15:.185,sp==SURF?.15:.185,.02,LG,2,1,0,0);
    // hockey: a stocking of the shirt's colour with a white ring
    if(sp==BLADES){V3 a_,b_;FOR(i,3){a_[i]=lerp(kn[i],f1[i],.04);b_[i]=lerp(kn[i],f1[i],.62);}bone(a_,b_,.215,.215,0,OR,2,1,0,0);FOR(i,3){a_[i]=lerp(kn[i],f1[i],.34);b_[i]=lerp(kn[i],f1[i],.46);}bone(a_,b_,.235,.235,0,WH,1,1,0,0);}
    memcpy(M_,Bm,sizeof M_);FOR(i,3)M_[12+i]=f1[i];shift(M_,.03,-.03,0);if(!fw_)turn(M_,1,-e*.22);if(sp==BLADES)turn(M_,1,-FT_[e>0][3]);M4 ft;memcpy(ft,M_,sizeof ft);FOR(i,3){M_[i]*=.33;M_[4+i]*=.17;M_[8+i]*=.17;}boxM(M_,sp==SURF?SK:bk?BK:WH,1);if(sp==BLADES){static const F S0[]={.80,.88,.98,1};memcpy(M_,ft,sizeof M_);shift(M_,.02,-.12,0);FOR(i,3){M_[i]*=.40;M_[4+i]*=.09;M_[8+i]*=.035;}boxM(M_,S0,0);}}
  // body
  FOR(i,3){o1[i]=hip[i]+up[i]*.10;o2[i]=hip[i]-up[i]*.09;}bone(o1,o2,.27,.31,.04,BK,1,sh[2]<0?1:-1,0,0);F fx=-(sh[1]*up[2]-sh[2]*up[1]),fy=-(sh[2]*up[0]-sh[0]*up[2]),fz=-(sh[0]*up[1]-sh[1]*up[0]);FOR(i,3)o2[i]=hip[i]+up[i]*.02;bone(nk,o2,.31,sp==BLADES?.50:.44,.07,OR,1,fx,fy,fz);if(sp==BLADES){FOR(e,2)FOR(i,3)(e?o2:o1)[i]=nk[i]-up[i]*.05+sh[i]*(e?-.31:.31);bone(o1,o2,.27,.23,.02,OR,1,fx,fy,fz);}
  FOR(i,3){o1[i]=hip[i]+up[i]*.215;o2[i]=hip[i]+up[i]*.115;}bone(o1,o2,.325,.455,0,CK,1,fx,fy,fz);
  // arms
  F gw=S_[GW];int gg=grabI<0?0:grabI;for(int e=-1;e<2;e+=2){int fr=e<0,o=fr?AX:BXX;FOR(i,3)s1[i]=nk[i]-up[i]*.07+sh[i]*(fr?.215:-.215);h1[0]=S_[o];h1[1]=S_[o+1]+S_[LIFT]*.4+sqz*.7;h1[2]=S_[o+2];if(!bk&&gw>.01&&(fw_?gg==4||(gg==1||gg==2)==fr:GR[gg].f==fr)){if(fw_)ap(Bm,.12,.04,fr?-.2:.2,g);else ap(Bm,GR[gg].x*(sp==SURF?1.6:1),.02,GR[gg].z,g);FOR(i,3)h1[i]+=(g[i]-h1[i])*gw;}
    joint(s1,h1,.285,.285,-.55,-.35,e*.75);bone(s1,kn,.165,.165,.06,OR,2,1,.1,0);bone(kn,h1,.150,.150,.03,sp==SURF?SK:CS,2,1,.1,0);FOR(i,3){o1[i]=h1[i]+(h1[i]-kn[i])*.28;o2[i]=h1[i]-(h1[i]-kn[i])*.12;}{F q=sp==BLADES?1.35:1;bone(o1,o2,.145*q,.125*q,.02,YE,1,1,.1,0);}}
  // head: looks where the ride goes
  F Y=yaw+S_[RW]+(fw_?PI/2:0),want=atan2(cos(Y),sin(Y));if(air&&fabs(rsp)>.2&&!fw_)want=rsp>0?1.3:.2;if(!run)want=fw_?0:.5;want=clamp(want,-1.35,1.45);look+=(want-look)*(1-exp(-11*dt));fw[0]=cos(look);fw[1]=.03-tb*.10;fw[2]=-sin(look);hd[0]=up[0]*.45;hd[1]=.55+up[1]*.45;hd[2]=up[2]*.45;norm(hd);
#define SEG(A,D_,W_,E_,X_,COL,ME,OF) FOR(i,3){o1[i]=nk[i]+hd[i]*(A)+fw[i]*OF;o2[i]=nk[i]+hd[i]*(D_)+fw[i]*OF;}bone(o1,o2,W_,E_,X_,COL,ME,fw[0],fw[1],fw[2]);
  FOR(i,3){o1[i]=nk[i]+hd[i]*.08;o2[i]=nk[i]-up[i]*.05;}bone(o1,o2,.29,.31,.03,CS,1,fw[0],fw[1],fw[2]);SEG(.345,.055,.26,.235,.02,SK,1,0)SEG(.262,.178,.155,.262,0,BK,1,.075)
  // a helmet for the bike and the ice, else a pork-pie hat, tipped back a little; bare head on the sea
  if(bk||sp==BLADES){SEG(.42,.17,.34,.33,0,BD,1,-.03)if(bk){SEG(.36,.31,.24,.22,0,BK,0,.20)SEG(.16,.05,.20,.16,0,BD,1,.13)}}else if(sp==SURF){static const F HR[]={.86,.62,.22,1};SEG(.40,.22,.29,.28,0,HR,1,-.035)}else{
  FOR(i,3)hd[i]-=fw[i]*.13;SEG(.325,.295,.43,.40,0,BK,4,0)SEG(.375,.32,.292,.272,0,WH,4,0)SEG(.465,.37,.285,.265,0,BK,4,0)}
  // scarf end in the wind
  F wv=t*11,b=mn(1,l/22),dx=-sin(Y),dz=cos(Y);FOR(i,3)o1[i]=nk[i]-fw[i]*.13;o2[0]=o1[0]+dx*.62*b+.09*sin(wv);o2[1]=o1[1]-.42+.42*b+.09*sin(wv*.8+1);o2[2]=o1[2]+dz*.62*b;bone(o1,o2,.05,.20,0,CS,1,dz,.2,-dx);}
