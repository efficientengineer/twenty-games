// The picture of the drop: cells are flat squares the shader fills with a soft body, seen from above. No models, no textures
#include "client.h"
#define sqr_(x) ((x)*(x))
static float R1_(void){static u32 h=7;h=h*1664525u+1013904223u;return(h>>8)/16777216.f;}
#define H3 "#version 300 es\nprecision highp float;\n"
static const char*const SRC[2][2]={
{H3 "layout(location=0)in vec4 i;layout(location=1)in vec4 a;layout(location=2)in vec4 k;layout(location=3)in vec4 b;uniform mat4 VP;uniform vec4 U;out vec2 q;flat out vec4 A,C,B;out vec3 V;\
void main(){vec2 c=vec2(gl_VertexID&1,gl_VertexID>>1)*2.-1.,s=vec2(sin(i.w),cos(i.w));float t=floor(a.x*255.+.5);A=vec4(t,a.yzw);C=k;B=b;q=c*(t<3.?vec2(1.9,2.6):t==4.?vec2(1.,1.):vec2(1.15));vec2 p=t==4.?vec2(c.x*b.x*2.,c.y*i.z):q*i.z;\
vec3 w=vec3(i.x+p.x*s.y+p.y*s.x,b.w*2.-1.,i.y-p.x*s.x+p.y*s.y);V=vec3(w.x*s.y-w.z*s.x,U.y,w.x*s.x+w.z*s.y)/length(vec3(w.x,U.y,w.z));gl_Position=VP*vec4(w-vec3(0.,U.y,0.),1.);}",
H3 "in vec2 q;flat in vec4 A,C,B;in vec3 V;uniform vec4 U;out vec4 o;\
float h1(vec2 p){return fract(sin(dot(p,vec2(41.3,289.1)))*4375.5);}\
float n1(float x){return sin(x)+.5*sin(x*2.1+1.3);}\
void main(){float t=A.x,T=U.x+C.a*50.,ph=A.y*6.2832,aa=fwidth(q.x)*1.4;vec3 c=C.rgb*C.rgb;\
if(t==4.){float e=1.-abs(q.x);o=vec4(vec3(.98,.55,.62)*(.75+.35*e),1.)*smoothstep(0.,.35,e);return;}\
if(t==5.){float d=length(q),g=B.x;o=vec4(sqrt(c),0.)*smoothstep(.16,0.,abs(d-.9))*g;return;}\
if(t==3.){float d=length(q),r=.8+.09*sin(atan(q.x,q.y)*(4.+floor(C.a*3.))+C.a*9.);float m=smoothstep(r,r-aa,d),z=sqrt(max(0.,1.-d*d/r/r));vec3 k=c*(.55+.6*z)+.5*pow(max(0.,dot(normalize(vec3(q,z+.2)),normalize(vec3(-.4,-.5,.8)))),14.);o=vec4(sqrt(k)*m,m*.93)+vec4(sqrt(c),0.)*.22*smoothstep(1.15,.6,d)*(1.-m);return;}\
vec2 p=q;float back=max(0.,p.y);p.x-=(B.y*2.-1.)*back*back*.22;vec2 e=t==1.?vec2(.74,1.2):t==2.?vec2(1.02,.98):vec2(.88,1.04);vec2 u=p/e;float an=atan(u.x,-u.y),R=1.+(t==2.?.085*n1(an*3.+T*1.3)+.05*sin(an*5.-T*2.1):.02*sin(an*3.+T*2.)),l=length(u),d=(l-R)*min(e.x,e.y);\
float jaw=A.z,w=.1+jaw*.75,deep=.4+.25*jaw,mx=abs(p.x)-(-p.y-(e.y-deep))*tan(w)*.95;bool big=B.z>.7;if(big)mx+=.1*abs(fract((-p.y)*7.)-.5)*step(.02,-p.y-e.y+deep);float mouth=max(-(e.y-deep)-p.y>0.?mx:9.,-1.);d=max(d,-mouth*.9);if(-p.y<e.y-deep)d=(l-R)*min(e.x,e.y);\
float body=smoothstep(aa,-aa,d);vec3 k;float al;\
float z=sqrt(max(0.,1.-min(1.,l*l/R/R)));vec3 N=normalize(vec3(u,z+.12));float rim=pow(1.-z,2.5),mem=smoothstep(.13,.04,abs(d+.07));\
k=mix(c*.42+vec3(0.,.012,.02),c*.95,rim);k=mix(k,c*1.15+.12,mem*.75);\
vec2 par=V.xz*.35*z;vec2 g=(p-par)*5.5+vec2(sin(T*.5),cos(T*.4))*.5,gi=floor(g),gf=fract(g)-.5;float hh=h1(gi+floor(C.a*90.));vec2 go=vec2(h1(gi+7.),h1(gi+3.))*.5-.25;k=mix(k,hh>.6?c*1.5+.16:c*.22,smoothstep(.17*hh+.04,.0,length(gf-go))*step(.35,hh)*z);\
vec2 nu=p-vec2(.06*sin(T),.32+.05*cos(T*.8))-par*1.3;float nd=length(nu)-.3;k=mix(k,c.gbr*.55+c*.25,smoothstep(.03,-.03,nd)*.85);k=mix(k,c.gbr*.2,smoothstep(.02,-.02,length(nu+.06)-.12)*.8);\
vec2 vc=p-vec2(-.35,.62)-par;float pu=.12+.035*sin(T*2.6);k=mix(k,vec3(.55,.85,.9),smoothstep(.03,0.,abs(length(vc)-pu))*.4);\
k+=.6*pow(max(0.,dot(N,normalize(vec3(-.45,-.55,.8)))),26.)+.05*z;\
vec2 ey=vec2(abs(p.x)-.4*e.x-.02,p.y+.42*e.y);float ed=length(ey)-.215;k=mix(k,vec3(.02,.03,.05),smoothstep(aa,-aa,ed-.045)*.8);k=mix(k,vec3(.95),smoothstep(aa,-aa,ed));vec2 pp=ey-vec2(sign(p.x)*(B.y-.5)*.1,-.07);k=mix(k,vec3(.01,.015,.03),smoothstep(aa,-aa,length(pp)-.118));k=mix(k,vec3(1.),smoothstep(aa,-aa,length(pp-vec2(-.04*sign(p.x),-.04))-.035));\
if(big)k=mix(k,vec3(.9,.92,.85),smoothstep(.085,.03,abs(d+.02))*step(mouth,.12)*step(e.y-deep,-p.y));\
if(B.z>.3){float g=length((p-vec2(0.,e.y*.8))/vec2(1.3,1.)),u=.5+.5*sin(U.x*6.);k=mix(k,vec3(1.,.16,.3),smoothstep(.34,.1,g)*(.55+.4*u));k+=smoothstep(.13,.04,g)*.6*u;}al=body*mix(.82,.97,rim);k=mix(k,vec3(1.),A.w);k=sqrt(k);vec4 r=vec4(k*al,al);float out_=1.-body;vec3 lc=sqrt(c*.9+.05);\
if(t==0.||t==2.){float n=t==0.?1.:0.;if(n>0.&&p.y>.7){float s=p.y-.95,wv=.24*sin(s*4.6-ph*2.)*smoothstep(-.2,.9,s),th=.075*(1.-s/1.7);float f=smoothstep(th+aa,th-aa,abs(p.x-wv))*step(s,1.55);r+=vec4(lc,1.)*f*out_*.9;}}\
if(t==1.){float a2=an*34.,s=sin(a2+sin(an*6.-ph*2.)*1.6),L=.2+.05*sin(an*6.-ph*2.);float f=smoothstep(.35,.95,s)*smoothstep(L,L*.3,d)*step(0.,d)*step(-mouth,0.02);r+=vec4(lc,1.)*f*out_*.75;}\
r+=vec4(sqrt(c),0.)*.2*exp(-max(d,0.)*7.)*out_*smoothstep(1.9,1.3,abs(q.x));o=r*(B.x);}"},
{H3 "uniform vec4 U;out vec2 q;void main(){q=vec2(gl_VertexID&1,gl_VertexID>>1)*2.-1.;gl_Position=vec4(q,0.,1.);}",
H3 "in vec2 q;uniform vec4 U,R,M,Q,W[6];out vec4 o;\
float h1(vec2 p){return fract(sin(dot(p,vec2(41.3,289.1)))*4375.5);}\
float n2(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h1(i),h1(i+vec2(1,0)),f.x),mix(h1(i+vec2(0,1)),h1(i+vec2(1,1)),f.x),f.y);}\
float motes(vec2 p,float s,float t){p*=s;vec2 i=floor(p),f=fract(p)-.5;float h=h1(i);vec2 o=vec2(h1(i+3.),h1(i+9.))*.6-.3+.1*vec2(sin(t+h*30.),cos(t*.8+h*20.));return smoothstep(.12*h+.02,.0,length(f-o))*step(.55,h);}\
void main(){vec3 d=normalize(q.x*R.x*vec3(M.x,0.,-M.y)+q.y*R.y*vec3(M.y*M.z,M.w,M.x*M.z)-vec3(M.y*M.w,-M.z,M.x*M.w));float dy=max(.12,-d.y);\
vec2 g=Q.xy+d.xz/dy*(U.y+7.),f=Q.xy+d.xz/dy*(U.y+2.5),e=Q.xy+d.xz/dy*max(1.,U.y-2.);float t=U.x;\
float n=n2(g*.13+t*.02)*.6+n2(g*.31-t*.03)*.4;vec3 c=mix(vec3(.012,.085,.11),vec3(.05,.27,.27),n);c=mix(c,vec3(.10,.26,.12),smoothstep(.5,.85,n2(g*.07+9.))*.7);\
vec2 w=g*.42;for(int k=0;k<3;k++)w+=.55*sin(w.yx*1.7+vec2(t*.5,-t*.43)+float(k)*2.1);float ca=pow(1.-abs(sin(w.x)*cos(w.y)),7.);c+=vec3(.10,.24,.2)*ca*.55;\
for(int k=0;k<6;k++){if(W[k].z<=0.)continue;vec2 v=g-W[k].xy;float a=smoothstep(1.25,.45,length(v)/W[k].z+.12*n);c*=1.-a*W[k].w;}\
c+=vec3(.35,.6,.5)*(motes(f,.55,t)*.16+motes(e+40.,.3,t*.7)*.10);c*=1.-.42*dot(q,q)*.6;o=vec4(sqrt(c),1.);}"}};
typedef struct{float x,z,r,yaw;u8 a[4],c[4],b[4];}CI;
#define MAXC 2600
static struct{u32 id;i32 VP,U,R,M,Q,W;}P[2];static CI I[MAXC];static int ni;static u32 vao,buf;
static struct{float x,z,t,l,r,g;u8 c[4],k;}Pf[96];static int npf;
void w_init(void){for(int i=0;i<2;i++){u32 p=P[i].id=glCreateProgram();for(int k=0;k<2;k++){u32 s=glCreateShader(k?0x8B30:0x8B31);glShaderSource(s,1,&SRC[i][k],0);glCompileShader(s);glAttachShader(p,s);}glLinkProgram(p);P[i].VP=glGetUniformLocation(p,"VP");P[i].U=glGetUniformLocation(p,"U");P[i].R=glGetUniformLocation(p,"R");P[i].M=glGetUniformLocation(p,"M");P[i].Q=glGetUniformLocation(p,"Q");P[i].W=glGetUniformLocation(p,"W");}
  glGenBuffers(1,&buf);glGenVertexArrays(1,&vao);glBindVertexArray(vao);glBindBuffer(G_ARRAY,buf);for(int i=0;i<4;i++){glEnableVertexAttribArray(i);glVertexAttribPointer(i,4,i?G_UBYTE:G_FLOAT,i>0,28,(const void*)(unsigned long)(i?12+i*4:0));glVertexAttribDivisor(i,1);}}
