// ---- rails to grind: steel, logs, and the ice ones that rise where you rode. pts: [x, s, y] about 3 m apart, y as in the height map (no slope), at the top of the rail where the board slides
const RAILS=[],RLR={rail:.1,log:.4,ice:.17},RLMAX=2200,RLICE=1100,rlA=new Float32Array(RLMAX*4),rlD=new Float32Array(RLMAX*4),rlB=[];let rlN=0,rlT=0,rlN0=0,rlC0=0,rlUp=0;
// c: control points [x, s, y]. A curve through them, cut into equal steps and kept clear of the snow; steel stays straight between its control points in height, the others follow the ground
const railAdd=(c,kind,name='',col=0)=>{const n=c.length,F=[],q=(i,k)=>c[clamp(i,0,n-1)][k];if(kind==='ice'&&rlN+20>RLMAX)return null;
  for(let i=0;i<n-1;i++)for(let j=0;j<12;j++){const t=j/12;F.push([0,1,2].map(k=>{const a=q(i-1,k)??0,b=q(i,k),d=q(i+1,k),e=q(i+2,k);return k===1&&n===2?lerp(b,d,t):b+.5*t*(d-a+t*(2*a-5*b+4*d-e+t*(3*(b-d)+e-a)))}))}F.push(c[n-1].slice());
  if(kind==='ice')for(let r=0;r<3;r++)for(let i=1;i<F.length-1;i++)for(let k=0;k<3;k++)F[i][k]=(F[i-1][k]+2*F[i][k]+F[i+1][k])/4;
  const A=[0];for(let i=1;i<F.length;i++)A.push(A[i-1]+Math.hypot(F[i][0]-F[i-1][0],F[i][1]-F[i-1][1],F[i][2]-F[i-1][2]));const len=A[A.length-1],m=Math.max(2,Math.round(len/3)),pts=[];
  for(let i=0,j=0;i<=m;i++){const d=len*i/m;while(j<A.length-2&&A[j+1]<d)j++;const f=clamp((d-A[j])/(A[j+1]-A[j]||1),0,1);pts.push([0,1,2].map(k=>lerp(F[j][k],F[j+1][k],f)))}
  const lo=kind==='log'?.5:.45;for(const p of pts)p[2]=Math.max(p[2],bil(B,p[0],p[1])+lo);for(let r=0;r<2;r++)for(let i=1;i<m;i++)pts[i][2]=Math.max(pts[i][2],(pts[i-1][2]+pts[i+1][2])/2);
  let L=0,x0=1e9,x1=-1e9;const at=[0];for(let i=0;i<=m;i++){const p=pts[i];x0=Math.min(x0,p[0]);x1=Math.max(x1,p[0]);if(i){const o=pts[i-1];L+=Math.hypot(p[0]-o[0],p[1]-o[1],p[2]-o[2]);at.push(L)}}
  const r={pts,kind,name,len:L,up:kind==='ice'?0:1,at,s0:pts[0][1],s1:pts[m][1],x0,x1,i0:rlN,n:m,t:0};
  for(let i=0;i<m;i++){const a=pts[i],b=pts[i+1],k=rlN++*4,R=RLR[kind];rlA[k]=a[0];rlA[k+1]=a[1];rlA[k+2]=a[2]-R;rlA[k+3]=kind==='ice'?5:kind==='log'?4:col;rlA[k+3]+=i?i===m-1?.2:0:.1;rlD[k]=b[0]-a[0];rlD[k+1]=b[1]-a[1];rlD[k+2]=b[2]-a[2];rlD[k+3]=kind==='ice'?1e9:-1e3}
  RAILS.push(r);if(rlB.length)rlSend(r);return r};
const rlHit=(r,i,f,s,d)=>{const a=r.pts[i],b=r.pts[i+1],l=r.at[i+1]-r.at[i],X=b[0]-a[0],S=b[1]-a[1],Y=b[2]-a[2],z=a[1]+S*f;return{r,i,f,u:r.at[i]+l*f,x:a[0]+X*f,s:z+LOOP*Math.round((s-z)/LOOP),y:a[2]+Y*f,dx:X/l,ds:S/l,dy:Y/l,d}};
// the nearest rail within rx to the side and ry up or down of a point; y in map height. The s that comes back is on the caller's round
const railNear=(x,s,y,rx,ry)=>{let br=null,bi=0,bf=0,bd=1e9;for(const r of RAILS){if(r.up<.6||x<r.x0-rx||x>r.x1+rx)continue;const z=r.s0+md(s-r.s0+3,LOOP)-3;if(z>r.s1+1)continue;
    for(let i=0;i<r.n;i++){const a=r.pts[i],b=r.pts[i+1];if(b[1]<z-2||a[1]>z+2)continue;const X=b[0]-a[0],S=b[1]-a[1],f=((x-a[0])*X+(z-a[1])*S)/(X*X+S*S);if(f<0&&(i||f<-.35)||f>1&&(i<r.n-1||f>1.05))continue;const g=clamp(f,0,1),h=Math.hypot(x-a[0]-X*g,z-a[1]-S*g),v=Math.abs(y-lerp(a[2],b[2],g));if(h>rx||v>ry)continue;const d=Math.hypot(h,v);if(d<bd){bd=d;br=r;bi=i;bf=g}}}
  return br&&rlHit(br,bi,bf,s,bd)};
