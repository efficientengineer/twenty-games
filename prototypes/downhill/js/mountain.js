const $=i=>document.getElementById(i),clamp=(x,a,b)=>x<a?a:x>b?b:x,lerp=(a,b,t)=>a+(b-a)*t,ss=(a,b,x)=>{x=clamp((x-a)/(b-a),0,1);return x*x*(3-2*x)},TAU=Math.PI*2,TOUCH=matchMedia('(pointer:coarse)').matches||/touch/.test(location.search);
// ---- the mountain: one heightmap, W points across and R points down, that joins up with itself. s: metres downhill, x: metres to the side. The steady slope SL is not in the map
const C=1.25,W=129,R=1200,LOOP=R*C,HW=(W-1)/2*C,SL=.32,md=(a,n)=>((a%n)+n)%n,wr=d=>d-LOOP*Math.round(d/LOOP);
const B=new Float32Array(W*R),H=new Float32Array(W*R),RM=new Float32Array(W*R),HM=new Float32Array(W*R),N=new Float32Array(W*R*4),T2=new Uint8Array(W*2*R*2);
let sd=11;const rnd=()=>{sd=sd*16807%2147483647;return sd/2147483647};const perm=Array.from({length:4096},rnd);
const vn=(x,s,l,k)=>{const n=Math.round(LOOP/l);x=x/l+50;s=md(s,LOOP)/LOOP*n;const a=Math.floor(x),b=Math.floor(s),f=x-a,g=s-b,p=(i,j)=>perm[(i*73+(j%n)*911+k*157)%4096],u=f*f*(3-2*f),v=g*g*(3-2*g);return lerp(lerp(p(a,b),p(a+1,b),u),lerp(p(a,b+1),p(a+1,b+1),u),v)*2-1};
const mid=s=>14*Math.sin(TAU*2*s/LOOP)+8*Math.sin(TAU*5*s/LOOP+1),half=s=>43+9*Math.sin(TAU*3*s/LOOP);
for(let j=0;j<R;j++)for(let i=0;i<W;i++){const x=i*C-HW,s=j*C,d=Math.abs(x-mid(s))-half(s);let h=5*Math.sin(TAU*7*s/LOOP)+vn(x,s,46,0)*3.4+vn(x,s,17,1)*.9;if(d>-10){const q=d+10;h+=q<30?q*q*.022:19.8+(q-30)*1.3;h+=vn(x,s,9,2)*ss(5,20,q)*1.8}B[j*W+i]=h}
// ---- stamps: every feature is a small shape added to the map. put runs f over the points near x,s
const put=(x,s,rx,rs,f)=>{const i0=Math.max(0,Math.ceil((x-rx+HW)/C)),i1=Math.min(W-1,Math.floor((x+rx+HW)/C)),j0=Math.ceil((s-rs)/C),j1=Math.floor((s+rs)/C);for(let j=j0;j<=j1;j++)for(let i=i0;i<=i1;i++)f(md(j,R)*W+i,i*C-HW-x,j*C-s)};
const ramps=[],trees=[];
const kicker=(x,s,l,h,w)=>{ramps.push({x,s,l,w});put(x,s-l/2,w+2,l/2+1,(k,u,v)=>{const t=(v+l/2)/l;if(t<0||t>1)return;const m=1-ss(w-1.2,w+1.6,Math.abs(u));B[k]+=h*t*t*(1.6-.6*t)*m;RM[k]=Math.max(RM[k],m*ss(0,.25,t))})};
const pipe=(x,s,l,w,d)=>put(x,s,w+6,l/2,(k,u,v)=>{const e=ss(0,16,l/2-Math.abs(v)),q=Math.abs(u)/w;B[k]+=e*d*(q<1?q*q*1.3-1:.3*(1-ss(1,1+6/w,q)))});
const bumps=(x,s,l,w)=>put(x,s,w,l/2,(k,u,v)=>{B[k]+=1.05*Math.sin(u*.85)*Math.sin(v*.62)*ss(0,6,l/2-Math.abs(v))*ss(0,4,w-Math.abs(u))});
const drop=(s,h)=>put(0,s,HW,46,(k,u,v)=>{B[k]+=h*(v<0?ss(-46,-8,v):1-ss(0,3.6,v))});
const spine=(x,s,l,w,h)=>{put(x,s,w,l/2,(k,u,v)=>{B[k]+=h*(1-(u/w)**2)**2*ss(0,l*.3,l/2-Math.abs(v))});for(let i=0;i<l/7;i++)trees.push([x+(rnd()-.5)*w*.8,s+(rnd()-.5)*l*.75,.8+rnd()*.5])};
drop(330,5);drop(1010,6);pipe(mid(480),480,120,13,5);pipe(mid(1180)-14,1180,100,11,4.5);bumps(mid(690),690,60,20);bumps(mid(1350)+10,1350,50,16);spine(mid(215),215,80,9,5);spine(mid(860),860,100,11,6);spine(mid(1270)+4,1270,60,8,4);
for(const [s,o,big] of [[90,0,0],[140,-20,0],[165,18,1],[270,24,0],[290,-22,0],[325,0,0],[400,-14,1],[420,18,0],[560,0,1],[600,-24,0],[625,20,0],[745,-8,0],[765,22,1],[800,-26,0],[930,12,0],[950,-18,1],[1005,2,0],[1070,24,0],[1090,-8,0],[1240,-24,1],[1310,-18,0],[1330,22,0],[1410,-6,1],[1440,24,0],[1465,-24,0]])big?kicker(mid(s)+o,s,20,5.6,6.5):kicker(mid(s)+o,s,12,2.9,4.5);
const bil=(A,x,s)=>{const f=clamp((x+HW)/C,0,W-1.001),g=md(s,LOOP)/C,i=f|0,j=(g|0)%R,u=f-i,v=g-(g|0),a=j*W+i,b=(j+1)%R*W+i;return(A[a]*(1-u)+A[a+1]*u)*(1-v)+(A[b]*(1-u)+A[b+1]*u)*v};
for(let i=0;i<2600&&trees.length<520;i++){const s=rnd()*LOOP,x=(rnd()-.5)*2*(HW-1),d=Math.abs(x-mid(s))-half(s);if(d>-1&&vn(x,s,30,4)>-.35)trees.push([x,s,.8+rnd()*.8])}
// normals come from the finished heights, so they blend wherever stamps meet
const dirty=[];
function normals(i0,i1,j0,j1){for(let j=j0;j<=j1;j++){const m=md(j,R),a=m*W,u=md(j-1,R)*W,d=md(j+1,R)*W;for(let i=i0;i<=i1;i++){const l=Math.max(i-1,0),r=Math.min(i+1,W-1),k=(a+i)*4;N[k]=(H[a+r]-H[a+l])/((r-l)*C);N[k+1]=(H[d+i]-H[u+i])/(2*C);N[k+2]=HM[a+i];N[k+3]=RM[a+i]}}}
// ---- what rises from your old track. g: how far it is out of the snow, 0 to 1
const KIND=[[4,4],[8.5,3.6],[6.6,2.4],[5.6,5.6]],hz=[];
const shape=(h,u,v)=>{const k=h.k;if(k===1){const e=1-ss(5.5,8,Math.abs(u)),q=1-ss(1.6,3.2,Math.abs(v+Math.sin(u*.9+h.x)*.6));return[-7*e*q,e*q]}if(k===2){const e=(1-ss(4.4,6.2,Math.abs(u)))*(1-ss(.4,2,Math.abs(v)));return[2.3*e,e]}
  let t=0;for(const [a,b,c,d] of k?[[-2.6,1.2,2.4,3.4],[2.4,.6,2.2,2.8],[0,-2.4,2.4,4]]:[[0,0,3.7,6]]){const q=((u-a)**2+(v-b)**2)/c/c;if(q<1)t=Math.max(t,d*(1-q)**1.6)}return[t,ss(.25,1.1,t)]};
