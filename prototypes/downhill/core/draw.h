// ---- one picture. A run goes through the day: noon, dusk, night, and the sun comes up as it ends. The menu flies slowly down the mountain, the end screen swings round the rider, a run looks over the rider's shoulder
static int mode,cw=800,ch=600;static F vw=800,vh=600;static F eye[3];static f32 VM[16];static F SKY_[9];
static struct{F x,y,on,fire,s,w,T,e,fy,fs;int n;}DR;
static struct{f32 VP[16],eye[3],lamp,sun[3],ex,sunC[3],p1,skyC[3],p2,hzC[3],p3,q[4],cv[128][4];}LI;
// the bends: for every 4 m from 32 behind the eye, where the middle of the run lies (to the right, ahead), how far it has turned, how fast it turns. The same sum as bd() in js/gl.js
static F inX(F x,F k){return k*x>0?x/(1+k*x):x;}
static void mCourse(F S0);static F mBend(F x,F y,F ds,F*o);
static F bend(F x,F y,F ds,F*o){if(THM==T_DIRT)return mBend(x,y,ds,o);F i=clamp(ds*.25+8,0,126.99);int k=(int)i;F f=i-k;f32*a=LI.cv[k],*b=LI.cv[k+1];F q=lerp(a[2],b[2],f),K=lerp(a[3],b[3],f),X=inX(x,K)-8*K*f*(1-f);o[0]=lerp(a[0],b[0],f)+X*cos(q)-LI.ex;o[1]=y;o[2]=-(lerp(a[1],b[1],f)-X*sin(q));return q;}
static void course(F S0){if(THM==T_DIRT){mCourse(S0);return;}F h0=head(S0);for(int d=1;d>=-1;d-=2){F x=0,z=0;for(int i=8;i>=0&&i<128;i+=d){F s=S0+(i-8)*4;f32*q=LI.cv[i];q[0]=x;q[1]=z;q[2]=head(s)-h0;q[3]=kap(s);F m=head(s+d*2)-h0;x+=d*4*sin(m);z+=d*4*cos(m);}}LI.ex=inX(eye[0],kap(S0));}
static void rotM(f32*m,F q){F c=cos(q),s=sin(q);FOR(i,3){F x=m[i*4],z=m[i*4+2];m[i*4]=x*c-z*s;m[i*4+2]=x*s+z*c;}}
static void mix3(const F*a,const F*b,F k,F*o){FOR(i,3)o[i]=lerp(a[i],b[i],k);}
static int seen(Blk*k,int r0){int a=k->a+r0,b=k->b+r0;F lo=1e9,hi=-1e9;for(int j=(int)floor(a/16.);j*16<b;j++){int i=(imod(j,R/16)*8+k->q)*2;lo=mn(lo,HB[i]);hi=mx(hi,HB[i+1]);}F x0=k->q*16*C_-HW-3,x1=x0+16*C_+6;int o=15;f32*M=VM;FOR(i,12){F d=lerp(a,b,(i>>2)/2.)*C_+eye[2],q[3];bend(i&1?x1:x0,(i&2?hi:lo)-SL*(d-eye[2])-eye[1],d,q);F x=q[0],y=q[1],z=q[2],X=M[0]*x+M[4]*y+M[8]*z,Y=M[1]*x+M[5]*y+M[9]*z,w=M[3]*x+M[7]*y+M[11]*z;o&=(X<-w?1:0)|(X>w?2:0)|(Y<-w?4:0)|(Y>w?8:0);}return!o;}
static void ground(Grid*g,int r0){vao(g->v);int o=0,n=0;FOR(i,g->nk){Blk*k=g->k+i;if(!seen(k,r0))continue;if(n&&k->o==o+n)n+=k->n;else{if(n)de(n,o*2);o=k->o;n=k->n;}}if(n)de(n,o*2);}
static void nearby(Many*q,F S0){F s=md(S0-14,LOOP);int a=0,b=q->c;while(a<b){int m=(a+b)>>1;if(q->S[m]<s)a=m+1;else b=m;}int e=a;while(e<q->c&&q->S[e]<s+(THM==T_ICE?300:424))e++;if(e==a)return;vao(q->v);attr(q->bi,3,4,0,a*16,1);if(q->be>=0)attr(q->be,4,2,0,a*8,1);dai(TRIS,0,q->n,e-a);}
static void railDraw(void){static int got[3];FOR(i,3)if(got[i]!=LT3[i].got){got[i]^=1;int a=LN[i][0],n=LN[i][1];FOR(j,n)BP_[a+j][3]=got[i]?-1:j<n-1?2:3;gsub(B_BP,a*16,BP_+a,n*16);}
  gprog(G_RAIL);u1(U_RT,rlT);vao(V_TUBE);F S=-eye[2];int o=0,n=0;
#define PUT_ if(n){attr(B_RA,1,4,0,o*16,1);attr(B_RD,2,4,0,o*16,1);dei(tubeIx,n);}
  FOR(i,nRL){Rail*r=RL+i;F d=wr(r->s0-S);if(d>412||d+r->s1-r->s0<-14)continue;if(n&&r->i0<=o+n+6&&r->i0>=o)n=r->i0+r->n-o;else{PUT_ o=r->i0;n=r->n;}}PUT_
  gprog(G_BOX);u1(U_XT,rlT);vao(V_BOX);dai(TRIS,0,36,nBP);}