// a rail at u metres along it, on the rider's round
const railAt=(r,u)=>{u=clamp(u,0,r.len);let i=Math.min(r.n-1,u/r.len*r.n|0);while(i&&r.at[i]>u)i--;while(i<r.n-1&&r.at[i+1]<u)i++;return rlHit(r,i,(u-r.at[i])/(r.at[i+1]-r.at[i]),typeof P==='undefined'||!P?r.s0:P.s,0)};
// is there a rail within w to the side, from a metres before its start to 6 after its end
const railBy=(x,s,w,a)=>{for(const r of RAILS){if(x<r.x0-w-3||x>r.x1+w+3)continue;const z=r.s0+md(s-r.s0+a,LOOP)-a;if(z>r.s1+6)continue;const i=clamp(Math.round((z-r.s0)/(r.s1-r.s0)*r.n),0,r.n);if(Math.abs(r.pts[i][0]-x)<w)return true}return false};
// ---- the park's own rails: [kind, name, colour, [s, metres from the middle, height over the snow, where that middle is taken, where the height is taken]...]
for(const [kind,name,col,...c] of [
 ['log','Morning Wood',0,[158,-24,.8],[196,-22,.9]],['rail','Handrail',1,[172,0,.9],[226,-2,1.1]],['rail','The Banana',2,[172,23,.9],[194,17,1],[216,8,1.1],[240,4,1]],
 ['log','Timber',0,[266,3,.8],[298,1,.9]],['rail','Upbeat',3,[234,-19,.9],[274,-21,1]],['rail','Pipe Cleaner',1,[446,0,.8,488],[490,0,.9,488]],
 ['rail','Left Coping',0,[446,-14.5,.6,488],[506,-14.5,.6,488]],['rail','Right Coping',3,[466,14.5,.6,488],[526,14.5,.6,488]],
 ['rail','Exit Sign',2,[560,0,.9],[608,2,1.1]],['log','Spinal Tap',0,[588,-24,.7],[636,-24,.7]],['rail','Wrong Way',1,[592,24,.9],[614,20,1],[640,11,1]],
 ['log','Knock Knock',0,[668,25,.8],[702,24,.9]],
 ['log','Walk the Plank',0,[680,-27.5,.8],[733,-22.5,.9],[748,-21,.9,748,733]],['rail','Backbeat',0,[984,0,.9],[1026,0,1]],
 ['rail','Rude Rail',1,[818,-22,.9],[860,-22,1]],['log','Beaver Tax',0,[812,23,.8],[850,22,.9]],['rail','Lane Change',3,[876,0,.9],[900,-3,1],[920,-8,1],[938,-14,1]],
 ['log','Long Log',0,[926,-22,.8],[982,-21,.9]],['rail','Shortcut',2,[936,18,.9],[966,14,1],[998,9,1]],
 ['rail','Pick It Up',1,[1196,8,.9],[1252,7,1.1]],['rail','Skankin Pickle',0,[1106,-27,.9],[1156,-26,1]],['log','Lumber Jack',0,[1106,27,.8],[1154,26,.9]],['rail','Checker Rail',3,[1202,27,.9],[1242,26,1]],
 ['rail','Trombone Slide',2,[1320,5,.9],[1352,7,1],[1384,14,1.1]],['rail','Upstroke',1,[1388,22,.9],[1416,16,1],[1442,7,1]],['log','One Drop',0,[1392,-20,.8],[1446,-18,.9]],
 ['log','Floater',0,[1222,-21,.8,1240],[1258,-21,.9,1240]],['rail','Soundcheck',2,[70,0,.9],[104,0,1]],['rail','Rock Steady',3,[1524,-22,.9],[1572,-24,1]],['log','Wood Stock',0,[1530,22,.8],[1568,23,.9]]])railAdd(c.map(([s,o,h,m,z])=>{const x=at(m??s,o);return[x,s,bil(B,x,z??s)+h]}),kind,name,col);
