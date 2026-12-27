// ---- the ice track: three programs of its own. 0 the solid part of the ribbon (ice, boards, ground), 1 what has holes (glass, people), 2 the houses or stacks of containers behind. w: metres to the side and along, what it is, a measure of its own (height on a wall, -1..1 across the ice)
// the words on the boards, in letters of four by five dots, a hex figure to a row from the top
{const FT={S:'78e1e',K:'9aca9',A:'69f99',B:'e9e9e',R:'e9ea9',U:'99996',D:'e999e',E:'f8e8f',T:'e4444',O:'69996',X:'99699',N:'9dbb9',H:'99f99',F:'f8e88',P:'e9e88',G:'78b97'},WD='SKA BRASS RUDE TUBA HORNS OFFBEAT SKANK UPBEAT SAX UPSTROKE'.split(' '),
GLS=`const int WL[${WD.length}]=int[](${WD.map(w=>w.length)}),GL[${WD.length*8}]=int[](${WD.map(w=>[...w.padEnd(8)].map(c=>parseInt(FT[c]||0,16)))});
`,V=LIT+BND+`uniform float so;layout(location=0)in vec4 a;layout(location=1)in vec3 b;out vec3 r;out vec4 w;out vec4 q;void main(){float s=a.z+so,ds=s+eye.z,t=bc(ds).z;r=bd(a.x,a.y-q0.x*s-eye.y,ds);w=vec4(a.x,s,b.xy);q=vec4(cos(t),sin(t),a.w,b.z);gl_Position=VP*vec4(r,1.);}`,
H=LIT+FOG+`float h1(float n){return fract(sin(n*91.345+4.1)*47453.5);}float h2(vec2 p){return fract(sin(dot(p,vec2(127.1,311.7)))*43758.5);}float ns(vec2 p){vec2 i=floor(p),f=p-i;f*=f*(3.-2.*f);return mix(mix(h2(i),h2(i+vec2(1,0)),f.x),mix(h2(i+vec2(0,1)),h2(i+1.),f.x),f.y);}
float bx(vec2 p,vec2 a,vec2 b,vec2 f){vec2 u=smoothstep(a-f,a+f,p)*(1.-smoothstep(b-f,b+f,p));return u.x*u.y;}
// pools of light under the masts, one every 35 m
vec3 pool(float s){return lamp*vec3(1.,.96,.86)*(.62+.38*cos((s-17.)*.17952));}
`,L=H+GLS+`uniform sampler2D TT;in vec3 r;in vec4 w;in vec4 q;out vec4 o;
// the boards: panels like those of sponsors, and arrows on the outside of a sharp bend
vec3 bdp(float s,float y,float sd,float k,float f){float i=floor(s/5.),u=fract(s/5.),h=h1(i+sd*7.),e=max(f,.01);vec3 a=h<.25?vec3(1.,.27,.07):h<.5?vec3(.96):h<.7?vec3(.08,.09,.14):h<.86?vec3(1.,.78,.08):vec3(.05,.42,.72),z=h<.25||h>.7?vec3(.06,.06,.09):h<.5?vec3(.92,.16,.08):vec3(1.,.97,.92);
 // one word to a panel, read forwards from the ice on both sides
 int n=int(h1(i*3.7+sd)*${WD.length}.),m=WL[n];float cw=min(.2,4.4/float(m*5)),g=(.5-sd*(u-.5))*5./cw-2.5/cw+float(m*5)*.5-.5,x=floor(g),yy=floor((y-.24)/.14);int k5=int(x)/5,cx=int(x)-k5*5;float t=g>=0.&&k5<m&&cx<4&&yy>=0.&&yy<5.?float(GL[n*8+k5]>>(int(yy)*4+3-cx)&1):0.;
 vec3 c1=mix(a,z,clamp(t,0.,1.)*(1.-smoothstep(.15,.6,f)));if(k*sd<-.026){float v=fract((s+abs(y-.58)*1.5)/2.);c1=mix(vec3(.07,.07,.09),vec3(1.,.80,.05),smoothstep(.0,.03+f*.5,v)*(1.-smoothstep(.5,.53+f*.5,v)));}
 c1=mix(vec3(1.,.80,.08),c1,smoothstep(.13,.13+e,y));return mix(c1,vec3(.06,.12,.45),smoothstep(1.02,1.02+e,y));}
void main(){float l=length(r),m=w.z,sd=sign(w.x);vec3 c,em=vec3(0.),n=vec3(0.,1.,0.),v=r/l;vec2 fw=fwidth(w.xy)+.002;
if(m<.5){n=normalize(vec3(0.,1.,q.z*-1.+q0.x));n=vec3(-n.z*q.y,n.y,n.z*q.x);float near=1.-smoothstep(12.,70.,l),a=ns(w.xy*vec2(.7,.16)),sc=near>0.?(smoothstep(.80,.95,ns(vec2(w.x*14.+sin(w.y*.21)*9.,w.y*.23)))+smoothstep(.82,.95,ns(vec2(w.x*11.-sin(w.y*.16+2.)*12.,w.y*.19))))*near:0.;
 c=mix(vec3(.62,.80,.93),vec3(.46,.68,.88),a);
 // paint under the ice: a red line, blue lines, a ring with a star of the town
 float y=mod(w.y,140.),p=1.-smoothstep(.22,.22+fw.y,abs(y-70.));c=mix(c,vec3(.90,.12,.12),p*.8);p=1.-smoothstep(.15,.15+fw.y,abs(abs(y-70.)-12.));c=mix(c,vec3(.06,.26,.85),p*.75);vec2 g=vec2(w.x,y-24.);float d=length(g),fd=max(fw.x,fw.y);p=(1.-smoothstep(.12,.12+fd,abs(d-3.)))+(1.-smoothstep(1.9,1.9+fd,d+abs(sin(atan(g.x,g.y)*2.5))*1.1));c=mix(c,vec3(1.,.27,.07),clamp(p,0.,1.)*.7);
 // the finish: checks across
 y=mod(w.y-20.+20.,1120.)-20.;if(abs(y)<1.6){vec2 z=floor(vec2(w.x,y)*1.25);c=mix(vec3(.05),vec3(.97),mod(z.x+z.y,2.));}
 c=mix(c,vec3(.95,.98,1.),clamp(sc*.42+smoothstep(.80,1.,abs(w.w))*.55,0.,1.));float dp=w.y-p1;if(dp<1.2&&dp>-150.){float T=texture(TT,vec2((w.x+80.)/161.25,w.y/160.)).r;c=mix(c,vec3(1.),smoothstep(.7,.95,T)*.7);}
 // the ice mirrors what stands beside it: boards, people, windows, sky
 vec3 R=reflect(v,normalize(n+vec3(ns(w.xy*vec2(2.,.7))-.5,0.,a-.5)*.05));vec3 Q=vec3(R.x*q.x+R.z*q.y,R.y,R.z*q.x-R.x*q.y);float t=(sign(Q.x)*(q0.y+.6)-w.x)/(abs(Q.x)<.02?.02*sign(Q.x):Q.x),y1=Q.y*t,s0=w.y-Q.z*t;vec3 e=mix(hzC,skyC*1.3,clamp(R.y*2.,0.,1.));
 if(y1<1.2)e=bdp(s0,y1,sign(Q.x),q.w,.2)*(skyC+pool(s0)+sunC*.4);else if(y1<11.){float b=smoothstep(3.,4.,y1);e=mix(e,mix(vec3(.16,.13,.14)*(skyC*2.+lamp),vec3(.2,.17,.17)*(skyC+sunC)*2.+lamp*vec3(1.5,.95,.4)*smoothstep(.52,.72,ns(vec2(s0*.6,y1*.3))),b),1.-smoothstep(8.,11.,y1));}
 float F=.10+.72*pow(1.-max(-v.y,0.),3.);em=e*F+sunC*.55*pow(max(dot(R,sun),0.),160.);c*=1.-F*.75;}
else if(m<1.5){float f=max(fw.y,fwidth(w.w));c=bdp(w.y,w.w,sd,q.w,f);n=vec3(-sd*q.x,.35,-sd*q.y);float sx=smoothstep(.8,.95,ns(vec2(w.y*.6,w.w*22.)))*(1.-smoothstep(10.,40.,l));c=mix(c,vec3(.75),sx*.4);c*=.72+.28*smoothstep(0.,.35,w.w);}
else if(m<2.5)c=vec3(.88,.90,.94);
else{float a=ns(w.xy*vec2(1.2,1.2));c=mix(vec3(.80,.85,.93),vec3(.62,.67,.76),a);if(m>3.5){c=mix(vec3(.30,.31,.36),vec3(.42,.40,.42),h2(floor(vec2(w.y*.7,w.w))));n=vec3(sd*q.x,.2,sd*q.y);}}
float k=max(dot(normalize(n),sun),0.);vec3 z=c*(sunC*k+skyC*(.62+.38*n.y)+pool(w.y)*(m<.5?.62:.78)+(m>1.5?lamp*.12:0.))+em;o=vec4(fog(z,l),1.);}`,
// glass on posts, and three rows of people: a body, a head with a hat, some with their arms up, some with a flag or a light
P=H+`uniform float so;in vec3 r;in vec4 w;in vec4 q;out vec4 o;void main(){float l=length(r),m=w.z,y=w.w;vec3 c;
if(m<5.5){float p=abs(fract(w.y/2.4)-.5)*2.4,f=fwidth(w.y)+.01;if(p<1.2-max(.05,f*.5)&&y<1.02)discard;c=vec3(.55,.60,.68)*(skyC+sunC*.6+lamp*.6);}
else{float j=m-6.,u=w.y/.6+j*.37,i=floor(u),h=h2(vec2(i,j)),g=h1(i*1.7+j*31.),x=(fract(u)-.5)*.6+(g-.5)*.1,hy=h*.22-.1+(g>.45?.10*abs(sin(p3*(4.+2.*h)+g*20.)):0.),Y=y-hy,ax=abs(x),e=fwidth(w.y)*.6+.004;
 float bo=1.-smoothstep(.235-e,.235+e,ax+smoothstep(1.12,1.38,Y)*.14);if(Y>1.36)bo=0.;if(Y<1.02)bo=1.;float hd=1.-smoothstep(.125-e,.125+e,length(vec2(x*1.08,Y-1.5))),up=step(.62,h),wv=.05*sin(p3*7.+h*30.),ar=up*(1.-smoothstep(.05-e*.4,.05+e,abs(ax-.23-(Y-1.2)*.10-wv)))*step(1.15,Y)*step(Y,1.86),fl=step(.93,g)*bx(vec2(x+.02*sin(p3*9.+Y*20.),Y),vec2(-.27,1.62),vec2(.27,1.94),vec2(.01));
 if(max(max(bo,hd),max(ar,fl))<.5&&e<.4)discard;if(e>=.4&&y>1.5)discard;
 vec3 J=h<.16?vec3(.85,.18,.12):h<.3?vec3(.95,.62,.10):h<.42?vec3(.12,.36,.62):h<.55?vec3(.16,.17,.22):h<.68?vec3(.90,.88,.84):h<.8?vec3(.14,.50,.42):h<.9?vec3(.55,.20,.45):vec3(.30,.32,.38);
 c=J*(ax<.025&&Y<1.3?.6:1.)*(.78+.22*smoothstep(.24,.05,ax));if(Y>1.27&&Y<1.38)c=mix(c,vec3(1.,.27,.07),step(.5,g));if(hd>.5&&bo<.5)c=Y>1.53?(g<.3?vec3(.9,.15,.1):g<.6?vec3(.95):g<.8?vec3(1.,.75,.1):vec3(.12,.14,.25)):vec3(.88,.62,.48);if(fl>.5)c=x<0.?vec3(1.,.27,.07):vec3(1.,.97,.92);
 c*=(skyC*.9+sunC*.75+pool(w.y)*.62)*(1.-.13*j)*(y<.9?.72:1.);}
o=vec4(fog(c,l),1.);}`;
OWN(4,0,V,L,['so']);OWN(4,1,V,P,['so'],1);
OWN(4,2,LIT+BND+`layout(location=0)in vec3 a;layout(location=1)in vec3 nn;layout(location=2)in vec3 cc;layout(location=3)in vec4 q;out vec3 r,p,n;flat out vec4 h;flat out vec2 k;
void main(){float ds=q.y+eye.z;ds-=${LOOP}.*floor(ds/${LOOP}.+.5);float s=-eye.z+ds,e=sign(q.x);h=fract(sin(vec4(1.,2.,3.,4.)*(floor(mod(q.y,1120.)*2.)*.731+e*3.7))*4375.85);float H=q0.z>.5?6.4+4.6*h.x:2.6*(1.+floor(h.x*3.6)),y=a.y<0.?a.y*6.:a.y<=1.?a.y*H:H+a.y-1.;
p=vec3(a.x,y,a.z);r=bd(q.x+e*a.x,q.z-q0.x*s-eye.y+y,ds-a.z);n=tn(vec3(nn.x*e,nn.yz),ds);k=vec2(cc.x+(abs(nn.x)<.5&&cc.x<.5?.25:0.),H);gl_Position=ds>-14.&&ds<330.?VP*vec4(r,1.):vec4(2.,2.,2.,1.);}`,
H+`in vec3 r,p,n;flat in vec4 h;flat in vec2 k;out vec4 o;void main(){float l=length(r),f=fwidth(p.y)+fwidth(p.z)+fwidth(p.x)+.005;vec3 c,em=vec3(0.),m=normalize(n);vec2 fv=vec2(f);
if(q0.z>.5){if(k.x>.5)c=vec3(.86,.90,.97)*(.92+.08*sin(p.x*9.));else{c=h.y<.18?vec3(.86,.62,.30):h.y<.36?vec3(.78,.40,.30):h.y<.52?vec3(.55,.66,.72):h.y<.7?vec3(.88,.80,.64):h.y<.85?vec3(.58,.66,.50):vec3(.70,.34,.28);c*=.9+.1*ns(vec2(p.z,p.y)*3.);float z=k.x>.1?p.x-4.5:p.z;
 // half-timbered or plastered; windows in rows, a shop below
 if(h.z>.55&&p.y>3.3){vec2 b=abs(fract(vec2(z/2.05+.5,(p.y-3.3)/2.7))-.5);float d=min(abs(b.x-.5)*2.05,abs(b.y-.5)*2.7);d=min(d,abs(b.x*2.05-b.y*2.7+.12)+.02);c=mix(vec3(.24,.15,.10),c,smoothstep(.10,.10+f,d));}
 vec2 g=vec2(z/2.05+.5,(p.y-3.5)/2.7),i=floor(g),u=(g-i-.5)*vec2(2.05,2.7);if(p.y>3.5&&p.y<k.y+2.9&&(p.y<k.y-.2||abs(z)<1.)&&abs(z)<3.6){float w=bx(u,vec2(-.52,-.85),vec2(.52,.85),fv),t=bx(u,vec2(-.42,-.75),vec2(.42,.75),fv)*(1.-(1.-smoothstep(.03,.03+f,min(abs(u.x),abs(u.y-.25)))));float s=bx(vec2(abs(u.x),u.y),vec2(.55,-.85),vec2(.85,.85),fv);c=mix(c,h.w<.5?vec3(.20,.34,.28):vec3(.45,.16,.13),s*step(.4,h.z));c=mix(c,vec3(.93,.92,.88),w);float on=step(.42,h2(i+h.xy*37.));vec3 G=mix(vec3(1.,.62,.24),vec3(1.,.82,.50),h2(i+h.zw*9.));c=mix(c,vec3(.10,.13,.19),t);em=t*on*lamp*G*(1.05+.25*u.y);}
 else if(p.y<3.2&&p.y>0.){float t=bx(vec2(abs(z),p.y),vec2(.35,.5),vec2(3.3,2.35),fv);c=mix(c*.6,vec3(.12),t);em=t*lamp*vec3(1.,.70,.32)*(.7+.3*step(.5,fract(z*1.3)));float a=step(2.4,p.y)*step(p.y,3.05);c=mix(c,step(.5,fract(z*1.1))>.5?vec3(.95):h.w<.5?vec3(.85,.16,.10):vec3(.12,.40,.30),a);}
 c=mix(c,vec3(.92,.95,1.),smoothstep(3.08,3.12,p.y)*(1.-smoothstep(3.24,3.28,p.y)));}}
else{float L=floor(p.y/2.6),y=p.y-L*2.6,g=h2(vec2(L,h.y*50.)),z=k.x>.1?p.x*3.:p.z,d=min(min(y,2.6-y),6.2-abs(z));c=g<.22?vec3(.80,.17,.11):g<.42?vec3(.08,.30,.58):g<.58?vec3(1.,.48,.08):g<.72?vec3(.13,.50,.40):g<.88?vec3(.93,.93,.90):vec3(.95,.74,.10);if(m.y>.5)c=vec3(.88,.92,.97);else{c*=1.-.30*step(.5,fract(z*3.2))*(1.-smoothstep(.06,.25,f));
 float t=bx(vec2(z,y),vec2(-4.+h.z*2.,.95),vec2(-1.+h.z*2.,1.65),fv)*step(.35,h.w);c=mix(c,g>.72&&g<.88?vec3(.1,.25,.5):vec3(.96),t*step(.3,fract(z*1.9)));c*=.55+.45*smoothstep(.10,.10+f,d);}}
o=vec4(fog(c*(sunC*max(dot(m,sun),0.)+skyC*(.68+.32*m.y)+lamp*vec3(1.,.86,.66)*(.10+.42*exp(-max(p.y,0.)*.16)))+em,l),1.);}`)}
