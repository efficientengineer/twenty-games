// ---- hoops to fly, ride and grind through, and paper walls with a slit to thread. Nothing here can hurt: a missed hoop only ends its chain, a missed slit is a hole in the paper
// x, s: middle; y: middle in map height (no slope); r: radius; l: its line; yaw: metres to the side per metre downhill; f: floats with the jump
const HOOPS=[],PWS=[],HPN=140,hpA=new Float32Array(HPN*4),hpS=new Float32Array(HPN*4),pwA=new Float32Array(64*4),pwS=new Float32Array(64*4),pwT=new Float32Array(64*4);let hpL=0,hpC=0,hpAt=-1,slo=0,hpT=0;
const hoop=(x,s,y,r,yaw,f=0)=>{HOOPS.push({x,s:md(s,LOOP),y,y0:y,r,yaw,f,l:hpL,d:0,got:0,n:0})};
// a line along the flight from a ramp at a good speed; the hoops glide up or down to where the rider really flies
const hoopAir=(i,V=34,gap=.42)=>{const q=ramps[i],h0=bil(B,q.x,q.s),up=(h0-bil(B,q.x-q.sh*1.3,q.s-1.3))/1.3-SL,vy=up*V+7.2;let T=0,n=0;const Y=T=>h0+vy*T-.5*G0*T*T+SL*V*T,X=T=>q.x+q.sh*V*T;while(T<4&&Y(T+.05)>bil(B,X(T+.05),q.s+V*(T+.05)))T+=.05;n=Math.max(2,Math.min(5,Math.round((T-.55)/gap)));
  for(let k=0;k<n;k++){const u=.32+(T-.62)*k/(n-1);hoop(X(u),q.s+V*u,Math.max(Y(u)+.9,bil(B,X(u),q.s+V*u)+2.6),3.5-.22*k,q.sh,1)}hpL++;return q.s+V*T};
