// The picture. Everything is placed relative to the camera, so the map can wrap and 16-bit corners stay sharp
#include "client.h"
#define VS "#version 300 es\nprecision highp float;precision highp int;\nuniform mat4 VP;uniform vec4 Cam;\
const vec3 SUN=vec3(.4734,.8178,.3271);\
vec3 lit(vec3 n){return mix(vec3(.319,.296,.15),vec3(.686,.863,1.),.5+.5*n.y)*.541+vec3(1.,.871,.644)*.796*max(dot(n,SUN),0.);}\
vec4 place(vec3 p,out vec2 f){float d=max(0.,length(p.xz)-95.*Cam.w);f=vec2(smoothstep(110.*Cam.w,330.*Cam.w,length(p)),smoothstep(-105.,-70.,p.y+Cam.y));p.y-=d*d*.0011/Cam.w;return VP*vec4(p,1.);}\n"
#define TONE "vec3 enc(vec3 c){c*=1.867;c=mat3(.59719,.076,.0284,.35458,.90834,.13383,.04823,.01566,.83777)*c;c=(c*(c+.0245786)-.000090537)/(c*(.983729*c+.4329510)+.238081);c=clamp(mat3(1.60475,-.10208,-.00327,-.53108,1.10813,-.07276,-.07367,-.00605,1.07602)*c,0.,1.);c=sqrt(c);return max(vec3(0.),c*(1.19819-.18775*c)-.01426);}const vec3 SKY=vec3(.663,.827,.918);\n"
#define FS "#version 300 es\nprecision mediump float;\n"
static const char*const SRC[][2]={
{VS "layout(location=0)in vec4 a;layout(location=1)in vec4 n;layout(location=2)in vec4 c;layout(location=3)in vec4 i;layout(location=4)in vec4 k;out highp vec2 uv;out vec3 L,K;out vec2 F;out float g,w;\
void main(){vec3 p=a.xyz*i.w+i.xyz;w=clamp((1.-Cam.w)*4.,0.,1.)*(1.-smoothstep(6.,45.,length(p)));L=lit(n.xyz);g=1.-c.a;K=a.w>=4.?k.rgb:c.rgb;K*=K;uv=(p.xz+Cam.xz)/320.+.5;gl_Position=place(p,F);}",
FS "uniform sampler2D T,N;in highp vec2 uv;in vec3 L,K;in vec2 F;in float g,w;out vec4 o;\n" TONE
"void main(){vec3 t=texture(T,uv).rgb;t*=t;t*=.68+.4*texture(N,uv*80.).r+.24*texture(N,uv*13.).r;t*=1.+w*(1.3*texture(N,uv*431.).r+1.1*texture(N,uv*1777.).r-1.2);o=vec4(mix(enc(mix(K,t,g)*L),SKY,F.x)*F.y,1.);}"},
// a body. a.w: which limb. n.w: how far down it. i: where, yaw. q: up, how much it sways. fx: white, size, jaw, size. m: crouch, beat, bend, how much in the air. f: how far each foot is from its place. J: hip, knee and foot of every leg. A leg is two stiff bones that bend at the knee so the foot gets there
{VS "layout(location=0)in vec4 a;layout(location=1)in vec4 n;layout(location=2)in vec4 c;layout(location=3)in vec4 i;layout(location=4)in vec4 q;layout(location=6)in vec4 k;layout(location=7)in vec4 fx;layout(location=8)in vec4 m;layout(location=9)in vec4 f0;layout(location=10)in vec4 f1;layout(location=11)in vec4 f2;layout(location=12)in vec4 f3;layout(location=13)in vec4 f4;layout(location=14)in vec4 f5;uniform vec4 U;uniform vec4 J[24];out vec3 K,Q;out vec2 F;out float Z;\n" TONE
"vec3 tn(vec3 v,vec3 a,vec3 b){vec3 c=cross(a,b);return v+cross(c,v)+cross(c,cross(c,v))/(1.0001+dot(a,b));}\
void main(){int l=int(a.w);vec3 p=a.xyz/2048.,N=n.xyz;float S=(fx.y*65280.+fx.w*255.)/65535.;S*=S*128.;Q=p;Z=S;\
float B=m.z*2.-1.,A=m.w,go=max(0.,q.w),beat=6.2832*m.y,T=U.x/(1.+S*.12)+k.a*40.,big=step(.5,S);\
float back=smoothstep(.3,3.4,p.z),fore=smoothstep(-.7,-2.3,p.z),dy=-m.x*mix(.42,.2,big)+(abs(sin(beat))-.5)*.09*go*(1.-A)*big;\
if(l>0&&l<9){int j=(l-1)*3;vec4 f[6]=vec4[6](f0,f1,f2,f3,f4,f5);vec3 H=J[j].xyz,E=J[j+1].xyz,G=J[j+2].xyz,o=vec3(f[j>>2][j&3],f[(j+1)>>2][(j+1)&3],f[(j+2)>>2][(j+2)&3])*4.,h=H+vec3(0.,dy,0.),D=G+o-h;\
float a1=length(E-H),a2=length(G-E),d=max(length(D),.05),st=max(1.,d/(a1+a2)*1.002);a1*=st;a2*=st;d=max(d,abs(a1-a2)+.02);vec3 u=normalize(D),v=normalize(G-H),w=E-H;w-=v*dot(w,v);w=tn(w,v,u);w=normalize(w-u*dot(w,u));\
float x=(a1*a1-a2*a2+d*d)/(2.*d),y=sqrt(max(0.,a1*a1-x*x));vec3 e=h+u*x+w*y,g=h+u*d,b0=normalize(E-H),b1=normalize(G-E),c0=normalize(e-h),c1=normalize(g-e);\
float t=smoothstep(.44,.56,n.w),r=smoothstep(.0,.14,n.w);vec3 P=mix(h+tn(p-H,b0,c0)*st,e+tn(p-E,b1,c1)*st,t);N=normalize(mix(N,mix(tn(N,b0,c0),tn(N,b1,c1),t),r));p=mix(p+vec3(0.,dy,0.),P,r);}\
else{if(l==9){float o=fx.z*n.w;p.y-=o*.5;p.z+=o*fx.z*.18;}else if(p.z<-1.2)p.y+=fx.z*.22*fore*big;\
p.x+=back*back*(sin(beat-p.z*1.1)*.5*go+sin(T*1.7-p.z)*.12)-(back*1.1-fore*.55)*B*big;p.y+=dy+back*back*(sin(T*1.1-p.z*.8)*.07+A*.5);p*=1.+.012*sin(T*2.);}\
vec3 y=normalize(q.xyz),z=vec3(sin(i.w),0.,cos(i.w));z=normalize(z-y*dot(z,y));mat3 M=mat3(cross(y,z),y,z);N=M*N;\
vec3 t=k.rgb;t=mix(vec3(dot(t,vec3(.3,.5,.2))),t,.8);vec3 b=mix(c.rgb,c.rgb*t,c.a);b*=b;K=enc(b*lit(N)*(.72+.28*smoothstep(-1.2,.5,p.y)));K=mix(K,vec3(1.),fx.x);gl_Position=place(M*p*S+i.xyz,F);F.x*=1.-min(.72,max(0.,S-1.)*.05);K=mix(K,SKY,F.x)*F.y;}",
FS "in highp vec3 Q;in vec3 K;in vec2 F;in float Z;out vec4 o;\
float h3(highp vec3 p){p=fract(p*.3183+.1);p*=17.;return fract(p.x*p.y*p.z*(p.x+p.y+p.z));}\
float ns(highp vec3 x){highp vec3 i=floor(x),f=fract(x);f=f*f*(3.-2.*f);return mix(mix(mix(h3(i),h3(i+vec3(1,0,0)),f.x),mix(h3(i+vec3(0,1,0)),h3(i+vec3(1,1,0)),f.x),f.y),mix(mix(h3(i+vec3(0,0,1)),h3(i+vec3(1,0,1)),f.x),mix(h3(i+vec3(0,1,1)),h3(i+vec3(1,1,1)),f.x),f.y),f.z);}\
void main(){vec3 k=K;if(Z>3.){highp vec3 w=fwidth(Q);highp float D=max(w.x,max(w.y,w.z)),e=7.;for(int j=0;j<3;j++){float a=1.-smoothstep(.12,.5,D*e);if(a>0.)k*=1.+a*(ns(Q*e)-.5)*.42;e*=5.;if(e>2.5*Z)break;}k=mix(k,K,F.x);}o=vec4(k,1.);}"},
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
static struct{u32 id;i32 VP,Cam,R,U,M,Q,J;}P[NPROG];
typedef struct{V3 p;float yaw;i16 q[4];u8 c[4],fx[4],m[4];i16 f[24];}BI;typedef struct{V3 p;float s;u8 c[4];}TI;
#define MAXSPR 5000
#define NEARS 36
#define MIDS 110
#define BODY 12 // parts: four bodies, three finenesses
#define TUFTS 3000
#define DETS 900
#define TREES 500
#define MAXB 2600
static struct{BI b[MAXB];TI t[TREES],g[TUFTS],d[3][DETS];Spr s[MAXSPR];}FX;static int nd[3];static u32 dvb,vdt[3];static int dn[3];static BI BT_[MAXB];static u8 bk[MAXB];static int nb_[BODY],nn,nf,no,nt,ng,ns;
#define MAXQ 6000
UV_ UQ[MAXQ*4];int nuq;
static u32 cvb,cib,vco[16];static u32 vao[24],vb,ib,sb,ub,ui_i,vfx[3],vbo_[BODY],vui,tex[3];
#define OFF(x) ((const void*)(unsigned long)(x))
static void attr(int l,int n,int ty,int nrm,int st,unsigned long o,int dv){glEnableVertexAttribArray(l);glVertexAttribPointer(l,n,ty,nrm,st,OFF(o));if(dv)glVertexAttribDivisor(l,1);}
static void corners(int part){unsigned long o=W_.part[part].v*16;glBindBuffer(G_ARRAY,vb);attr(0,4,G_SHORT,0,16,o,0);attr(1,4,G_BYTE,1,16,o+8,0);attr(2,4,G_UBYTE,1,16,o+12,0);glBindBuffer(G_ELEM,ib);}
static void param(int mip,int wrap,int mag){glTexParameteri(G_TEX,0x2801,mip?0x2703:0x2601);glTexParameteri(G_TEX,0x2800,mag);glTexParameteri(G_TEX,0x2802,wrap?0x2901:0x812F);glTexParameteri(G_TEX,0x2803,wrap?0x2901:0x812F);}
void d_init(void){w_init();
  for(int i=0;i<NPROG;i++){u32 p=P[i].id=glCreateProgram();for(int k=0;k<2;k++){u32 s=glCreateShader(k?0x8B30:0x8B31);glShaderSource(s,1,&SRC[i][k],0);glCompileShader(s);glAttachShader(p,s);}glLinkProgram(p);}
  for(int i=0;i<NPROG;i++){u32 p=P[i].id;glUseProgram(p);P[i].VP=glGetUniformLocation(p,"VP");P[i].Cam=glGetUniformLocation(p,"Cam");P[i].R=glGetUniformLocation(p,"R");P[i].U=glGetUniformLocation(p,"U");P[i].M=glGetUniformLocation(p,"M");P[i].Q=glGetUniformLocation(p,"Q");P[i].J=glGetUniformLocation(p,"J");i32 l;if((l=glGetUniformLocation(p,"T"))>=0)glUniform1i(l,0);if((l=glGetUniformLocation(p,"N"))>=0)glUniform1i(l,1);if((l=glGetUniformLocation(p,"A"))>=0)glUniform1i(l,2);}
  glGenBuffers(1,&vb);glGenBuffers(1,&ib);glGenBuffers(1,&sb);glGenBuffers(1,&ub);glGenBuffers(1,&ui_i);glGenVertexArrays(24,vao);glGenVertexArrays(3,vfx);glGenVertexArrays(BODY,vbo_);glGenVertexArrays(1,&vui);glBindVertexArray(vao[0]);
  glBindBuffer(G_ARRAY,vb);glBufferData(G_ARRAY,W_.nvtx*16,W_.vtx,G_STATIC);glBindBuffer(G_ELEM,ib);glBufferData(G_ELEM,W_.nidx*2,W_.idx,G_STATIC);
  int np=W_.npart-2-BODY;for(int i=0;i<np;i++){glBindVertexArray(vao[i]);corners(i);}
// the same ground in squares of 5 m, for what is far from someone big: 16 pieces like the fine one
  {typedef struct{i16 p[4];i8 n[4];u8 c[4];}CV;static CV cv[16*289];static u16 ci[1536];int k=0;for(int x=0;x<16;x++)for(int z=0;z<16;z++){int a=z*17+x,q[6]={a,a+17,a+1,a+1,a+17,a+18};for(int i=0;i<6;i++)ci[k++]=q[i];}
    for(int i=0;i<16;i++){const Part*p=W_.part+i;for(int j=0;j<289;j++){float x=p->ox+(j%17-8)*5,z=p->oz+(j/17-8)*5;V3 n;float h=ground(x,z,&n);int in=pitAt(x,z,-1)>=0;if(in)h-=30;cv[i*289+j]=(CV){{(j%17-8)*640,h*128,(j/17-8)*640,0},{n.x*127,n.y*127,n.z*127,0},{20,14,10,in?255:0}};}}
    glGenBuffers(1,&cvb);glGenBuffers(1,&cib);glGenVertexArrays(16,vco);for(int i=0;i<16;i++){glBindVertexArray(vco[i]);glBindBuffer(G_ARRAY,cvb);if(!i)glBufferData(G_ARRAY,sizeof cv,cv,G_STATIC);unsigned long o=i*289*16;attr(0,4,G_SHORT,0,16,o,0);attr(1,4,G_BYTE,1,16,o+8,0);attr(2,4,G_UBYTE,1,16,o+12,0);glBindBuffer(G_ELEM,cib);if(!i)glBufferData(G_ELEM,sizeof ci,ci,G_STATIC);}}
// pebble, mushroom, flower: turned on a lathe, one unit high
  {typedef struct{i16 p[4];i8 n[4];u8 c[4];}CV;static CV dv[2400];int k=0;static int d0[3];
#define P_(X,Y,Z,I,R_,G_,B_) dv[k++]=(CV){{(X)*4096,(Y)*4096,(Z)*4096,(I)?4:0},{0},{R_,G_,B_,255}}
    for(int t=0;t<3;t++){d0[t]=k;static const float A[3][9][3]={{{.55f,-.6f,1},{1,-.1f,1},{.85f,.45f,1},{.4f,.8f,1},{0,.86f,1},{-1}},{{.09f,0,0},{.07f,.55f,0},{.34f,.7f,0},{.36f,.76f,1},{.3f,.9f,1},{.16f,.98f,1},{0,1,1},{-1}},{{.018f,0,2},{.012f,.93f,2},{.07f,.93f,3},{.06f,.97f,3},{0,.985f,3},{-1}}};int S=t==0?7:t==1?9:5;
      for(int q=0;A[t][q+1][0]>=0;q++)for(int i=0;i<S;i++){const float*a=A[t][q],*b=A[t][q+1];float g0=i*2*PI/S,g1=(i+1)*2*PI/S,j0=t?1:1+.22f*msin(i%S*2.4f+q),j1=t?1:1+.22f*msin((i+1)%S*2.4f+q),j2=t?1:1+.22f*msin(i%S*2.4f+q+1),j3=t?1:1+.22f*msin((i+1)%S*2.4f+q+1);int I=b[2]==1,m=b[2];u8 R=m==2?92:m==3?245:236,G=m==2?140:m==3?190:226,B=m==2?60:m==3?60:204;
        V3 v[4]={{a[0]*mcos(g0)*j0,a[1],a[0]*msin(g0)*j0},{a[0]*mcos(g1)*j1,a[1],a[0]*msin(g1)*j1},{b[0]*mcos(g0)*j2,b[1],b[0]*msin(g0)*j2},{b[0]*mcos(g1)*j3,b[1],b[0]*msin(g1)*j3}};static const u8 o[6]={0,2,1,1,2,3};for(int w=0;w<6;w++)P_(v[o[w]].x,v[o[w]].y,v[o[w]].z,I,R,G,B);}
      if(t==2)for(int i=0;i<7;i++){float g=i*2*PI/7,h=.36f;V3 c=V(mcos(g)*.05f,.95f,msin(g)*.05f),a=V(mcos(g-h)*.2f,1,msin(g-h)*.2f),b=V(mcos(g+h)*.2f,1,msin(g+h)*.2f),e=V(mcos(g)*.27f,.96f,msin(g)*.27f);V3 T[12]={c,b,a,a,b,e,c,a,b,b,a,e};for(int w=0;w<12;w++)P_(T[w].x,T[w].y,T[w].z,1,0,0,0);}
      if(t==1)for(int i=0;i<6;i++){float g=i*1.05f,r=i&1?.2f:.29f,y=i&1?.965f:.9f,s=.05f;V3 u=V(-msin(g),0,mcos(g)),n=norm(V(mcos(g),i&1?2.2f:.9f,msin(g))),w=cross(n,u),c=add(V(mcos(g)*r,y,msin(g)*r),mul(n,.02f));V3 T[6]={add(c,mul(u,s)),add(c,mul(w,-s)),add(c,mul(u,-s)),add(c,mul(u,s)),add(c,mul(u,-s)),add(c,mul(w,s))};V3 q=cross(sub(T[1],T[0]),sub(T[2],T[0]));int f=dot(q,n)<0;for(int z=0;z<6;z+=3)for(int y_=0;y_<3;y_++){V3 p=T[z+(f?2-y_:y_)];P_(p.x,p.y,p.z,0,250,246,236);}}
      dn[t]=k-d0[t];}
    for(int i=0;i<k;i+=3){V3 a=V(dv[i].p[0],dv[i].p[1],dv[i].p[2]),b=V(dv[i+1].p[0],dv[i+1].p[1],dv[i+1].p[2]),c=V(dv[i+2].p[0],dv[i+2].p[1],dv[i+2].p[2]),n=norm(cross(sub(b,a),sub(c,a)));for(int q=0;q<3;q++){dv[i+q].n[0]=n.x*127;dv[i+q].n[1]=n.y*127;dv[i+q].n[2]=n.z*127;}}
    glGenBuffers(1,&dvb);glGenVertexArrays(3,vdt);for(int t=0;t<3;t++){glBindVertexArray(vdt[t]);glBindBuffer(G_ARRAY,dvb);if(!t)glBufferData(G_ARRAY,k*16,dv,G_STATIC);unsigned long o=d0[t]*16;attr(0,4,G_SHORT,0,16,o,0);attr(1,4,G_BYTE,1,16,o+8,0);attr(2,4,G_UBYTE,1,16,o+12,0);glBindBuffer(G_ARRAY,sb);o=__builtin_offsetof(__typeof__(FX),d)+t*sizeof FX.d[0];attr(3,4,G_FLOAT,0,20,o,1);attr(4,4,G_UBYTE,1,20,o+16,1);}}
#define F_(x) __builtin_offsetof(__typeof__(FX),x)
  for(int k=0;k<BODY;k++){glBindVertexArray(vbo_[k]);corners(np+k);for(int j=3;j<15;j++)if(j!=5){glEnableVertexAttribArray(j);glVertexAttribDivisor(j,1);}}
  for(int k=0;k<2;k++){glBindVertexArray(vfx[k]);corners(np+BODY+k);glBindBuffer(G_ARRAY,sb);unsigned long o=k?F_(g):F_(t);attr(3,4,G_FLOAT,0,20,o,1);attr(4,4,G_UBYTE,1,20,o+16,1);}
  glBindVertexArray(vfx[2]);glBindBuffer(G_ARRAY,sb);{unsigned long o=F_(s);attr(3,4,G_FLOAT,0,40,o,1);attr(4,4,G_FLOAT,0,40,o+16,1);attr(6,4,G_UBYTE,1,40,o+32,1);attr(7,4,G_UBYTE,1,40,o+36,1);}
  glBindVertexArray(vui);glBindBuffer(G_ARRAY,ub);attr(0,2,G_FLOAT,0,16,0,0);attr(1,2,G_USHORT,0,16,8,0);attr(2,4,G_UBYTE,1,16,12,0);{static u16 q[MAXQ*6];for(int i=0;i<MAXQ;i++){static const u8 o[6]={0,1,2,2,1,3};for(int k=0;k<6;k++)q[i*6+k]=i*4+o[k];}glBindBuffer(G_ELEM,ui_i);glBufferData(G_ELEM,sizeof q,q,G_STATIC);}
  glGenTextures(3,tex);glActiveTexture(0x84C0);glBindTexture(G_TEX,tex[0]);{static const u8 g[4]={127,166,80,255};glTexImage2D(G_TEX,0,0x1908,1,1,0,0x1908,G_UBYTE,g);param(0,1,0x2601);}h_ground(tex[0]);
  // grain for the ground, soft and without a seam
  {static u8 z[128*128];u32 r=7;for(int i=0;i<128*128;i++)z[i]=rnd_u(&r)*255;for(int k=0;k<2;k++)for(int y=0;y<128;y++)for(int x=0;x<128;x++){int i=y*128+x;z[i]=(z[i]*2+z[y*128+(x+1)%128]+z[(y+1)%128*128+x])/4;}glActiveTexture(0x84C1);glBindTexture(G_TEX,tex[1]);glTexImage2D(G_TEX,0,0x8229,128,128,0,0x1903,G_UBYTE,z);glGenerateMipmap(G_TEX);param(1,1,0x2601);}
  glActiveTexture(0x84C2);glBindTexture(G_TEX,tex[2]);glTexImage2D(G_TEX,0,0x8229,1024,512,0,0x1903,G_UBYTE,W_.font);glGenerateMipmap(G_TEX);param(1,0,0x2601);glActiveTexture(0x84C0);
  glClearColor(.663,.827,.918,1);glEnable(G_CULL);glBlendFunc(1,0x303);}
// ---- camera
void camera_(void){float a=C.w/C.h,f=1/mtan(C.fov*DEG/2),N=.15f*C.vf*C.vf,Z=700*C.vf,sy=msin(C.yaw),cy=mcos(C.yaw),sp=msin(C.pit),cp=mcos(C.pit);V3 r=V(cy,0,-sy),u=V(sy*sp,cp,cy*sp),b=V(sy*cp,-sp,cy*cp);float A=(Z+N)/(N-Z),B=2*Z*N/(N-Z),fx=f/a;if(a<1)fx=f,f=f*a;float*m=C.VP;
  m[0]=r.x*fx;m[4]=r.y*fx;m[8]=r.z*fx;m[12]=0;m[1]=u.x*f;m[5]=u.y*f;m[9]=u.z*f;m[13]=0;m[2]=b.x*A;m[6]=b.y*A;m[10]=b.z*A;m[14]=B;m[3]=-b.x;m[7]=-b.y;m[11]=-b.z;m[15]=0;C.fw=mul(b,-1);
  for(int i=0;i<5;i++){float*q=C.f[i],s=i&1?-1:1;int k=i>>1;for(int j=0;j<4;j++)q[j]=i<4?m[3+j*4]+s*m[k+j*4]:m[3+j*4];float l=sq(q[0]*q[0]+q[1]*q[1]+q[2]*q[2]);for(int j=0;j<4;j++)q[j]/=l;}}
static float bend(float x,float z){float d=mx(0,sq(x*x+z*z)-95*C.vf);return d*d*.0011f/C.vf;}
static int vis(V3 p,float r){float b=bend(p.x,p.z);for(int i=0;i<5;i++)if(C.f[i][0]*p.x+C.f[i][1]*(p.y-b)+C.f[i][2]*p.z<-r)return 0;return 1;}
// x and y on the screen, z: how far. z<=0: behind you
V3 d_screen(V3 p){const float*m=C.VP;p.y-=bend(p.x,p.z);float w=m[3]*p.x+m[7]*p.y+m[11]*p.z,x=m[0]*p.x+m[4]*p.y+m[8]*p.z,y=m[1]*p.x+m[5]*p.y+m[9]*p.z;if(w<.1f)return V(0,0,-1);return V((x/w*.5f+.5f)*C.w,(.5f-y/w*.5f)*C.h,w);}
void spr(V3 p,float s,V3 a,int k,const u8*c,int al,int tile,int add_){if(ns>=MAXSPR)return;FX.s[ns++]=(Spr){p,s,a,k,{c[0],c[1],c[2],al},tile,add_*255,{0,0}};}
static void use(int i){glUseProgram(P[i].id);if(P[i].VP>=0)glUniformMatrix4fv(P[i].VP,1,0,C.VP);if(P[i].Cam>=0)glUniform4f(P[i].Cam,C.cam.x,C.cam.y,C.cam.z,C.vf);}
static void inst(int k,int n){const Part*p=W_.part+W_.npart-2+k;if(!n)return;glBindVertexArray(vfx[k]);glDrawElementsInstanced(G_TRI,p->ni,G_USHORT,OFF(p->i*2),n);C.draws++;C.tris+=p->ni/3*n;}
// the bodies, sorted by shape
static void bodies(void){int n=0,J=-1;glUniform4f(P[P_BALL].U,C.t,0,0,0);glBindBuffer(G_ARRAY,sb);for(int k=0;k<BODY;k++){if(!nb_[k])continue;const Part*p=W_.part+W_.npart-2-BODY+k;glBindVertexArray(vbo_[k]);unsigned long o=n*sizeof(BI);const int S=sizeof(BI);glVertexAttribPointer(3,4,G_FLOAT,0,S,OFF(o));glVertexAttribPointer(4,4,G_SHORT,1,S,OFF(o+16));for(int j=0;j<3;j++)glVertexAttribPointer(6+j,4,G_UBYTE,1,S,OFF(o+24+j*4));for(int j=0;j<6;j++)glVertexAttribPointer(9+j,4,G_SHORT,1,S,OFF(o+36+j*8));if(k/3!=J){J=k/3;glUniform4fv(P[P_BALL].J,24,W_.leg+J*96);}glDrawElementsInstanced(G_TRI,p->ni,G_USHORT,OFF(p->i*2),nb_[k]);n+=nb_[k];C.draws++;C.tris+=p->ni/3*nb_[k];}}
// how far full and middling shapes reach: closer when it is crowded, so the nearest always get them
static float Rn=48,Rm=100;static float reach(float r,int want,int cap,float most){return want>cap?r*.93f:want<cap*3/4?mn(most,r*1.03f):r;}
// the feet of those near: a foot that stands stays where it is in the world. It lifts when its turn comes, or when the body got too far from it, and comes down ahead of where the body goes. id: player, or NP + prey
#define NFEET 64
typedef struct{int id;u32 fr;float ph,yaw;struct{V3 p,o;float u;u8 done;}f[8];}Feet;static Feet FT[NFEET];static u32 fr_;static float ft_,fdt;
static void legs(BI*B,int id,int st,V3 p,float yaw,V3 U,V3 v,V3 car,float air,float ph,int near,int ride,float Z){const float*L=W_.leg+st*96,*w=WALK[st];int n=st?4:8;float hv=sq(v.x*v.x+v.z*v.z),D=w[1];Feet*F=0;zero(B->f,sizeof B->f);
  if(near){Feet*e=0;for(int k=0;k<NFEET;k++){if(FT[k].id==id+1){F=FT+k;break;}if(!e&&FT[k].fr+1<fr_)e=FT+k;}if(!F&&e){F=e;F->id=id+1;F->fr=0;}}
  if(!F){for(int k=0;k<n;k++){float c=ph+((k&1^k>>1&1)?.5f:0)+(st>1&&k>1?.25f:0),z,h=0;c-=ifl(c);if(c<D)z=c/D-.5f;else{float u=(c-D)/(1-D);z=.5f-u*u*(3-2*u);h=msin(PI*u);}float g=mn(1,hv/(6*Z)),y=h*w[2]*g+air*.5f;B->f[k*3+1]=y*8191;B->f[k*3+2]=(z*2*w[0]*g*(1-air)+air*(L[k*12+10]<-.3f?-.5f:.35f))*8191;}return;}
  V3 z=V(msin(yaw),0,mcos(yaw));z=norm(sub(z,mul(U,dot(z,U))));V3 x=cross(U,z);int new=F->fr+1<fr_;float ty=new||fdt<=0?0:fab(ang(yaw-F->yaw))/fdt,ve=hv+ty*Z*1.1f,cy=ve*D/(2*w[0]*Z);F->fr=fr_;F->yaw=yaw;V3 vd=hv>.01f?mul(V(v.x,0,v.z),1/hv):V(0,0,0);int mv=ve>1.2f*Z,up=0;F->ph+=cy*fdt;F->ph-=ifl(F->ph);
  float rate=mv?mx(cy/(1-D),.5f/w[3]):1/w[3];for(int k=0;k<n;k++)if(F->f[k].u>=0)up|=1<<(k&1^k>>1&1);
  for(int k=0;k<n;k++){__typeof__(F->f[0])*f=F->f+k;const float*r=L+k*12+8;int gp=k&1^k>>1&1;V3 R=add(add(mul(x,r[0]*Z),mul(U,r[1]*Z)),mul(z,r[2]*Z));
    if(!ride&&air<.6f){float X=wr(p.x+R.x),Q=wr(p.z+R.z);if(pitAt(X,Q,0)<0)R.y=cl((Z<2?ground(X,Q,0):hfast(X,Q))+(BR+r[1])*Z-p.y,R.y-.7f*Z,R.y+.7f*Z);}
    V3 q=wv(f->p,p);if(new||dot(q,q)>25*Z*Z){q=R;f->u=-1;f->done=0;}q=add(q,mul(car,fdt));
    V3 to=add(R,mul(vd,w[0]*Z*mn(1,hv/(4*Z))));float c=F->ph+(gp?.5f:0)+(st>1&&k>1?.25f:0);c-=ifl(c);if(c<D)f->done=0;V3 e=sub(q,R);float er=sq(e.x*e.x+e.z*e.z)/Z;
    if(f->u<0){int lift=mv?(c>=D&&!f->done)||er>1.7f*w[0]:er>.16f&&!(up&~(1<<gp));if(lift){f->u=0;f->done=1;f->o=wrap(add(p,q));up|=1<<gp;}else if(!ride&&er<3)q.y+=(R.y-q.y)*mn(1,fdt*20);}
    if(f->u>=0){f->u+=fdt*rate;float u=mn(1,f->u),s=u*u*(3-2*u);V3 o=add(wv(f->o,p),mul(car,fdt));q=lerp3(o,add(to,mul(v,mn(.2f,(1-u)/rate))),s);if(u<1)q.y+=msin(PI*u)*w[2]*Z*mn(1,.45f+er*.6f);else f->u=-1;f->o=wrap(add(f->o,mul(car,fdt)));}
    f->p=wrap(add(p,q));if(air>.02f){V3 a=add(R,add(mul(U,.5f*Z),mul(z,(r[2]<-.3f?-.5f:.35f)*Z)));q=lerp3(q,a,mn(1,air*1.4f));if(air>.7f){f->p=wrap(add(p,q));f->u=-1;}}
    float l[3]={dot(q,x)/Z-r[0],dot(q,U)/Z-r[1],dot(q,z)/Z-r[2]};for(int a=0;a<3;a++)B->f[k*3+a]=cl(l[a],-3.9f,3.9f)*8191;}}
static void balls(void){fdt=cl(C.t-ft_,0,.1f);ft_=C.t;fr_++;int N=0,wn=0,wm=0;nn=nf=no=0;zero(nb_,sizeof nb_);static const u8 K0[4]={0,0,0,0},PINK[4]={236,96,120,0},DUST[4]={196,170,124,0};
  for(int i=0;i<C.np&&N<MAXB-500;i++){Look*A=C.a+i,*B=C.b+i;const Ball*b=C.m.b+i;if(!B->on)continue;V3 p=A->on?add(B->p,mul(wv(A->p,B->p),1-C.al)):B->p,r=rel(p);float Z=b->s;if(Z<1)r.y+=.05f*(1-Z)*mn(1,Z*4);float d=len(r);if(d>330*C.vf+Z*12||(i!=C.view&&d<1.45f*Z))continue;
    int over=pitAt(p.x,p.z,-.5f)>=0;if(d<110*mx(C.vf,Z*.6f)&&!over){V3 n;float g=ground(p.x,p.z,&n),h=p.y-g;if(h>.5f*Z&&h<40*Z){float s=(1.35f+h/Z*.04f)*Z,a=(i==C.view?165:140)*mx(0,1-h/40/Z);spr(sub(r,V(0,h-.07f*mn(1,Z)-d*.004f-mx(0,Z-1)*.12f,0)),s*1.35f,n,1,K0,a,2,0);}}
    float t=A->on?C.al:1,yw=A->yaw+ang(B->yaw-A->yaw)*t,jaw=0;V3 U=norm(lerp3(A->up,B->up,t)),f=look(yw,0);f=norm(sub(f,mul(U,dot(f,U))));V3 mo=add(r,add(mul(f,1.75f*Z),mul(U,.12f*Z)));
    if(b->pw==1)jaw=.35f+.65f*b->pc+.05f*msin(C.t*50)*b->pc;else if(b->pw==2)jaw=1-sstep(.1f,.2f,b->pt);
    // the tongue
    if(b->r.k&&(d<140*mx(1,Z)||i==C.view)){jaw=mx(jaw,.6f);V3 q=b->r.k==ROPE_BALL?C.b[b->r.o].p:b->r.big>=0?add(C.b[b->r.big].p,b->r.off):b->r.p,e=sub(rel(q),mo);float k=cl(b->r.t/.1f,.1f,1);if(d<250*C.vf&&vis(mul(add(mo,rel(q)),.5f),len(e)*.5f+1)){spr(mo,.12f*Z+d*.0008f,mul(e,k),2,PINK,255,3,0);spr(add(mo,mul(e,k)),.34f*Z,V(0,0,0),0,PINK,255,0,0);}}
    if(!vis(r,3.6f*Z))continue;
    float dz=d/Z;wn+=dz<Rn;wm+=dz>=Rn&&dz<Rm;int lod=dz<Rn&&nn<NEARS?0:dz<Rm&&nf<MIDS?1:2;*(lod?lod>1?&no:&nf:&nn)+=1;u32 z16=sq(cl(Z/128,0,1))*65535;const u8*c=colr(i);int safe=C.m.t<b->safeT;u8 fl=mx(cl(B->fl,0,1)*230,safe?(msin(C.t*14)*.5f+.5f)*110:0);
    float ph=B->ph-A->ph;ph=A->ph+(ph-ifl(ph+.5f))*t;ph-=ifl(ph);int k=(b->st&3)*3+lod;bk[N]=k;nb_[k]++;
    int rd=C.m.t<b->rideT;BI*I=BT_+N++;*I=(BI){r,yw,{U.x*32767,U.y*32767,U.z*32767,B->st*32767},{c[0],c[1],c[2],i*37&255},{fl,z16>>8,cl(jaw,0,1)*255,z16&255},{cl(lerp(A->du,B->du,t),0,1)*255,ph*255,B->bend*127+128,B->air*255}};
    legs(I,i,b->st&3,p,yw,U,rd?sub(b->v,b->rv):b->v,rd?b->rv:V(0,0,0),lerp(A->air,B->air,t),ph,!lod,rd,Z);
    if(C.grow&&i!=C.view&&b->st&&Z>1.3f*C.m.b[C.view].s&&d<40*Z+30){static const u8 WK[4]={255,50,84,0};float u=.5f+.5f*msin(C.t*6);V3 q=add(r,add(mul(f,-1.35f*Z),mul(U,-.1f*Z)));/* seen from behind it lies over the tail */if(dot(f,r)>.3f*d)q=mul(q,mx(.2f,1-1.7f*Z/d));spr(q,.55f*Z,V(0,0,0),0,WK,110+90*u,2,0);spr(q,(.3f+.05f*u)*Z,V(0,0,0),0,WK,230,1,0);}
    if(safe&&d<120*Z)spr(r,2.2f*Z,V(0,0,0),0,c,70,1,0);
    if(b->boosting&&b->ground&&d<150*Z){V3 q=add(r,add(mul(f,-1.6f*Z),mul(U,-.9f*Z)));spr(q,(.6f+.25f*msin(C.t*31+i))*Z,V(0,0,0),0,DUST,90,2,0);}}
  // prey: the same bodies, small and in the colours of the ground
  static const u8 SH[4]={0,0,1,2},DR[5][4]={{176,140,96},{150,150,110},{196,172,132},{128,112,92},{168,120,92}};if(C.grow)for(int k=0;k<C.m.npr&&N<MAXB;k++){const Prey*p=C.m.prey+k;if(!p->on)continue;float Z=PS[p->k],q=(1-C.al)*DT*p->v,x=p->x+msin(p->yaw)*q,z=p->z+mcos(p->yaw)*q;V3 r=rel(V(x,C.cam.y,z));float d=sq(r.x*r.x+r.z*r.z);if(d>330*C.vf+Z*12||d>330*Z+4)continue;V3 n;r.y=ground(x,z,&n)+BR*Z-C.cam.y;if(!vis(r,3*Z))continue;
    int lod=d<26*Z&&nn<NEARS?0:d<100*Z&&nf<MIDS?1:2;*(lod?lod>1?&no:&nf:&nn)+=1;u32 z16=sq(cl(Z/128,0,1))*65535;int s=SH[p->k]*3+lod;bk[N]=s;nb_[s]++;const u8*c=DR[p->sd%5];BI*I=BT_+N++;*I=(BI){r,p->yaw,{n.x*32767,n.y*32767,n.z*32767,mn(1,p->v/(PS[p->k]*20))*32767},{c[0],c[1],c[2],p->sd},{0,z16>>8,0,z16&255},{0,p->ph*255,128,0}};
    legs(I,NP+k,SH[p->k],V(x,r.y+C.cam.y,z),p->yaw,n,mul(look(p->yaw,0),p->v),V(0,0,0),0,p->ph,!lod,0,Z);
    if(d<60*Z)spr(add(r,V(0,-(BR-.08f)*Z,0)),1.7f*Z,n,1,K0,130,2,0);}
  int at[BODY],n=0;for(int k=0;k<BODY;k++)at[k]=n,n+=nb_[k];for(int i=0;i<N;i++)FX.b[at[bk[i]]++]=BT_[i];
  Rn=reach(Rn,wn,NEARS,42);Rm=mx(Rn,reach(Rm,wm,MIDS,90));}
static void scraps(void){if(!C.grow)return;static const u8 GO[3][4]={{206,226,96,0},{255,150,70,0},{232,84,84,0}},MEAT[4]={206,62,58,0},K0[4]={0,0,0,0};float z=C.m.b[C.view].s,far=z<.3f?26:z<2?70:mn(700,60*sq(z)*1.2f);const Ball*vb=C.m.b+C.view;for(int k=0;k<NORB;k++){const Orb*o=C.m.orb+k;if(!eats(vb,o->v)||ns>MAXSPR-900)continue;V3 r=wv(V(o->x,o->y,o->z),C.cam);float d2=r.x*r.x+r.z*r.z;if(d2>far*far)continue;float R=mx(o->v<2?.045f:.05f*mpow(o->v,.72f),.05f*mn(z,20));r.y+=R*1.5f+.3f*R*msin(C.t*3+k);if(!vis(r,R))continue;float d=sq(d2),a=cl((far-d)*.06f,0,1)*(k>=NWORB?cl(o->t-C.m.t,0,1):1);const u8*c=o->c<0?GO[o->v>30?2:o->v>2]:MEAT;spr(r,R*1.35f,V(0,0,0),0,K0,150*a,0,0);spr(mul(r,.998f),R,V(0,0,0),0,c,255*a,0,0);spr(mul(r,.997f),R*.4f,V(0,0,0),0,(const u8[4]){255,255,255,0},200*a,0,0);}}
static void plants(void){nt=ng=0;for(int i=0;i<W_.nst;i++){const Still*s=W_.st+i;if(s->t!=0)continue;V3 R=twv(V(s->x,s->y,s->z),C.cam);int w=C.vf>1.2f?2:1;for(int a=-w;a<=w;a++)for(int b=-w;b<=w;b++){if(nt>=TREES)break;V3 r=V(R.x+a*TS,R.y,R.z+b*TS);if(r.x*r.x+r.z*r.z>330*330*C.vf*C.vf||!vis(add(r,V(0,4,0)),6)||gone_(&C.m,C.cam.x+r.x,C.cam.z+r.z,i))continue;FX.t[nt++]=(TI){r,s->h/8/2048,{255,255,255,255}};}}
  // grass. For the small it is a forest, in meadows, and it makes way for the camera
  float vs_=C.m.b[C.view].s;int tiny=C.grow&&vs_<TINY,mini=tiny&&vs_<.3f;float c=mini?.4f:tiny?1:3,far=mini?12.8f:tiny?31:39;int N=tiny?32:13,X=ifl(C.cam.x/c),Z=ifl(C.cam.z/c);if(C.grow&&vs_>5)N=-1;for(int a=-N;a<=N;a++)for(int b=-N;b<=N;b++){if(ng>=TUFTS)break;u32 h=((X+a+4096)*7919u^(Z+b+4096)*104729u)*2654435761u;h^=h>>15;float x=(X+a+(h&255)/256.f)*c,z=(Z+b+(h>>8&255)/256.f)*c,dx=x-C.cam.x,dz=z-C.cam.z,d=sq(dx*dx+dz*dz);if(d>far||(W_.sf[((int)((tw(z)+160)*.4f)&127)*128+((int)((tw(x)+160)*.4f)&127)]&3)!=3||pitAt(x,z,tiny?1:7)>=0)continue;u8 k=h>>16&31;float s=.7f+k*.025f;
    if(tiny){float w=msin(x*.21f+1)*mcos(z*.17f)+.6f*msin(x*.07f-z*.11f);if(mini)s*=w<.25f?(h>>21&7)?.1f:.2f:.35f+.9f*mn(.9f,w-.2f);else s*=w<.05f?.4f:.6f+1.5f*mn(.8f,w);s*=mini?cl((d-.45f)*.6f,.05f,1):cl((d-3)*.3f,.12f,1);}V3 r=V(dx,hfast(x,z)-C.cam.y,dz);if(!vis(r,1.4f))continue;FX.g[ng++]=(TI){r,mn(1,(far-d)*.15f)*s/2048,{104+k,150+k,62+k/2,255}};}
  nd[0]=nd[1]=nd[2]=0;if(C.grow&&vs_<5){static const u8 CO[3][4][4]={{{168,160,150},{140,134,130},{186,172,150},{150,150,160}},{{214,64,50},{226,150,60},{190,90,150},{230,214,180}},{{255,214,70},{245,120,160},{250,250,250},{150,130,240}}};int X=ifl((C.cam.x+160)*.2f),Z=ifl((C.cam.z+160)*.2f),n=tiny?17:22;float far=n*5-3;for(int a=-n;a<=n;a++)for(int b=-n;b<=n;b++){__typeof__(W_.det[0])*D=W_.det+((X+a&63)*64+(Z+b&63));if(!D->t)continue;int t=D->t-1;V3 r=twv(V(D->x,D->y,D->z),C.cam);float d=sq(r.x*r.x+r.z*r.z);if(d>far||nd[t]>=DETS||!vis(add(r,V(0,1.5f,0)),2.5f))continue;
    // nothing between the eye and you
    {V3 e=twv(C.m.b[C.view].p,C.cam);float E=sq(e.x*e.x+e.z*e.z)+.01f,q=(r.x*e.x+r.z*e.z)/E;if(t&&q>-.2f&&q<E&&fab(r.x*e.z-r.z*e.x)<E*(.25f+D->h*.08f))continue;}const u8*k=CO[t][D->c];float s=(t?D->h:D->r)*mn(1,(far-d)*.1f);FX.d[t][nd[t]++]=(TI){r,s/4096,{k[0],k[1],k[2],255}};}
    // grit, and clover the size of a hat
    if(mini){int X=ifl(C.cam.x/.7f),Z=ifl(C.cam.z/.7f);for(int a=-20;a<=20;a++)for(int b=-20;b<=20;b++){u32 h=((X+a+9000)*50021u^(Z+b+9000)*7727u)*2654435761u;h^=h>>14;float x=(X+a+(h&255)/256.f)*.7f,z=(Z+b+(h>>8&255)/256.f)*.7f,dx=x-C.cam.x,dz=z-C.cam.z,d=sq(dx*dx+dz*dz);int sf=W_.sf[((int)((tw(z)+160)*.4f)&127)*128+((int)((tw(x)+160)*.4f)&127)]&3,t=sf==3&&(h>>16&3)?1+(h>>18&1):0;if(!sf&&h>>16&3||d>13.5f||d<.5f||nd[t]>=DETS||pitAt(x,z,.5f)>=0)continue;V3 r=V(dx,hfast(x,z)-C.cam.y,dz);if(!vis(r,.6f))continue;const u8*k=CO[t][h>>20&3];float s=(t==1?.1f+.012f*(h>>22&15):t?.25f+.02f*(h>>22&15):.012f+.003f*(h>>22&15))*mn(1,(13.5f-d)*.4f);FX.d[t][nd[t]++]=(TI){r,s/4096,{k[0],k[1],k[2],255}};}}}}
void d_frame(void){C.draws=C.tris=0;camera_();ns=0;balls();scraps();plants();
  for(int i=0;i<1024;i++){Puff*q=C.pf+i;if(q->t>=q->l)continue;V3 r=rel(q->p);if(!vis(r,q->s))continue;float k=q->t/q->l;spr(r,q->s*(1+q->gr*k),V(0,0,0),0,q->c,q->c[3]*(1-k),q->tile,q->add);}
  // ponds: out of these the cells climb
  if(C.grow)for(int i=0;i<W_.npond;i++){static const u8 WA[4]={46,150,166,0},FO[4]={206,240,236,0};V3 q=twv(W_.pond[i],C.cam);for(int a=-1;a<2;a++)for(int c=-1;c<2;c++){V3 r=V(q.x+a*TS,q.y,q.z+c*TS);if(!vis(r,7))continue;V3 u=V(0,1,0);spr(r,6.2f,u,1,WA,225,0,0);float k=C.t*.3f+i*.4f;k-=ifl(k);spr(add(r,V(1,.03f,-.6f)),.4f+3.4f*k,u,1,FO,120*(1-k),1,0);}}
  if(C.scr==S_PLAY&&C.aimK){static const u8 a[4]={255,214,60,0},b[4]={255,80,60,0};V3 r=rel(C.aimB>=0&&C.m.b[C.aimB].s<=2.5f*C.m.b[C.view].s?C.b[C.aimB].p:C.aimP);spr(mul(r,.985f),mx(.7f*C.m.b[C.view].s,len(r)*.022f)*(C.aimB>=0?1.6f:1),V(0,0,0),0,C.aimB>=0?b:a,240,1,0);}
  glViewport(0,0,C.w,C.h);glDepthMask(1);glEnable(G_DEPTH);glDisable(G_BLEND);glClear(0x4100);glBindBuffer(G_ARRAY,sb);glBufferData(G_ARRAY,F_(s)+ns*sizeof(Spr),&FX,G_STREAM);
  use(P_BALL);bodies();use(P_WORLD);inst(0,nt);inst(1,ng);for(int t=0;t<3;t++)if(nd[t]){glBindVertexArray(vdt[t]);glDrawArraysInstanced(G_TRI,0,dn[t],nd[t]);C.draws++;C.tris+=dn[t]/3*nd[t];}
  // the still world, nearest first: what is hidden behind it costs nothing
  static struct{float d,x,y,z;int p,far;}L[200];int n=0;for(int i=0;i<W_.npart-2-BODY;i++){const Part*p=W_.part+i;int w=C.vf>1.15f?2:1;for(int a=-w;a<=w;a++)for(int b=-w;b<=w;b++){float x=tw(p->ox-C.cam.x)+a*TS,z=tw(p->oz-C.cam.z)+b*TS,y=(p->y0+p->y1)*.5f-C.cam.y,h=(p->y1-p->y0)*.5f,d=sq(x*x+z*z);if(d>330*C.vf+57||!vis(V(x,y,z),sq(3300+h*h))||n>199)continue;int k=n++;while(k&&L[k-1].d>d){L[k]=L[k-1];k--;}L[k].d=d;L[k].x=x;L[k].y=-C.cam.y;L[k].z=z;L[k].p=i;L[k].far=C.vf>1.15f&&d>(C.vf>1.8f?140:210*C.vf);}}
  for(int k=0;k<n;k++){const Part*p=W_.part+L[k].p;int fa=L[k].far;glBindVertexArray(fa?vco[L[k].p]:vao[L[k].p]);glVertexAttrib4f(3,L[k].x,L[k].y,L[k].z,1/128.f);glDrawElements(G_TRI,fa?1536:p->ni,G_USHORT,OFF(fa?0:p->i*2));C.draws++;C.tris+=fa?512:p->ni/3;}
  if(ns){glDepthMask(0);glEnable(G_BLEND);glDisable(G_CULL);use(P_SPR);float sy=msin(C.yaw),cy=mcos(C.yaw),sp=msin(C.pit),cp=mcos(C.pit);glUniform4f(P[P_SPR].R,cy,0,-sy,0);glUniform4f(P[P_SPR].U,sy*sp,cp,cy*sp,0);glBindVertexArray(vfx[2]);glDrawArraysInstanced(G_STRIP,0,4,ns);glEnable(G_CULL);C.draws++;}}
void d_map(float x,float y,float r,float yaw,float range){glDisable(G_DEPTH);glDisable(G_CULL);glEnable(G_BLEND);glUseProgram(P[P_MAP].id);glUniform4f(P[P_MAP].R,2/C.w,2/C.h,0,0);glUniform4f(P[P_MAP].M,x,y,r,range);V3 p=C.b[C.view].p;glUniform4f(P[P_MAP].Q,p.x,p.z,mcos(yaw),msin(yaw));glBindVertexArray(vfx[2]);glDrawArraysInstanced(G_STRIP,0,4,1);C.draws++;}
void d_ui(void){C.quads=nuq/4;if(!nuq)return;glDisable(G_DEPTH);glDisable(G_CULL);glEnable(G_BLEND);glUseProgram(P[P_UI].id);glUniform4f(P[P_UI].R,2/C.w,2/C.h,0,0);glBindVertexArray(vui);glBindBuffer(G_ARRAY,ub);glBufferData(G_ARRAY,nuq*16,UQ,G_STREAM);glDrawElements(G_TRI,nuq/4*6,G_USHORT,0);glEnable(G_CULL);C.draws++;nuq=0;}
