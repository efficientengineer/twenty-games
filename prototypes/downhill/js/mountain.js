const $=i=>document.getElementById(i),clamp=(x,a,b)=>x<a?a:x>b?b:x,lerp=(a,b,t)=>a+(b-a)*t,ss=(a,b,x)=>{x=clamp((x-a)/(b-a),0,1);return x*x*(3-2*x)},TAU=Math.PI*2;let TOUCH=matchMedia('(pointer:coarse)').matches||/touch/.test(location.search);
// ---- the mountain: one heightmap, W points across and R points down, that joins up with itself. s: metres downhill, x: metres to the side. The steady slope SL is not in the map
const C=1.25,W=129,R=1200,LOOP=R*C,HW=(W-1)/2*C,SL=.32,md=(a,n)=>((a%n)+n)%n,wr=d=>d-LOOP*Math.round(d/LOOP);
const B=new Float32Array(W*R),H=new Float32Array(W*R),RM=new Float32Array(W*R),HM=new Float32Array(W*R),N=new Float32Array(W*R*4),TQ=3,T2=new Uint8Array(W*TQ*R*TQ);
let sd=11;const rnd=()=>{sd=sd*16807%2147483647;return sd/2147483647};const perm=Array.from({length:4096},rnd);
const vn=(x,s,l,k)=>{const n=Math.round(LOOP/l);x=x/l+50;s=md(s,LOOP)/LOOP*n;const a=Math.floor(x),b=Math.floor(s),f=x-a,g=s-b,p=(i,j)=>perm[(i*73+(j%n)*911+k*157)%4096],u=f*f*(3-2*f),v=g*g*(3-2*g);return lerp(lerp(p(a,b),p(a+1,b),u),lerp(p(a,b+1),p(a+1,b+1),u),v)*2-1};
const mid=s=>12*Math.sin(TAU*2*s/LOOP)+4*Math.sin(TAU*5*s/LOOP+1),half=s=>45+7*Math.sin(TAU*3*s/LOOP);
// the long shape of the slope: flatter where you ride up to a jump, steeper where you land. A smooth curve through these [s, height] points
const PF=[[0,2],[60,2.5],[125,3.5],[190,-1.5],[290,.5],[325,2],[352,1],[424,-8],[552,-4],[600,-1],[700,2.5],[732,3],[750,1.6],[824,-13],[900,-7],[1000,1],[1070,5],[1100,3],[1186,-11],[1240,-6],[1300,-3],[1345,1],[1370,.3],[1430,-4],[1465,-1]];
const prof=(()=>{const n=PF.length,X=i=>PF[md(i,n)][0]+Math.floor(i/n)*LOOP,Y=i=>PF[md(i,n)][1],D=i=>(Y(i+1)-Y(i))/(X(i+1)-X(i)),M=PF.map((_,i)=>{const a=D(i-1),b=D(i);return a*b<=0?0:2*a*b/(a+b)});return s=>{s=md(s,LOOP);let i=n-1;while(X(i)>s)i--;const h=X(i+1)-X(i),t=(s-X(i))/h,q=t*t,c=q*t;return Y(i)*(2*c-3*q+1)+Y(i+1)*(3*q-2*c)+h*(M[i]*(c-2*q+t)+M[(i+1)%n]*(c-q))}})();
for(let j=0;j<R;j++){const s=j*C,z=prof(s),m=mid(s),w=half(s);for(let i=0;i<W;i++){const x=i*C-HW,d=Math.abs(x-m)-w;let h=z+vn(x,s,60,0)*1.5+vn(x,s,19,1)*.28;if(d>-10){const q=d+10;h+=q<30?q*q*.022:19.8+(q-30)*1.3;h+=vn(x,s,9,2)*ss(8,20,q)*1.8}B[j*W+i]=h}}
// ---- stamps: every feature is a small shape added to the map. put runs f over the points near x,s
const put=(x,s,rx,rs,f)=>{const i0=Math.max(0,Math.ceil((x-rx+HW)/C)),i1=Math.min(W-1,Math.floor((x+rx+HW)/C)),j0=Math.ceil((s-rs)/C),j1=Math.floor((s+rs)/C);for(let j=j0;j<=j1;j++)for(let i=i0;i<=i1;i++)f(md(j,R)*W+i,i*C-HW-x,j*C-s)};
// keep: [x, s0, s1, half width, 1 = ice rails may] where no ice may rise: run-ups, flights and landings
// the paint of a ramp: the numbers go on below 0 outside it, so that its edge comes out straight between the coarse points
const paint=(k,v)=>{v=clamp(v,-.6,1);RM[k]=RM[k]?Math.max(RM[k],v):v};
const ramps=[],trees=[],keep=[],at=(s,o)=>mid(s)+o;
// o: metres to the side of the middle. s: the lip, always on a grid row so that it stays sharp; sh: the ramp leans to that side as it goes, which points you there
const kicker=(s,o,l,h,w,sh=(mid(s+20)-mid(s-20))/40,far=2.6*l+18)=>{s=Math.round(s/C)*C;const x=at(s,o);ramps.push({x,s,l,w,h,sh});keep.push([x,s-l-14,s+4,w+5],[x+sh*far,s+far*.45,s+far,w+1,1]);put(x,s-l/2,w+4+Math.abs(sh)*l,l/2+.1,(k,u,v)=>{const t=(v+l/2)/l;if(t<0||t>1.001)return;const q=Math.abs(u-sh*(v-l/2)),m=1-ss(w-1.4,w+2.2,q);B[k]+=h*t*t*(1.6-.6*t)*m;paint(k,Math.min((w+1.6-q)*.36,t*5))})};
// walls to fly off: [x of the middle (a half pipe) or null (the edge of the run), s0, s1, how far out the lip is, side: 0 both]
const walls=[];
// half pipe, straight so that its lips lie on the grid: steep walls with a sharp lip, behind it a bank that leans back in and brings you home
const pipe=(s,o,l,w,d)=>{const X=Math.round(at(s,o)/C)*C;w=Math.round(w/C)*C;walls.push([X,s-l/2+14,s+l/2-14,w,0]);keep.push([X,s-l/2-12,s+l/2,w*.6,1]);put(0,s,HW,l/2,(k,u,v)=>{const e=ss(0,22,l/2-Math.abs(v)),q=Math.abs(u-X),t=q/w,b=q-w,L=Math.min(1.1,d*.3);if(b>7+d*2.6)return;B[k]+=e*(t<1.001?d*(t**2.8*1.2-1):b<7?d*.2-L*ss(0,2.5,b)+Math.max(0,b-1.2)*.42:(d*.2-L+2.44)*(1-ss(0,d*2.6,b-7)));if(t>.86&&t<1.001)RM[k]=Math.max(RM[k],.8*e)})};
// a quarter wall on the edge of the run. side: 1 right, -1 left
const quarter=(s,l,side,h)=>{walls.push([null,s-l/2+14,s+l/2-14,-4,side]);put(0,s,HW,l/2,(k,u,v)=>{const e=ss(0,20,l/2-Math.abs(v)),d=(u-mid(s+v))*side-half(s+v)+12;if(d<0||d>28)return;B[k]+=e*h*(d<8?(d/8)**2.5:(1-.72*ss(8,10.5,d))*(1-ss(10,28,d)));if(d>2&&d<13)paint(k,(1.5-Math.abs(d-7.4)*.4)*e-.4)})};
// in the air behind a lip: the push to the side that brings a rider back over the wall, m/s2; 0 anywhere else
const pull=(x,s)=>{for(const [X,a,b,w,k] of walls){const v=md(s-a,LOOP);if(v>b-a)continue;const u=x-(X??mid(s)),o=Math.abs(u)-(X===null?half(s)+w:w);if(o>-.6&&o<15&&(!k||u*k>0))return-Math.sign(u)*26}return 0};
const bumps=(s,o,l,w)=>put(at(s,o),s,w,l/2,(k,u,v)=>{B[k]+=.8*Math.sin(u*.7)*Math.sin(v*.5)*ss(0,6,l/2-Math.abs(v))*ss(0,4,w-Math.abs(u))});
const rollers=(s,o,n,w,h=1.3,g=15)=>put(at(s,o),s,w+4,n*g/2,(k,u,v)=>{const t=(v+n*g/2)/g;B[k]+=h*(.5-.5*Math.cos(t*TAU))*(1-ss(w-3,w+4,Math.abs(u)))});
// a kicker with its landing hill, which starts right behind the lip: small, middle, big, huge. b: how long the way down is
const jump=(s,o,z,sh,b,wide)=>{let [l,h,w,a,b0,h2]=[[11,1.7,4.5,25,42,2.2],[13,2.4,5,28,48,3.1],[19,4.4,7,32,54,5],[29,7,8.5,34,68,7.6]][z];b??=b0;w=wide||w;kicker(s,o,l,h,w,sh,a+b*.7);const r=ramps[ramps.length-1];put(r.x+r.sh*a,r.s+(a+b)/2,w+9+b*Math.abs(r.sh),(a+b)/2,(k,u,v)=>{v+=(b-a)/2;const t=v<0?1+v/a:1-v/b;B[k]+=h2*(v<0?ss(0,1,t):t*t*(1.8-.8*t))*(1-ss(w-2,w+7,Math.abs(u-r.sh*v)))})};
const drop=(s,h)=>{s=Math.round(s/C)*C;keep.push([0,s-22,s+4,HW],[0,s+25,s+50,HW,1]);put(0,s-30,HW,30,(k,u,v)=>{v-=30;B[k]+=h*ss(-60,-10,v);if(v>-3&&Math.abs(u-mid(s))<half(s)-6)RM[k]=Math.max(RM[k],.75)})};
const spine=(s,o,l,w,h)=>put(at(s,o),s,w+6,l/2,(k,u,v)=>{const q=(u-(mid(s+v)-mid(s)))/w;if(q*q<1)B[k]+=h*(1-q*q)**2*ss(0,l*.3,l/2-Math.abs(v))});
// the run: a park. Jumps across all lanes, then rails across all lanes, and again. The rails are in rails.js
rollers(47,0,2,9);jump(112,-24,0);jump(130,0,0,undefined,undefined,17);jump(121,23,1);
quarter(248,80,-1,3.6);bumps(268,25,46,9);
jump(312,-23,1);jump(327,0,2,undefined,52);jump(320,24,1);
pipe(488,0,140,12.5,4.2);
spine(612,-24,86,9,4.2);quarter(612,84,1,3.6);jump(662,3,0);
drop(735,5);kicker(735,0,13,1.7,5.5);
bumps(847,0,38,13);jump(886,-22,0);jump(894,23,1,-.12);quarter(1000,84,-1,3.6);
jump(1070,0,3);jump(1058,-27,1);jump(1062,27,1);
pipe(1240,-21,106,8.75,3.2);quarter(1275,80,1,3.6);jump(1285,6,0);
jump(1347,-20,2);jump(1340,24,0);bumps(1412,2,40,10);jump(1466,1,0);
const bil=(A,x,s)=>{const f=clamp((x+HW)/C,0,W-1.001),g=md(s,LOOP)/C,i=f|0,j=(g|0)%R,u=f-i,v=g-(g|0),a=j*W+i,b=(j+1)%R*W+i;return(A[a]*(1-u)+A[a+1]*u)*(1-v)+(A[b]*(1-u)+A[b+1]*u)*v};
for(let i=0;i<2600&&trees.length<520;i++){const s=rnd()*LOOP,x=(rnd()-.5)*2*(HW-1),d=Math.abs(x-mid(s))-half(s);if(d>1&&vn(x,s,30,4)>-.35)trees.push([x,s,.8+rnd()*.8])}
// normals come from the finished heights, so they blend wherever stamps meet
const dirty=[];
function normals(i0,i1,j0,j1){for(let j=j0;j<=j1;j++){const m=md(j,R),a=m*W,u=md(j-1,R)*W,d=md(j+1,R)*W;for(let i=i0;i<=i1;i++){const l=Math.max(i-1,0),r=Math.min(i+1,W-1),k=(a+i)*4;N[k]=(H[a+r]-H[a+l])/((r-l)*C);N[k+1]=(H[d+i]-H[u+i])/(2*C);N[k+2]=HM[a+i];N[k+3]=RM[a+i]}}}
// ---- what rises from your old track. g: how far it is out of the snow, 0 to 1
const KIND=[[4,4],[8.5,5.6],[6.6,2.4],[5.6,5.6]],hz=[];
// the crack has a raised purple rim to see it by, and the rim hurts too
const shape=(h,u,v)=>{const k=h.k;if(k===1){const e=1-ss(5.5,8,Math.abs(u)),z=Math.abs(v+Math.sin(u*.9+h.x)*.6),q=1-ss(1.6,2.8,z),r=ss(2.2,3.4,z)*(1-ss(3.5,5,z));return[e*(1.6*r-7*q),e*(1-ss(3.7,4.8,z))]}if(k===2){const e=(1-ss(4.4,6.2,Math.abs(u)))*(1-ss(.4,2,Math.abs(v)));return[2.3*e,e]}
  let t=0;for(const [a,b,c,d] of k?[[-2.6,1.2,2.4,3.4],[2.4,.6,2.2,2.8],[0,-2.4,2.4,4]]:[[0,0,3.7,6]]){const q=((u-a)**2+(v-b)**2)/c/c;if(q<1)t=Math.max(t,d*(1-q)**1.6)}return[t,ss(.25,1.1,t)]};
