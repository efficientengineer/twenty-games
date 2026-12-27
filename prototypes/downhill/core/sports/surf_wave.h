// ---- the water: flat, with two kinds of waves. The big one stands along the left side of the whole course: a wall to ride up, and in places its lip comes over and makes a tunnel. Swells come rolling at you over the open water, and their crests throw you
// what the board rides on is what the picture shows: both ask the functions here
#define NC 120
#define NRW 85
// H: how high the wave is at its highest, ck: the clock of the water, ps: where the one who looks is
static struct{F H,ck,ps;}SE;
#define XC (-32.)
#define XR (XC+2.2*SE.H)
typedef struct{F X[15],Y[15],s,th,H;}Wc;
// the wall and the tunnel, in heights of the wave: 0 behind it, 5 the crest, 14 the foot
static const f32 SHP[2][15][2]={
 {{-3,0},{-2.2,.1},{-1.5,.33},{-.8,.72},{-.3,.94},{0,1},{.12,.95},{.25,.84},{.42,.65},{.62,.45},{.88,.27},{1.2,.12},{1.55,.03},{1.9,0},{2.2,0}},
 {{-3,0},{-1.8,.2},{-1,.55},{-.4,.88},{.1,1},{.65,.95},{1.12,.70},{1.36,.33},{1.06,.62},{.55,.78},{.02,.68},{-.16,.35},{.12,.07},{1.3,0},{2.2,0}}};
static F wkH(char k){return k=='W'||k=='B'?1:k=='T'?.8:k=='C'?.2:.34;}
static int secAt(F s){int i=nSec-1;while(i&&SC2[i].s>s)i--;return i;}
// how high the wave is and how far its lip is over, s metres along. It rears up as you come
static F wvK(F s,F*th){s=md(s,LOOP);int i=secAt(s);Sec*q=SC2+i,*n=SC2+(i+1)%nSec;F u=q->l-(s-q->s),a=wkH(q->k),h=lerp(wkH(n->k),a,ss(0,36,u)),d=wr(s-SE.ps);*th=q->k=='B'?ss(4,34,s-q->s)*ss(2,30,u):0;return SE.H*h*(1-pinch(s))*(1+.07*vn(0,s,37,3)+.04*sin(SE.ck*1.1+s*.05))*lerp(.5,1,ss(300,110,d));}
static void wcol(F s,Wc*c){c->H=wvK(s,&c->th);c->s=s;F t=c->th;FOR(i,15){c->X[i]=lerp(SHP[0][i][0],SHP[1][i][0],t)*SE.H;c->Y[i]=lerp(SHP[0][i][1],SHP[1][i][1],t)*c->H;}}
static void wpt(const Wc*c,F p,F*o){p=clamp(p,0,13.999);int i=(int)p,a=i?i-1:0,d=i<13?i+2:14;F t=p-i;const F*V[]={c->X,c->Y};FOR(e,2){const F*q=V[e];o[e]=q[i]+.5*t*(q[i+1]-q[a]+t*(2*q[a]-5*q[i]+4*q[i+1]-q[d]+t*(3*(q[i]-q[i+1])+q[d]-q[a])));}}
// hy_: how high the one is who asks: under the lip he stands on the floor of the tunnel, over it on its roof. wRoof: the water over his head
static F wRoof;
static F waveH(F x,F s){F X=x-XC;wRoof=99;if(X<-3*SE.H||X>2.2*SE.H)return 0;Wc c;wcol(s,&c);if(c.H<.05)return 0;F l[2],o[2],y[3],Xm=1e9,Ym=0;int n=0,f=0;wpt(&c,14,l);
  for(F p=13.75;p>=0&&n<3;p-=.25){wpt(&c,p,o);if(!f){if(o[0]<l[0]||p>13){Xm=o[0];Ym=o[1];}else f=1;}if((o[0]-X)*(l[0]-X)<=0&&(n||!f||X>Xm)&&(!n||p<12.5)){F w=o[0]-l[0];y[n++]=fabs(w)>1e-4?lerp(l[1],o[1],(X-l[0])/w):o[1];if(c.th<.01)break;}else if(f&&!n&&X<Xm&&o[0]<=X&&l[0]>=X)y[n++]=1e3+lerp(l[1],o[1],.5);l[0]=o[0];l[1]=o[1];}
  if(!n)return 0;if(y[0]>900){F t=y[0]-1e3;return hy_>t-1.5?t:Ym+(Xm-X)*3;}if(n==3){F t=mx(y[1],y[2]),r=mn(y[1],y[2]);if(hy_>(t+r)/2-.3)return t;wRoof=r;}return y[0];}
