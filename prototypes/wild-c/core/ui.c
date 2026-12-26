// HUD, menus and touch buttons: one pile of quads. Sizes are in units of a 760 high screen
#include "client.h"
static const u8 W[4]={255,255,255,255},K[4]={12,18,26,255},DIM[4]={190,204,214,255},YEL[4]={255,214,60,255},REDD[4]={255,82,58,255},ORG[4]={255,154,46,255},BLU[4]={127,214,255,255};
static struct{float x,y,w,h;int id;}BT[24];static int nbt;static float A_=1;
static void quad(float x,float y,float w,float h,float u0,float v0,float u1,float v1,const u8*c,float a){if(nuq>23990)return;UV_*q=UQ+nuq;nuq+=4;for(int i=0;i<4;i++){q[i]=(UV_){(x+(i&1)*w)*C.s,(y+(i>>1)*h)*C.s,i&1?u1:u0,i>>1?v1:v0,{c[0],c[1],c[2],cl(a*A_,0,1)*255}};}}
static void rect(float x,float y,float w,float h,const u8*c,float a){quad(x,y,w,h,220,476,222,478,c,a);}
static void disc(float x,float y,float r,int tile,const u8*c,float a){quad(x-r,y-r,r*2,r*2,tile*64+1,449,tile*64+63,511,c,a);}
static void rrect(float x,float y,float w,float h,float r,const u8*c,float a){r=mn(r,mn(w,h)/2);float X[4]={x,x+r,x+w-r,x+w},Y[4]={y,y+r,y+h-r,y+h},T[4]={1,32,32,63};for(int j=0;j<3;j++)for(int i=0;i<3;i++)quad(X[i],Y[j],X[i+1]-X[i],Y[j+1]-Y[j],T[i],448+T[j],T[i+1],448+T[j+1],c,a);}
static float width(const char*s,float z){float w=0;for(;*s;s++)w+=W_.adv[(u8)*s<32||(u8)*s>130?0:(u8)*s-32];return w*z/44;}
static float raw(float x,float y,const char*s,float z,const u8*c,float a){float k=z/44;for(;*s;s++){int g=(u8)*s-32;if(g<0||g>98)g=0;if(g)quad(x-8*k,y-47*k,64*k,64*k,g%16*64,g/16*64,g%16*64+64,g/16*64+64,c,a);x+=W_.adv[g]*k;}return x;}
// al 0 left, 1 middle, 2 right. y is the line the letters stand on. out: thickness of a dark rim
static float text(float x,float y,const char*s,float z,const u8*c,float a,int al,float out){if(al)x-=width(s,z)*(al==1?.5f:1);if(out>0){for(int i=0;i<(out>2?8:4);i++)raw(x+mcos(i*.7854f*(out>2?1:2)+.4f)*out,y+msin(i*.7854f*(out>2?1:2)+.4f)*out,s,z,K,a*.8f);}return raw(x,y,s,z,c,a);}
static char*num(char*p,int v){char b[12];int n=0;if(v<0){*p++='-';v=-v;}do b[n++]='0'+v%10;while(v/=10);while(n)*p++=b[--n];*p=0;return p;}
static char*str(char*p,const char*s){while(*s)*p++=*s++;*p=0;return p;}
static const char*name(int i){return i==C.me&&!C.m.b[i].bot?"You":W_.name+i%200*16;}
static void bar(float x,float y,float w,float h,float k,const u8*c){rrect(x,y,w,h,h/2,K,.6f);if(k>.02f)rrect(x+2,y+2,mx(h-4,(w-4)*cl(k,0,1)),h-4,h/2,c,1);}
static int hot(float x,float y,float w,float h){float X=C.cx/C.s,Y=C.cy/C.s;return X>=x&&Y>=y&&X<x+w&&Y<y+h;}
static void button(int id,float x,float y,float w,float h,const char*s,int on){int k=!C.touch&&hot(x,y,w,h);rrect(x,y,w,h,8,on?YEL:K,on?1:k?.95f:.72f);if(k&&!on)rrect(x,y,w,h,8,W,.15f);text(x+w/2,y+h/2+h*.17f,s,mn(h*.46f,w*.36f),on?K:W,1,1,0);if(nbt<24){BT[nbt].x=x;BT[nbt].y=y;BT[nbt].w=w;BT[nbt].h=h;BT[nbt++].id=id;}}
static const u8*heat(float p){return p<40?W:p<90?YEL:p<150?ORG:REDD;}
static void keycap(float*x,float y,const char*k,const char*t){float w=width(k,15)+14;rrect(*x,y-17,w,23,5,W,.95f);raw(*x+7,y,k,15,K,1);*x=raw(*x+w+8,y,t,16,W,1)+22;}
static const int CNT[8]={8,32,100,256,1024,2048,4096,8192};
static void how(float x,float y){static const char*const D[][2]={{"WASD","Move"},{"Left click","Hold, let go: bite"},{"Right click","Tongue"},{"Shift","Sprint"},{"Space","Brake"},{"P","Pause"}},*const T[][2]={{"Left thumb","Move"},{"Right thumb","Look"},{"Bite","Hold, let go"},{"Tongue","Smaller fly to you"}};int n=C.touch?4:6;if(C.grow){float X=x+(C.touch?230:300);keycap(&X,y,"Food","Makes you grow");X=x+(C.touch?230:300);keycap(&X,y+31,"Bigger ones","Bite from behind");X=x+(C.touch?230:300);keycap(&X,y+62,"Damage","Shrinks big ones");}for(int i=0;i<n;i++){float X=x;keycap(&X,y+i*31,C.touch?T[i][0]:D[i][0],C.touch?T[i][1]:D[i][1]);}}
static const u8*pale(int i){static u8 r[4][4];static int k;u8*o=r[k++&3];const u8*c=colr(i);for(int j=0;j<3;j++)o[j]=c[j]+(255-c[j])*2/5;return o;}
// is there a bigger one with its back to you, within reach
static int back_(void){Ball*b=C.m.b+C.me;for(int k=0;k<C.np;k++){Ball*o=C.m.b+k;if(o->on&&o->st&&o->s>1.3f*b->s&&dxz(o->p.x,o->p.z,b->p.x,b->p.z)<BR*o->s+9*b->ls&&behind(b,o))return 1;}return 0;}
static void hud(void){char s[64],*p;Ball*b=C.m.b+C.view,*me=C.m.b+C.me;float H=C.H,Wd=C.W,t=C.m.t;
  if(C.fade>0){static const u8 WA[4]={150,232,226,255};rect(0,0,Wd,H,WA,C.fade*C.fade);}int in=C.in;Cell*ce=b->cell?C.m.d.c+b->cell-1:0;
  // over their heads: only the nearest, more would be a wall of words
  if(!in)  {int L[14];float D[14];int n=0;for(int i=0;i<C.np;i++){if(i==C.view||!C.b[i].on)continue;float d=len(rel(C.b[i].p));if(d>95*C.vf+C.m.b[i].s*8||dot(rel(C.b[i].p),C.fw)<1)continue;int k=n<14?n++:d<D[13]?13:-1;if(k<0)continue;while(k&&D[k-1]>d){D[k]=D[k-1];L[k]=L[k-1];k--;}D[k]=d;L[k]=i;}
   float R4[14][3];int nr=0;for(int q=0;q<n;q++){int i=L[q];V3 a=C.a[i].on?add(C.b[i].p,mul(wv(C.a[i].p,C.b[i].p),1-C.al)):C.b[i].p,r=add(rel(a),V(0,2.7f*C.m.b[i].s,0)),S=d_screen(r);if(S.z<0)continue;float k=cl(1.25f-D[q]/110/C.vf,.55f,1),x=S.x/C.s,y=S.y/C.s,z=14*k;p=num(s,(int)C.m.b[i].pct);str(p,"%");float w1=width(name(i),z),w2=width(s,z),w=w1+w2+20*k;int o=0;for(int e=0;e<nr;e++)if(fab(R4[e][0]-x)<(R4[e][2]+w)*.5f&&fab(R4[e][1]-y)<22*k)o=1;if(o)continue;R4[nr][0]=x;R4[nr][1]=y;R4[nr++][2]=w;A_=cl(2.2f-D[q]/50/C.vf,.35f,1);rrect(x-w/2,y-20*k,w,20*k,5,K,.66f);rect(x-w/2+3,y-16*k,3*k,12*k,colr(i),1);raw(x-w/2+9*k,y-5*k,name(i),z,W,1);raw(x+w/2-w2-5*k,y-5*k,s,z,heat(C.m.b[i].pct),1);for(int h=0;h<(C.grow?C.m.b[i].st:C.m.b[i].lives);h++)disc(x-w/2+12*k+h*9*k,y+5*k,3.4f*k,0,REDD,1);A_=1;}}
  if(!in)for(int i=0;i<24;i++){Num*n=C.nm+i;if(n->t>.9f||n->v<=0)continue;V3 S=d_screen(add(rel(n->p),V(0,n->t*3,0)));if(S.z<0)continue;p=num(s,(int)n->v);str(p,"%");float k=n->t<.1f?1.5f-n->t*5:1;text(S.x/C.s,S.y/C.s,s,26*k,n->c,1-n->t*n->t,1,1.6f);}
  if(!C.grow){int m=(int)t/60,q=(int)t%60;p=num(s,m);p=str(p,q<10?":0":":");num(p,q);text(20,42,s,34,W,1,0,1.6f);}p=num(s,C.grow?C.np:C.m.alive);str(p,C.grow?" players":" left");text(20,C.grow?40:68,s,19,DIM,1,0,1.2f);if(me->kos){p=num(s,me->kos);str(p," KO");text(20,C.grow?64:92,s,19,YEL,1,0,1.2f);}
  float R=C.touch?74:C.showmap?210:104,mx_=Wd-R-16,my_=R+16,rg=(C.showmap?165:112)*C.vf,cy=mcos(C.yaw),sy=msin(C.yaw);
  // map: yours always up
  if(!in){d_ui();d_map(mx_*C.s,my_*C.s,R*C.s,C.yaw,rg);
  for(int i=0;i<C.np;i++){if(!C.b[i].on||i==C.view)continue;V3 d=wv(C.b[i].p,C.b[C.view].p);float x=(d.x*cy-d.z*sy)/rg,y=(d.x*sy+d.z*cy)/rg;if(x*x+y*y>.93f)continue;float r=(C.grow?1.9f:C.np>200?2.4f:C.np>64?3.4f:5)*(1+.8f*C.m.b[i].st*sq(C.m.b[i].st));if(C.np<=200)disc(mx_+x*R,my_+y*R,r+1.5f,0,K,.9f);disc(mx_+x*R,my_+y*R,r,0,colr(i),1);}
  disc(mx_,my_,6,0,W,1);disc(mx_,my_-7,2.6f,0,W,1);}
  // who took out whom
  for(int i=0;i<6;i++){int k=C.nfd-1-i;if(k<0)break;Feed*f=C.fd+k%6;float g=C.t-f->t;if(g>6)continue;A_=cl(6-g,0,1);float y=my_+R+34+i*23,x=Wd-18;text(x,y,name(f->b),16,pale(f->b),1,2,1);x-=width(name(f->b),16)+8;const char*w=f->sky?"sky":"pit";text(x,y,w,13,DIM,1,2,1);x-=width(w,13)+8;if(f->a>=0)text(x,y,name(f->a),16,pale(f->a),1,2,1);A_=1;}
  if(C.t-C.koT<2.2f&&C.koBy<=-2){int k=-2-C.koBy;text(Wd/2,H*.24f,k==8?"Broken":k==3?"Colossus":k==2?"Giant":"Bigger",46,k==8?REDD:YEL,cl(2.2f-C.t+C.koT,0,1),1,2.4f);}
  if(C.grow){int L[8],n=0,rank=1;float mine=me->mass;for(int i=0;i<C.np;i++){float w=C.m.b[i].mass;rank+=w>mine||(w==mine&&i<C.me);if(n==8&&w<=C.m.b[L[7]].mass)continue;int k=n<8?n++:7;while(k&&C.m.b[L[k-1]].mass<w){L[k]=L[k-1];k--;}L[k]=i;}
    int rows=C.touch?4:8;float x=C.touch?168:22,y=C.touch?30:100,g=C.touch?19:23,z=C.touch?14:16;for(int q=0;q<=rows;q++){int i=q<rows?L[q]:C.me;if(q<rows?q>=n:rank<=rows)continue;const u8*c=i==C.me?YEL:pale(i);num(s,q<rows?q+1:rank);text(x+(q<rows?20:38),y+q*g,s,z,DIM,1,2,1);text(x+(q<rows?28:46),y+q*g,name(i),z,c,1,0,1);num(s,(int)C.m.b[i].mass);text(x+168,y+q*g,s,z,W,1,2,1);}}
  if(C.t-C.koT<1.8f&&C.koBy>=0){float g=C.t-C.koT;p=str(s,"KO ");str(p,name((int)C.koBy));text(Wd/2,H*.24f,s,34*(g<.12f?1.6f-g*5:1),YEL,cl(1.8f-g,0,1),1,2);}
  if(C.m.foldT>0){p=str(s,"World folds in ");num(p,1+(int)mx(0,C.m.foldT-t));text(Wd/2,H*.16f,s,28,YEL,1,1,1.8f);}
  if(!b->on&&!ce){if(C.view==C.me&&!me->out){p=str(s,"Back in ");num(p,1+(int)mx(0,b->backT-t));text(Wd/2,H*.42f,s,30,W,1,1,1.8f);if(C.by>=0){p=str(s,name(C.by));str(p,C.in?" ate you":" got you");text(Wd/2,H*.42f+30,s,20,pale(C.by),1,1,1.4f);}}else if(me->out)text(Wd/2,H*.42f,"Out",44,REDD,1,1,2.4f);if(C.touch)goto pad;return;}
  if(C.view!=C.me){p=str(s,"Watching ");str(p,name(C.view));text(Wd/2,H-70,s,22,W,1,1,1.4f);text(Wd/2,H-46,C.touch?"":"Click for the next",15,DIM,1,1,1);}
  // in the water: how much is still to eat, and what to do
  if(ce){float x=C.touch?20:22,y=C.touch?H*.5f-60:H-78,m=ce->m-1;int i=ce->who;text(x,y,m<.5f?"Eat":"Food",24,W,1,0,1.4f);bar(x,y+10,C.touch?96:210,C.touch?9:13,m/(OUTM-1),YEL);bar(x,y+(C.touch?25:29),C.touch?96:210,C.touch?8:13,ce->boost,BLU);if(i==C.me&&m<2)text(Wd/2,H*.8f,"Eat what is smaller. Bite big ones from behind",22,W,1,1,1.6f);
    if(C.view!=C.me)return;goto pad;}
  // own numbers
  {float x=C.touch?20:22,y=C.touch?H*.5f-60:H-78,z=C.touch?46:64,k=C.t-C.hitT<.25f?1.25f-(C.t-C.hitT):1;p=num(s,(int)b->pct);str(p,"%");text(x,y,s,z*k,heat(b->pct),1,0,3);if(C.grow){char q[16];num(q,(int)b->mass);float a=NEED[b->st],e=NEED[b->st+1];bar(x,y+10,C.touch?96:210,C.touch?9:13,(b->mass-a)/(e-a),YEL);if(!C.touch)text(x+218,y+22,q,16,YEL,1,0,1);if(b->st&&b->pct>BREAK(b->st)*.6f)text(x+width(s,z)+14,y,b->st>2?"Shrinks at 500":b->st>1?"Shrinks at 300":"Shrinks at 140",16,REDD,1,0,1);}else for(int i=0;i<3;i++){float X=x+12+i*24;if(i<b->lives){disc(X,y+19,8.5f,0,K,.8f);disc(X,y+19,6.8f,0,REDD,1);}else disc(X,y+19,7,1,DIM,.5f);}
   if(!C.touch){bar(22,H-34,210,14,b->boost,BLU);}else bar(x,y+34,96,8,b->boost,BLU);}
  if(!C.touch){p=num(s,(int)(b->speed*3.6f));text(Wd-66,H-26,s,40,W,1,2,2);text(Wd-60,H-26,"km/h",15,DIM,1,0,1);}
  if(C.view!=C.me)return;
  // crosshair, and under it the punch
  float X=Wd/2,Y=H/2;rect(X-9,Y-1,6,2,W,.9f);rect(X+3,Y-1,6,2,W,.9f);rect(X-1,Y-9,2,6,W,.9f);rect(X-1,Y+3,2,6,W,.9f);if(b->pw==1)bar(X-34,Y+22,68,9,b->ph,b->ph>=1?REDD:ORG);else if(t<b->puT)bar(X-28,Y+23,56,6,1-(b->puT-t)/mx(.1f,b->puD),DIM);
  if(t<b->grT&&b->grT-t>.45f)bar(X-28,Y+33,56,5,1-(b->grT-t)/4,BLU);
  {int h=hooker(&C.m,C.me);if(h>=0){p=str(s,C.touch?"Bite: ":"Left click: ");p=str(p,name(h));str(p," flies to you");text(X,H*.7f,s,22,YEL,1,1,1.6f);}
   else if(C.grow&&back_())text(X,H*.7f,C.touch?"Bite now":"Bite now: hold, let go",22,YEL,1,1,1.6f);
   else if(t<b->safeT)text(X,H*.7f,"Safe",18,W,.9f,1,1.2f);}
  // someone is flying at you with a punch from outside the picture
  for(int i=0;i<C.np;i++){Ball*o=C.m.b+i;if(!o->on||i==C.me||t>=o->punT)continue;V3 d=wv(b->p,o->p);float l=len(d);if(l>60*o->ls||dot(o->v,d)<l*len(o->v)*.85f)continue;V3 r=rel(o->p);V3 S=d_screen(r);if(S.z>0&&S.x>0&&S.x<C.w&&S.y>0&&S.y<C.h)continue;float x=-(d.x*cy-d.z*sy),y=-(d.x*sy+d.z*cy),q=sq(x*x+y*y);if(q<1)continue;disc(X+x/q*150,Y+y/q*150,13,0,REDD,.55f+.45f*msin(C.t*20));}
  pad:if(C.touch){static const char*const N[4]={"Bite","Tongue","Sprint","Brake"};float bx[4]={Wd-84,Wd-190,Wd-74,Wd-164},by[4]={H-92,H-66,H-206,H-172},br[4]={56,42,36,34};for(int i=0;i<4;i++){int on=0;for(int k=0;k<8;k++)on|=C.tc[k].id>=0&&C.tc[k].b==i+1;disc(bx[i],by[i],br[i],0,on?YEL:K,on?.7f:.4f);disc(bx[i],by[i],br[i],1,W,.7f);text(bx[i],by[i]+6,N[i],i?15:19,W,1,1,1);if(nbt<24){BT[nbt].x=bx[i]-br[i]*1.12f;BT[nbt].y=by[i]-br[i]*1.12f;BT[nbt].w=BT[nbt].h=br[i]*2.24f;BT[nbt++].id=101+i;}}
    rrect(Wd/2-24,12,48,34,8,K,.5f);rect(Wd/2-7,21,5,16,W,1);rect(Wd/2+2,21,5,16,W,1);BT[nbt].x=Wd/2-34;BT[nbt].y=0;BT[nbt].w=68;BT[nbt].h=60;BT[nbt++].id=105;
    float x=C.st>=0?C.ox/C.s:110,y=C.st>=0?C.oy/C.s:H-120;disc(x,y,56,1,W,.45f);disc(x+C.sx*44,y-C.sy*44,26,0,W,.5f);}}