// on the snow, through [s, metres from the middle] points
const hoopRide=(c,n)=>{const p=c.map(([s,o])=>[at(s,o),s]),L=p.length-1;for(let k=0;k<n;k++){const u=k/(n-1)*L,i=Math.min(L-1,u|0),t=u-i,a=p[Math.max(0,i-1)],b=p[i],d=p[i+1],e=p[Math.min(L,i+2)],f=j=>b[j]+.5*t*(d[j]-a[j]+t*(2*a[j]-5*b[j]+4*d[j]-e[j]+t*(3*(b[j]-d[j])+e[j]-a[j]))),x=f(0),s=f(1);hoop(x,s,bil(B,x,s)+1.1,2.5,(d[0]-b[0])/(d[1]-b[1]))}hpL++};
const hoopRail=(name,n)=>{const r=RAILS.find(q=>q.name===name);for(let k=0;k<n;k++){const i=Math.round(r.n*(k+1)/(n+1)),p=r.pts[i],o=r.pts[i-1];hoop(p[0],p[1],p[2]+1,2.1,(p[0]-o[0])/(p[1]-o[1]))}hpL++};
// o: the slit, metres from the middle; w: how wide it is; a, b: paper to the left and to the right of it; h: how high
const paper=(s,o,w,a,b,h)=>{const x=at(s,o);PWS.push({x,s:md(s,LOOP),w,a,b,h,g:Math.min(bil(B,x-a,s),bil(B,x,s),bil(B,x+b,s)),d:0,at:-99,hx:0,hy:0,ok:0})};
const G0=21;
const hoopReset=()=>{hpC=slo=hpT=0;hpAt=-1;for(const h of HOOPS){h.d=h.got=0;h.y=h.y0}for(const w of PWS){w.d=0;w.at=-99}};
const hoopStep=dt=>{hpT+=dt;const p=P,v=p.v,V=Math.max(12,v[2]),Y=p.y+SL*p.s+.9,k=Math.max(.72,1-.1*p.lap);let nx=null,nd=1e9;
  for(const h of HOOPS){const d=wr(h.s-p.s);
    if(d>0){if(d<130){if(h.f&&p.air>.12&&!p.fall&&Math.abs(h.x-p.x)<16){const T=d/V,y=clamp(Y+(v[1]+SL*v[2])*T-.5*G0*T*T,Math.max(h.y0-4.5,bil(B,h.x,h.s)+2.3),h.y0+4.5);h.y+=(y-h.y)*(1-Math.exp(-5*dt))}if(d<nd&&!h.got){nd=d;nx=h}}if(d>200&&h.got)h.got=0,h.y=h.y0}
    else if(h.d>0&&h.d<6){const f=h.d/(h.d-d),x=p.x-v[0]*dt*(1-f)-h.x,y=Y-v[1]*dt*(1-f)-h.y;if(!p.fall&&x*x+y*y<(h.r*k+.7)**2){hpC=h.l===hpAt?hpC+1:1;hpAt=h.l;h.got=hpT;h.n=hpC;SC.hoops++;const last=!HOOPS.some(q=>q.l===h.l&&!q.got);
        addTrick('Hoops ×'+hpC,100+100*hpC,last&&hpC>2?2:1,0,1);if(!p.air)CB.hold=1.9;emit('hoop',{n:hpC,last});for(let i=0;i<10;i++){const a=i/10*TAU;puff(h.x+Math.cos(a)*h.r*k,h.y-SL*p.s+Math.sin(a)*h.r*k,p.s,Math.cos(a)*4,Math.sin(a)*4+2,v[2]*.8)}}
      else if(h.l===hpAt)hpC=0,hpAt=-1}
    h.d=d}
  // a little help towards the next hoop of a flight, never for the slits
  hpNx=nx;if(nx&&p.air>.15&&!p.fall&&nx.f){const T=nd/V,m=nx.x-p.x-v[0]*T;if(T<1.6&&Math.abs(m)<nx.r+3)v[0]+=clamp(2*m/(T*T+.05),-8,8)*dt}
  for(const w of PWS){const d=wr(w.s-p.s);if(d<=0&&w.d>0&&w.d<6&&!p.fall){const x=p.x-w.x,q=Math.abs(x),W=w.w*k/2;if(q<W+.3){const b=q<.55;SC.thread++;addTrick(b?'Dead centre':'Thread the needle',b?1500:700,b?3:2,b?1:0,1);if(!p.air)CB.hold=1.9;if(b)slo=.3;w.at=hpT;w.ok=1;emit('thread',{b})}
      else if(x>-w.a&&x<w.b&&Y-w.g<w.h+1){w.at=hpT;w.ok=0;w.hx=x;w.hy=Y-w.g;emit('tear');for(let i=0;i<26;i++)puff(p.x+(Math.random()-.5)*2,p.y+Math.random()*2,p.s,(Math.random()-.5)*8,Math.random()*6,v[2]*.7)}}
    else if(d>200)w.at=-99;w.d=d}};
let hpNx=null;
// ---- where they stand
{const R=(s,x)=>ramps.reduce((b,r,i)=>Math.abs(r.s-s)+Math.abs(r.x-at(s,x))<Math.abs(ramps[b].s-s)+Math.abs(ramps[b].x-at(s,x))?i:b,0);
 for(const [s,o,V] of [[130,0],[121,23],[312,-23],[327,0,36],[320,24],[735,0,36],[894,23],[1070,0,38],[1058,-27],[1285,6],[1347,-20],[1466,1]])hoopAir(R(s,o),V);
 for(const [n,...c] of [[4,[394,24],[415,20],[440,15.5],[460,14.5]],[3,[386,-22],[412,-19],[438,-15]],[3,[754,20],[780,23],[804,23]],[3,[1164,-25],[1190,-23],[1214,-21]],[2,[1176,10],[1190,8.5]]])hoopRide(c,n);
 for(const q of [[72,0,4,17,8,5],[255,3.5,3.4,15,17,6],[410,0,3.2,17,16,7],[546,.5,3.2,16,16,6],[822,-4,4.2,14,18,13],[1174,-1,4.2,17,9,12],[1434,-4,3.2,11,14,6]])paper(...q);
 hoopRail('Handrail',2);hoopRail('The Banana',3);hoopRail('Exit Sign',2);hoopRail('Lane Change',3);hoopRail('Long Log',3);hoopRail('Shortcut',2);hoopRail('Trombone Slide',3);hoopRail('Upstroke',2)}
