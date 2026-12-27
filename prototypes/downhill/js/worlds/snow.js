// ---- snow. g.z: metres inside the piste; g.w: over 0 a kicker, up to 1 at its lip, under 0 the shadow of a tree; q0.z: which of the three mountains
SH[20]=[GVS,GF0.replace('void main',`vec2 ng(vec2 p){vec2 i=floor(p),f=p-i,u=f*f*(3.-2.*f);float a=h2(i),b=h2(i+vec2(1.,0.)),c=h2(i+vec2(0.,1.)),e=h2(i+1.);return 6.*f*(1.-f)*(vec2(b-a,c-a)+(a-b-c+e)*u.yx);}void main`)+`float gr=smoothstep(-.5,.5,g.z)*(1.-step(.5,q0.z)*step(q0.z,1.5)),kk=smoothstep(.0,.12,g.w),pd=1.-smoothstep(-2.5,.4,g.z),nr=1.-smoothstep(14.,70.,l),tx=dFdx(T);
// combed by the machine; in the powder small waves of the wind
if(l<70.)d.x+=nr*gr*(1.-kk)*(1.-t)*.085*sin(w.x*9.);if(l<90.&&gr<1.){d+=ng(w*vec2(.42,.23))*(.22*pd+.10*(1.-gr))*(1.-smoothstep(40.,90.,l))*(1.-kk);}
if(l<40.)d.x+=tx*2.;`+GF1+`float st=1.-smoothstep(.70,.92,n.y),nn_=ns(w*vec2(.16,.10)),sh=clamp(-g.w*1.7,0.,1.);k*=1.-.88*sh;c=mix(vec3(.95,.97,1.),vec3(.64,.74,.88),st*.7);c*=.965+.05*nn_;
// lane beside lane of the machine, light and dark, with a seam between
float ps=g.z/5.2,b=fract(ps*.5)-.5,fz=fwidth(ps)*.5+.004;c*=1.-gr*(1.-kk)*(.045*smoothstep(-fz,fz,b)*smoothstep(-fz,fz,.5-abs(b)*1.)+.16*(1.-smoothstep(.0,.02+fz,min(abs(b),.5-abs(b))))*nr);
c=mix(c,vec3(.80,.87,.97),(1.-smoothstep(.15,.7,abs(g.z+.35)))*.6*(1.-kk)*step(q0.z,.5));
c=mix(c,vec3(.985,.99,1.),pd*.5*(1.-st));if(l<22.&&pd>.0)em=vec3(.9)*step(.992,h2(floor(w*16.)+floor(r.xy*3.)))*(1.-smoothstep(8.,22.,l))*k;
// what lies under the snow: rock where nothing holds on to it, and ice up on the glacier
float rk=n.y>.62?0.:1.-smoothstep(.40,.50,n.y+.22*(ns(vec2(w.x*.5+w.y*.3,y*.45))-.5));if(rk>0.){float u=w.x+w.y,a=ns(vec2(u*.10+y*.05,y*.16)),q=ns(vec2(u*.30-y*.2,y*.42));vec3 R_=mix(vec3(.27,.28,.37),vec3(.62,.60,.66),a*.6+q*.5);if(q0.z>.5&&q0.z<1.5)R_=mix(mix(vec3(.16,.50,.72),vec3(.55,.86,.96),a*.6+q*.5),R_,smoothstep(.55,.75,ns(w*.03+3.)));R_=mix(R_,vec3(.93,.96,1.),smoothstep(.70,.80,q+.10*nn_)*.8*smoothstep(.10,.30,n.y));c=mix(c,R_,rk);em+=c*rk*(skyC+sunC)*.22;}
// a jump: clean cut snow, the last step before its lip dyed
if(kk>0.){c=mix(c,vec3(.82,.90,1.),kk*.55*(1.-rk));float f=ew.y*1.5;c=mix(c,q0.z<.5?vec3(1.,.20,.32):q0.z<1.5?vec3(.0,.55,.60):vec3(1.,.62,.05),smoothstep(.83-f,.83+f,g.w));c=mix(c,vec3(.10,.30,.85),ln(g.w-.62,.03,f)*.75);}
c*=1.-t*vec3(.30,.17,.05)*(.75+.25*smoothstep(.6,1.,T));
if(q0.z>1.5&&g.z>-13.){float z=g.z+.8,a=(fract(w.y/24.)-.5)*24.;em+=c*lamp*vec3(1.,.60,.24)*.95*exp(-(z*z+a*a)*.035);}
`+GF2.slice(GF2.indexOf('vec3 e=c'))];UL.push([20,'row0',140]);
