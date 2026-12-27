// ---- rails to grind: steel, logs, and the ice ones that rise where you rode. A point: x, s, y about 3 m apart, y as in the height map (no slope), at the top of the rail where the board slides
enum{RAIL,LOG,ICE};static const F RLR[]={.1,.4,.17};
#define RLMAX 2200
#define RMAX 420
static Rail RL[RMAX];static int nRL,rlC0,rlN,rlN0,rpN,rpN0;static F RP[RLMAX+RMAX][3],RA[RLMAX+RMAX],rlT,FR,NEAR=90;static f32 rlA[RLMAX*4],rlD[RLMAX*4];static int sendA=1<<30,sendB=-1;
static void rlSend(int a,int b){if(a<sendA)sendA=a;if(b>sendB)sendB=b;}
static int railAdd(F(*c)[3],int n,int kind,const char*name,int col){static F Q[900][3],A[900];int m=0;if(kind==ICE&&(rlN+20>RLMAX||nRL>=RMAX))return 0;
#define CP(i,k) c[(i)<0?0:(i)>n-1?n-1:(i)][k]
  FOR(i,n-1)FOR(j,12){F t=j/12.;FOR(k,3){F a=CP(i-1,k),b=CP(i,k),d=CP(i+1,k),e=CP(i+2,k);Q[m][k]=k==1&&n==2?lerp(b,d,t):b+.5*t*(d-a+t*(2*a-5*b+4*d-e+t*(3*(b-d)+e-a)));}m++;}FOR(k,3)Q[m][k]=c[n-1][k];m++;
  if(kind==ICE)FOR(r,3)for(int i=1;i<m-1;i++)FOR(k,3)Q[i][k]=(Q[i-1][k]+2*Q[i][k]+Q[i+1][k])/4;
  A[0]=0;for(int i=1;i<m;i++)A[i]=A[i-1]+hyp3(Q[i][0]-Q[i-1][0],Q[i][1]-Q[i-1][1],Q[i][2]-Q[i-1][2]);F len=A[m-1];int q=(int)mx(2,rnd0(len/3));if(rlN+q>RLMAX)return 0;F(*p)[3]=RP+rpN,*at_=RA+rpN;
  for(int i=0,j=0;i<=q;i++){F d=len*i/q;while(j<m-2&&A[j+1]<d)j++;F w=A[j+1]-A[j],f=clamp((d-A[j])/(w!=0?w:1),0,1);FOR(k,3)p[i][k]=lerp(Q[j][k],Q[j+1][k],f);}
  F lo=kind==LOG?.5:.45;FOR(i,q+1)p[i][2]=mx(p[i][2],bil(B,p[i][0],p[i][1])+lo);FOR(r,2)for(int i=1;i<q;i++)p[i][2]=mx(p[i][2],(p[i-1][2]+p[i+1][2])/2);
  Rail*r=RL+nRL++;*r=(Rail){kind,col,q,rlN,rpN,name?nm(name):-1,0,kind==ICE?0:1,p[0][1],p[q][1],1e9,-1e9,0};F L=0;at_[0]=0;
  FOR(i,q+1){r->x0=mn(r->x0,p[i][0]);r->x1=mx(r->x1,p[i][0]);if(i){L+=hyp3(p[i][0]-p[i-1][0],p[i][1]-p[i-1][1],p[i][2]-p[i-1][2]);at_[i]=L;}}r->len=L;
  FOR(i,q){int k=rlN++*4;rlA[k]=p[i][0];rlA[k+1]=p[i][1];rlA[k+2]=p[i][2]-RLR[kind];rlA[k+3]=(kind==ICE?5:kind==LOG?4:col)+(i?i==q-1?.2:0:.1);FOR(e,3)rlD[k+e]=p[i+1][e]-p[i][e];rlD[k+3]=kind==ICE?1e9:-1e3;}rpN+=q+1;rlSend(r->i0,r->i0+q);return 1;}
