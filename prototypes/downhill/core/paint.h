// ---- paintball: a race on the side of the race. Tricks fill the gun; the ring finds a rival ahead by itself and one button shoots. The first ball makes him wobble, a second one while he does spins him out. The others mostly shoot each other; who aims at you shows it for a second, and a jump lets the ball go by under you
#define GUNMAX 6
typedef struct{int from,to;F u,T,q0,x0,y0,bend;}Ball;static Ball BL[8];typedef struct{F q,x,y,v[3],t;int c;}Drop;static Drop DP[48];static int nDP;typedef struct{F x,s,r;int c;}Blot;static Blot BLT_[16];static int nBT;
static struct{F wob[NRV],down[NRV],me,warn,next,safe,mine,cd,lx,ly,ld,al,pop,fill;int n,tg,tp,by,used;}PG;static F ORo[3],DNo[3];static int pgDirty;
static const F PCL[6][4]={{.05,.78,1,1},{.60,.95,.10,1},{1,.80,.05,1},{.80,.35,1,1},{1,.48,.80,1},{1,1,.98,1}};
static F pgH(F x,F q){F s=md(20+q,LOOP);return GM->ht?GM->ht(x,s)+SL*s:bil(B,x,s);}
static void paintReset(void){memset(&PG,0,sizeof PG);memset(BL,0,sizeof BL);memset(DP,0,sizeof DP);nBT=0;PG.n=2;PG.tg=-1;PG.by=-1;PG.next=9;PG.safe=22;if(pgDirty){memcpy(OR,ORo,sizeof ORo);memcpy(DN,DNo,sizeof DNo);pgDirty=0;}}
// a banked combo is worth paint: about 1100 points a ball, a big one two
#define PGF .03
static void paintBank(F pts){int k=0;FOR(i,CB.nn){const char*s=NM[CB.names[i]];k+=!(s[0]=='S'&&s[1]=='p'&&s[2]=='l');}if(!rLen||!k)return;PG.fill+=mn(2,sqrt(pts)*PGF);while(PG.fill>=1){PG.fill-=1;if(PG.n<GUNMAX)PG.n++,PG.pop=.3;}}
static void splash(F q,F x,F y,F v,int c){FOR(i,14){Drop*d=DP+nDP++%48;*d=(Drop){q,x+(rnd()-.5)*.5,y+rnd()*.5,{(rnd()-.5)*8,1+rnd()*5,v*.8+(rnd()-.5)*8},.5+rnd()*.4,c};}}
static void shoot(int from,int to){FOR(i,8){Ball*b=BL+i;if(b->T>0)continue;F me=rGo(),q=from<0?me:rv[from].q,q1=to<0?me:rv[to].q;*b=(Ball){from,to,0,.20+fabs(q1-q)*.0055,q-me,from<0?P.x:rv[from].x,from<0?P.y+SL*P.s+1.3:rv[from].h+1.3,(rnd()-.5)*1.4};b->q0=q;ev(E_SHOT,from<0,0,0,0);return;}}
static void hitOne(Ball*b){int c=b->from+1;F me=rGo();if(b->to<0){
    if(P.air>.05||P.g.r){if(b->from>=0&&!P.fall)trick("Dodged",200,1,0);return;}
    if(P.fall||P.inv>0)return;if(!pgDirty){memcpy(ORo,OR,sizeof ORo);memcpy(DNo,DN,sizeof DNo);pgDirty=1;}FOR(k,3){OR[k]=lerp(OR[k],PCL[c][k],.85);}
    PG.me=.8;push(.86);P.shk=.28;splash(me,P.x,P.y+SL*P.s+1,P.v[2],c);ev(E_SPLAT,1,0,0,0);return;}
  Riv*r=rv+b->to;int i=b->to,dn=PG.wob[i]>0;if(PG.down[i]>0)return;splash(r->q,r->x,r->h+1,r->v,c);if(dn){PG.down[i]=1.5;PG.wob[i]=0;}else PG.wob[i]=2.6;
  FOR(k,3)rSk[i].c[dn][k]=lerp(rSk[i].c[dn][k],PCL[c][k],.9);if(!r->air&&CR->sport!=SURF)BLT_[nBT++%16]=(Blot){r->x,md(20+r->q,LOOP),.7+rnd()*.5,c};
  if(b->from<0){if(!P.fall)trick(dn?"Splat out":"Splat",dn?600:250,dn?2:1,0);ev(E_SPLAT,0,dn,0,0);P.shk=mx(P.shk,.08);}else if(fabs(r->q-me)<60)ev(E_SPLAT,2,0,0,0);}