static float dw(float x){return x-DS*__builtin_floorf(x/DS+.5f);}
static void put(float x,float z,float r,float yaw,int k,float ph,float jaw,float white,const u8*c,float seed,float al,float bend,float big,float y){if(ni<MAXC)I[ni++]=(CI){x,z,r,yaw,{k,(ph-ifl(ph))*255,cl(jaw,0,1)*255,cl(white,0,1)*255},{c[0],c[1],c[2],seed*255},{cl(al,0,1)*255,cl(bend,-1,1)*127+128,big*255,y*127+128}};}
static void pop(float x,float z,float r,float g,float l,const u8*c,int k){__typeof__(Pf[0])*p=Pf+npf++%96;p->x=x;p->z=z;p->r=r;p->g=g;p->l=l;p->t=0;p->k=k;__builtin_memcpy(p->c,c,3);}
static const u8 WH[4]={255,255,255},LIME[4]={206,232,96},PINK[4]={238,96,104};
// what happened in the water: sound and rings
void w_events(void){Drop*D=&C.m.d;for(;C.dseen<D->ne;C.dseen++){DEv*e=D->e+C.dseen%64;float x=dw(e->x-C.dx),z=dw(e->z-C.dz),v=cl(1.2f-sq(x*x+z*z)/14,0,1);if(e->k==DE_DIE&&e->a==C.dk&&C.view==C.me)C.by=e->b>=0?D->c[e->b].who:-1;if(!C.in||v<=0)continue;int me=e->a==C.dk;switch(e->k){
  case DE_EAT:if(me){s_tone(420+R1_()*160,900,.06f,.14f,1);pop(e->x,e->z,.3f,2,.25f,e->b<0?LIME:PINK,5);}break;
  case DE_BITE:pop(e->x,e->z,.7f,2,.3f,WH,5);s_noise(.12f,900,200,.45f*v);s_tone(200,70,.14f,.35f*v,1);if(me||e->b==C.dk)C.shake=mx(C.shake,.35f);break;
  case DE_DIE:pop(e->x,e->z,e->v,2.2f,.4f,PINK,5);s_tone(300,60,.25f,.3f*v,1);if(e->a==C.dk)C.shake=.7f;break;
  case DE_LUNGE:s_noise(.12f,500,200,.2f*v);break;case DE_TONG:s_tone(700,1300,.07f,.16f*v,1);break;
  case DE_OUT:if(e->b==C.me){s_tone(140,900,.8f,.5f,1);C.fade=1;}break;}}}