// the swells of a stretch S: a slope up of 16 m, a sharp crest, a short way down, 56 m from one to the next, 5 m a second towards you
#define SGAP 56.
static F swellH(F x,F s){s=md(s,LOOP);Sec*q=SC2+secAt(s);if(q->k!='S')return 0;F a=s-q->s,u=md(a+SE.ck*5+x*.2,SGAP),t=u<16?u/16:u<28?1-(u-16)/12:0,g=u<16?t*t*(1.6-.6*t):t*t*(3-2*t);return q->a*.1*g*mn(1,mn(a,q->l-a)/25)*ss(XR,XR+10,x)*ss(48,39,x);}
static F surfH(F x,F s){return mx(waveH(x,s)+swellH(x,s),bil(B,x,s));}
// ---- its picture
static f32 WTX[NC/3*W],zo_[NC];
// SKY_ (draw.h): the colours of the sky, for the water to give back: overhead, sun, its light
enum{SG_R=98,SG_C=43};
static void surfMesh(void){sN=iN=0;FOR(c,NC-1)FOR(r,NRW-1){int a=c*NRW+r,q[]={a,a+1,a+NRW,a+1,a+NRW+1,a+NRW};FOR(z,6)IX[iN++]=q[z];}vao(OWN(0));gidx(IX,iN*2);
  FOR(i,NC)zo_[i]=-14+i*1.1+pow(i,2.6)*.00142;
  // the open sea: rows ahead of the eye that get further apart, columns close together on the course
  sN=iN=0;FOR(j,SG_R){F d=-14+.9*(pow(1.03,j)-1)/.03;FOR(i,SG_C){F x=i<5?-620+i*140:i>37?62+(i-37)*(i-37)*22:-58+(i-5)*3.75;v3p(x,d,0);}}
  FOR(j,SG_R-1)FOR(i,SG_C-1){int a=j*SG_C+i,q[]={a,a+1,a+SG_C,a+1,a+SG_C+1,a+SG_C};FOR(z,6)IX[iN++]=q[z];}gdata(OWN(0),SC_,sN*4,0);vao(OWN(1));attr(OWN(0),0,3,0,0,0);gidx(IX,iN*2);}
static void sky3(int o){FOR(i,3)u3(OWN(o+i),SKY_[i*3],SKY_[i*3+1],SKY_[i*3+2]);}
static void surfSea(void){F es=-eye[2];
  FOR(i,NC){Wc c;wcol(es+zo_[i],&c);f32*q=WTX+i/3*W+i%3*43;FOR(j,15){q[j*2]=c.X[j];q[j*2+1]=c.Y[j];}q[30]=zo_[i];q[31]=9;q[32]=mx(c.th,.55*ss(.72*SE.H,SE.H,c.H)*(.6+.4*vn(5,es+zo_[i]-SE.ck*9,23,1)));q[33]=q[34]=0;q[35]=c.H;}
  trow(0,0,W,R,NC/3,WTX);cap(CULL,0);
  gprog(OWN(0));sky3(0);u3(OWN(3),XC,md(es,LOOP),0);u3(OWN(4),0,SE.H,SE.ck);vao(OWN(0));de((NC-1)*(NRW-1)*6,0);
  gprog(OWN(1));sky3(5);u3(OWN(8),XC,md(es,LOOP),XR);u3(OWN(9),0,SE.H,SE.ck);
  // the three nearest stretches of swells
  int k=0;FOR(i,nSec){Sec*q=SC2+i;F d=wr(q->s-es);if(d<-LOOP/2+q->l&&0)continue;if(q->k=='S'&&k<3&&d+q->l>-20&&d<480){u3(OWN(10+k),d,q->l,q->a*.1);k++;}}for(;k<3;k++)u3(OWN(10+k),1e5,1,0);
  vao(OWN(1));de((SG_R-1)*(SG_C-1)*6,0);cap(CULL,1);}
