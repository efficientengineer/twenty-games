// ---- everything that changes
enum{E_JUMP=1,E_LAND,E_TRICK,E_BANK,E_BUST,E_FALL,E_SPECIAL,E_GRIND,E_LETTER,E_GAP,E_CLOCK,E_ROUND,E_KICK,E_PRESS,E_HOOP,E_THREAD,E_TEAR,E_BUMP,E_END,E_COACH,E_START,E_SHOW,E_DONE,E_SHOT,E_SPLAT,E_AIM};
typedef struct{int kind,col,n,i0,p0,name;F len,up,s0,s1,x0,x1,t;}Rail;
struct Player_{F x,y,s,v[3],a,air,spin,flip,ch,inv,fall,d,lap,rnd,e,red,lean,n[3],gap,gy,ttg,off,jb,jc,cv,ox,oy,sx,sy,stuck,shk,up,look,roll,fov,sv,fv,ch0,airB,grabT,grabF,pT,pF,bal,balV,ph,tb,railT,nd,dk;/* lat: a manual without the finger on Trick */int sw,bl,fl,lat,jp,held,tp,kept,grab,spc,press,why,tree;Rail*rail0;
  struct{Rail*r;F u,v,t,f;int hv,style,n;}g;};
static Player P;
#define MAXN 600
static struct{int live,mult,nn;F base,hold,pT,gT,gD,oD,d0;short names[MAXN];}CB;
// read by the page too: keep in step with ST in host.js
static struct{F score,left,special,on,letters,top,count,gd,own,od,cl,far,hoops,thread,tc,drop,f0,b0,b1,live,lap,d,speed,air,mult,nbest,nlast,b1st,rr,gaps,sec,slo,t,ch,place,rt,togo;}SC;
// rLen: length of the race, 0 in a trick run; bst: seconds of push left from landed tricks; UP_: what the shop sold: speed, pop, edges, spin
static F rLen,bst,UP_[4];
// the page leaves words here
static char TXB_[64];
static short bestN[MAXN],lastN[MAXN];static F best;static int gapNew[24];
#define RUN 200.
#define HOLD .45
static F t,comboT,cam[3],camA,mt_;static int run,runs,tall,touch;static struct{F x,y;int j,t,k,p;}in;/* k: down on the knees for speed */
// what happened, for the page: sound, saves, goals
static F EV[256][5];static int nEv;static void onEv(int k,F a,F b,F c,F d);
static void ev(int k,F a,F b,F c,F d){if(nEv<256){F*e=EV[nEv++];e[0]=k;e[1]=a;e[2]=b;e[3]=c;e[4]=d;}onEv(k,a,b,c,d);}
// the names of tricks, each stored once
static char NM[320][28];static int nNm;static F ST[320];static int same(const char*a,const char*b){while(*a&&*a==*b)a++,b++;return*a==*b;}
static char*cat(char*d,const char*s){while(*s)*d++=*s++;*d=0;return d;}static char*num(char*d,int n){char b[12];int i=0;do b[i++]='0'+n%10;while(n/=10);while(i)*d++=b[--i];*d=0;return d;}
static int nm(const char*s){FOR(i,nNm)if(same(NM[i],s))return i;if(nNm>=320)return 0;cat(NM[nNm],s);return nNm++;}
// snow dust
#define PN 420
static f32 pp[PN*4],pv[PN*3];static int pi;static void puff(F x,F y,F s,F a,F b,F c){int i=pi=(pi+1)%PN;pp[i*4]=x;pp[i*4+1]=y;pp[i*4+2]=-s;pp[i*4+3]=1;pv[i*3]=a;pv[i*3+1]=b;pv[i*3+2]=-c;}
static __attribute__((noinline)) F spd(void){return hyp3(P.v[0],P.v[1],P.v[2]);}static __attribute__((noinline)) void push(F k){FOR(i,3)P.v[i]*=k;}
static F hy_;// how high the one is who asks for the ground, where there is a roof (surf)
static F gh(F x,F s){return GM->ht?GM->ht(x,s):bil(B,x,s)-SL*s;}
// stk: in the air the body keeps to the wall it came from, P.n (a vert ramp, a wall ride). ftW, ftP: a foot that is off the board, how much and where
static int stk;static F ftW[2],ftP[2][3];