static void paintStep(F dt){if(!rLen||rDone)return;F me=rGo();int hit=in.p&&!PG.tp;PG.tp=in.p;PG.cd-=dt;PG.me=mx(0,PG.me-dt);PG.pop=mx(0,PG.pop-dt);PG.safe-=dt;
  // the ring stays on whom it has as long as it can, else the nearest one ahead
  F bd=1e9;int bi=-1;FOR(i,NRV){F d=rv[i].q-me,x=fabs(rv[i].x-P.x);if(d<3||d>(i==PG.tg?82:70)||x>4+d*.6||PG.down[i]>0)continue;F w=d+x-(i==PG.tg?18:0)-(PG.wob[i]>0?25:0);if(w<bd){bd=w;bi=i;}}PG.tg=bi;
  if(hit&&bi>=0&&PG.n>0&&PG.cd<=0&&!P.fall){PG.n--;PG.cd=.28;PG.used++;shoot(-1,bi);}
  FOR(i,NRV){Riv*r=rv+i;PG.wob[i]=mx(0,PG.wob[i]-dt);PG.down[i]=mx(0,PG.down[i]-dt);F k=PG.down[i]>0?.62:PG.wob[i]>0?.24:0;r->q-=r->v*dt*k;}
  // the others: now and then one of them shoots who is ahead of him; at the player seldom, and only after a warning
  if(PG.by>=0){F d=rv[PG.by].q-me;if((PG.warn-=dt)<=0){if(fabs(d)<60&&!P.fall)shoot(PG.by,-1);PG.by=-1;}}
  else if((PG.next-=dt)<0){PG.next=2.2+rnd()*3;int i=(int)(rnd()*NRV),to=-2;F b=60;if(PG.down[i]<=0&&PG.wob[i]<=0){FOR(j,NRV){F d=rv[j].q-rv[i].q;if(d>3&&d<b&&PG.down[j]<=0){b=d;to=j;}}F d=me-rv[i].q;if(PG.safe<0&&d>-40&&d<45&&!P.fall&&!P.g.r&&(to<0||rnd()<.6)){PG.by=i;PG.warn=1.0;PG.safe=13+rnd()*8;ev(E_AIM,0,0,0,0);}else if(to>=0&&fabs(rv[i].q-me)<130)shoot(i,to);}}
  FOR(i,8){Ball*b=BL+i;if(b->T<=0)continue;b->u+=dt/b->T;if(b->u>=1){b->T=0;hitOne(b);}}
  FOR(i,48){Drop*d=DP+i;if(d->t<=0)continue;d->t-=dt;d->v[1]-=14*dt;d->x+=d->v[0]*dt;d->y+=d->v[1]*dt;d->q+=d->v[2]*dt;}}
// ---- its picture: balls, drops and blots are pieces like those of a rider
static void blob(F x,F y,F q,F r,F lng,const F*c){F e[3];F d=q-rGo(),s=P.s+d;if(d<-10||d>160)return;bend(x,y-SL*s-eye[1],s+eye[2],e);F M[16]={r,0,0,0,0,r,0,0,0,0,r*lng,0,e[0],e[1],e[2],1};boxM(M,c,1);}
static void paintDraw(void){if(!rLen)return;ident(Rr_,0,0,0);F me=rGo();FOR(i,8){Ball*b=BL+i;if(b->T<=0)continue;F q1=b->to<0?me:rv[b->to].q,x1=b->to<0?P.x:rv[b->to].x,y1=b->to<0?P.y+SL*P.s+1:rv[b->to].h+1,u=b->u,q0=b->q0+(b->from<0?me-b->q0:rv[b->from].q-b->q0);FOR(z,3){F w=mx(0,u-z*.05);blob(lerp(b->x0,x1,w)+b->bend*w*(1-w)*2,lerp(b->y0,y1,w)+4*w*(1-w)*(.4+b->T),lerp(q0,q1,w),.34-z*.07,1.5,PCL[b->from+1]);}}
  FOR(i,48){Drop*d=DP+i;if(d->t>0)blob(d->x,d->y,d->q,.10+.22*d->t,1,PCL[d->c]);}
  FOR(i,mn(nBT,16)){Blot*b=BLT_+i;F d=wr(b->s-P.s);if(d<-6||d>90)continue;F g=gh(b->x,b->s-0),n[3]={gh(b->x-.6,b->s)-gh(b->x+.6,b->s),1.2,gh(b->x,b->s-.6)-gh(b->x,b->s+.6)},e[3],s=P.s+d;norm(n);bend(b->x,g+SL*b->s-SL*s-eye[1]+.03,s+eye[2],e);F X[3]={n[1],-n[0],0},Z[3];norm(X);F N[3]={n[0],n[1],-n[2]};crs(X,N,Z);
    FOR(k,3){F r=b->r*(k?.45:1)*2,ox=k?(k>1?1.1:-.9)*b->r:0,oz=k?(k>1?.6:-.9)*b->r:0;F M[16]={X[0]*r,X[1]*r,X[2]*r,0,N[0]*.03,N[1]*.03,N[2]*.03,0,Z[0]*r,Z[1]*r,Z[2]*r,0,e[0]+X[0]*ox+Z[0]*oz,e[1]+X[1]*ox+Z[1]*oz,e[2]+X[2]*ox+Z[2]*oz,1};boxM(M,PCL[b->c],4);}}}