// ---- drawing: a ring bent out of a strip, and flat sheets of paper
const HP=prog(LIT+`uniform float T,K;layout(location=0)in vec2 a;layout(location=1)in vec4 A;layout(location=2)in vec4 S;out vec3 n,r;out vec2 q;flat out vec2 k;
void main(){${`float ds=A.y+eye.z;ds-=${LOOP}.*floor(ds/${LOOP}.+.5);float s=-eye.z+ds;vec3 o=vec3(A.x,A.z-${SL}*s,-s)-eye;`}float g=S.y>0.?T-S.y:0.,R=A.w*K*(1.+g*2.4),w=max(.17,length(o)*.0035)*max(0.,1.-g*2.2);vec2 c=vec2(cos(a.x),sin(a.x)),e=vec2(cos(a.y),sin(a.y));vec3 fx=normalize(vec3(1.,0.,S.x)),fz=vec3(-fx.z,0.,fx.x);
vec3 u=fx*c.x+vec3(0.,c.y,0.);n=u*e.x+fz*e.y;r=o+u*R+n*w;q=vec2(a.x,0.);k=vec2(S.z,S.w);gl_Position=ds>-6.&&ds<330.&&g<.45?VP*vec4(r,1.):vec4(2.,2.,2.,1.);}`,
LIT+FOG+`uniform float T;in vec3 n,r;in vec2 q;flat in vec2 k;out vec4 o;void main(){vec3 m=normalize(n);float l=length(r);if(l<3.4&&fract(52.98*fract(dot(floor(gl_FragCoord.xy),vec2(.0671,.00584))))>=smoothstep(1.7,3.4,l))discard;
float b=step(.5,fract(q.x*1.90986+T*.35*k.x));vec3 c=mix(vec3(1.,.27,.07),vec3(1.,.97,.9),b),z=c*(sunC*max(dot(m,sun),0.)+skyC*(.8+.3*m.y))+c*lamp*.5;z=mix(z,mix(vec3(1.,.72,.04),vec3(1.,.95,.6),b)*(.95+.15*sin(T*9.)),k.x);o=vec4(fog(z,l*.6),1.);}`);
const hpV=(()=>{const P=[],I=[],n=28,m=6;for(let i=0;i<=n;i++)for(let j=0;j<=m;j++)P.push(i/n*TAU,j/m*TAU);for(let i=0;i<n;i++)for(let j=0;j<m;j++){const a=i*(m+1)+j,b=a+m+1;I.push(a,a+1,b,b,a+1,b+1)}return{v:vao([[0,2,new Float32Array(P)],[1,4,hpA,1],[2,4,hpS,1]],new Uint16Array(I)),n:I.length}})(),hpB=[1,2].map(l=>gl.getVertexAttrib(l,gl.VERTEX_ATTRIB_ARRAY_BUFFER_BINDING));
const PPR=prog(LIT+`uniform float T;layout(location=0)in vec2 a;layout(location=1)in vec4 A;layout(location=2)in vec4 S;layout(location=3)in vec4 H;out vec3 r;out vec2 q;flat out vec4 h,z;
void main(){${`float ds=A.y+eye.z;ds-=${LOOP}.*floor(ds/${LOOP}.+.5);float s=-eye.z+ds;vec3 o=vec3(A.x,A.z-${SL}*s,-s)-eye;`}q=vec2(mix(S.x,S.y,a.x),a.y*S.z);h=H;z=S;float e=abs(q.x)-min(abs(S.x),abs(S.y));r=o+vec3(q.x,q.y,.12*sin(T*2.6+q.x*1.3+q.y)*min(1.,e));gl_Position=ds>-6.&&ds<330.?VP*vec4(r,1.):vec4(2.,2.,2.,1.);}`,
LIT+FOG+`uniform float T;in vec3 r;in vec2 q;flat in vec4 h,z;out vec4 o;float N(vec2 p){return fract(sin(dot(floor(p),vec2(12.99,78.2)))*437.5);}void main(){float l=length(r),t=T-h.z;if(l<4.5&&fract(52.98*fract(dot(floor(gl_FragCoord.xy),vec2(.0671,.00584))))>=smoothstep(2.2,4.5,l))discard;
if(t<9.&&h.w<.5&&length(q-h.xy)<min(1.,t*7.+.4)*(1.7+.5*sin(atan(q.y-h.y,q.x-h.x)*7.)+.4*N(q*5.)))discard;
float w=max(fwidth(q.x),fwidth(q.y)),e=abs(q.x)-min(abs(z.x),abs(z.y)),f=max(abs(z.x),abs(z.y))-abs(q.x);vec2 s=clamp(.5+(abs(fract(q*.38)-.5)-.25)/(w*.38+.001),0.,1.);float b=mix(abs(s.x-s.y),.5,smoothstep(.4,1.4,w));vec3 c=mix(vec3(.10,.10,.13),vec3(1.,.97,.9),b);
float g=t<1.2&&h.w>.5?1.-t/1.2:0.;if(e<.55)c=mix(vec3(1.,.72,.04),vec3(1.),g);else if(f<.2||z.z-q.y<.3)c=vec3(1.,.27,.07);o=vec4(fog(c*(sunC*(.35+.45*max(sun.z,0.))+skyC)+c*lamp*(.35+(e<.55?.5:0.)),l*.7),1.);}`);
let pwV,pwB,pwN=0;const paperInit=()=>{for(const w of PWS)for(const e of [-1,1]){const i=pwN++*4;w.i=pwN-2+(e<0?1:0);pwA.set([w.x,w.s,w.g-1.2,0],i);pwT.set([0,0,-99,0],i)}pwV=vao([[0,2,new Float32Array([0,0,1,0,0,1,1,1])],[1,4,pwA,1],[2,4,pwS,1],[3,4,pwT,1]]);pwB=[2,3].map(l=>gl.getVertexAttrib(l,gl.VERTEX_ATTRIB_ARRAY_BUFFER_BINDING))};
const hoopDraw=use=>{if(!pwV)paperInit();const K=Math.max(.72,1-.1*P.lap),n=HOOPS.length;for(let i=0,j=0;i<n;i++,j+=4){const h=HOOPS[i];hpA[j]=h.x;hpA[j+1]=h.s;hpA[j+2]=h.y;hpA[j+3]=h.r;hpS[j]=h.yaw;hpS[j+1]=h.got;hpS[j+2]=h===hpNx?1:0}
  use(HP);gl.uniform1f(HP.u('T'),hpT);gl.uniform1f(HP.u('K'),K);gl.bindVertexArray(hpV.v);gl.bindBuffer(gl.ARRAY_BUFFER,hpB[0]);gl.bufferSubData(gl.ARRAY_BUFFER,0,hpA);gl.bindBuffer(gl.ARRAY_BUFFER,hpB[1]);gl.bufferSubData(gl.ARRAY_BUFFER,0,hpS);gl.drawElementsInstanced(gl.TRIANGLES,hpV.n,gl.UNSIGNED_SHORT,0,n);
  let j=0;for(const w of PWS)for(let e=0;e<2;e++,j+=4){const s=w.w*K/2;pwS[j]=e?s:-w.a;pwS[j+1]=e?w.b:-s;pwS[j+2]=w.h+1.2;pwT[j]=w.hx;pwT[j+1]=w.hy+1.2;pwT[j+2]=w.at;pwT[j+3]=w.ok}
  use(PPR);gl.disable(gl.CULL_FACE);gl.uniform1f(PPR.u('T'),hpT);gl.bindVertexArray(pwV);gl.bindBuffer(gl.ARRAY_BUFFER,pwB[0]);gl.bufferSubData(gl.ARRAY_BUFFER,0,pwS);gl.bindBuffer(gl.ARRAY_BUFFER,pwB[1]);gl.bufferSubData(gl.ARRAY_BUFFER,0,pwT);gl.drawArraysInstanced(gl.TRIANGLE_STRIP,0,4,pwN);gl.enable(gl.CULL_FACE)};