function stamp(h){const [rx,rs]=KIND[h.k],i0=Math.max(0,Math.ceil((h.x-rx+HW)/C)),i1=Math.min(W-1,Math.floor((h.x+rx+HW)/C)),j0=Math.ceil((h.s-rs)/C),j1=Math.floor((h.s+rs)/C),near=hz.filter(o=>o.g>0&&Math.abs(o.x-h.x)<18&&Math.abs(wr(o.s-h.s))<12);
  for(let j=j0;j<=j1;j++)for(let i=i0;i<=i1;i++){const k=md(j,R)*W+i;let up=0,dn=0,m=0;for(const o of near){const u=i*C-HW-o.x,v=wr(j*C-o.s);if(Math.abs(u)>KIND[o.k][0]||Math.abs(v)>KIND[o.k][1])continue;const [a,b]=shape(o,u,v);up=Math.max(up,a*o.g);dn=Math.min(dn,a*o.g);m=Math.max(m,b*Math.min(1,o.g*1.5))}H[k]=B[k]+up+dn;HM[k]=m}
  const a=Math.max(0,i0-1),b=Math.min(W-1,i1+1);normals(a,b,j0-1,j1+1);dirty.push([a,b,j0-1,j1+1])}
const hzAdd=(x,s,k)=>{s=md(s,LOOP);if(Math.abs(x)>HW-6||hz.length>1500||ramps.some(r=>Math.abs(x-r.x)<r.w+KIND[k][0]&&wr(s-r.s)>-r.l-16&&wr(s-r.s)<4))return;hz.push({x,s,k,g:0,up:0})};
