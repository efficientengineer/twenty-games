// The picture. Everything is placed relative to the camera, so the map can wrap and 16-bit corners stay sharp
#include "client.h"
#define VS "#version 300 es\nprecision highp float;precision highp int;\nuniform mat4 VP;uniform vec4 Cam;\
const vec3 SUN=vec3(.4734,.8178,.3271);\
vec3 lit(vec3 n){return mix(vec3(.319,.296,.15),vec3(.686,.863,1.),.5+.5*n.y)*.541+vec3(1.,.871,.644)*.796*max(dot(n,SUN),0.);}\
vec4 place(vec3 p,out vec2 f){float d=max(0.,length(p.xz)-95.);f=vec2(smoothstep(110.,330.,length(p)),smoothstep(-105.,-70.,p.y+Cam.y));p.y-=d*d*.0011;return VP*vec4(p,1.);}\n"
#define TONE "vec3 enc(vec3 c){c*=1.867;c=mat3(.59719,.076,.0284,.35458,.90834,.13383,.04823,.01566,.83777)*c;c=(c*(c+.0245786)-.000090537)/(c*(.983729*c+.4329510)+.238081);c=clamp(mat3(1.60475,-.10208,-.00327,-.53108,1.10813,-.07276,-.07367,-.00605,1.07602)*c,0.,1.);c=sqrt(c);return max(vec3(0.),c*(1.19819-.18775*c)-.01426);}const vec3 SKY=vec3(.663,.827,.918);\n"
#define FS "#version 300 es\nprecision mediump float;\n"
static const char*const SRC[][2]={
{VS "layout(location=0)in vec4 a;layout(location=1)in vec4 n;layout(location=2)in vec4 c;layout(location=3)in vec4 i;layout(location=4)in vec4 k;out highp vec2 uv;out vec3 L,K;out vec2 F;out float g;\
void main(){vec3 p=a.xyz*i.w+i.xyz;L=lit(n.xyz);g=1.-c.a;K=a.w>=4.?k.rgb:c.rgb;K*=K;uv=(p.xz+Cam.xz)/320.+.5;gl_Position=place(p,F);}",
FS "uniform sampler2D T,N;in highp vec2 uv;in vec3 L,K;in vec2 F;in float g;out vec4 o;\n" TONE
"void main(){vec3 t=texture(T,uv).rgb;t*=t;t*=.68+.4*texture(N,uv*80.).r+.24*texture(N,uv*13.).r;o=vec4(mix(enc(mix(K,t,g)*L),SKY,F.x)*F.y,1.);}"},
{VS "layout(location=0)in vec4 a;layout(location=1)in vec4 n;layout(location=2)in vec4 c;layout(location=3)in vec4 i;layout(location=4)in vec4 q;layout(location=5)in vec4 d;layout(location=6)in vec4 k;layout(location=7)in vec4 fx;out vec3 K;out vec2 F;\n" TONE
"vec3 rot(vec3 v){return v+2.*cross(q.xyz,cross(q.xyz,v)+q.w*v);}\
void main(){int f=int(a.w),m=f&3;vec3 p=a.xyz/2048.,N=n.xyz;if(m==3){p=rot(p);N=rot(N);}else if(m==1){float s=sin(i.w),c=cos(i.w);mat3 R=mat3(c,0.,-s,0.,1.,0.,s,0.,c);p=R*p;N=R*N;}\
else{vec3 z=-normalize(d.xyz),x=normalize(cross(vec3(0.,1.,0.),z)),y=cross(z,x);mat3 R=mat3(x,y,z);p=R*(p*(1.+.7*fx.z))+vec3(0.,.55,0.)-z*(1.45+d.w*5.);N=R*N;}\
vec3 b=(f&4)!=0?k.rgb:c.rgb;b*=b;K=enc((f&8)!=0?b*1.6:b*lit(N));K=mix(K,vec3(1.),fx.x);gl_Position=place(p+i.xyz,F);K=mix(K,SKY,F.x)*F.y;}",
FS "in vec3 K;in vec2 F;out vec4 o;void main(){o=vec4(K,1.);}"},
{VS "layout(location=3)in vec4 i;layout(location=4)in vec4 x;layout(location=6)in vec4 k;layout(location=7)in vec4 t;uniform vec4 R,U;out vec2 uv;out vec4 K;\
void main(){vec2 c=vec2(gl_VertexID&1,gl_VertexID>>1)*2.-1.;vec3 p=i.xyz;if(x.w<.5)p+=(R.xyz*c.x+U.xyz*c.y)*i.w;else if(x.w<1.5){vec3 a=normalize(cross(x.xyz,vec3(0.,.1,1.))),b=cross(x.xyz,a);p+=(a*c.x+b*c.y)*i.w;}\
else{p+=x.xyz*(c.y*.5+.5);p+=normalize(cross(x.xyz,p))*c.x*i.w;}\
vec2 f;gl_Position=place(p,f);uv=(vec2(t.x*255.*64.+32.,480.)+c*30.)/vec2(1024.,512.);float a=k.a*(1.-f.x)*f.y;K=vec4(k.rgb*a,a*(1.-t.y));}",
FS "uniform sampler2D A;in vec2 uv;in vec4 K;out vec4 o;void main(){o=K*texture(A,uv).r;}"},
{"#version 300 es\nprecision highp float;layout(location=0)in vec2 a;layout(location=1)in vec2 t;layout(location=2)in vec4 c;uniform vec4 R;out vec2 uv;out vec4 K;void main(){gl_Position=vec4(a.x*R.x-1.,1.-a.y*R.y,0.,1.);uv=t/vec2(1024.,512.);K=vec4(c.rgb*c.a,c.a);}",
FS "uniform sampler2D A;in vec2 uv;in vec4 K;out vec4 o;void main(){o=K*texture(A,uv).r;}"},
{"#version 300 es\nprecision highp float;uniform vec4 R,M,Q;out vec2 q;out highp vec2 uv;void main(){q=vec2(gl_VertexID&1,gl_VertexID>>1)*2.-1.;vec2 p=M.xy+q*M.z;gl_Position=vec4(p.x*R.x-1.,1.-p.y*R.y,0.,1.);uv=(Q.xy+mat2(Q.z,-Q.w,Q.w,Q.z)*q*M.w)/320.+.5;}",
FS "uniform sampler2D T;uniform highp vec4 M;in vec2 q;in highp vec2 uv;out vec4 o;void main(){float d=length(q),a=clamp((1.-d)*M.z,0.,1.);vec3 c=texture(T,uv).rgb;c=mix(vec3(dot(c,vec3(.3,.5,.2))),c,.7)*.72;c=mix(c,vec3(.95),clamp((d-.97)*M.z,0.,1.));o=vec4(c*a,a);}"}};
enum{P_WORLD,P_BALL,P_SPR,P_UI,P_MAP,NPROG};
static struct{u32 id;i32 VP,Cam,R,U,M,Q;}P[NPROG];
typedef struct{V3 p;float yaw;i16 q[4],d[4];u8 c[4],fx[4];}BI;typedef struct{V3 p;float s;u8 c[4];}TI;
#define MAXSPR 1800
#define NEARS 48
#define MIDS 160
#define TUFTS 700
#define TREES 160
static struct{BI n[NEARS],f[MIDS],o[NP];TI t[TREES],g[TUFTS];Spr s[MAXSPR];}FX;static int nn,nf,no,nt,ng,ns;
#define MAXQ 6000
UV_ UQ[MAXQ*4];int nuq;
static u32 vao[24],vb,ib,sb,ub,ui_i,vfx[6],vui,tex[3];
#define OFF(x) ((const void*)(unsigned long)(x))
static void attr(int l,int n,int ty,int nrm,int st,unsigned long o,int dv){glEnableVertexAttribArray(l);glVertexAttribPointer(l,n,ty,nrm,st,OFF(o));if(dv)glVertexAttribDivisor(l,1);}
static void corners(int part){unsigned long o=W_.part[part].v*16;glBindBuffer(G_ARRAY,vb);attr(0,4,G_SHORT,0,16,o,0);attr(1,4,G_BYTE,1,16,o+8,0);attr(2,4,G_UBYTE,1,16,o+12,0);glBindBuffer(G_ELEM,ib);}
static void param(int mip,int wrap,int mag){glTexParameteri(G_TEX,0x2801,mip?0x2703:0x2601);glTexParameteri(G_TEX,0x2800,mag);glTexParameteri(G_TEX,0x2802,wrap?0x2901:0x812F);glTexParameteri(G_TEX,0x2803,wrap?0x2901:0x812F);}
void d_init(void){
  for(int i=0;i<NPROG;i++){u32 p=P[i].id=glCreateProgram();for(int k=0;k<2;k++){u32 s=glCreateShader(k?0x8B30:0x8B31);glShaderSource(s,1,&SRC[i][k],0);glCompileShader(s);glAttachShader(p,s);}glLinkProgram(p);}
  for(int i=0;i<NPROG;i++){u32 p=P[i].id;glUseProgram(p);P[i].VP=glGetUniformLocation(p,"VP");P[i].Cam=glGetUniformLocation(p,"Cam");P[i].R=glGetUniformLocation(p,"R");P[i].U=glGetUniformLocation(p,"U");P[i].M=glGetUniformLocation(p,"M");P[i].Q=glGetUniformLocation(p,"Q");i32 l;if((l=glGetUniformLocation(p,"T"))>=0)glUniform1i(l,0);if((l=glGetUniformLocation(p,"N"))>=0)glUniform1i(l,1);if((l=glGetUniformLocation(p,"A"))>=0)glUniform1i(l,2);}
  glGenBuffers(1,&vb);glGenBuffers(1,&ib);glGenBuffers(1,&sb);glGenBuffers(1,&ub);glGenBuffers(1,&ui_i);glGenVertexArrays(24,vao);glGenVertexArrays(6,vfx);glGenVertexArrays(1,&vui);glBindVertexArray(vao[0]);
  glBindBuffer(G_ARRAY,vb);glBufferData(G_ARRAY,W_.nvtx*16,W_.vtx,G_STATIC);glBindBuffer(G_ELEM,ib);glBufferData(G_ELEM,W_.nidx*2,W_.idx,G_STATIC);
  int np=W_.npart-5;for(int i=0;i<np;i++){glBindVertexArray(vao[i]);corners(i);}
#define F_(x) __builtin_offsetof(__typeof__(FX),x)
  for(int k=0;k<3;k++){glBindVertexArray(vfx[k]);corners(np+k);glBindBuffer(G_ARRAY,sb);unsigned long o=k>1?F_(o):k?F_(f):F_(n);attr(3,4,G_FLOAT,0,40,o,1);attr(4,4,G_SHORT,1,40,o+16,1);attr(5,4,G_SHORT,1,40,o+24,1);attr(6,4,G_UBYTE,1,40,o+32,1);attr(7,4,G_UBYTE,1,40,o+36,1);}
  for(int k=0;k<2;k++){glBindVertexArray(vfx[3+k]);corners(np+3+k);glBindBuffer(G_ARRAY,sb);unsigned long o=k?F_(g):F_(t);attr(3,4,G_FLOAT,0,20,o,1);attr(4,4,G_UBYTE,1,20,o+16,1);}
  glBindVertexArray(vfx[5]);glBindBuffer(G_ARRAY,sb);{unsigned long o=F_(s);attr(3,4,G_FLOAT,0,40,o,1);attr(4,4,G_FLOAT,0,40,o+16,1);attr(6,4,G_UBYTE,1,40,o+32,1);attr(7,4,G_UBYTE,1,40,o+36,1);}
  glBindVertexArray(vui);glBindBuffer(G_ARRAY,ub);attr(0,2,G_FLOAT,0,16,0,0);attr(1,2,G_USHORT,0,16,8,0);attr(2,4,G_UBYTE,1,16,12,0);{static u16 q[MAXQ*6];for(int i=0;i<MAXQ;i++){static const u8 o[6]={0,1,2,2,1,3};for(int k=0;k<6;k++)q[i*6+k]=i*4+o[k];}glBindBuffer(G_ELEM,ui_i);glBufferData(G_ELEM,sizeof q,q,G_STATIC);}
  glGenTextures(3,tex);glActiveTexture(0x84C0);glBindTexture(G_TEX,tex[0]);{static const u8 g[4]={127,166,80,255};glTexImage2D(G_TEX,0,0x1908,1,1,0,0x1908,G_UBYTE,g);param(0,1,0x2601);}h_ground(tex[0]);
  // grain for the ground, soft and without a seam
  {static u8 z[128*128];u32 r=7;for(int i=0;i<128*128;i++)z[i]=rnd_u(&r)*255;for(int k=0;k<2;k++)for(int y=0;y<128;y++)for(int x=0;x<128;x++){int i=y*128+x;z[i]=(z[i]*2+z[y*128+(x+1)%128]+z[(y+1)%128*128+x])/4;}glActiveTexture(0x84C1);glBindTexture(G_TEX,tex[1]);glTexImage2D(G_TEX,0,0x8229,128,128,0,0x1903,G_UBYTE,z);glGenerateMipmap(G_TEX);param(1,1,0x2601);}
  glActiveTexture(0x84C2);glBindTexture(G_TEX,tex[2]);glTexImage2D(G_TEX,0,0x8229,1024,512,0,0x1903,G_UBYTE,W_.font);glGenerateMipmap(G_TEX);param(1,0,0x2601);glActiveTexture(0x84C0);
  glClearColor(.663,.827,.918,1);glEnable(G_CULL);glBlendFunc(1,0x303);}