static void counts(float x,float y,float w){char s[8];float g=6,k=(w-g*7)/8;for(int i=0;i<8;i++){num(s,CNT[i]);button(20+i,x+i*(k+g),y,k,40,s,C.fps==CNT[i]);}}
void ui_frame(void){nbt=0;A_=1;C.s=cl(mn(C.w/C.dpr/(C.touch?900:1250),C.h/C.dpr/(C.touch?460:760)),.5f,1.6f)*C.dpr;C.W=C.w/C.s;C.H=C.h/C.s;float X=C.W/2,H=C.H;char s[32],*p;
  if(C.scr==S_PLAY){hud();d_ui();return;}rect(0,0,C.W,H,K,C.scr==S_MENU?.28f:.55f);float w=mn(500,C.W-40),x=X-w/2,y=mx(16,H*.5f-(C.grow||C.fps>256?232:205));const u8*c=C.scr==S_END?(C.m.win==C.me?YEL:W):W;
  if(C.scr==S_MENU)text(X,y+58,"Up the food chain",mn(66,C.W*.1f),c,1,1,3);else if(C.scr==S_PAUSE)text(X,y+58,"Pause",56,c,1,1,2.4f);
  else{if(C.m.win==C.me)text(X,y+44,"You win",56,c,1,1,2.4f);else{p=str(s,name(mx(0,C.m.win)));str(p," wins");text(X,y+44,s,46,c,1,1,2.4f);}p=s;if(!C.m.b[C.me].out){}else{int r=1;for(int i=0;i<C.np;i++)r+=!C.m.b[i].out||C.m.b[i].outT>C.m.b[C.me].outT;p=str(p,"You: place ");p=num(p,r);p=str(p,", ");}p=num(p,C.m.b[C.me].kos);str(p," KO");text(X,y+74,s,22,YEL,1,1,1.2f);}
  y+=88;button(1,x,y,w,58,C.scr==S_MENU?"Play":C.scr==S_PAUSE?"Resume":"Again",1);y+=72;if(C.scr!=S_PAUSE){text(x,y+16,"Players",16,DIM,1,0,1);counts(x,y+24,w);y+=78;button(5,x,y,w,42,C.grow?"Mode: grow":"Mode: last one left",0);y+=54;if(!C.grow&&C.fps>256){button(4,x,y,w,42,C.wide?"Map: repeats":"Map: all in one",0);y+=54;}}else{button(2,x,y,w,42,"New match",0);y+=54;}
  button(3,x,y,w,42,C.sound?"Sound on":"Sound off",0);y+=76;how(x,y);d_ui();}
int ui_click(float x,float y){x/=C.s;y/=C.s;for(int i=0;i<nbt;i++)if(x>=BT[i].x&&y>=BT[i].y&&x<BT[i].x+BT[i].w&&y<BT[i].y+BT[i].h){int k=BT[i].id;if(k==1){if(C.scr==S_END)C.scr=S_MENU;g_screen(S_PLAY);}else if(k==2){C.scr=S_MENU;g_start(C.grow?256:32);C.m.b[0].bot=1;}else if(k==3){C.sound=!C.sound;h_save(1,C.sound);}else if(k==4){C.wide=!C.wide;h_save(2,C.wide);}else if(k==5){C.grow=!C.grow;h_save(3,!C.grow);g_start(C.grow?256:32);C.m.b[0].bot=1;}else if(k>=20&&k<28){C.fps=CNT[k-20];h_save(0,C.fps);}return 1;}return 0;}
int ui_touch(int id,int ph,float x,float y){x/=C.s;y/=C.s;for(int i=0;i<nbt;i++)if(BT[i].id>100&&x>=BT[i].x&&y>=BT[i].y&&x<BT[i].x+BT[i].w&&y<BT[i].y+BT[i].h)return BT[i].id-100;return-2;}