const GAPS=[['Mind the gap',300,130,0,5,167,0,8.5],['Banana split',400,240,4,5,281,1,9],['Pipe dream',500,327,0,7,382,0,11],['Cliff notes',500,735,0,8,792,0,14],['Rude awakening',800,733,-22,7,822,-22,9],['Long distance log',500,886,-22,5,925,-22,9],['Short circuit',500,894,23,5,939,18,8],['In a pickle',600,1058,-27,5,1106,-27,8],['Lumber party',600,1062,27,5,1106,27,8],['Frequent flyer',1500,1070,0,9,1132,0,12],['Slide show',500,1285,6,5,1319,5,8.5],['Brass monkey',300,1384,14,4,1398,22,5],['No spill',600,1347,-20,7,1392,-20,8],['Encore',500,1340,24,5,1386,22,8],['Round trip',500,1466,1,5,1500,0,8],['Spine doctor',700,636,-24,5,676,-26,8]].map(([name,pts,s0,a,r0,s1,b,r1])=>({name,pts,x0:at(s0,a),s0,r0,x1:at(s1,b),s1:md(s1,LOOP),r1}));
// h: height over the snow
const LETTERS=[['S',336,-23,5.6],['K',614,-24,4],['A',1094,0,11]].map(([c,s,o,h])=>({c,x:at(s,o),s,h,got:0}));
// ---- posts and letters are boxes. Post: middle, size, turn. Letter bar: middle of the letter, size, turn in the letter's plane, place in the letter
const rlP=[],rlQ=[],rlO=[];for(const r of RAILS)for(let i=0;i<=r.n;i++)if(i%2===0||i===r.n){const p=r.pts[i],a=r.pts[Math.max(0,i-1)],b=r.pts[Math.min(r.n,i+1)],g=bil(B,p[0],p[1]),R=RLR[r.kind],log=r.kind==='log',h=p[2]-(log?R*1.6:R)-g+.3;if(log&&h<.35)continue;rlP.push(p[0],p[1],g-.3+h/2,log?1:0);rlQ.push(log?.3:.1,h,log?.3:.1,Math.atan2(b[0]-a[0],b[1]-a[1]));rlO.push(0,0,0,0)}
const rlL0=rlP.length/4,rlLN=[];LETTERS.forEach(l=>{const W={S:[[0,1.05,1.5,.4,0],[0,0,1.5,.4,0],[0,-1.05,1.5,.4,0],[-.55,.52,.4,1.3,0],[.55,-.52,.4,1.3,0]],K:[[-.55,0,.42,2.5,0],[.12,.55,.4,1.65,-.78],[.12,-.55,.4,1.65,.78]],A:[[-.4,0,.42,2.6,-.3],[.4,0,.42,2.6,.3],[0,-.35,.9,.36,0]]}[l.c];rlLN.push([rlP.length/4,W.length+1]);for(const [x,y,w,h,a] of W){rlP.push(l.x,l.s,bil(B,l.x,l.s)+l.h+1,2);rlQ.push(w,h,.42,a);rlO.push(x,y,0,0)}rlP.push(l.x,l.s,bil(B,l.x,l.s)+l.h+1,3);rlQ.push(.1,26,.1,0);rlO.push(0,14.5,0,0)});
const rlPA=new Float32Array(rlP),rlN1=rlPA.length/4;
// ---- drawing: every piece of rail is one round bar with ends, bent into place by the shader. What comes close to the camera dissolves, or it would fill the screen
const RLV=`float ds=A.y+eye.z;ds-=${LOOP}.*floor(ds/${LOOP}.+.5);float s=-eye.z+ds;vec3 o=vec3(A.x,A.z-${SL}*s,-s)-eye;`;
const RLP=prog(LIT+`uniform float T;layout(location=0)in vec4 a;layout(location=1)in vec4 A;layout(location=2)in vec4 D;out vec3 n,r;out vec2 q;flat out float k;
void main(){${RLV}vec3 d=vec3(D.x,D.z-${SL}*D.y,-D.y),f=normalize(d),x=normalize(vec3(-f.z,0.,f.x)),y=cross(x,f);k=floor(A.w+.01);float R=k>4.5?.17:k>3.5?.4:.1,g=clamp((T-D.w)*1.1,0.,1.),w=max(R,length(o)*.0011);
g=g>=1.?1.:1.-pow(1.-g,3.)*cos(g*5.);r=o+d*a.z+(x*a.x+y*a.y)*w+f*(a.z*2.-1.)*.03;bool e=a.w>.5&&abs(fract(A.w+.005)-.105-a.z*.1)>.03;if(e)r=o+d*a.z;n=a.w>.5?f*(a.z*2.-1.):x*a.x+y*a.y;if(k>4.5&&!e){r.y+=(g-1.)*1.3;if(a.y<-.1){r.y-=.75;r+=x*a.x*.12;n=normalize(vec3(n.x,.25,n.z));}}q=vec2(s+d.z*-a.z,a.w>.5?9.:a.y);
gl_Position=ds>-14.&&ds<412.&&g>.001?VP*vec4(r,1.):vec4(2.,2.,2.,1.);}`,
LIT+FOG+`in vec3 n,r;in vec2 q;flat in float k;out vec4 o;void main(){vec3 m=normalize(n),v=normalize(r),R=reflect(v,m);float l=length(r);if(l<3.4&&fract(52.98*fract(dot(floor(gl_FragCoord.xy),vec2(.0671,.00584))))>=smoothstep(1.7,3.4,l))discard;float e=max(dot(m,sun),0.),sp=pow(max(dot(R,sun),0.),40.),fr=pow(1.-max(dot(-v,m),0.),3.);vec3 c,h=vec3(0);
if(k>4.5){float b=smoothstep(-.9,1.,q.y);c=mix(vec3(.20,.52,.86),vec3(.72,.95,1.),b);h=c*(.16+.22*b)+vec3(.5,.8,1.)*fr*.35;}
else if(k>3.5){float z=fract(sin(floor(q.x*1.7+m.y*2.3)*12.99+floor(m.x*4.+m.y*3.)*78.2)*437.5),u=1.-smoothstep(20.,70.,l);c=vec3(.40,.25,.14)*(1.-.3*z*u);c=mix(c,vec3(.93,.96,1.),smoothstep(.62,.8,m.y)*.92);if(q.y>5.)c=vec3(.86,.68,.42);h=c*.12*lamp;}
else{vec3 p=k<.5?vec3(.98,.24,.14):k<1.5?vec3(1.,.72,.08):k<2.5?vec3(.10,.72,.52):vec3(.93,.20,.58);float u=1.-smoothstep(40.,120.,l),w=step(.8,fract(q.x/3.));c=mix(p,vec3(.95),w*u);float g=smoothstep(-.25,.35,R.y);h=mix(vec3(.10,.12,.16),skyC*1.1+hzC*.25,g)*.28+sunC*sp*1.2+hzC*fr*.4+p*lamp*.38;}
o=vec4(fog(c*(sunC*e+skyC*(.7+.3*m.y))+c*lamp*exp(-l/45.)+h,l),1.);}`);
const RLX=prog(LIT+`uniform float T;layout(location=0)in vec3 a;layout(location=1)in vec3 nn;layout(location=2)in vec4 A;layout(location=3)in vec4 S;layout(location=4)in vec4 O;out vec3 n,r,b;flat out float k;
void main(){${RLV}k=A.w;float c=cos(S.w),e=sin(S.w);vec3 p=a*S.xyz;b=vec3(a.xy,a.y+.5);if(k<1.5){float w=max(1.,length(o)*.0014/S.x);p.xz*=w;p=vec3(p.x*c-p.z*e,p.y,p.x*e+p.z*c);n=vec3(nn.x*c-nn.z*e,nn.y,nn.x*e+nn.z*c);}
else{p.xy=mat2(c,e,-e,c)*p.xy+O.xy;n=vec3(mat2(c,e,-e,c)*nn.xy,nn.z);float t=T*2.2+A.y;p.y+=.25*sin(t*1.3);t=mod(t,3.14159)-1.5708;if(k>2.5)p.xz*=max(1.,length(o)*.012);else p*=max(1.,length(o)*.011);c=cos(t);e=sin(t);p.xz=vec2(p.x*c-p.z*e,p.x*e+p.z*c);n.xz=vec2(n.x*c-n.z*e,n.x*e+n.z*c);}
r=o+p;gl_Position=ds>-14.&&ds<412.&&k>-.5?VP*vec4(r,1.):vec4(2.,2.,2.,1.);}`,
LIT+FOG+`uniform float T;in vec3 n,r,b;flat in float k;out vec4 o;void main(){vec3 m=normalize(n);float l=length(r);if(l<3.4&&fract(52.98*fract(dot(floor(gl_FragCoord.xy),vec2(.0671,.00584))))>=smoothstep(1.7,3.4,l))discard;float e=max(dot(m,sun),0.);vec3 c=k<.5?vec3(.50,.54,.60):vec3(.36,.23,.13);vec3 z=c*(sunC*e+skyC*(.7+.3*m.y))+c*lamp*(exp(-l/45.)+.1);
if(k>2.5)z=mix(vec3(1.,.86,.35),hzC,smoothstep(.0,.9,b.z));else if(k>1.5){float f=pow(1.-abs(dot(normalize(r),m)),2.);z=mix(vec3(1.,.62,.05),vec3(1.,.92,.45),.5+.5*m.y)*(.82+.16*sin(T*5.))+vec3(1.,.9,.6)*(.35*f+.5*pow(max(dot(reflect(normalize(r),m),sun),0.),20.));l*=.7;}
o=vec4(fog(z,l),1.);}`);
const rlTube=(()=>{const V=[],I=[],n=8;for(const cap of [0,1])for(const z of [0,1])for(let i=0;i<n;i++){const a=(i+.5)/n*TAU;V.push(Math.cos(a),Math.sin(a),z,cap)}for(let i=0;i<n;i++){const j=(i+1)%n;I.push(i,j,n+i,j,n+j,n+i);if(i>1)I.push(2*n,2*n+i-1,2*n+i,3*n,3*n+i,3*n+i-1)}return{v:vao([[0,4,new Float32Array(V)],[1,4,rlA,1],[2,4,rlD,1]],new Uint16Array(I)),n:I.length}})();for(const l of [1,2])rlB.push(gl.getVertexAttrib(l,gl.VERTEX_ATTRIB_ARRAY_BUFFER_BINDING));
const rlBox=(()=>{const P=[],Q=[],q=[[-.5,-.5,-.5],[.5,-.5,-.5],[.5,.5,-.5],[-.5,.5,-.5],[-.5,-.5,.5],[.5,-.5,.5],[.5,.5,.5],[-.5,.5,.5]];for(const [a,b,c,d] of [[0,3,2,1],[4,5,6,7],[0,4,7,3],[1,2,6,5],[3,7,6,2],[0,1,5,4]]){tri(P,Q,[],q[a],q[b],q[c],[]);tri(P,Q,[],q[a],q[c],q[d],[])}return vao([[0,3,new Float32Array(P)],[1,3,new Float32Array(Q)],[2,4,rlPA,1],[3,4,new Float32Array(rlQ),1],[4,4,new Float32Array(rlO),1]])})(),rlPB=gl.getVertexAttrib(2,gl.VERTEX_ATTRIB_ARRAY_BUFFER_BINDING);
function rlSend(r){gl.bindBuffer(gl.ARRAY_BUFFER,rlB[0]);gl.bufferSubData(gl.ARRAY_BUFFER,r.i0*16,rlA,r.i0*4,r.n*4);gl.bindBuffer(gl.ARRAY_BUFFER,rlB[1]);gl.bufferSubData(gl.ARRAY_BUFFER,r.i0*16,rlD,r.i0*4,r.n*4)}
rlN0=rlN;rlC0=RAILS.length;const rlGot=[0,0,0];
// ice rails come up when you are about five seconds away; the shader does the movement from one start time
const railStep=dt=>{rlT+=dt;for(let i=rlC0;i<RAILS.length;i++){const r=RAILS[i];if(r.up>=1)continue;if(!r.t){const d=wr(r.s0-P.s);if(d<=0||d>190)continue;r.t=rlT;for(let j=0;j<r.n;j++)rlD[(r.i0+j)*4+3]=rlT;gl.bindBuffer(gl.ARRAY_BUFFER,rlB[1]);gl.bufferSubData(gl.ARRAY_BUFFER,r.i0*16,rlD,r.i0*4,r.n*4)}r.up=Math.min(1,(rlT-r.t)*1.1)}};
const railReset=()=>{RAILS.length=rlC0;rlN=rlN0;rlT=0;for(const l of LETTERS)l.got=0};
const railDraw=use=>{for(let i=0;i<3;i++)if(rlGot[i]!==+!!LETTERS[i].got){rlGot[i]^=1;const [a,n]=rlLN[i];for(let j=a;j<a+n;j++)rlPA[j*4+3]=rlGot[i]?-1:j<a+n-1?2:3;gl.bindBuffer(gl.ARRAY_BUFFER,rlPB);gl.bufferSubData(gl.ARRAY_BUFFER,a*16,rlPA,a*4,n*4)}
  use(RLP);gl.uniform1f(RLP.u('T'),rlT);gl.bindVertexArray(rlTube.v);gl.drawElementsInstanced(gl.TRIANGLES,rlTube.n,gl.UNSIGNED_SHORT,0,rlN);use(RLX);gl.uniform1f(RLX.u('T'),rlT);gl.bindVertexArray(rlBox);gl.drawArraysInstanced(gl.TRIANGLES,0,36,rlN1)};
