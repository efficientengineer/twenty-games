// ---- the dirt track: a closed curve that lies in the plane and is turned under the eye. pc: where the eye's origin is in it, then 0 for the land around, else 1 + the first row of the piece; cs: how it is turned
{const PL=`uniform vec3 pc,cs;vec3 pl(vec3 a){a.xz-=pc.xy;return vec3(a.x*cs.x+a.z*cs.y,a.y-eye.y,a.z*cs.x-a.x*cs.y);}vec3 pn(vec3 n){return vec3(n.x*cs.x+n.z*cs.y,n.y,n.z*cs.x-n.x*cs.y);}`;
OWN(3,0,LIT+PL+`layout(location=0)in vec3 a;layout(location=1)in vec4 q;layout(location=2)in vec4 h;out vec3 r,n,rt;out vec2 w,p;out vec2 f;flat out float k;void main(){r=pl(a);p=a.xz;k=pc.z;vec2 m=q.xy*2.-1.;n=pn(vec3(m.x,sqrt(max(0.,1.-dot(m,m))),m.y));vec2 d=h.xy*2.-1.;rt=pn(vec3(d.x,0.,d.y));f=q.zw;w=vec2(float(gl_VertexID%39)*.5-9.5,(float(gl_VertexID/39)+pc.z-1.)*cs.z/(cs.z>9e2?2240.:1472.));gl_Position=VP*vec4(r,1.);}`,
LIT+FOG+`uniform vec3 cs;uniform sampler2D TT;in vec3 r,n,rt;in vec2 w,p,f;flat in float k;out vec4 o;float h2(vec2 p){return fract(sin(dot(p,vec2(127.1,311.7)))*43758.5);}float ns(vec2 p){vec2 i=floor(p),f=p-i;f*=f*(3.-2.*f);return mix(mix(h2(i),h2(i+vec2(1,0)),f.x),mix(h2(i+vec2(0,1)),h2(i+1.),f.x),f.y);}
void main(){float l=length(r),nr=1.-smoothstep(12.,60.,l),ng=q0.y<0.?1.:0.,A=ns(p*.23),b=ns(p*3.1),g=ns(p*11.)*nr;vec3 m=normalize(n),dry=ng>.5?vec3(.56,.335,.20):vec3(.55,.32,.185),wet=ng>.5?vec3(.27,.14,.075):vec3(.29,.125,.065),gr=mix(vec3(.23,.43,.09),vec3(.40,.60,.16),A*.5+b*.2+.3*smoothstep(-.12,.12,sin(p.x*.62+p.y*.21)));vec3 c;
if(k<.5){float d=f.x*60.;c=ng>.5?mix(dry,wet,.35+.4*A)*.72:mix(gr,dry*.92,(1.-smoothstep(8.,13.+9.*A,d))*(.35+.5*b));}
else{float s=w.y,ax=abs(w.x),bk=abs(f.y*2.-1.)*2.,fc=f.x-.5,wb=1.1*sin(s*.05)+sin(s*.017),u=w.x+wb*(1.-bk);
// ruts: long grooves that wander along the line; deep where everybody turns
float R0=ns(vec2(u*2.3,s*.07)),R1=ns(vec2(u*2.3+.35,s*.07)),in_=1.-smoothstep(3.2,5.4,ax),dp=in_*(.35+.65*bk)*(1.-smoothstep(40.,130.,l)*.6);m=normalize(m-rt*(R1-R0)*1.5*dp+(b-.5)*.10*nr);
float rt_=smoothstep(.30,.62,R0),q=mix(.45,1.-rt_,dp);q=mix(q,.95,smoothstep(.05,.30,fc)*.6*in_);c=mix(dry,wet,clamp(q*.8+(A-.5)*.5,0.,1.));c*=.90+.22*g+.10*b;
// the crumbs thrown to the side, then the verge
c=mix(c,dry*1.08,smoothstep(4.4,5.6,ax+b*.8)*.75);if(ng<.5)c=mix(c,gr,smoothstep(6.6,8.2,ax+(b-.5)*2.6+(A-.5)*2.)*(1.-bk*.55));else c=mix(c,mix(dry,wet,.35+.4*A)*.72,smoothstep(7.,9.,ax));
// the tyre's own line, behind you
float ds=s-p1;ds-=cs.z*floor(ds/cs.z+.5);if(ds<1.&&ds>-120.)c*=1.-.42*smoothstep(.4,.7,textureLod(TT,vec2((w.x+80.)/161.25,(p1+ds)/160.),0.).r);}
float K=max(dot(m,sun),0.);vec3 e=c*(sunC*K+skyC*(.55+.45*m.y));if(lamp>0.)e+=c*lamp*exp(-l/60.);o=vec4(fog(e,l),1.);}`,['pc','cs'],0);
// what is built on it. Red over 4: people, green how high in the row, blue which row; 5: a screen
OWN(3,1,LIT+PL+`layout(location=0)in vec3 a;layout(location=1)in vec3 q;layout(location=2)in vec3 h;out vec3 r,n,c;out float u;void main(){vec3 b=a;b.y+=pc.z;r=pl(b);n=pn(q);c=h;u=dot(a.xz,normalize(vec2(q.z,-q.x)+1e-5));gl_Position=VP*vec4(r,1.);}`,
LIT+FOG+`uniform vec3 cs;in vec3 r,n,c;in float u;out vec4 o;float h1(float n){return fract(sin(n*91.345)*47453.5);}void main(){float l=length(r);vec3 m=normalize(n),b=c;if(dot(m,r)>0.)m=-m;float em=0.,al=1.;
if(c.r>3.9&&c.r<4.9){float x=u/.62+c.b*.37,i=floor(x),R=floor(c.b+.5),a=h1(i+R*37.7),q=h1(a*9.+3.),st=c.r>4.2?1.75:1.;vec2 v=vec2(x-i-.5,c.g*st-.09*max(0.,sin(p3*(5.+3.*q)+a*40.))*step(.45,q));
float hd=length(vec2(v.x,(v.y-(st>1.?1.45:.74))*(st>1.?1.:1.6)))-.21,bd=max(abs(v.x)-.38+.10*max(0.,v.y-(st>1.?.9:.3)),v.y-(st>1.?1.28:.56));vec3 sh=a<.25?vec3(.85,.16,.12):a<.42?vec3(.95,.75,.15):a<.62?vec3(.9):a<.8?vec3(.12,.3,.7):vec3(.12,.13,.15);
float fw=smoothstep(.25,1.1,fwidth(x));if(st>1.&&min(hd,bd)>0.)discard;b=hd<0.?mix(q<.5?sh:vec3(.80,.56,.42),vec3(.25,.16,.10),step(.0,v.y-(st>1.?1.5:.79))*.8):bd<0.?sh*(.75+.25*q):vec3(.13,.14,.21);b=mix(b,sh*.8+.06,fw);m=normalize(m+vec3(0.,1.5,0.));if(st<1.5)em=.32;if(h1(i+R*13.+floor(p3*5.))>.9988){b=vec3(1.);em=3.;}}
else if(c.r>5.9){em=1.;al=c.g*.7*smoothstep(-6.,20.,r.y+eye.y)*smoothstep(6.,30.,l);b=vec3(.8,.9,1.);}
// the screen: SKA, then the place you are in. Letters are three by five dots, a number each
else if(c.r>4.9){vec2 v=vec2((u-c.b)*.5+6.5,c.g*7.),i=floor(v),z=fract(v)-.5;int g=int(cs.z+.5),k=int(i.x-1.)/4,x=int(i.x-1.)%4,y=int(i.y)-1;bool w=fract(p3*.2)<.5||g<1;int n=w?ivec3(31183,23469,11245)[k]:k<1?int[](11415,29671,29647,23497,31183,31215)[g-1]:k<2?(g<2?31183:g<3?27501:g<4?27565:29842):g<2?29842:g<4?27502:23533;
float t=i.x>0.&&x<3&&y>=0&&y<5&&k<3?float((n>>(y*3+2-x))&1):0.;b=mix(w?vec3(.55,.03,.02):vec3(.02,.05,.30),vec3(1.,.85,.12),t)*(1.-.5*smoothstep(.35,.5,max(abs(z.x),abs(z.y))));em=1.3;}
else if(max(c.r,c.b)>1.5)em=1.;
vec3 e=b*(sunC*max(dot(m,sun),0.)+skyC*(.7+.3*m.y))+b*em;o=vec4(em>0.?e:fog(e,l),al);}`,['pc','cs'],2)}