static void hoopDraw(void){F K=hpK();FOR(i,nHO){Hoop*h=HO+i;hpA[i][0]=h->x;hpA[i][1]=h->s;hpA[i][2]=h->y;hpA[i][3]=h->r;hpS[i][0]=h->yaw;hpS[i][1]=h->got;hpS[i][2]=h==hpNx;}
  // the finish: one big ring over the run
  hpA[nHO][0]=mid(20);hpA[nHO][1]=20;hpA[nHO][2]=bil(B,mid(20),20)+3;hpA[nHO][3]=15;hpS[nHO][0]=hpS[nHO][1]=0;hpS[nHO][2]=1;gprog(G_HOOP);u1(U_HT,hpT);u1(U_HK,K);gsub(B_HA,0,hpA,nHO*16+16);gsub(B_HS,0,hpS,nHO*16+16);vao(V_HOOP);dei(hoopIx,nHO+(rLen&&run&&SC.togo<420&&THM<T_CITY));}
static void inst(int o){FOR(i,5)attr(B_PI,2+i,4,80,o*80+i*16,1);}
static void hudDraw(F dT);
static void mBody(const Player*p,const F*q,F rq,F*BM);
// surf: the board lies on the face of a wave, not on the map
static void seaBody(const Player*,F*);static void seaUnder(const Player*,F*,F*);
// where a rider stands: on the snow, or level in the air, o says how much of each; and his shadow
static void bodyM(const Player*p,F o,const F*q,F rq,F*BM){if(CR->sport==MOTO){mBody(p,q,rq,BM);return;}const F*V=p->v;F vv=V[0]*V[0]+V[2]*V[2]+.01,m[]={-V[0]*V[1],vv,V[2]*V[1]};if(p->g.r)norm(m);else{m[0]=p->n[0];m[1]=p->n[1];m[2]=-p->n[2];}
  F n[]={m[0]*(1-o),lerp(m[1],1,o),lerp(m[2],-.1,o)};norm(n);F fw[]={sin(p->a),0,-cos(p->a)},k=dot(fw,n),Fw[3],Rr[3];FOR(i,3)Fw[i]=fw[i]-k*n[i];norm(Fw);crs(Fw,n,Rr);FOR(i,3){BM[i]=Rr[i];BM[4+i]=n[i];BM[8+i]=-Fw[i];}BM[3]=BM[7]=BM[11]=0;BM[12]=q[0];BM[13]=q[1]+.02;BM[14]=q[2];BM[15]=1;{F c=cos(rq),s=sin(rq);FOR(i,3){F x=BM[i*4],z=BM[i*4+2];BM[i*4]=x*c-z*s;BM[i*4+2]=x*s+z*c;}}if(CR->sport==SURF)seaBody(p,BM);}
static void shade(const Player*p,const F*q,F rq,f32*s){F gy=gh(p->x,p->s),al=clamp(p->y-gy,0,30),gx=(gh(p->x-.8,p->s)-gh(p->x+.8,p->s))/1.6,gs=(gh(p->x,p->s-.8)-gh(p->x,p->s+.8))/1.6,sn[]={gx,1,-gs};if(CR->sport==SURF){seaUnder(p,&gy,sn);al=clamp(p->y-gy,0,30);}norm(sn);F h=p->a+p->spin,s0[]={sin(h),0,-cos(h)},qq=dot(s0,sn),sf[3],sr[3],g=1+al*.05;FOR(i,3)sf[i]=s0[i]-qq*sn[i];norm(sf);crs(sf,sn,sr);
  FOR(i,3){s[i]=sr[i]*g*.62;s[4+i]=sn[i];s[8+i]=-sf[i]*g*1.05;}s[3]=s[7]=s[11]=0;s[12]=q[0];s[13]=gy-eye[1]+.14;s[14]=q[2];s[15]=1;rotM(s,rq);s[16]=.03;s[17]=.06;s[18]=.20;s[19]=.72-al*.018;}