// ---- camera
static void camera_(void){float a=C.w/C.h,f=1/mtan(C.fov*DEG/2),N=.15f,Z=700,sy=msin(C.yaw),cy=mcos(C.yaw),sp=msin(C.pit),cp=mcos(C.pit);V3 r=V(cy,0,-sy),u=V(sy*sp,cp,cy*sp),b=V(sy*cp,-sp,cy*cp);float A=(Z+N)/(N-Z),B=2*Z*N/(N-Z),fx=f/a;if(a<1)fx=f,f=f*a;float*m=C.VP;
  m[0]=r.x*fx;m[4]=r.y*fx;m[8]=r.z*fx;m[12]=0;m[1]=u.x*f;m[5]=u.y*f;m[9]=u.z*f;m[13]=0;m[2]=b.x*A;m[6]=b.y*A;m[10]=b.z*A;m[14]=B;m[3]=-b.x;m[7]=-b.y;m[11]=-b.z;m[15]=0;C.fw=mul(b,-1);
  for(int i=0;i<5;i++){float*q=C.f[i],s=i&1?-1:1;int k=i>>1;for(int j=0;j<4;j++)q[j]=i<4?m[3+j*4]+s*m[k+j*4]:m[3+j*4];float l=sq(q[0]*q[0]+q[1]*q[1]+q[2]*q[2]);for(int j=0;j<4;j++)q[j]/=l;}}