function stamp(h){const [rx,rs]=KIND[h.k],i0=Math.max(0,Math.ceil((h.x-rx+HW)/C)),i1=Math.min(W-1,Math.floor((h.x+rx+HW)/C)),j0=Math.ceil((h.s-rs)/C),j1=Math.floor((h.s+rs)/C),near=hz.filter(o=>o.g>0&&Math.abs(o.x-h.x)<18&&Math.abs(wr(o.s-h.s))<12);
  for(let j=j0;j<=j1;j++)for(let i=i0;i<=i1;i++){const k=md(j,R)*W+i;let up=0,dn=0,m=0;for(const o of near){const u=i*C-HW-o.x,v=wr(j*C-o.s);if(Math.abs(u)>KIND[o.k][0]||Math.abs(v)>KIND[o.k][1])continue;const [a,b]=shape(o,u,v);up=Math.max(up,a*o.g);dn=Math.min(dn,a*o.g);m=Math.max(m,b*Math.min(1,o.g*1.5))}H[k]=B[k]+up+dn;HM[k]=m}
  const a=Math.max(0,i0-1),b=Math.min(W-1,i1+1);normals(a,b,j0-1,j1+1);dirty.push([a,b,j0-1,j1+1])}
const inKeep=(x,s,r,rail)=>keep.some(q=>!(rail&&q[4])&&Math.abs(x-q[0])<q[3]+r&&md(s-q[1],LOOP)<q[2]-q[1]);
// for a beginner none behind a ramp either
const hzAdd=(x,s,k)=>{s=md(s,LOOP);if(Math.abs(x-mid(s))>half(s)-5||hz.length>160||inKeep(x,s,KIND[k][0])||railBy(x,s,KIND[k][0]*.7+1.5,12)||icy()<.5&&ramps.some(r=>{const d=wr(s-r.s);return d>0&&d<50&&Math.abs(x-r.x-r.sh*d)<r.w+7}))return;hz.push({x,s,k,g:0,up:0});return 1};
// 0 to 1: how much ice a player gets. Every piece passed close by counts up, a fall over one takes four away: at first, and all through the first run, it is rare, small and beside your line, in the end every 62 m, of all kinds and right on it
const icy=()=>GT.runs?Math.min(1,(GT.i|0)/12):0;
// the few that are there from the start
const hzStart=()=>{for(let i=0,n=0;i<200&&n<8*icy();i++){const s=170+(n+Math.random())*160;if(hzAdd(mid(s)+(Math.random()-.5)*70,s,n%4))n++}};
// ---- your own line comes back: ice rails along the exact way you rode, ice in some of the gaps between them, others free. ride.js calls this about every 3 m
const LT=new Float32Array(1000).fill(NaN),LB=new Float32Array(1000).fill(NaN);let ln=[],lnG=0,lnN=0,lnH=0,lnD=0;
const lineReset=()=>{ln=[];lnG=0;lnN=0;lnH=90;lnD=0};
// a stretch of line is over: long enough, it becomes a rail and a hole follows
const lineEnd=()=>{const n=ln.length;let L=0;for(let i=1;i<n;i++)L+=Math.hypot(ln[i][0]-ln[i-1][0],ln[i][1]-ln[i-1][1]);if(L>=23&&railAdd(ln.map(q=>[q[0],q[1],bil(B,q[0],q[1])+.7]),'ice')){lnG=++lnN%4?26:36;lnH=Math.max(lnH,lnD+(lnN%4?14:48))}ln=[]};
// air: true when this piece of the line is no good (falling, on a rail, far off the snow)
const lineAdd=(x,s,y,air,d)=>{const e=ln[ln.length-1];lnG-=clamp(d-lnD,0,9);lnD=d;if(!ln.length&&d>=lnH&&!air){const q=icy();if(hzAdd(x+(1-q)*(Math.random()<.5?-4.6:4.6),s,Math.random()*(1+3*q)|0)){lnH=d+240-178*q;lnG=Math.max(lnG,13);return}}
  if(lnG>0)return;if(air||y+SL*s-bil(B,x,s)>1.3||Math.abs(x-mid(s))>half(s)-2||inKeep(x,s,1,1)||railBy(x,s,3,7)||hz.some(h=>Math.abs(wr(h.s-s))<11&&Math.abs(h.x-x)<KIND[h.k][0]+1)){if(e)lineEnd();return}
  ln.push([x,e?e[1]+wr(s-e[1]):md(s,LOOP),y,d]);if(d-ln[0][3]>25+(lnN*7)%20)lineEnd()};
