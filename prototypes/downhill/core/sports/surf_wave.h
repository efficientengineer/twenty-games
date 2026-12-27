// ---- the wave. Not a map of heights: a row of cross-sections along its crest, each a smooth curve through 15 points that is blended between six shapes: swell, wall, the lip on its way, the tube, the lip as it lands, white water. The board rides the same curves the picture is made of
// z runs along the crest, X from the crest to the shore, y up. The crest lies at an angle to the beach, so while the wave rolls in, the place where it breaks runs along the beach and stays as far from the sand as it was: that place is where the whole game happens
#define CAL .9131
#define SAL .4078
#define NC 120
#define NRW 85
#define SWG 46.
// zb: where it breaks, Sb: that same place in metres along the course, off: how far out the wave still is, A: how much of its height it has, k: which wave of the race, e: where it ends
static struct{F zb,Sb,off,A,vb,H,ck,st,e,fz;int k,lap;}SE;
typedef struct{F X[15],Y[15],z,d,th,cr,fo,H,hol,g;}Wc;
static const f32 SHP[5][15][2]={
 {{-3,0},{-2,.14},{-1.2,.38},{-.6,.55},{-.2,.6},{.05,.59},{.25,.55},{.45,.48},{.65,.39},{.85,.3},{1.05,.21},{1.3,.12},{1.6,.05},{2.2,.01},{3,0}},
 {{-3,0},{-1.9,.15},{-1.1,.45},{-.5,.82},{-.12,.98},{.05,1},{.14,.96},{.2,.88},{.24,.76},{.28,.6},{.35,.4},{.5,.2},{.8,.06},{1.6,0},{3,0}},
 {{-3,0},{-1.8,.2},{-1,.55},{-.4,.88},{.05,1},{.5,.93},{.85,.68},{1.02,.33},{.8,.6},{.42,.76},{.02,.66},{-.14,.35},{.1,.07},{1.2,-.02},{3,0}},
 {{-3,0},{-1.8,.18},{-1,.46},{-.4,.74},{.05,.84},{.5,.8},{.92,.55},{1.22,0},{.95,.42},{.45,.55},{.05,.45},{-.08,.25},{.15,.05},{1.4,-.03},{3,0}},
 {{-3,0},{-1.8,.1},{-1,.28},{-.45,.44},{-.05,.52},{.45,.53},{.95,.4},{1.35,0},{1,.2},{.5,.25},{.2,.2},{.1,.1},{.3,0},{1.6,-.02},{3,0}}};
// what a stretch of the wave is like: speed of the break, how far ahead of it the rider wants to be, how hollow, how high. W a wall, F it runs, B the tube, S slow and fat, R a ramp for airs, C a part ahead breaks early
static const F WK[6][4]={{1,5.5,.4,1},{1.10,7,.35,.96},{1.03,-3,1,1.1},{.9,7.5,.05,.84},{1.02,5,.65,1.08},{1,6,.35,1}};
static int wk(char k){return k=='F'?1:k=='B'?2:k=='S'?3:k=='R'?4:k=='C'?5:0;}
static F secs(F g,F*o){g=md(g,LOOP);int i=nSec-1;while(i&&SC2[i].s>g)i--;Sec*q=SC2+i;const F*a=WK[wk(SC2[i?i-1:nSec-1].k)],*b=WK[wk(q->k)];F u=g-q->s,w=ss(0,16,u),l=0;FOR(j,4)o[j]=lerp(a[j],b[j],w);if(q->k=='C'){F h=q->a?q->a*.5:10;l=52*ss(h+10,h-2,fabs(u-q->l*.55));}return l;}
// the wave number k ends this many metres after the start; four stretches make a wave
#define NWV 6
static F wEnd(int k){return k/NWV*LOOP+(k%NWV==NWV-1?LOOP:SC2[(k%NWV+1)*4].s);}
static F gOf(F z){return SE.Sb+(z-SE.zb)*CAL-20+P.lap*LOOP;}
static void wcol(F z,Wc*c){F q[4],g=gOf(z),ld=secs(g,q),d=z-SE.zb-ld-SE.off*1.7+1.3*vn(0,z,9,1)+.5*vn(9,z,3.1,2),hol=q[2],
    H=SE.H*SE.A*q[3]*(1+.07*vn(0,z,31,3))*(SE.k%NWV==NWV-1&&rLen?1:1-ss(-46,-2,g-SE.e))*(1-.45*ss(-14,-90,d));
  F sw=ss(16,85,d),th=ss(5.5,-.5,d)*(.36+.64*hol),L=2.5+14*hol,cr=ss(-L,-L-3.5,d),fo=ss(-L-3,-L-11,d);
  FOR(i,15){const f32*w=SHP[0][i],*s=SHP[1][i],*b=SHP[2][i],*r=SHP[3][i],*f=SHP[4][i];F v[2];FOR(e,2)v[e]=lerp(lerp(lerp(lerp(s[e],w[e],sw),b[e],th),r[e],cr),f[e],fo);c->X[i]=v[0]*SE.H;c->Y[i]=v[1]*H;}
  c->z=z;c->d=d;c->th=th;c->cr=cr;c->fo=fo;c->H=H;c->hol=hol;c->g=g;}