typedef struct{Rail*r;int i;F f,u,x,s,y,dx,ds,dy;}Hit;
static Hit rlHit(Rail*r,int i,F f,F s){F*a=RP[r->p0+i],*b=RP[r->p0+i+1],l=RA[r->p0+i+1]-RA[r->p0+i],X=b[0]-a[0],S=b[1]-a[1],Y=b[2]-a[2],z=a[1]+S*f;return(Hit){r,i,f,RA[r->p0+i]+l*f,a[0]+X*f,z+LOOP*rnd0((s-z)/LOOP),a[2]+Y*f,X/l,S/l,Y/l};}
// the nearest rail within rx to the side and ry up or down of a point; y in map height. The s that comes back is on the caller's round
static Hit railNear(F x,F s,F y,F rx,F ry){Rail*br=0;int bi=0;F bf=0,bd=1e9;FOR(q,nRL){Rail*r=RL+q;if(r->up<.6||x<r->x0-rx||x>r->x1+rx)continue;F z=r->s0+md(s-r->s0+3,LOOP)-3;if(z>r->s1+1)continue;
    FOR(i,r->n){F*a=RP[r->p0+i],*b=RP[r->p0+i+1];if(b[1]<z-2||a[1]>z+2)continue;F X=b[0]-a[0],S=b[1]-a[1],f=((x-a[0])*X+(z-a[1])*S)/(X*X+S*S);if((f<0&&(i||f<-.35))||(f>1&&(i<r->n-1||f>1.05)))continue;F g=clamp(f,0,1),h=hyp(x-a[0]-X*g,z-a[1]-S*g),v=fabs(y-lerp(a[2],b[2],g));if(h>rx||v>ry)continue;F d=hyp(h,v);if(d<bd){bd=d;br=r;bi=i;bf=g;}}}
  return br?rlHit(br,bi,bf,s):(Hit){0};}
// a rail at u metres along it, on the rider's round
static Hit railAt(Rail*r,F u){u=clamp(u,0,r->len);F*A=RA+r->p0;int i=(int)mn(r->n-1,(int)(u/r->len*r->n));while(i&&A[i]>u)i--;while(i<r->n-1&&A[i+1]<u)i++;return rlHit(r,i,(u-A[i])/(A[i+1]-A[i]),P.s);}
// is there a rail within w to the side, from a metres before its start to 6 after its end
static int railBy(F x,F s,F w,F a){FOR(q,nRL){Rail*r=RL+q;if(x<r->x0-w-3||x>r->x1+w+3)continue;F z=r->s0+md(s-r->s0+a,LOOP)-a;if(z>r->s1+6)continue;int i=(int)clamp(rnd0((z-r->s0)/(r->s1-r->s0)*r->n),0,r->n);if(fabs(RP[r->p0+i][0]-x)<w)return 1;}return 0;}
// ---- the park's own rails: kind, name, colour, up to four of (s, metres from the middle, height over the snow, where that middle is taken, where the height is taken)
typedef struct{int kind;const char*name;int col,n;F c[4][5];}Def;
#define P3(s,o,h) {s,o,h,-1,-1}
static const Def DEF[]={{LOG,"Morning Wood",0,2,{P3(158,-24,.8),P3(196,-22,.9)}},{RAIL,"Handrail",1,2,{P3(172,0,.9),P3(226,-2,1.1)}},{RAIL,"The Banana",2,4,{P3(172,23,.9),P3(194,22,1),P3(216,19.5,1.1),P3(240,16,1)}},
 {LOG,"Timber",0,2,{P3(266,3,.8),P3(298,1,.9)}},{RAIL,"Upbeat",3,2,{P3(234,-19,.9),P3(274,-21,1)}},{RAIL,"Pipe Cleaner",1,2,{{446,0,.8,488,-1},{490,0,.9,488,-1}}},
 {RAIL,"Left Coping",0,2,{{446,-14.5,.6,488,-1},{506,-14.5,.6,488,-1}}},{RAIL,"Right Coping",3,2,{{466,14.5,.6,488,-1},{526,14.5,.6,488,-1}}},
 {RAIL,"Exit Sign",2,2,{P3(560,0,.9),P3(608,2,1.1)}},{LOG,"Spinal Tap",0,2,{P3(588,-24,.7),P3(634,-24,.7)}},{RAIL,"Wrong Way",1,3,{P3(576,24,.9),P3(596,23,1),P3(622,20,1)}},
 
 {RAIL,"Rude Rail",1,2,{P3(818,-22,.9),P3(860,-22,1)}},{LOG,"Beaver Tax",0,2,{P3(812,23,.8),P3(850,22,.9)}},{RAIL,"Lane Change",3,4,{P3(876,0,.9),P3(900,-.5,1),P3(920,-2.5,1),P3(942,-5.5,1)}},
 {LOG,"Long Log",0,2,{P3(926,-22,.8),P3(982,-21,.9)}},{RAIL,"Shortcut",2,3,{P3(936,18,.9),P3(966,17,1),P3(998,14,1)}},
 {RAIL,"Pick It Up",1,2,{P3(1196,8,.9),P3(1252,7,1.1)}},{RAIL,"Checker Rail",3,2,{P3(1202,27,.9),P3(1242,26,1)}},
 {RAIL,"Trombone Slide",2,3,{P3(1320,6,.9),P3(1352,7,1),P3(1384,10,1.1)}},{RAIL,"Upstroke",1,3,{P3(1388,21,.9),P3(1416,19.5,1),P3(1442,16,1)}},{LOG,"One Drop",0,2,{P3(1392,-20,.8),P3(1446,-18,.9)}},
 {LOG,"Floater",0,2,{{1222,-21,.8,1240,-1},{1258,-21,.9,1240,-1}}},{RAIL,"Soundcheck",2,2,{P3(70,10,.9),P3(104,10,1)}},{RAIL,"Rock Steady",3,2,{P3(1524,-22,.9),P3(1572,-24,1)}},{LOG,"Wood Stock",0,2,{P3(1530,22,.8),P3(1568,23,.9)}}};