void w_frame(float dt){Drop*D=&C.m.d;Ball*b=C.m.b+C.view;float al=C.al;if(b->cell){Cell*c=D->c+b->cell-1;C.dk=b->cell-1;C.dx=dw(c->px+dw(c->x-c->px)*al);C.dz=dw(c->pz+dw(c->z-c->pz)*al);C.dr+=(c->r-C.dr)*mn(1,dt*3);C.in=1;}
  float keepP=C.pit,fv=C.fov,f0=C.vf;C.pit=C.w<C.h?-1.2f:-1.08f;C.fov=52;C.vf=1;float hi=(9+6.5f*C.dr)*(C.w<C.h?1.35f:1),lag=hi*mcos(-C.pit)/msin(-C.pit)*.86f;camera_();
  float sh=C.shake*C.shake*.35f,cx=C.dx+msin(C.yaw)*lag+msin(C.t*71)*sh,cz=C.dz+mcos(C.yaw)*lag+msin(C.t*83)*sh,far=hi*2.3f+4;C.D=12;ni=0;float mine=C.dr;
  for(int k=0;k<NBIT;k++){Bit*o=D->b+k;float x=dw(o->x-cx),z=dw(o->z-cz);if(x*x+z*z>far*far)continue;float s=k*.618f;s-=ifl(s);put(x+msin(C.t*.7f+k)*.06f,z+mcos(C.t*.6f+k*2)*.06f,.13f+.16f*mpow(o->v,.6f),k,3,0,0,0,o->c<0?LIME:PINK,s,1,0,0,o->y);}
  for(int k=0;k<NFISH;k++){Fish*f=D->f+k;float x=dw(f->x-cx),z=dw(f->z-cz);static const u8 DR[3][4]={{214,186,130},{176,196,150},{206,160,140}};if(x*x+z*z<far*far)put(x,z,.22f,f->yaw,k%2?0:2,f->ph,0,0,DR[k%3],f->sd,1,0,0,0);}
  // small ones first, so the big lie over them
  static i16 L[NC];int n=0;for(int k=0;k<NC;k++){Cell*c=D->c+k;if(!c->on)continue;float x=dw(c->x-cx),z=dw(c->z-cz);if(x*x+z*z>sqr_(far+c->r*3))continue;int q=n++;while(q&&D->c[L[q-1]].r>c->r)L[q]=L[q-1],q--;L[q]=k;}
  for(int q=0;q<n;q++){Cell*c=D->c+L[q];float ax=dw(c->px+dw(c->x-c->px)*al-cx),az=dw(c->pz+dw(c->z-c->pz)*al-cz),yw=c->yaw0+ang(c->yaw-c->yaw0)*al,fx=-msin(yw),fz=-mcos(yw),jaw=mx(mx(c->pw>0?.3f+.7f*c->pw:0,c->lt>0?1:0),c->gulp*.8f);float tx=0,tz=0;int t=0;if(c->tg>=0&&D->c[c->tg].on){Cell*o=D->c+c->tg;tx=dw(o->px+dw(o->x-o->px)*al-cx);tz=dw(o->pz+dw(o->z-o->pz)*al-cz);t=1;}else if(c->tb>=0){tx=dw(D->b[c->tb].x-cx);tz=dw(D->b[c->tb].z-cz);t=1;}
    if(t){jaw=mx(jaw,.5f);float sx=ax+fx*c->r*.5f,sz=az+fz*c->r*.5f,X=tx-sx,Z=tz-sz,l=sq(X*X+Z*Z)+.01f;put(sx+X*.5f,sz+Z*.5f,l*.5f,matan2(X,Z),4,0,0,0,PINK,0,.06f+.05f*c->r,0,0,.02f);}
    int safe=C.m.t<c->safeT;const u8*col=colr(c->who);put(ax,az,c->r,yw,c->kind,c->ph,jaw,mx(c->hurt*.8f,safe?.18f+.18f*msin(C.t*14):0),col,c->sd,1,ang(c->yaw0-c->yaw)*7,L[q]==C.dk?0:c->r*.62f>mine?1:c->r*1.6f>mine?.5f:0,0);}
  for(int k=0;k<96;k++){__typeof__(Pf[0])*p=Pf+k;if(p->t>=p->l)continue;p->t+=dt;float u=p->t/p->l;if(u>=1)continue;put(dw(p->x-cx),dw(p->z-cz),p->r*(1+p->g*u),0,p->k,0,0,0,p->c,0,1-u,0,0,.1f);}
  glViewport(0,0,C.w,C.h);glDisable(G_DEPTH);glDisable(G_CULL);glDisable(G_BLEND);float sy=msin(C.yaw),cy=mcos(C.yaw),sp=msin(C.pit),cp=mcos(C.pit),a=C.w/C.h,tn=mtan(C.fov*DEG/2);
  glUseProgram(P[1].id);glUniform4f(P[1].U,C.t,hi,0,0);glUniform4f(P[1].R,a<1?tn:tn*a,a<1?tn/a:tn,0,0);glUniform4f(P[1].M,cy,sy,sp,cp);glUniform4f(P[1].Q,cx,cz,0,0);
  // the big ones on land pass over like clouds
  float w[24]={0};int m=0;for(int q=0;q<C.m.nb&&m<6;q++){const Ball*o=C.m.b+C.m.bg[q];if(o->s<3)continue;V3 d=wv(o->p,b->hp);if(d.x*d.x+d.z*d.z>sqr_(90+o->s*2))continue;w[m*4]=C.dx+d.x*.5f;w[m*4+1]=C.dz+d.z*.5f;w[m*4+2]=2.5f+o->s*.35f;w[m*4+3]=.45f;m++;}glUniform4fv(P[1].W,6,w);
  glBindVertexArray(vao);glBindBuffer(G_ARRAY,buf);glBufferData(G_ARRAY,mx(1,ni)*28,I,G_STREAM);glDrawArraysInstanced(G_STRIP,0,4,1);glEnable(G_BLEND);glUseProgram(P[0].id);glUniformMatrix4fv(P[0].VP,1,0,C.VP);glUniform4f(P[0].U,C.t,hi,0,0);glDrawArraysInstanced(G_STRIP,0,4,ni);C.draws=2;C.tris=ni*2;glEnable(G_CULL);C.pit=keepP;C.fov=fv;C.vf=f0;}