static float bend(float x,float z){float d=mx(0,sq(x*x+z*z)-95);return d*d*.0011f;}
static int vis(V3 p,float r){float b=bend(p.x,p.z);for(int i=0;i<5;i++)if(C.f[i][0]*p.x+C.f[i][1]*(p.y-b)+C.f[i][2]*p.z<-r)return 0;return 1;}
// x and y on the screen, z: how far. z<=0: behind you
V3 d_screen(V3 p){const float*m=C.VP;p.y-=bend(p.x,p.z);float w=m[3]*p.x+m[7]*p.y+m[11]*p.z,x=m[0]*p.x+m[4]*p.y+m[8]*p.z,y=m[1]*p.x+m[5]*p.y+m[9]*p.z;if(w<.1f)return V(0,0,-1);return V((x/w*.5f+.5f)*C.w,(.5f-y/w*.5f)*C.h,w);}
void spr(V3 p,float s,V3 a,int k,const u8*c,int al,int tile,int add_){if(ns>=MAXSPR)return;FX.s[ns++]=(Spr){p,s,a,k,{c[0],c[1],c[2],al},tile,add_*255,{0,0}};}
static void use(int i){glUseProgram(P[i].id);if(P[i].VP>=0)glUniformMatrix4fv(P[i].VP,1,0,C.VP);if(P[i].Cam>=0)glUniform4f(P[i].Cam,C.cam.x,C.cam.y,C.cam.z,C.t);}
static void inst(int k,int n){const Part*p=W_.part+W_.npart-5+k;if(!n)return;glBindVertexArray(vfx[k]);glDrawElementsInstanced(G_TRI,p->ni,G_USHORT,OFF(p->i*2),n);C.draws++;C.tris+=p->ni/3*n;}
// how far full and middling shapes reach: closer when it is crowded, so the nearest always get them
static float Rn=48,Rm=100;static float reach(float r,int want,int cap,float most){return want>cap?r*.93f:want<cap*3/4?mn(most,r*1.03f):r;}
static void balls(void){nn=nf=no=0;int wn=0,wm=0;static const u8 K0[4]={0,0,0,0},ORG[4]={255,170,50,0},WHT[4]={255,255,255,0};
  for(int i=0;i<C.np;i++){Look*A=C.a+i,*B=C.b+i;const Ball*b=C.m.b+i;if(!B->on)continue;V3 p=A->on?add(B->p,mul(wv(A->p,B->p),1-C.al)):B->p,r=rel(p);float d=len(r);if(d>330||(i!=C.view&&d<3.6f))continue;
    int over=pitAt(p.x,p.z,-.5f)>=0;if(d<110&&!over){V3 n;float g=ground(p.x,p.z,&n),h=p.y-g;if(h>.5f&&h<40){float s=1.25f+h*.04f,a=(i==C.view?150:125)*mx(0,1-h/40);spr(sub(r,V(0,h-.07f-d*.004f,0)),s*1.25f,n,1,K0,a,2,0);}}
    if(b->r.k){V3 q=b->r.k==ROPE_BALL?C.b[b->r.o].p:b->r.p,a=add(r,V(0,.9f,0)),e=sub(rel(q),a);float k=cl(b->r.t/.1f,.1f,1);if(d<250&&vis(mul(add(a,rel(q)),.5f),len(e)*.5f+1)){spr(a,.09f+d*.0008f,mul(e,k),2,colr(i),255,3,0);spr(add(a,mul(e,k)),.45f,V(0,0,0),0,WHT,230,b->r.k==ROPE_BALL?1:0,0);}}
    if(!vis(r,2.4f))continue;float t=C.al;Q4 qa=A->on?A->q:B->q,qb=B->q;float s=qa.x*qb.x+qa.y*qb.y+qa.z*qb.z+qa.w*qb.w<0?-1:1,x=lerp(qa.x*s,qb.x,t),y=lerp(qa.y*s,qb.y,t),z=lerp(qa.z*s,qb.z,t),w=lerp(qa.w*s,qb.w,t),l=32767/sq(x*x+y*y+z*z+w*w);
    float yw=A->yaw+ang(B->yaw-A->yaw)*t,ex=0,ch=0;V3 D=look(i==C.view?C.yaw:b->in.yaw*(2*PI/65536),i==C.view?C.pit:b->in.pit*(PI/65536));if(i==C.view&&C.scr==S_PLAY&&!b->pw)D=look(C.yaw,0);
    if(b->pw==1){ch=b->pc;ex=-.12f*b->pc+.015f*msin(C.t*90)*b->pc;}else if(b->pw==2){ch=b->pc*mx(0,1-b->pt/.7f);ex=sstep(0,.1f,b->pt)*(1-sstep(.3f,.7f,b->pt))*(.35f+.5f*b->pc);D=b->pe;}
    wn+=d<Rn;wm+=d>=Rn&&d<Rm;int near=d<Rn&&nn<NEARS;BI*o=near?FX.n+nn++:d<Rm&&nf<MIDS?FX.f+nf++:FX.o+no++;const u8*c=colr(i);int safe=C.m.t<b->safeT;u8 fl=mx(cl(B->fl,0,1)*230,safe?(msin(C.t*14)*.5f+.5f)*150:0);
    *o=(BI){r,yw,{x*l,y*l,z*l,w*l},{D.x*32000,D.y*32000,D.z*32000,ex*32000},{c[0],c[1],c[2],255},{fl,0,ch*255,0}};
    if(safe&&d<120)spr(r,2.2f,V(0,0,0),0,c,120,1,0);
    if(b->boosting&&d<150){V3 q=add(r,mul(look(yw,0),-1.9f));spr(q,.55f+.2f*msin(C.t*60+i),V(0,0,0),0,ORG,230,2,1);}
    if(b->pw==1&&d<150)spr(add(add(r,V(0,.75f,0)),mul(D,1.7f)),.6f+1.2f*b->pc,V(0,0,0),0,ORG,90+130*b->pc,2,1);}
  Rn=reach(Rn,wn,NEARS,48);Rm=mx(Rn,reach(Rm,wm,MIDS,100));}