typedef struct{const char*name;F pts,s0,a,r0,s1,b,r1,x0,x1;}Gap;static Gap GAPS[]={{"Mind the gap",300,130,0,5,167,0,8.5},{"Banana split",400,240,16,5,281,14,9},{"Pipe dream",500,327,0,7,382,0,11},{"Long distance log",500,886,-22,5,925,-22,9},{"Short circuit",500,894,23,5,939,18,8},{"Slide show",500,1285,6,5,1319,5,8.5},{"Brass monkey",300,1384,10,4,1398,20.5,5},{"No spill",600,1347,-20,7,1392,-20,8},{"Encore",500,1340,24,5,1386,22,8},{"Round trip",500,1466,1,5,1500,0,8}};static int GS[NEL(GAPS)];
static struct{F x,s,h;int got;}LT3[3];
static void park(void){int o[NEL(DEF)];FOR(i,NEL(DEF)){int j=i;while(j&&DEF[o[j-1]].c[0][0]>DEF[i].c[0][0]){o[j]=o[j-1];j--;}o[j]=i;}
  FOR(q,NEL(DEF)){const Def*d=DEF+o[q];F c[4][3];FOR(i,d->n){const F*e=d->c[i];c[i][0]=at(e[3]<0?e[0]:e[3],e[1]);c[i][1]=e[0];c[i][2]=bil(B,c[i][0],e[4]<0?e[0]:e[4])+e[2];}railAdd(c,d->n,d->kind,d->name,d->col);}
  FOR(i,NEL(GAPS)){Gap*g=GAPS+i;g->x0=at(g->s0,g->a);g->x1=at(g->s1,g->b);g->s1=md(g->s1,LOOP);}static const F L[3][3]={{336,-23,4.8},{614,-24,3},{1304,6,4.2}};FOR(i,3){LT3[i].x=at(L[i][0],L[i][1]);LT3[i].s=L[i][0];LT3[i].h=L[i][2];}
  rlN0=rlN;rlC0=nRL;rpN0=rpN;}
