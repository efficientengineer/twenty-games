// ---- the sea. The common ground is only the beach here: sand, wet where the water reaches it, grass on the dunes
GROUND(2,``,`float a=ns(w*.5),Y=r.y+eye.y,b=ns(w*3.)*near,gr=smoothstep(2.6,4.2,Y+a*2.2);c=mix(vec3(.94,.83,.62),vec3(.86,.72,.50),a)*(1.-.10*b);c=mix(c*vec3(.66,.62,.60),c,smoothstep(.25,.9,Y+a*.3));c=mix(c,mix(vec3(.20,.42,.16),vec3(.36,.52,.20),b*.6+a*.4),gr);c=mix(vec3(1.),c,smoothstep(.02,.09,abs(Y-.16-.12*sin(p3*.8+w.y*.05)-.1*a)));`);
// water, for the wave and for the open sea: sky in it by its angle to the eye, the sun's glitter, light that comes through where it is thin, and foam
const WAT=LIT+`uniform vec3 zen,sd,dc,o0,k0;
float h2(vec2 p){p=fract(p*vec2(.1031,.1030));p+=dot(p,p.yx+33.33);return fract((p.x+p.y)*p.x);}float ns(vec2 p){vec2 i=floor(p),f=p-i;f*=f*(3.-2.*f);return mix(mix(h2(i),h2(i+vec2(1,0)),f.x),mix(h2(i+vec2(0,1)),h2(i+1.),f.x),f.y);}
vec3 rip(vec2 p,float e){return vec3(ns(p),ns(p+vec2(e,0.)),ns(p+vec2(0.,e)));}
vec3 sky(vec3 d){float s=max(dot(d,sd),0.);return mix(hzC,zen,1.-exp(-max(d.y+.02,0.)*3.4))+dc*(.30*pow(s,40.)+.14*pow(s,7.));}
vec3 water(vec3 n,vec3 v,vec3 b,float f,float l){float c=max(dot(n,v),.0),F=.02+.98*pow(1.-c,5.);vec3 R=reflect(-v,n);R.y=abs(R.y);vec3 lt=skyC*.8+sunC*.45,q=mix(b*lt,sky(R),F*.85)+dc*(1.3*pow(max(dot(R,sd),0.),200.)+.10*pow(max(dot(R,sd),0.),18.));
q=mix(q,vec3(.97,.99,1.)*(sunC*(.72+.30*max(dot(n,sun),0.))+skyC*(.92+.16*n.y)),f);q+=q*lamp*.25;return mix(q,hzC,smoothstep(130.,820.,l));}
// foam that is coming (1) or going (0): what is left breaks up into cells
float foam(float a,vec2 p){float n=ns(p)*.42+ns(p*2.7+3.)*.33+ns(p*7.3)*.25;return smoothstep(1.-a,1.-a+.16,n+.02)*step(.01,a);}`,
PT=`vec3 pt(float z,float X,float y){return vec3(o0.x-z*.4078+X*.9131,y+o0.y,-(o0.z+z*.9131+X*.4078));}`;
// the wave: rows of points on curves that the core has worked out. u: place on the curve, 0 out at sea to 14 on the shore side
OWN(2,0,WAT+PT+`uniform sampler2D HT;out vec3 r,n;out vec4 q,w;out float X;float F(int c,int i){return texelFetch(HT,ivec2((c%3)*43+i,c/3),0).r;}vec2 P(int c,int i){i=clamp(i,0,14)*2;return vec2(F(c,i),F(c,i+1));}
vec2 C(int c,int i,float t){vec2 a=P(c,i-1),b=P(c,i),d=P(c,i+1),e=P(c,i+2);return b+.5*t*(d-a+t*(2.*a-5.*b+4.*d-e+t*(3.*(b-d)+e-a)));}
void main(){int c=gl_VertexID/85,k=gl_VertexID%85;float g=float(k),u=g<9.?g/3.:g<79.?3.+(g-9.)/7.:13.+(g-79.)/5.;int i=min(int(u),13);float t=u-float(i);
vec2 a=C(c,i,t),l=C(max(c-1,0),i,t),h=C(min(c+1,119),i,t),d=(C(c,i,min(t+.04,1.))-C(c,i,max(t-.04,0.)));float z=F(c,30),dz=F(min(c+1,119),30)-F(max(c-1,0),30);w=vec4(F(c,32),F(c,33),F(c,34),F(c,35)/k0.y);
vec3 N=cross(vec3(dz,h-l),vec3(0.,d));float L=length(N);N=L>1e-7?N/L:vec3(0.,0.,1.);
float lump=w.y*w.w*smoothstep(3.4,4.6,u)*(1.-smoothstep(12.9,13.6,u));if(lump>0.){vec2 p=vec2(z+k0.x,u*1.3+k0.z*3.);float b=ns(p*vec2(.55,.9))-.4+.5*ns(p*vec2(1.4,1.9));a+=N.yz*sign(N.z+.001)*b*lump*1.5;}float ld=w.x*w.w*smoothstep(.7,1.,w.x)*smoothstep(12.2,12.7,u)*(1.-smoothstep(12.9,13.35,u));if(ld>0.)a.y+=ld*ns(vec2((z+k0.x)*.8,u*4.+k0.z*4.))*.8;
q=vec4(z+k0.x,u,F(c,31),a.y/k0.y);X=a.x;r=pt(z,a.x,a.y);n=vec3(-N.x*.4078+N.y*.9131,N.z,-(N.x*.9131+N.y*.4078));gl_Position=VP*vec4(r,1.);}`,
WAT+`in vec3 r,n;in vec4 q,w;in float X;out vec4 o;void main(){float l=length(r),u=q.y,T=k0.z,nr=1.-smoothstep(25.,110.,l);vec3 v=-r/l,m=normalize(n);if(dot(m,v)<0.)m=-m;float y=clamp(q.w,0.,1.2),fc=smoothstep(4.6,6.6,u)*(1.-smoothstep(12.6,13.6,u));
// the water is drawn up the face: long streaks from the foot to the lip
float sv=u*.62+T*1.9;vec3 a=rip(vec2(q.x*2.1+.4*sin(sv*.7),sv*.9),.12),b=rip(vec2(q.x*.8+u*.2,u*.9+T*1.3),.2);vec2 g=((a.yz-a.x)*vec2(1.5,.35)*nr+(b.yz-b.x)*.9)*mix(.55,1.,fc);g*=fc;{vec2 p=vec2(q.x,X+T*4.);vec3 a1=rip(p*vec2(.35,.55)+T*.3,.3),b1=rip(p*vec2(1.1,1.9)-T*.5,.3);g+=((a1.yz-a1.x)*.7+(b1.yz-b1.x)*.5*nr)*(1.-fc);}m=normalize(m+vec3(g.x*-.45,g.y*.8*fc,g.x*-.9));
float up=smoothstep(.12,.95,y/max(w.w,.2)),thin=max(smoothstep(.55,1.,y)*fc,w.x*smoothstep(4.8,6.2,u)*(1.-smoothstep(9.5,11.2,u)));
vec3 c=mix(vec3(.015,.37,.47),vec3(.03,.58,.57),up*fc);c=mix(c,vec3(.02,.42,.52),(1.-fc)*.6);c*=.86+.34*a.x*mix(1.,nr,.6);
float bk=pow(max(dot(-v,normalize(vec3(sd.x,sd.y*.4,sd.z))),0.),4.);c+=thin*(1.-v.y*v.y)*(.42+1.5*bk)*vec3(.10,.62,.52)*(.75+.5*a.x);
// foam: the edge of the lip, the line where it lands, all that has broken, and the lace that is left on the water
float ed=w.x*(1.-smoothstep(.0,.9,abs(u-7.1)))*.85+w.x*.45*smoothstep(5.2,7.,u)*(1.-smoothstep(7.,7.8,u)),ld=smoothstep(.75,1.,w.x)*(1.-smoothstep(.0,.55,abs(u-12.95)))*.9,br=w.y*smoothstep(3.7,4.7,u)*(1.-smoothstep(12.8,13.7,u)),bh=w.y*(.30+.35*w.z)*(1.-smoothstep(3.7,4.7,u))*smoothstep(.6,2.5,u)+w.y*.55*smoothstep(12.8,13.2,u)*(1.-smoothstep(13.3,13.9,u)),
lc=fc*(1.-smoothstep(2.,26.,q.z))*(.30+.15*up)*(1.-w.x*.4);
float fb=foam(clamp(max(max(ed,ld),br*1.08),0.,1.1),vec2(q.x*1.1,u*1.6+T*(1.6+w.y))),f2=foam(clamp(max(lc,bh),0.,.8),vec2(q.x*.9,u*1.5+T*1.7)),f=max(fb,f2*.8);
float sh=ns(vec2(q.x*1.3,u*2.2+T*3.))*.45+ns(vec2(q.x*3.1,u*5.+T*5.))*.3+ns(vec2(q.x*8.,u*11.+T*7.))*.25*nr+.12*(1.-nr);m=normalize(m+vec3(0.,(sh-.5)*1.3,0.)*f);vec3 e=water(m,v,c,f,l);e*=1.-.26*f*(1.-smoothstep(.25,.7,sh))-.45*w.x*(1.-w.y)*smoothstep(8.,9.2,u)*(1.-smoothstep(11.8,13.,u))*(1.-thin*.7);o=vec4(e,1.);}`,['zen','sd','dc','o0','k0'],0);
// the open sea: flat but for ripples and the next waves of the set, which come in from the horizon. h: how far out the wave is, where its own mesh begins, h1: from where to where along the crest
OWN(2,1,WAT+PT+`layout(location=0)in vec3 a;out vec3 r;out vec4 q;void main(){float z=a.y+k0.y,X=a.x;if(X<-27.)X+=h.x;float s=z+k0.x,m=.45+.75*ns(vec2(s*.012,floor((a.x-15.)/46.)*7.)),y=a.z*m*1.5*smoothstep(-900.,-300.,-abs(a.y));q=vec4(X,s,y,z);r=pt(z,X,y);gl_Position=VP*vec4(r,1.);}`.replace('out vec3 r','uniform vec3 h;out vec3 r'),
WAT+`uniform vec3 h,h1;in vec3 r;in vec4 q;out vec4 o;void main(){if(q.w>h1.x&&q.w<h1.y&&abs(q.x-h.x)<h1.z*2.93)discard;float l=length(r),T=k0.z;vec3 v=-r/l,m=normalize(cross(dFdx(r),dFdy(r)));if(m.y<0.)m=-m;vec2 p=vec2(q.y,q.x+T*4.);
vec3 a=rip(p*vec2(.35,.55)+T*.3,.3),b=rip(p*vec2(1.1,1.9)-T*.5,.3),c=rip(p*vec2(.05,.11),.3);float k=1.-smoothstep(40.,260.,l),k2=1.-smoothstep(12.,70.,l);vec2 g=(a.yz-a.x)*.55*k+(b.yz-b.x)*.40*k2+(c.yz-c.x)*.35;m=normalize(m+vec3(g.y*.9,0.,-g.x*.9)*.9);
float X=-(o0.x+0.);vec3 w=vec3(.018,.40,.51);w=mix(w,vec3(.06,.58,.56),smoothstep(6.,60.,r.x-o0.x)*.85);w=mix(w,vec3(.02,.42,.46),smoothstep(.35,1.4,q.z));w*=.85+.3*c.x;
float f=foam(.24*smoothstep(.45,.8,c.x)*k+.55*smoothstep(1.0,1.5,q.z)*smoothstep(.5,.75,ns(vec2(q.y*.05,floor(q.x/46.)*3.))),p*vec2(.7,.9));o=vec4(water(m,v,w,f*.9,l),1.);}`,['zen','sd','dc','o0','k0','h','h1'],5);
// the trail a board leaves on the face: it is drawn up with the water
OWN(2,2,LIT+`layout(location=0)in vec4 a;out vec2 v;out vec3 p;void main(){v=vec2(gl_VertexID%2==0?-1.:1.,a.w);p=a.xyz;gl_Position=VP*vec4(a.xyz,1.);}`,WAT+`uniform float hot;in vec2 v;in vec3 p;out vec4 o;void main(){vec3 w=p+eye;float n=ns(vec2(w.x+w.y,w.z)*2.6)*.6+ns(vec2(w.x+w.y,w.z)*7.)*.4,e=1.-abs(v.x);o=vec4(mix(sunC*.72+skyC*.9,mix(vec3(1.,.30,.04),vec3(1.,.90,.35),smoothstep(.3,.9,e*n*2.)),hot*v.y),smoothstep(.15,.75,e*.7+(n-.42)*1.5-(1.-v.y)*.35)*min(1.,v.y*2.)*.8);}`,['hot'],12);