static void draw(F now){F dT=clamp(now-DR.T,0,.05);DR.T=now;Player*p=&P;F as=(F)cw/ch,l=spd();DR.w+=((run?ss(26,44,l):0)-DR.w)*(1-exp(-3*dT));
  for(int a=tkA;a<=tkB;){int m=imod(a,TRH),c=(int)mn(tkB-a+1,TRH-m);trow(2,2,TW,m,c,T2+m*TW);a+=c;}tkB=tkA-1;
  F fv=(as<1?1.32:.98)+(p->spc?.05:0),to[3];
  if(!mode){fv=as<1?1.15:.9;F s=md(now*7+40,LOOP),x=mid(s)+5*sin(now*.11),g=bil(B,x,s)+4.6;DR.fy=DR.fs>s||!DR.fy?g:lerp(DR.fy,g,1-exp(-1.2*dT));DR.fs=s;eye[0]=x;eye[1]=mx(DR.fy,bil(B,x,s)+2)-SL*s;eye[2]=-s;to[0]=mid(s+45)+4*sin(now*.17);to[1]=eye[1]-SL*45-1;to[2]=-(s+45);}
  else if(mode==2){DR.e+=dT;F a=camA+.55*sin(DR.e*.35),D=5.4,q=as>1?2.7:0;eye[0]=p->x-sin(a)*D;eye[2]=-(p->s-cos(a)*D);eye[1]=mx(p->y+2.2,bil(B,eye[0],-eye[2])+SL*eye[2]+1);p->y=lerp(p->y,gh(p->x,p->s),1-exp(-6*dT));to[0]=p->x+cos(a)*q;to[1]=p->y+(as<1?-2.6:.8);to[2]=-p->s+sin(a)*q;}
  else{DR.e=0;F k=p->shk;eye[0]=cam[0]+k*.4*sin(now*71);eye[1]=cam[1]+k*.6*sin(now*59+1);eye[2]=-cam[2];fv+=p->fov;to[0]=p->x+sin(camA)*9;to[1]=p->y+1.5-SL*7-(as<1?2.3+1.7*clamp((780-vh)/140,0,1):1.5)+p->look;to[2]=-(p->s+cos(camA)*9);}
  F f=1/tan(fv/2),nr=.3,far=900,z[3],x[3],y[3],up[]={0,1,0};course(-eye[2]);bend(to[0],to[1]-eye[1],eye[2]-to[2],z);FOR(i,3)z[i]=-z[i];norm(z);crs(up,z,x);norm(x);crs(z,x,y);F ro=mode==1?p->roll:0;if(ro){F c=cos(ro),s=sin(ro);FOR(i,3){F X=x[i]*c+y[i]*s;y[i]=y[i]*c-x[i]*s;x[i]=X;}}
  F zz=(far+nr)/(nr-far);FOR(i,3){VM[i*4]=f/as*x[i];VM[i*4+1]=f*y[i];VM[i*4+2]=zz*z[i];VM[i*4+3]=-z[i];}VM[12]=VM[13]=VM[15]=0;VM[14]=2*far*nr/(nr-far);
  // the light
  static const F c0[]={.12,.16,.32},c1[]={.66,.60,.50},c2[]={1.05,.52,.26},d0[]={.15,.20,.40},d1[]={.34,.43,.56},d2[]={.42,.34,.46},h0[]={.07,.10,.24},h1[]={.76,.88,.96},h2[]={1,.56,.34},z0[]={.015,.03,.11},z1[]={.13,.42,.80},z2[]={.20,.16,.42},g0[]={1,.36,.12},g1[]={1,.95,.74};
  F S0=-eye[2],day=1-SC.left/RUN,e=lerp(CR->day0,CR->day1,ss(.1,.95,day)),dk=ss(-.35,.35,e),du=exp(-e*e/.09),sun[]={-.62,.24+.42*dk,-.5},sC[3],sk[3],hz[3],zen[3],sd_[3],dc[3];norm(sun);
  mix3(c0,c1,dk,sC);mix3(sC,c2,du*.62,sC);mix3(d0,d1,dk,sk);mix3(sk,d2,du*.4,sk);mix3(h0,h1,dk,hz);mix3(hz,h2,du*.62,hz);mix3(z0,z1,dk,zen);mix3(zen,z2,du*.45,zen);{static const F TN[5][6]={{1,1,1,1,1,1},{1.04,.97,.92,1,.95,.95},{.98,1.04,1.02,.8,1.1,1.12},{1.2,.98,.78,1.5,1.05,.9},{.9,1,1.12,1,1,1.1}};FOR(i,3){hz[i]*=TN[THM][i];zen[i]*=TN[THM][3+i];}}
  if(e>-.45){sd_[0]=-.27;sd_[1]=.01+.24*ss(-.45,.9,e);sd_[2]=-1;mix3(g0,g1,ss(-.1,.6,e),dc);F k=ss(-.45,-.38,e);FOR(i,3)dc[i]*=k;}else{sd_[0]=.25;sd_[1]=.27;sd_[2]=-1;F k=ss(-.47,-.62,e);dc[0]=.8*k;dc[1]=.86*k;dc[2]=k;}norm(sd_);if(THM==T_SEA){sd_[0]=-1.35;sd_[1]=mx(sd_[1]*1.7,.09);norm(sd_);sun[0]=-.75;sun[2]=-.35;norm(sun);FOR(i,3){SKY_[i]=zen[i];SKY_[3+i]=sd_[i];SKY_[6+i]=dc[i];}}
  memcpy(LI.VP,VM,64);FOR(i,3){LI.eye[i]=eye[i];LI.sun[i]=sun[i];LI.sunC[i]=sC[i];LI.skyC[i]=sk[i];LI.hzC[i]=hz[i];}{F q=head(S0),c=cos(q),s=sin(q);LI.sun[0]=sun[0]*c+sun[2]*s;LI.sun[2]=-sun[0]*s+sun[2]*c;}LI.lamp=1-dk;LI.p1=p->s;LI.p2=THM;LI.p3=md(now,600);LI.q[0]=SL;LI.q[1]=CR->hw;if(THM==T_ICE)LI.q[2]=CR->day0<0;if(GM->light)GM->light(zen,dc);ubo(&LI);
  gscene();cap(DEPTH,1);cap(CULL,1);cap(BLEND,0);dmask(1);int r0=(int)floor(S0/C_/2)*2;if(GM->ground)GM->ground(r0);else{gprog(G_WORLD+THM);ui(U_ROW0+THM*4,r0);ground(&G1_,r0);ground(&G2_,r0);}
  F q[3],rq=bend(p->x,p->y-eye[1],p->s+eye[2],q),px=q[0],pz=q[2],w=-dot(z,q);
  gprog(G_MANY);u1(U_D,!mode?0:w);nearby(&TR_,S0);nearby(&BG_,S0);nearby(&FL_,S0);nearby(&LF_,S0);railDraw();hoopDraw();if(GM->draw)GM->draw();
  if(mode){// the board lies on the snow, or level in the air: eased from one to the other
    DR.on+=((p->air>.12&&!stk)-DR.on)*(1-exp(-9*dT));M4 BM;memset(nPC,0,sizeof nPC);static f32 sh_[NRV+1][20];int nS=1;F h=p->a+p->spin;bodyM(p,DR.on,q,rq,BM);
    int show=!(p->bl&&p->inv>0&&p->inv<1.4&&!p->fall&&run&&md(t*12,2)<.6);if(show)riderDraw(BM,now,p);shade(p,q,rq,sh_[0]);
    // the rivals
    FOR(i,NRV)rTag[i][2]=0;int n1=nPC[1];if(rLen&&mode==1)FOR(i,NRV){Riv*r=rv+i;F d=r->q-rGo(),e[3];if(d>230||d<-12||(THM==T_DIRT&&d<-1.2&&fabs(r->x-p->x)<1.1))continue;Player z_;memset(&z_,0,sizeof z_);Player*z1=&z_;z1->x=r->x;z1->s=p->s+d;z1->y=r->h-SL*z1->s;z1->a=r->a;z1->air=r->air;z1->spin=r->spin;z1->lean=r->lean;z1->v[0]=r->vx;z1->v[1]=r->hv-SL*r->v;z1->v[2]=r->v;z1->grab=-1;z1->g.v=0;z1->fall=0;if(GM->riv)GM->riv(i,z1);z1->ph=i;
      F c=.6;z1->n[0]=gh(r->x-c,z1->s)-gh(r->x+c,z1->s);z1->n[1]=2*c;z1->n[2]=gh(r->x,z1->s-c)-gh(r->x,z1->s+c);norm(z1->n);F rr=bend(z1->x,z1->y-eye[1],z1->s+eye[2],e),ww=-dot(z,e);if(ww<(THM==T_ICE?3.4:THM==T_CITY?3.2:1))continue;bodyM(z1,r->on,e,rr,BM);skel(rSk+i);riderDraw(BM,now,z1);skel(rSk+i);shade(z1,e,rr,sh_[nS++]);
      e[1]+=2.35;ww=-dot(z,e);rTag[i][0]=(dot(x,e)*f/as/ww*.5+.5)*vw;rTag[i][1]=(.5-dot(y,e)*f/ww*.5)*vh;rTag[i][2]=ww;}
    int c=0,at_[5];FOR(i,5){at_[i]=c;memcpy(PCa+c*20,PC[i],nPC[i]*80);c+=nPC[i];}memcpy(PCa+c*20,sh_,nS*80);gsub(B_PI,0,PCa,(c+nS)*80);
    gprog(G_PIECE);vao(V_PM);// on the ice all six stay close together: the others get coarser limbs
    if(THM!=T_ICE)n1=nPC[1];FOR(i,5)if(nPC[i]){int j=i==3&&THM==T_DIRT?6:i;inst(at_[i]);dai(TRIS,PMat[j],PMat[j+1]-PMat[j],i==1?n1:nPC[i]);}if(nPC[1]>n1){inst(at_[1]+n1);dai(TRIS,PMat[6],PMat[7]-PMat[6],nPC[1]-n1);}
    if(w>.5){DR.x=dot(x,q)*f/as/w*.5+.5;DR.y=.5-dot(y,q)*f/w*.5;}
    cap(BLEND,1);dmask(0);cap(CULL,0);inst(c);dai(TRIS,PMat[5],60,nS);
    // the burning track: a ribbon of the last places the board has been
    int sp=(SC.on||(bst>0&&THM!=T_CITY&&CR->sport!=BLADES))&&run&&CR->sport!=SURF;DR.fire+=(sp-DR.fire)*(1-exp(-(sp?6:2.5)*dT));f32*T=tp_;
    if(DR.fire>.02&&run){if(!DR.n||(fabs(p->s-DR.s)>60&&fabs(p->s-DR.s)<LOOP/2)){FOR(i,88){T[i*4]=p->x;T[i*4+1]=p->y+.06;T[i*4+2]=-p->s;T[i*4+3]=0;}DR.n=1;DR.s=p->s;}if(p->s<DR.s-LOOP/2){FOR(i,88){T[i*4+2]+=LOOP;T[i*4+1]+=SL*LOOP;}DR.s-=LOOP;}
      if(hyp(p->s-DR.s,p->x-T[8]*.5-T[12]*.5)>.4){memmove(T+8,T,(44*8-8)*4);DR.s=p->s;}F rx=cos(p->a)*mx(.3,fabs(cos(h-p->a))),rz=sin(p->a)*.5;T[0]=p->x-rx*.26;T[1]=T[5]=p->y+.07;T[2]=-p->s-rz*.3;T[4]=p->x+rx*.26;T[6]=-p->s+rz*.3;FOR(i,44)T[i*8+3]=T[i*8+7]=clamp(1-(p->s+T[i*8+2])/8.5,0,1);
      gprog(G_FIRE);u1(U_FTM,md(now,100));u1(U_FU,DR.fire);gsub(B_FIRE,0,T,sizeof tp_);vao(V_FIRE);da(STRIP,0,88);}else DR.n=0;
    dmask(1);cap(BLEND,0);}
  cap(CULL,0);gprog(G_SKY);F h=1/f;F hq=head(S0),hc=cos(hq),hs=sin(hq);
#define TURN(U,v,k) u3(U,(v[0]*hc-v[2]*hs)*(k),v[1]*(k),(v[0]*hs+v[2]*hc)*(k))
  TURN(U_FX,x,h*as);TURN(U_FY,y,h);TURN(U_FZ,z,-1);u3(U_ZEN,zen[0],zen[1],zen[2]);u3(U_SD,sd_[0],sd_[1],sd_[2]);u3(U_DC,dc[0],dc[1],dc[2]);vao(V_QUAD);da(TRIS,0,3);
  cap(BLEND,1);dmask(0);
  F pw_=ch*f*.5;gprog(G_PUFF);u1(U_PPX,pw_);gsub(B_PUFF,0,pp,sizeof pp);vao(V_PUFF);da(PTS,0,PN);if(THM==T_SNOW||THM==T_ICE){gprog(G_SNOW);u1(U_SPX,pw_);u1(U_STM,md(now,1000));vao(V_NONE);da(PTS,0,touch?260:420);}
  if(DR.w>.04){cap(DEPTH,0);gprog(G_LINES);u1(U_WTM,md(now,60));u1(U_WU,DR.w);u1(U_WAS,as);da(TRIS,0,102);}
  dmask(1);cap(BLEND,0);cap(DEPTH,0);gshow();hudDraw(dT);}