// what a hit does to the body of a rival
static void paintRiv(int i,Player*z){if(PG.wob[i]>0){F k=mn(1,PG.wob[i]);z->lean+=1.3*k*sin(t*15+i);z->a+=.35*k*sin(t*11+i);}if(PG.down[i]>0){z->spin+=TAU*2*(1-PG.down[i]/1.5)*(1-PG.down[i]/1.5);z->fall=PG.down[i];}}
// ---- the ring, the button with what is in the gun, the warning
static F rPix;// how many points a metre is at 1 m away
static void paintHud(F dT){if(!rLen||!run||rDone){LAY[15]=0;return;}int tg=PG.tg>=0&&PG.n>0&&rTag[PG.tg][2]>1,kn=touch&&tg;char b[8];
  if(tg){f32*r=rTag[PG.tg];F m=rPix/r[2],k=clamp(m*2.3/100,.30,1.5)*(1+.05*sin(DR.T*9));F e=PG.al>.02?1-exp(-16*dT):1;PG.lx+=(r[0]-PG.lx)*e;PG.ly+=(r[1]+m*1.45-PG.ly)*e;PG.ld+=(k-PG.ld)*e;}
  PG.al=clamp(PG.al+(tg?dT:-dT)*6,0,1);LAY[15]=kn;
  if(PG.al>0){oA=PG.al;F k=PG.ld*(1.8-.8*PG.al);at_T(PG.lx,PG.ly,1,DR.T*.8);FOR(i,4){F a=i*PI/2;F c=cos(a),s=sin(a),rr=46*k;rect(PG.lx+c*rr-(c*c>.5?8:2.5),PG.ly+s*rr-(s*s>.5?8:2.5),c*c>.5?16:5,s*s>.5?16:5,0,CK_);rect(PG.lx+c*rr-(c*c>.5?6.5:1.5),PG.ly+s*rr-(s*s>.5?6.5:1.5),c*c>.5?13:3,s*s>.5?13:3,0,0xffffc814);}noT();oA=PG.al;
    if(!touch&&PG.used<5){txt("K",PG.lx,PG.ly+46*k+18,20,1,CY_,CK_);}oA=1;}
  if(touch){if(PG.al>0){F X=LAY[12],Y=LAY[13],D=LAY[14];oA=PG.al*.92;at_T(X,Y,(in.p?.92:1)*(1+PG.pop),0);sprC(S_DISC,X,Y,(D+4)/100,CK_);sprC(S_DISC,X,Y,(D-4)/100,0xffffc814);txt("Splat",X,Y-5,D*.24,1,CK_,0);num(b,PG.n);txt(b,X,Y+14,D*.24,1,CK_,0);noT();oA=1;}}
  else FOR(i,GUNMAX){F X=vw-30-i*21,Y=vh-30;sprC(S_DISC,X,Y,.18,CK_);if(i<PG.n)sprC(S_DISC,X,Y,(i==PG.n-1?1+PG.pop*2:1)*.135,0xffffc814);}
  // someone aims at you
  if(PG.by>=0){F k=1-PG.warn,X=DR.x*vw,Y=DR.y*vh;at_T(X,Y-vh*.17,1+.12*sin(DR.T*22),0);txt("Jump!",X,Y-vh*.17,big?44:28,1,CY_,CK_);noT();F rr=(big?120:80)*(1.6-k);FOR(i,12){F a=i*TAU/12+DR.T*2;rect(X+cos(a)*rr-4,Y+sin(a)*rr-4,8,8,0,CK_);rect(X+cos(a)*rr-2.5,Y+sin(a)*rr-2.5,5,5,0,CY_);}}}
