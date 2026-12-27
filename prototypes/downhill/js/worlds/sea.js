// ---- the sea. The common ground is only the beach here: sand, wet where the water reaches it, grass on the dunes
GROUND(2,``,`float a=ns(w*.5),Y=r.y+eye.y,b=ns(w*3.)*near,gr=smoothstep(2.6,4.2,Y+a*2.2);c=mix(vec3(.94,.83,.62),vec3(.86,.72,.50),a)*(1.-.10*b);c=mix(c*vec3(.66,.62,.60),c,smoothstep(.25,.9,Y+a*.3));c=mix(c,mix(vec3(.20,.42,.16),vec3(.36,.52,.20),b*.6+a*.4),gr);{float b2=ns(w*.9)*.6+ns(vec2(w.x*.4,Y*1.6))*.4;c=mix(mix(vec3(.34,.29,.27),vec3(.58,.49,.42),b2),c,smoothstep(.62,.80,n.y));}`);
// water, for the wave and for the open sea: sky in it by its angle to the eye, the sun's glitter, light that comes through where it is thin, and foam
const WAT=LIT+BND+`uniform vec3 zen,sd,dc,o0,k0;
float h2(vec2 p){p=fract(p*vec2(.1031,.1030));p+=dot(p,p.yx+33.33);return fract((p.x+p.y)*p.x);}float ns(vec2 p){vec2 i=floor(p),f=p-i;f*=f*(3.-2.*f);return mix(mix(h2(i),h2(i+vec2(1,0)),f.x),mix(h2(i+vec2(0,1)),h2(i+1.),f.x),f.y);}
vec3 rip(vec2 p,float e){return vec3(ns(p),ns(p+vec2(e,0.)),ns(p+vec2(0.,e)));}
vec3 sky(vec3 d){float s=max(dot(d,sd),0.);return mix(hzC,zen,1.-exp(-max(d.y+.02,0.)*3.4))+dc*(.30*pow(s,40.)+.14*pow(s,7.));}
vec3 water(vec3 n,vec3 v,vec3 b,float f,float l){float c=max(dot(n,v),.0),F=.02+.98*pow(1.-c,5.);vec3 R=reflect(-v,n);R.y=abs(R.y);vec3 lt=skyC*.8+sunC*.45,q=mix(b*lt,sky(R),F*.85)+dc*(1.3*pow(max(dot(R,sd),0.),200.)+.10*pow(max(dot(R,sd),0.),18.));
q=mix(q,vec3(.97,.99,1.)*(sunC*(.72+.30*max(dot(n,sun),0.))+skyC*(.92+.16*n.y)),f);q+=q*lamp*.25;return mix(q,hzC,smoothstep(130.,470.,l));}
// foam that is coming (1) or going (0): what is left breaks up into cells
float foam(float a,vec2 p){float n=ns(p)*.42+ns(p*2.7+3.)*.33+ns(p*7.3)*.25;return smoothstep(1.-a,1.-a+.16,n+.02)*step(.01,a);}`;
// the wave: rows of points on curves that the core has worked out. u: place on the curve, 0 out at sea to 14 on the shore side
OWN(2,0,WAT+`uniform sampler2D HT;out vec3 r,n;out vec4 q,w;out float X;float F(int c,int i){return texelFetch(HT,ivec2((c%3)*43+i,c/3+1792),0).r;}vec2 P(int c,int i){i=clamp(i,0,14)*2;return vec2(F(c,i),F(c,i+1));}
vec2 C(int c,int i,float t){vec2 a=P(c,i-1),b=P(c,i),d=P(c,i+1),e=P(c,i+2);return b+.5*t*(d-a+t*(2.*a-5.*b+4.*d-e+t*(3.*(b-d)+e-a)));}
void main(){int c=gl_VertexID/85,k=gl_VertexID%85;float g=float(k),u=g<9.?g/3.:g<79.?3.+(g-9.)/7.:13.+(g-79.)/5.;int i=min(int(u),13);float t=u-float(i);
vec2 a=C(c,i,t),l=C(max(c-1,0),i,t),h=C(min(c+1,119),i,t),d=(C(c,i,min(t+.04,1.))-C(c,i,max(t-.04,0.)));float z=F(c,30),dz=F(min(c+1,119),30)-F(max(c-1,0),30);w=vec4(F(c,32),F(c,33),F(c,34),F(c,35)/k0.y);
vec3 N=cross(vec3(dz,h-l),vec3(0.,d));float L=length(N);N=L>1e-7?N/L:vec3(0.,0.,1.);
float lump=w.y*w.w*smoothstep(3.4,4.6,u)*(1.-smoothstep(12.9,13.6,u));if(lump>0.){vec2 p=vec2(z+k0.x,u*1.3+k0.z*3.);float b=ns(p*vec2(.55,.9))-.4+.5*ns(p*vec2(1.4,1.9));a+=N.yz*sign(N.z+.001)*b*lump*1.5;}float ld=w.x*w.w*smoothstep(.7,1.,w.x)*smoothstep(12.2,12.7,u)*(1.-smoothstep(12.9,13.35,u));if(ld>0.)a.y+=ld*ns(vec2((z+k0.x)*.8,u*4.+k0.z*4.))*.8;
q=vec4(z+o0.y,u,F(c,31),a.y/k0.y);X=a.x;r=bd(o0.x+a.x,a.y-eye.y,z);n=tn(vec3(N.y,N.z,-N.x),z);gl_Position=VP*vec4(r,1.);}`,
WAT+`in vec3 r,n;in vec4 q,w;in float X;out vec4 o;void main(){float l=length(r),u=q.y,T=k0.z,nr=1.-smoothstep(25.,110.,l);vec3 v=-r/l,m=normalize(n);if(dot(m,v)<0.)m=-m;float y=clamp(q.w,0.,1.2),fc=smoothstep(4.6,6.6,u)*(1.-smoothstep(12.6,13.6,u));
// the water is drawn up the face: long streaks from the foot to the lip
float sv=u*.62+T*1.9;vec3 a=rip(vec2(q.x*2.1+.4*sin(sv*.7),sv*.9),.12),b=rip(vec2(q.x*.8+u*.2,u*.9+T*1.3),.2);vec2 g=((a.yz-a.x)*vec2(1.5,.35)*nr+(b.yz-b.x)*.9)*mix(.55,1.,fc);g*=fc;vec2 p=vec2(q.x+T*2.,X+o0.x),g2;vec3 a1=rip(p*vec2(.35,.55)+T*.3,.3),b1=rip(p*vec2(1.1,1.9)-T*.5,.3),c1=rip(p*vec2(.05,.11),.3);g2=(a1.yz-a1.x)*.55*(1.-smoothstep(40.,260.,l))+(b1.yz-b1.x)*.40*(1.-smoothstep(12.,70.,l))+(c1.yz-c1.x)*.35;m=normalize(m+vec3(g.x*-.45,g.y*.8*fc,g.x*-.9)+vec3(g2.y*.9,0.,-g2.x*.9)*.9*(1.-fc));
float up=smoothstep(.12,.95,y/max(w.w,.2)),thin=max(smoothstep(.55,1.,y)*fc,w.x*smoothstep(4.8,6.2,u)*(1.-smoothstep(9.5,11.2,u)));
vec3 c=mix(vec3(.015,.37,.47),vec3(.03,.58,.57),up*fc);c*=.86+.34*a.x*mix(1.,nr,.6);c=mix(vec3(.018,.40,.51)*(.85+.3*c1.x),c,fc);
float bk=pow(max(dot(-v,normalize(vec3(sd.x,sd.y*.4,sd.z))),0.),4.);c+=thin*(1.-v.y*v.y)*(.42+1.5*bk)*vec3(.10,.62,.52)*(.75+.5*a.x);
// foam: the edge of the lip, the line where it lands, all that has broken, and the lace that is left on the water
float ed=w.x*(1.-smoothstep(.0,.9,abs(u-7.1)))*.85+w.x*.45*smoothstep(5.2,7.,u)*(1.-smoothstep(7.,7.8,u)),ld=smoothstep(.75,1.,w.x)*(1.-smoothstep(.0,.55,abs(u-12.95)))*.9,br=w.y*smoothstep(3.7,4.7,u)*(1.-smoothstep(12.8,13.7,u)),bh=w.y*(.30+.35*w.z)*(1.-smoothstep(3.7,4.7,u))*smoothstep(.6,2.5,u)+w.y*.55*smoothstep(12.8,13.2,u)*(1.-smoothstep(13.3,13.9,u)),
lc=fc*(1.-smoothstep(2.,26.,q.z))*(.30+.15*up)*(1.-w.x*.4);
float fb=foam(clamp(max(max(ed,ld),br*1.08),0.,1.1),vec2(q.x*1.1,u*1.6+T*(1.6+w.y))),f2=foam(clamp(max(lc,bh),0.,.8),vec2(q.x*.9,u*1.5+T*1.7)),f=max(fb,f2*.8);
float sh=ns(vec2(q.x*1.3,u*2.2+T*3.))*.45+ns(vec2(q.x*3.1,u*5.+T*5.))*.3+ns(vec2(q.x*8.,u*11.+T*7.))*.25*nr+.12*(1.-nr);m=normalize(m+vec3(0.,(sh-.5)*1.3,0.)*f);vec3 e=water(m,v,c,f,l);e*=1.-.26*f*(1.-smoothstep(.25,.7,sh))-.45*w.x*(1.-w.y)*smoothstep(8.,9.2,u)*(1.-smoothstep(11.8,13.,u))*(1.-thin*.7);o=vec4(e,1.);}`,['zen','sd','dc','o0','k0'],0);
// the open sea: flat, with the swells of the stretches S (surf_wave.h: swellH), clear over sand, foam on the shores and behind the boards
OWN(2,1,WAT+`uniform vec3 S0,S1,S2;layout(location=0)in vec3 a;out vec3 r,n;out vec4 q;float s1(float x,float s,vec3 p){float d=s-p.x;if(d<0.||d>p.y)return 0.;float u=mod(d+k0.z*5.+x*.2,56.),t=u<16.?u/16.:u<28.?1.-(u-16.)/12.:0.;return p.z*(u<16.?t*t*(1.6-.6*t):t*t*(3.-2.*t))*min(1.,min(d,p.y-d)/25.)*smoothstep(o0.z,o0.z+10.,x)*(1.-smoothstep(39.,48.,x));}
float H(float x,float s){return s1(x,s,S0)+s1(x,s,S1)+s1(x,s,S2);}void main(){float x=a.x,s=a.y,y=H(x,s);n=tn(normalize(vec3((H(x-1.,s)-H(x+1.,s))*.5,1.,(H(x,s+.7)-H(x,s-.7))/1.4)),s);q=vec4(x,s+o0.y,y,s);r=bd(x,y-eye.y,s);gl_Position=VP*vec4(r,1.);}`,
WAT+`uniform sampler2D HT,TT;in vec3 r,n;in vec4 q;out vec4 o;float B(ivec2 p){return texelFetch(HT,ivec2(clamp(p.x,0,128),((p.y%1792)+1792)%1792),0).r;}void main(){if(q.x>o0.x-3.*k0.y&&q.x<o0.z)discard;float l=length(r),T=k0.z;vec3 v=-r/l,m=normalize(n);vec2 p=vec2(q.y+T*2.,q.x);
vec3 a=rip(p*vec2(.35,.55)+T*.3,.3),b=rip(p*vec2(1.1,1.9)-T*.5,.3),c=rip(p*vec2(.05,.11),.3);float k=1.-smoothstep(40.,260.,l),k2=1.-smoothstep(12.,70.,l);vec2 g=(a.yz-a.x)*.55*k+(b.yz-b.x)*.40*k2+(c.yz-c.x)*.35;m=normalize(m+vec3(g.y*.9,0.,-g.x*.9)*.9);
vec2 e=vec2((q.x+80.)/1.25,q.y/1.25),f=fract(e);ivec2 i=ivec2(floor(e));float h=abs(q.x)<79.?mix(mix(B(i),B(i+ivec2(1,0)),f.x),mix(B(i+ivec2(0,1)),B(i+1),f.x),f.y):q.x>0.?1.:-3.,sh=smoothstep(-2.9,-.2,h);
vec3 w=mix(vec3(.018,.40,.51),vec3(.03,.50,.55),smoothstep(-10.,40.,q.x)*.7);w=mix(w,vec3(.16,.74,.66),sh*.85);w=mix(w,vec3(.05,.62,.60),smoothstep(.5,2.4,q.z)*.7);w*=.85+.3*c.x;
float dp=q.y-p1,wk=dp<1.2&&dp>-150.&&abs(q.x)<80.?texture(TT,vec2((q.x+80.)/161.25,q.y/160.)).r:0.;
float fm=foam(.24*smoothstep(.45,.8,c.x)*k,p*vec2(.7,.9));fm=max(fm,foam(clamp(smoothstep(-1.1,-.05,h+.25*sin(T*1.3+q.y*.15))*.95,0.,1.),p*vec2(.8,.9))*step(q.x,79.));fm=max(fm,foam(smoothstep(.62,1.,1.-abs(q.z/max(max(S0_,.1),.1)-1.))*0.,p));fm=max(fm,foam(smoothstep(.25,.9,wk)*.8,p*2.));float cr=smoothstep(.10,.30,-m.z*0.+q.z*.16)*smoothstep(.55,.8,ns(vec2(q.x*.35,q.y*.7)));fm=max(fm,cr*.75);o=vec4(water(m,v,w,fm*.92,l),1.);}`.replace(/fm=max\(fm,foam\(smoothstep\(\.62.*?p\)\);/,''),['zen','sd','dc','o0','k0','S0','S1','S2'],5);