static void plants(void){nt=ng=0;for(int i=0;i<W_.nst;i++){const Still*s=W_.st+i;if(s->t!=0)continue;V3 R=twv(V(s->x,s->y,s->z),C.cam);for(int q=0;q<9&&nt<TREES;q++){V3 r=V(R.x+(q/3-1)*TS,R.y,R.z+(q%3-1)*TS);if(r.x*r.x+r.z*r.z>330*330||!vis(add(r,V(0,4,0)),6)||gone_(&C.m,C.cam.x+r.x,C.cam.z+r.z,i))continue;FX.t[nt++]=(TI){r,s->h/8/2048,{255,255,255,255}};}}
  int X=ifl(C.cam.x/3),Z=ifl(C.cam.z/3);for(int a=-13;a<=13;a++)for(int b=-13;b<=13;b++){if(ng>=TUFTS)return;u32 h=((X+a+4096)*7919u^(Z+b+4096)*104729u)*2654435761u;h^=h>>15;float x=(X+a+(h&255)/256.f)*3,z=(Z+b+(h>>8&255)/256.f)*3,dx=x-C.cam.x,dz=z-C.cam.z,d=sq(dx*dx+dz*dz);if(d>39||W_.sf[((int)((tw(z)+160)*.4f)&127)*128+((int)((tw(x)+160)*.4f)&127)]!=3||pitAt(x,z,7)>=0)continue;V3 r=V(dx,hfast(x,z)-C.cam.y,dz);if(!vis(r,1))continue;u8 k=h>>16&31;FX.g[ng++]=(TI){r,mn(1,(39-d)*.15f)*(.7f+k*.025f)/2048,{104+k,150+k,62+k/2,255}};}}
