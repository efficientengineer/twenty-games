// ---- the numbers on the glass: quads out of one sheet of letters and shapes that the page paints once (js/gl.js). Nothing of the page lies over the picture in a run
enum{S_WHITE,S_PLATE,S_CLOCK,S_FLAME1,S_FLAME2,S_RING,S_KNOB,S_JUMP,S_TRICK,S_DISC,S_HAND,S_ARR,S_CIRC,S_KEY,S_SPACE,S_PAUSE,S_SND,S_MUTE,S_BOXO,S_TICK,NSPR};
enum{CK_=0xff171313,CW_=0xfff0faff,CY_=0xff12cbff,CO_=0xff1245ff,WH_=0xffffffff};typedef unsigned u32;
// the sheet: per sprite u0 v0 u1 v1 and its size, per letter (space to Z, 0: x) its left edge, width; two sets: plain and fat for the outline
static f32 AS[NSPR][6],AG[60][3],AGi[4];EX(sheet)f32*sheet(int i){return i==0?AS[0]:i==1?AG[0]:AGi;}
static struct{f32 x,y,u,v;u32 c;}HQ[HUDQ*4];static int nH;static F oX,oY,oS=1,oC=1,oN,oA=1,dX,dY;
static void at_T(F x,F y,F s,F r){oX=x;oY=y;oS=s;oC=cos(r);oN=sin(r);}static void noT(void){oX=oY=oN=dX=dY=0;oS=oC=oA=1;}
static void vtx(int i,F x,F y,F u,F v,u32 c){x=(x-oX)*oS;y=(y-oY)*oS;F X=x*oC-y*oN+oX+dX,Y=x*oN+y*oC+oY+dY;HQ[i].x=X;HQ[i].y=Y;HQ[i].u=u;HQ[i].v=v;HQ[i].c=c;}
// a quad between x0..x1 and y0..y1, its top pushed sk to the right
static void quad(F x0,F y0,F x1,F y1,F sk,F u0,F v0,F u1,F v1,u32 c){if(nH>=HUDQ)return;if(oA<1){u32 a=(u32)((c>>24)*clamp(oA,0,1));c=(c&0xffffff)|a<<24;}if(!(c>>24))return;int i=nH++*4;vtx(i,x0+sk,y0,u0,v0,c);vtx(i+1,x1+sk,y0,u1,v0,c);vtx(i+2,x1,y1,u1,v1,c);vtx(i+3,x0,y1,u0,v1,c);}
static void rect(F x,F y,F w,F h,F sk,u32 c){f32*s=AS[S_WHITE];quad(x,y,x+w,y+h,sk,s[0],s[1],s[2],s[3],c);}
static void spr(int i,F x,F y,F w,F h,u32 c){f32*s=AS[i];quad(x,y,x+w,y+h,0,s[0],s[1],s[2],s[3],c);}
static void sprC(int i,F x,F y,F k,u32 c){f32*s=AS[i];spr(i,x-s[4]*k/2,y-s[5]*k/2,s[4]*k,s[5]*k,c);}
static int gi(char c){if(c>='a'&&c<='z')c-=32;return c==1?59:c<32||c>90?0:c-32;}
// words: x, middle of the capitals, size; al 0 left 1 middle 2 right; line: with an outline. Gives back the width
static F txw(const char*s,F z){F w=0;while(*s)w+=AG[gi(*s++)][1];return w*z/64;}
static F txt(const char*s,F x,F y,F z,int al,u32 c,u32 line){F w=txw(s,z),k=z/64,X=x-w*al/2;y+=AGi[0]*k/2;for(int e=line?0:1;e<2;e++){F q=X;for(const char*p=s;*p;p++){f32*g=AG[gi(*p)];F v=g[2]+(e?0:AGi[1]);if(*p!=' ')quad(q-18*k,y-74*k,q+(g[1]+18)*k,y+18*k,0,g[0],v,g[0]+(g[1]+36)/2048,v+92/1024.,e?c:line);q+=g[1]*k;}}return w;}
static char*comma(char*d,F n){char b[16];int q=(int)n,l=0;num(b,q);while(b[l])l++;FOR(i,l){*d++=b[i];if((l-i-1)%3==0&&i<l-1)*d++=',';}*d=0;return d;}
// ---- the slips of the goals; the words come from the page
#define NQ 6
static struct{char a[64],b[24];int gap;F ms;}SQ[NQ];static int nSQ;static F sqT;static char GL_[3][64];static int gDone[3];static F ghT;EX(txb)char*txb(void){return TXB_;}
static void cpy(char*d,const char*s,int n){while(--n&&*s)*d++=*s++;*d=0;}
EX(slip)void slip(int gap,F ms){if(nSQ<NQ){cpy(SQ[nSQ].a,TXB_,64);cpy(SQ[nSQ].b,gap?"Next goal":"Goal done",24);SQ[nSQ].gap=gap;SQ[nSQ++].ms=ms;}}
EX(goalLine)void goalLine(int i,int done){cpy(GL_[i],TXB_,64);gDone[i]=done;}EX(goalShow)void goalShow(void){ghT=4.3;}
// ---- states of the numbers
static struct{F shown,wait,pop,fT,cT,ck,lt[3],cn,hot,flame,buzz;int fNo,n;char f[24],why[28];}HD;static int gate_=0,first_=0,rook=0,muted;static F sL,sR,sT,sB;static int jOn,tOn;static F jP,tP;static struct{int on;F x,y,dx,dy;}ST_;
static F LAY[16];static int big,flat,smal;static F low;
EX(size)F*resize(int w,int h,F W_,F H_,F l,F r,F t_,F b,int tc){cw=w;ch=h;vw=W_;vh=H_;sL=l;sR=r;sT=t_;sB=b;touch=tc;tall=vh>vw;big=vw>=900&&vh>620;flat=vw>vh&&vh<=620;smal=vh<=740&&vh>vw&&vw<=620;low=vh-(big?238:flat?150:vh<=740?308:368);
  F j=smal?94:108,k=smal?74:86,c=big?52:46,y=big?18:8+sT,m=vw-(big?20:8+sR)-c;LAY[0]=vw-sR-(smal?14:18)-j/2;LAY[1]=vh-sB-(smal?14:24)-j/2;LAY[2]=j;LAY[3]=vw-sR-(smal?96:112)-k/2;LAY[4]=vh-sB-(smal?90:112)-k/2;LAY[5]=k;LAY[6]=vw-(vw>=900&&vh>=560?78:58+sR)-c;LAY[7]=y;LAY[8]=c;LAY[9]=m;LAY[10]=y;LAY[11]=c;LAY[14]=k*.86;LAY[12]=LAY[0]+(smal?4:6);LAY[13]=LAY[1]-j/2-LAY[14]/2-(smal?12:16);return LAY;}
static void hudReset(void){memset(&HD,0,sizeof HD);nSQ=0;sqT=ghT=0;jP=tP=0;}
static void coachEv(int k,F a,F b,F c,F d);
static void onEv(int k,F a,F b,F c,F d){
  if(k==E_TRICK)HD.pop=.2,HD.fT=mn(HD.fT,0);else if(k==E_BANK){HD.wait=.1;HD.f[0]='+';comma(HD.f+1,a);HD.fT=.8;HD.fNo=0;if(d)first_=0;}else if(k==E_BUST&&a){comma(HD.f,a);HD.fT=.8;HD.fNo=1;}else if(k==E_FALL&&rook){cpy(HD.why,NM[(int)a],28);HD.cT=1.3;}else if(k==E_LETTER)HD.lt[(int)a]=.45;else if(k==E_CLOCK)HD.ck=.42;coachEv(k,a,b,c,d);}
EX(count)void count(int n){HD.cn=.39;HD.n=n;}