// ---- the glowing line where you rode: true to height, a jump is only a low hop in it
static f32 TH[724*4];static int thN=2,thM,thSend;
static void thAdd(F x,F s,F y){if(thN<720&&chasm(s)<0){F b=bil(B,x,s),h=mx(0,y+SL*s-b);f32*q=TH+thN++*4;q[0]=x;q[1]=s;q[2]=b+h/(1+h*.8);q[3]=0;}}
static void thUp(int keep){for(int i=2;!keep&&i<thN&&TH[i*4+1]<P.s+80;i++){f32*q=TH+i*4;F x=q[0],s=q[1],X=lerp(P.x,x,ss(5,80,s-P.s));q[0]=X;q[2]+=bil(B,X,s)-bil(B,x,s);}TH[0]=P.x;TH[1]=P.s;TH[2]=P.y+SL*P.s;TH[3]=0;FOR(k,4){TH[4+k]=TH[k];TH[thN*4+k]=TH[thN*4-4+k];}thSend=thN*4+4;thM=thN-2;thN=2;}
// ---- your own line comes back: ice rails along the exact way you rode. LT: this round, LB: the best combo of the last run
static f32 LT[1000],LB[1000];static F ln[80][4];static int lnN,lnC;static F lnG,lnD;
static void lineReset(void){lnC=0;lnG=0;lnN=0;lnD=0;}
// a stretch of line is over: long enough, it becomes a rail and a hole follows
static void lineEnd(void){F L=0;for(int i=1;i<lnC;i++)L+=hyp(ln[i][0]-ln[i-1][0],ln[i][1]-ln[i-1][1]);if(L>=23){static F c[80][3];FOR(i,lnC){c[i][0]=ln[i][0];c[i][1]=ln[i][1];c[i][2]=bil(B,ln[i][0],ln[i][1])+.7;}if(railAdd(c,lnC,ICE,0,0))lnG=++lnN%4?26:36;}lnC=0;}
// air: true when this piece of the line is no good (falling, on a rail, far off the snow)
static void lineAdd(F x,F s,F y,int air,F d){lnG-=clamp(d-lnD,0,9);lnD=d;if(lnG>0)return;if(air||y+SL*s-bil(B,x,s)>1.3||fabs(x-mid(s))>half(s)-2||inKeep(x,s,1,1)||railBy(x,s,3,7)){if(lnC)lineEnd();return;}
  F*e=lnC?ln[lnC-1]:0,z=e?e[1]+wr(s-e[1]):md(s,LOOP);F*q=ln[lnC++];q[0]=x;q[1]=z;q[2]=y;q[3]=d;if(d-ln[0][3]>25+(lnN*7)%20||lnC>70)lineEnd();}
static void lineBack(void){thN=2;int n=0;lnG=0;for(int i=56;i<500;i++){F x=LB[i*2],s=i*3+1.5,h=LB[i*2+1];if(!(fabs(x)<HW&&fabs(h)<60)){lineEnd();continue;}n++;F y=bil(B,x,s)-SL*s+h;thAdd(x,s,y);lineAdd(x,s,y-mx(0,h-.5),0,s);}lineEnd();lineReset();if(n>20){thUp(1);FR=.01;}}
// a new biggest combo from a to b metres of the run: its stretch is kept
static void lineCopy(F a,F b){for(F d=a;d<b;d+=3){int q=(int)(md(P.s-P.d+d,LOOP)/3)*2;if(LB[q]!=LB[q]){LB[q]=LT[q];LB[q+1]=LT[q+1];}}}
static void lineKeep(F a,F b){FOR(i,1000)LB[i]=__builtin_nanf("");SC.b0=a;SC.b1=b;lineCopy(mx(a,b-1400),b);}
EX(lineSave)void lineSave(void){F m=(400-(SC.b1-SC.b0))/2;if(SC.top&&m>0){lineCopy(mx(0,SC.b0-m-mx(0,SC.b1+m-P.d)),SC.b0);lineCopy(SC.b1,mn(P.d,SC.b1+m+mx(0,m-SC.b0)));}}
// ice rails come up when you are about five seconds away; the shader does the movement from one start time
static int wake(F d){return d>4&&((d<NEAR&&P.s+d<LOOP)||(FR<430&&d<mn(FR,270)));}
static void railStep(F dt){rlT+=dt;if(FR)FR=mn(430,FR+dt*(55+FR));NEAR=mx(75,spd()*2.6);for(int i=rlC0;i<nRL;i++){Rail*r=RL+i;if(r->up>=1)continue;if(!r->t){F d=wr(r->s0-P.s);if(!wake(d))continue;r->t=rlT;ev(E_ICEUP,d,0,0,0);
    if(d<150)FOR(j,r->n+1)FOR(q,2){F*c=RP[r->p0+j],z=P.s+wr(c[1]-P.s),x=c[0]+rnd()-.5,a=(rnd()-.5)*5,b=3+rnd()*5;puff(x,c[2]-SL*z-.4,z,a,b,(rnd()-.5)*4);}FOR(j,r->n)rlD[(r->i0+j)*4+3]=rlT;rlSend(r->i0,r->i0+r->n);}r->up=mn(1,(rlT-r->t)*1.1);}}
static void railReset(void){FR=thM=0;thN=2;nRL=rlC0;rlN=rlN0;rpN=rpN0;rlT=0;FOR(i,3)LT3[i].got=0;}
