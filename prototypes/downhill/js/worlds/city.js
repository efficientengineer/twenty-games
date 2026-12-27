// ---- the town: a street built of plain faces, each with a number for what it is made of; all the detail (windows, tiles, lane paint) is worked out here
OWN(1,0,LIT+`uniform vec3 off;layout(location=0)in vec3 a;layout(location=1)in vec4 nn;layout(location=2)in vec4 cc;out vec3 r,w_;out vec4 c;flat out vec3 n;flat out float m;
void main(){r=vec3(a.x-eye.x,a.y+off.y-eye.y,-a.z-off.x);w_=a;c=cc;m=floor(nn.w*255.+.5);n=nn.xyz*2.-1.;gl_Position=VP*vec4(r,1.);if(m>127.)gl_Position.z-=.0004*gl_Position.w+.002;}`,
LIT+FOG+`in vec3 r,w_;in vec4 c;flat in vec3 n;flat in float m;out vec4 o;
float h2(vec2 p){return fract(sin(dot(p,vec2(127.1,311.7)))*43758.5);}float ns(vec2 p){vec2 i=floor(p),f=p-i;f*=f*(3.-2.*f);return mix(mix(h2(i),h2(i+vec2(1,0)),f.x),mix(h2(i+vec2(0,1)),h2(i+1.),f.x),f.y);}
float bx(float v,float a,float b,float f){return clamp((v-a)/f+.5,0.,1.)*clamp((b-v)/f+.5,0.,1.);}
void main(){float l=length(r),sh=step(127.5,m),M=m-128.*sh;vec3 w=w_,N=n;
// houses stand level on the hill: their windows count from their own floor, which comes in the place of the slope of the wall
if(M>4.5&&M<6.5){w.y+=(n.y*.5+.5)*153.;N.y=0.;}

// what hangs between the camera and the skater thins out
if(l<6.&&(M<.5||M>10.5||abs(M-7.)<.5)&&r.y>.1&&l<(M>10.5?6.:4.2)&&fract(52.98*fract(dot(floor(gl_FragCoord.xy),vec2(.0671,.00584))))>=l*(M>10.5?.17:.26)-.2)discard;float near=1.-smoothstep(18.,70.,l),L=lamp*lamp;N=normalize(N);vec3 v=r/l,b=c.rgb,em=vec3(0.);b*=1.12;vec2 p=w.xz,f=fwidth(p)*.75+.001;float u=abs(N.x)>.5?w.z:w.x,fu=fwidth(u)*.8+.001,fy=fwidth(w.y)*.8+.001,gl=0.,q=mod(w.z,112.),X=abs(w.x);
if(M>.5&&M<4.5){float g=ns(p*7.)*near,y=ns(p*vec2(.31,.23));b*=.93+.10*y+.08*g;
 if(M<1.5){float W_=0.;W_=bx(X,.0,.07,f.x)*step(.5,fract(q/8.))*step(q,94.)*step(X,1.);W_=max(W_,bx(X,4.05,4.15,f.x)*step(q,93.)*.7);
  W_=max(W_,(bx(q,97.,100.,f.y)+bx(q,107.,110.,f.y))*bx(fract(w.x/1.1),.25,.75,f.x/1.1)*step(X,6.4));W_=max(W_,bx(q,95.3,95.8,f.y)*step(X,6.4));b=mix(b,vec3(.88),W_*(.75+.25*ns(p*3.)));
  vec2 d=vec2(w.x-2.6,mod(w.z,56.)-28.);float e=length(d);b=mix(b,vec3(.17),bx(e,-1.,.38,f.x)*.8);b=mix(b,vec3(.30),bx(e,.29,.33,f.x));b*=1.-.25*smoothstep(.05,.0,abs(ns(p*.35)-.5))*near;}
 else if(M<2.5){vec2 t=abs(fract(p/1.5)-.5);b*=1.-.30*near*max(bx(t.x,.49,1.,f.x/1.5),bx(t.y,.49,1.,f.y/1.5));b*=.96+.08*h2(floor(p/1.5));}
 else if(M<3.5){vec2 z=p/.8,i=floor(z),t=abs(fract(z)-.5);b*=mix(.93,mod(i.x+i.y,2.)<.5?.93:1.,near)+.05*h2(i)*near;b*=1.-.22*near*max(bx(t.x,.488,1.,f.x),bx(t.y,.488,1.,f.y));if(N.y<.5)b=c.rgb*.8;gl=.10;}
 else{vec2 t=abs(fract(p/5.)-.5);b*=1.-.22*near*max(bx(t.x,.497,1.,f.x*.2),bx(t.y,.497,1.,f.y*.2))*step(.5,N.y);}
 if(N.y>.5&&X<13.&&w.z<30.){float s=bx(w.z,19.,21.,f.y);vec2 t=floor(p);b=mix(b,mod(t.x+t.y,2.)<.5?vec3(.05):vec3(.95),s);}}
else if(M>4.5&&M<5.5){float s=floor(c.a*255.+.5),t=floor(mod(s,3.)),W=t<.5?2.4:t<1.5?3.2:1.6,Y=(w.y-4.1)/3.4;vec2 z=vec2(u/W,Y),i=floor(z),e=fract(z),F=vec2(fu/W,fy/3.4);float g=t<1.5?bx(e.x,.22,.78,F.x)*bx(e.y,.25,.82,F.y):bx(e.x,.05,.95,F.x)*bx(e.y,.10,.90,F.y),k=mix(g,t<1.5?.32:.72,smoothstep(.25,.7,max(F.x,F.y))),h=h2(i+s);
 vec3 R=reflect(v,N),G=mix(vec3(.07,.10,.15),hzC*.75+.1*sunC,.22+.5*clamp(R.y*1.5+.3,0.,1.));if(t<.5)b*=1.-.10*near*step(.5,fract(w.y*3.+.5*step(.5,fract(u*1.5))));b*=.9+.1*step(.12,e.y);b=mix(b,G,k);em=k*L*step(.52,h)*mix(vec3(1.,.72,.36),vec3(.65,.85,1.),step(.86,h))*.85*mix(1.,.6,smoothstep(.25,.7,F.y));}
else if(M>5.5&&M<6.5){float s=floor(c.a*255.+.5),z=u/4.2,i=floor(z),e=fract(z)*4.2,h=h2(vec2(i,s)),dr=step(.62,h),gw=bx(e,.22,3.98,fu)*bx(w.y,mix(.55,.08,dr*step(2.6,e)),2.95,fy)*(1.-bx(e,2.05,2.12,fu))*(1.-dr*bx(e,2.98,3.06,fu));
 vec3 sg=.5+.45*cos(6.28*(h*3.+vec3(0.,.33,.67))),in_=mix(vec3(1.,.80,.52),sg,.35);float sv=bx(fract(w.y/.72),.08,.62,fy*1.4)*step(.35,h2(vec2(floor(u*3.1),floor(w.y/.72))+s));
 vec3 G=mix(vec3(.08,.10,.13)+in_*(.10+.22*sv),hzC*.8,.10+.55*pow(1.-abs(dot(v,N)),2.));b*=.72;b=mix(b,G,gw);em=gw*L*in_*(.45+.5*sv)*(.6+.4*h);float bd=bx(w.y,3.12,3.92,fy),lt=bx(w.y,3.32,3.72,fy)*step(.35,h2(vec2(floor(u*3.4),i+s)))*bx(fract(u*3.4),.12,.88,fu*3.4)*bx(e,.8,3.4,fu);b=mix(b,mix(sg*.55,vec3(.96),lt),bd);em+=bd*L*mix(sg*.35,vec3(1.,.95,.85),lt)*.8;}
else if(M>6.5&&M<7.5){float s=abs(N.x)>.5?fract(w.y*4.):fract((abs(w.x)>9.?w.z*.625:w.x*2.));b*=1.-.35*step(.5,s)*step(9.,abs(w.x))-.12*bx(s,.94,1.,.05)*near;if(abs(w.x)<9.)b*=.92+.12*ns(p*vec2(9.,1.));}
else if(M>7.5&&M<8.5)gl=.5;
else if(M>8.5&&M<9.5){float a=ns(p*vec2(.10,.5)+vec2(p3*.25,p3*.35)),e=ns(p*vec2(.35,1.7)-vec2(p3*.4,0.));N=normalize(vec3((a-.5)*.16,1.,(e-.5)*.18));b=vec3(.03,.16,.22);gl=1.3;}
else if(M>9.5&&M<10.5){// signs carry a column of letters
 if(abs(N.z)>.5&&X>9.){vec2 z=vec2(u*7.,w.y*7.),e=fract(vec2(w.y/.7,0.));b=mix(b,vec3(.98,.96,.9),step(.42,h2(floor(z)))*bx(e.x,.14,.86,fy/.7)*bx(fract((X-.15)/.9),.2,.8,fu)*near);}
 em=b*(.30+L*1.1);}
else if(M>10.5)b*=.78+.44*ns(vec2(u*5.,w.y*5.));
if(gl>0.){vec3 R=reflect(v,N);float F=.10+.7*pow(1.-max(dot(-v,N),0.),4.);em+=gl*(mix(hzC,skyC,clamp(R.y*1.6,0.,1.))*F+sunC*1.3*pow(max(dot(R,sun),0.),50.)*(1.-sh));}
float k=max(dot(N,sun),0.);if(sh>.5)k*=.18;vec3 e=b*(sunC*(k+.16)+skyC*(.80+.30*N.y+.14*N.x))+em;
// the lamps along the street: pools of light on whatever is under them
if(L>.02){float z=mod(q,28.)-14.,d=X-6.2;float P_=exp(-(z*z*.022+d*d*.03+(M>4.5&&M<6.5?max(0.,w.y-2.)*.35:0.)));e+=b*L*vec3(1.,.78,.48)*P_*.72+b*L*vec3(.35,.30,.62)*.30;}
o=vec4(fog(e,l*.92),1.);}`,['off']);