// the curve at p, 0 far out at sea to 14 on the shore side
static void wpt(const Wc*c,F p,F*o){p=clamp(p,0,13.999);int i=(int)p,a=i?i-1:0,d=i<13?i+2:14;F t=p-i;const F*V[]={c->X,c->Y};FOR(e,2){const F*q=V[e];o[e]=q[i]+.5*t*(q[i+1]-q[a]+t*(2*q[a]-5*q[i]+4*q[i+1]-q[d]+t*(3*(q[i]-q[i+1])+q[d]-q[a])));}}
// where on the curve a board is: a 0 the foot of the wave, 1 under the lip. Where it has broken: on top of the foam
static F pOf(const Wc*c,F a){return c->cr>.5?a<.2?lerp(13.4,13.05,a*5):lerp(7,4.8,(a-.2)*1.25):lerp(12.7,lerp(7.1,10.3,ss(.1,.6,c->th)),a);}
static void wat(const Wc*c,F a,F*o){wpt(c,pOf(c,a),o);}
// the highest water at X: what a flying board comes down on
static F wTop(const Wc*c,F X){F m=0,o[2],l[2];wpt(c,2,l);for(F p=2.5;p<=14;p+=.5){wpt(c,p,o);if((o[0]-X)*(l[0]-X)<=0){F w=o[0]-l[0];m=mx(m,fabs(w)>1e-4?lerp(l[1],o[1],(X-l[0])/w):mx(o[1],l[1]));}l[0]=o[0];l[1]=o[1];}return m;}
static F aAt(const Wc*c,F X,F y){F b=1e9,r=0,o[2];FOR(i,25){F a=i/24.,q;wat(c,a,o);q=(o[0]-X)*(o[0]-X)+(o[1]-y)*(o[1]-y);if(q<b){b=q;r=a;}}return r;}
// from the wave to the course: x across, s along
static F sW(F z,F X){return SE.Sb+(z-SE.zb)*CAL+(X+SE.off)*SAL;}static F xW(F z,F X){return-(z-SE.zb)*SAL+(X+SE.off)*CAL;}
static F zOf(F s,F X){return SE.zb+(s-SE.Sb-(X+SE.off)*SAL)/CAL;}
// ---- its picture: the points of every curve go to the chip, which bends the mesh to them
static f32 WTX[NC/3*W],zo_[NC];
static struct{f32 tr[6][20][3];}WK_;
// SKY_ (draw.h): the colours of the sky, for the water to give back: overhead, sun, its light
enum{SG_R=74,SG_C=44};
static void surfMesh(void){sN=iN=0;FOR(c,NC-1)FOR(r,NRW-1){int a=c*NRW+r,q[]={a,a+1,a+NRW,a+1,a+NRW+1,a+NRW};FOR(z,6)IX[iN++]=q[z];}vao(OWN(0));gidx(IX,iN*2);
  FOR(i,NC)zo_[i]=i<8?-80+i*7:i<84?-24+(i-8)*.75:33+(i-83)*1.1+pow(i-83,2)*.105;
  // the open sea: rows along the crest, close together where a swell rolls, and cells that grow with the distance
  static const f32 SR[8][2]={{-13,0},{-7,.22},{-4,.62},{-1.5,.96},{0,1},{2,.8},{4.5,.35},{9,0}};F X[SG_R],Y[SG_R];int n=0;X[n]=-900;Y[n++]=0;for(int k=8;k>0;k--)FOR(j,8){X[n]=-SWG*k+SR[j][0];Y[n++]=SR[j][1]*mn(1,.55+k*.09);}{static const F Q[]={-22,-17,-12.7,12.7,20,34,60,140,500};FOR(j,9){X[n]=Q[j];Y[n++]=0;}}
  sN=iN=0;FOR(j,n)FOR(i,SG_C){F u=i/(SG_C-1.)*2-1;v3p(X[j],u*60+u*u*u*640,Y[j]);}FOR(j,n-1)FOR(i,SG_C-1){int a=j*SG_C+i,q[]={a,a+1,a+SG_C,a+1,a+SG_C+1,a+SG_C};FOR(z,6)IX[iN++]=q[z];}gdata(OWN(0),SC_,sN*4,0);vao(OWN(1));attr(OWN(0),0,3,0,0,0);gidx(IX,iN*2);
  // the trails
  gdata(OWN(1),0,6*40*16,1);vao(OWN(2));attr(OWN(1),0,4,0,0,0);}
static void sky3(int o){FOR(i,3)u3(OWN(o+i),SKY_[i*3],SKY_[i*3+1],SKY_[i*3+2]);}
static F md0(F x){return md(x,1024);}
static void surfSea(void){F bx=xW(SE.zb,0)-eye[0],bs=sW(SE.zb,0)+eye[2],zc=SE.fz,ze=zOf(-eye[2],0),z0=zc+zo_[0],z1=zc+zo_[NC-1];
  FOR(i,NC){Wc c;wcol(zc+zo_[i],&c);F e=ss(0,2,i)*(1-ss(NC-9,NC-1,i));f32*q=WTX+i/3*W+i%3*43;FOR(j,15){q[j*2]=c.X[j];q[j*2+1]=c.Y[j]*e;}q[30]=c.z-SE.zb;q[31]=c.d;q[32]=c.th*mn(1,SE.A*1.5);q[33]=c.cr*mn(1,SE.A*1.5);q[34]=c.fo;q[35]=c.H*e;}
  trow(0,0,W,0,NC/3,WTX);cap(CULL,0);
  gprog(OWN(0));sky3(0);u3(OWN(3),bx,-eye[1],bs);u3(OWN(4),md0(SE.zb),SE.H,SE.ck);vao(OWN(0));de((NC-1)*(NRW-1)*6,0);
  gprog(OWN(1));sky3(5);u3(OWN(8),bx-SE.off*CAL,-eye[1],bs-SE.off*SAL);u3(OWN(9),md0(SE.zb),ze-SE.zb,SE.ck);u3(OWN(10),SE.off,SE.off+SE.H*2.93,0);u3(OWN(11),z0-SE.zb,z1-SE.zb,SE.H);vao(OWN(1));de((SG_R-1)*(SG_C-1)*6,0);cap(CULL,1);}
