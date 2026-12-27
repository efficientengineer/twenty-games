// ---- a race: five rivals down the same run. Each is one row of numbers: a lane, a speed and a height over the snow; ramps and lips throw them like the rider. Height is map height, so nothing has to know which round they are on
#define NRV 5
typedef struct{F q,x,h,v,hv,vx,air,spin,sv,lane,lt,a,lean,on,bias,fall;}Riv;typedef struct{F S[NP],sq,sv,fist,rlt,fm,fs,look,rls,rsp,rlf,rfp;int gi,first;F c[3][3];}Skel;
static Riv rv[NRV];static Skel rSk[NRV];static char rName[NRV][16];static int rLook[NRV],rDone;static F rSkill,rPop,rHold;static f32 rTag[NRV][3];
#define SW_(A,B) {__typeof__(A) z_=A;A=B;B=z_;}
static void skel(Skel*k){FOR(i,NP)SW_(S_[i],k->S[i])SW_(sq,k->sq)SW_(sv_,k->sv)SW_(fist,k->fist)SW_(rlt,k->rlt)SW_(fm,k->fm)SW_(fseed,k->fs)SW_(look,k->look)SW_(rls,k->rls)SW_(rsp,k->rsp)SW_(rlf,k->rlf)SW_(rfp,k->rfp)SW_(grabI,k->gi)SW_(first,k->first)FOR(i,3){SW_(OR[i],k->c[0][i])SW_(DN[i],k->c[1][i])SW_(BD[i],k->c[2][i])}}
static F rGo(void){return P.lap*LOOP+P.s-20;}
static void paintReset(void);static void paintStep(F dt);
static void raceReset(void){paintReset();static const F X[]={-9,-4.5,4.5,9,13.5},BI[]={-1.7,-.9,-.1,.6,1.3};bst=rPop=rHold=0;rDone=0;SC.place=rLen?NRV+1:0;SC.rt=0;SC.togo=rLen;FOR(i,NRV){Riv*r=rv+i;*r=(Riv){.q=i%2*2-1,.x=mid(20)+X[i]*(THM==T_DIRT?.34:1),.v=16,.bias=BI[i],.lane=X[i]/16,.lt=1.5+i*.6,.a=0};r->h=bil(B,r->x,20+r->q);Skel*k=rSk+i;memset(k,0,sizeof*k);k->gi=-1;k->first=1;k->look=1.5;k->fm=1;FOR(a,3)FOR(b,3)k->c[a][b]=LK[rLook[i]][a][b];}}
static void rivals_(F dt){F me=rGo();
  FOR(i,NRV){Riv*r=rv+i;F s=md(20+r->q,LOOP),d=r->q-me,vt=rSkill+r->bias+1.4*sin(t*.5+i*2.1)+clamp(-d*.045,-4,4),h0=half(s);r->fall=mx(0,r->fall-dt);if(r->fall)vt*=.6;
    if((r->lt-=dt)<0){r->lt=2.5+rnd()*4;r->lane=(rnd()*2-1)*.62;}
    if(!r->air)r->v+=clamp(vt-r->v,-9*dt,(r->v<24?9:4)*dt);F T=mid(s+r->v*.8)+r->lane*half(s+r->v*.8),w=clamp((T-r->x)*.9,-9,9);if(!r->air)r->vx+=(w-r->vx)*(1-exp(-2.6*dt));
    r->q+=r->v*dt;r->x+=r->vx*dt;F s1=md(20+r->q,LOOP),g=GM->ht?(hy_=r->h,GM->ht(r->x,s1)):bil(B,r->x,s1);
    FOR(z,nNDL){F e=wr(s1-NDL[z]);if(e>=0&&e<r->v*dt+.01&&r->fall<9){r->v=mx(r->v,40);r->hv=NVY+SL*r->v+rnd()*2;r->air=.01;r->h=g+.1;r->spin=0;r->sv=(rnd()<.5?-1:1)*TAU/1.9;r->vx+=clamp((r->lane*14-r->x)/2.2-r->vx,-3,3);}}
    if(r->air){r->air+=dt;r->hv-=G*dt;r->h+=r->hv*dt;r->spin+=r->sv*dt;if(r->h<=g&&chasm(s1)<0){r->h=g;r->hv=0;r->air=0;r->spin=r->sv=0;}}
    else{F up=(g-r->h)/dt;if(r->hv-G*dt>up+3.2&&r->hv-SL*r->v>-6){r->air=.01;r->hv+=3;F y=r->hv-SL*r->v,Ta=(y+sqrt(mx(0,y*y)+8*G))/G;r->sv=Ta>.8?(rnd()<.5?-1:1)*TAU*(Ta>1.6?2:1)/Ta:0;}else{r->hv=lerp(r->hv,up,1-exp(-20*dt));r->h=g;if(fabs(r->vx)>5&&rnd()<.3&&fabs(d)<70)puff(r->x,g-SL*(P.s+d),P.s+d,-r->vx*.3,1+rnd()*2,r->v*.7);}}
    r->a+=(atan2(r->vx,r->v)-r->a)*(1-exp(-8*dt));r->lean+=(clamp((w-r->vx)*.5,-1,1)-r->lean)*(1-exp(-5*dt));r->on+=((r->air>.12)-r->on)*(1-exp(-9*dt));
    // shoulder to shoulder: whoever comes from the side wins it
    F dx=r->x-P.x,dy=r->h-SL*(P.s+d)-P.y;if(!r->fall&&!P.fall&&fabs(d)<1.7&&fabs(dx)<1.15&&fabs(dy)<1.6){F k=dx<0?-1:1;r->vx=k*7;r->x+=k*.3;P.v[0]-=k*2.2;P.shk=.15;r->fall=.9;ev(E_BUMP,0,0,0,0);if(P.v[0]*k>2)trick("Shoulder",300,1,0);}}}
static void raceStep(F dt){bst=mx(0,bst-dt);if(!rLen)return;F me=rGo();int pl=1;
  (GM->rivals?GM->rivals:rivals_)(dt);paintStep(dt);FOR(i,NRV)if(rv[i].q>me)pl++;
  if(!rDone){rPop=mx(0,rPop-dt);if(pl!=SC.place){if((rHold+=dt)>.25){SC.place=pl;rPop=.3;rHold=0;}}else rHold=0;SC.togo=mx(0,rLen-me);SC.left=mx(10.5,RUN*(1-me/rLen));if(me>=rLen){rDone=1;SC.place=pl;SC.rt=t;SC.left=0;ev(E_DONE,pl,t,0,0);}}}
EX(race)void raceSet(F len,F skill){rLen=len;rSkill=skill;raceReset();}EX(rival)void rival(int i,int lk){rLook[i]=lk;FOR(z,16)rName[i][z]=0;FOR(z,15){if(!TXB_[z])break;rName[i][z]=TXB_[z];}}EX(up)void up_(int i,int l){UP_[i]=l;}