void d_frame(void){C.draws=C.tris=0;camera_();ns=0;balls();plants();
  for(int i=0;i<1024;i++){Puff*q=C.pf+i;if(q->t>=q->l)continue;V3 r=rel(q->p);if(!vis(r,q->s))continue;float k=q->t/q->l;spr(r,q->s*(1+q->gr*k),V(0,0,0),0,q->c,q->c[3]*(1-k),q->tile,q->add);}
  if(C.scr==S_PLAY&&C.aimK){static const u8 a[4]={255,214,60,0},b[4]={255,80,60,0};V3 r=rel(C.aimB>=0?C.b[C.aimB].p:C.aimP);spr(mul(r,.985f),mx(.7f,len(r)*.018f)*(C.aimB>=0?1.6f:1),V(0,0,0),0,C.aimB>=0?b:a,240,1,0);}
  glViewport(0,0,C.w,C.h);glDepthMask(1);glEnable(G_DEPTH);glDisable(G_BLEND);glClear(0x4100);glBindBuffer(G_ARRAY,sb);glBufferData(G_ARRAY,F_(s)+ns*sizeof(Spr),&FX,G_STREAM);
  use(P_BALL);inst(0,nn);inst(1,nf);inst(2,no);use(P_WORLD);inst(3,nt);inst(4,ng);
  // the still world, nearest first: what is hidden behind it costs nothing
  static struct{float d,x,y,z;int p;}L[96];int n=0;for(int i=0;i<W_.npart-5;i++){const Part*p=W_.part+i;for(int a=-1;a<2;a++)for(int b=-1;b<2;b++){float x=tw(p->ox-C.cam.x)+a*TS,z=tw(p->oz-C.cam.z)+b*TS,y=(p->y0+p->y1)*.5f-C.cam.y,h=(p->y1-p->y0)*.5f,d=sq(x*x+z*z);if(d>330+57||!vis(V(x,y,z),sq(3300+h*h))||n>95)continue;int k=n++;while(k&&L[k-1].d>d){L[k]=L[k-1];k--;}L[k].d=d;L[k].x=x;L[k].y=-C.cam.y;L[k].z=z;L[k].p=i;}}
  for(int k=0;k<n;k++){const Part*p=W_.part+L[k].p;glBindVertexArray(vao[L[k].p]);glVertexAttrib4f(3,L[k].x,L[k].y,L[k].z,1/128.f);glDrawElements(G_TRI,p->ni,G_USHORT,OFF(p->i*2));C.draws++;C.tris+=p->ni/3;}
  if(ns){glDepthMask(0);glEnable(G_BLEND);glDisable(G_CULL);use(P_SPR);float sy=msin(C.yaw),cy=mcos(C.yaw),sp=msin(C.pit),cp=mcos(C.pit);glUniform4f(P[P_SPR].R,cy,0,-sy,0);glUniform4f(P[P_SPR].U,sy*sp,cp,cy*sp,0);glBindVertexArray(vfx[5]);glDrawArraysInstanced(G_STRIP,0,4,ns);glEnable(G_CULL);C.draws++;}}
void d_map(float x,float y,float r,float yaw,float range){glDisable(G_DEPTH);glDisable(G_CULL);glEnable(G_BLEND);glUseProgram(P[P_MAP].id);glUniform4f(P[P_MAP].R,2/C.w,2/C.h,0,0);glUniform4f(P[P_MAP].M,x,y,r,range);V3 p=C.b[C.view].p;glUniform4f(P[P_MAP].Q,p.x,p.z,mcos(yaw),msin(yaw));glBindVertexArray(vfx[5]);glDrawArraysInstanced(G_STRIP,0,4,1);C.draws++;}
void d_ui(void){C.quads=nuq/4;if(!nuq)return;glDisable(G_DEPTH);glDisable(G_CULL);glEnable(G_BLEND);glUseProgram(P[P_UI].id);glUniform4f(P[P_UI].R,2/C.w,2/C.h,0,0);glBindVertexArray(vui);glBindBuffer(G_ARRAY,ub);glBufferData(G_ARRAY,nuq*16,UQ,G_STREAM);glDrawElements(G_TRI,nuq/4*6,G_USHORT,0);glEnable(G_CULL);C.draws++;nuq=0;}
