// ---- the rider: 24 pieces hung on a skeleton that is worked out every frame. A pose is a row of numbers; each frame they move a bit towards the pose the moment asks for, so nothing ever snaps.
// Body space: board along z with the nose at -z, chest towards +x, y up, metres
const RD=(()=>{
const HX=0,HY=1,HZ=2,TB=3,TR=4,TY=5,AX=6,AY=7,AZ=8,BXX=9,BY=10,BZ=11,LIFT=12,BP=13,BW=14,BR=15,RW=16,GW=17,LEAN=18,NOD=19,FZ=20,n=21;
const S=new Float32Array(n),T=new Float32Array(n),A=new Float32Array(16),M=new Float32Array(16),R=new Float32Array(16),R2=new Float32Array(16),Bm=new Float32Array(16);
let sq=0,sv=0,fist=0,lt=0,fm=1,fseed=0,grab=-1,box,first=1,look=1.5;
const OR=[1,.27,.06,1],BK=[.075,.075,.10,1],WH=[1,.97,.92,1],YE=[1,.80,.08,1],SK=[.93,.66,.48,1],CK=[1,1,1,1.105],CS=[1,1,1,1.075],BD=[1,.80,.08,2.13],GL=[.30,.85,.95,1],DN=[.17,.19,.27,1];
const LK=[['Classic',OR,DN,BD],['Mint',[.10,.72,.52],[.16,.17,.24],[1,.45,.10]],['Plum',[.42,.13,.62],[.80,.78,.74],[.95,.78,.10]],['Two tone',[.09,.09,.11],[.09,.09,.11],[1,.97,.92]],['Rose',[.95,.33,.52],[.20,.22,.40],[.25,.80,.90]],['Lime',[.55,.80,.10],[.14,.15,.18],[.95,.25,.50]],['Snow',[.93,.95,.98],[.30,.42,.62],[.95,.20,.10]],['Gold',[.98,.68,.10],[.30,.10,.08],[.98,.80,.30]]].map(([n,...c])=>[n,...c.map(q=>q.slice(0,3))]);
const wear=i=>{const q=LK[i];[OR,DN,BD].forEach((a,j)=>{for(let k=0;k<3;k++)a[k]=q[j+1][k]});return q[0]};
const v3=()=>new Float32Array(3),hip=v3(),up=v3(),nk=v3(),sh=v3(),f1=v3(),f2=v3(),s1=v3(),s2=v3(),h1=v3(),h2=v3(),k=v3(),hd=v3(),fw=v3(),o1=v3(),o2=v3(),d=v3(),X=v3(),Z=v3(),g=v3();
const ap=(m,x,y,z,o)=>{o[0]=m[0]*x+m[4]*y+m[8]*z+m[12];o[1]=m[1]*x+m[5]*y+m[9]*z+m[13];o[2]=m[2]*x+m[6]*y+m[10]*z+m[14];return o};
const id=(m,x,y,z)=>{m.fill(0);m[0]=m[5]=m[10]=m[15]=1;m[12]=x;m[13]=y;m[14]=z;return m};
// turn m about its own axis: 0 x, 1 y, 2 z
const turn=(m,ax,a)=>{const c=Math.cos(a),s=Math.sin(a),i=(ax+1)%3*4,j=(ax+2)%3*4;for(let q=0;q<3;q++){const u=m[i+q],w=m[j+q];m[i+q]=u*c+w*s;m[j+q]=w*c-u*s}return m};
const shift=(m,x,y,z)=>{for(let q=0;q<3;q++)m[12+q]+=m[q]*x+m[4+q]*y+m[8+q]*z;return m};
// a piece with its y axis from b up to a, x axis as near as can be to h
const bone=(a,b,w,e,ex,c,mesh,hx,hy,hz)=>{let l=0;for(let i=0;i<3;i++){d[i]=a[i]-b[i];l+=d[i]*d[i]}l=Math.sqrt(l)||1e-3;for(let i=0;i<3;i++)d[i]/=l;const q=hx*d[0]+hy*d[1]+hz*d[2];X[0]=hx-q*d[0];X[1]=hy-q*d[1];X[2]=hz-q*d[2];const r=Math.hypot(X[0],X[1],X[2])||1;for(let i=0;i<3;i++)X[i]/=r;Z[0]=X[1]*d[2]-X[2]*d[1];Z[1]=X[2]*d[0]-X[0]*d[2];Z[2]=X[0]*d[1]-X[1]*d[0];
  for(let i=0;i<3;i++){M[i]=X[i]*w;M[4+i]=d[i]*(l+ex);M[8+i]=Z[i]*e;M[12+i]=(a[i]+b[i])/2}M[3]=M[7]=M[11]=0;M[15]=1;box(M,c,mesh)};
// elbow or knee k between a and b; b is pulled in when it is out of reach
const joint=(a,b,l1,l2,px,py,pz)=>{let l=0;for(let i=0;i<3;i++){d[i]=b[i]-a[i];l+=d[i]*d[i]}l=Math.sqrt(l)||1e-3;const m=Math.min(l,(l1+l2)*.995);for(let i=0;i<3;i++){d[i]/=l;b[i]=a[i]+d[i]*m}const c=(l1*l1+m*m-l2*l2)/(2*m),h=Math.sqrt(Math.max(0,l1*l1-c*c)),q=px*d[0]+py*d[1]+pz*d[2];px-=q*d[0];py-=q*d[1];pz-=q*d[2];const r=h/(Math.hypot(px,py,pz)||1);k[0]=a[0]+d[0]*c+px*r;k[1]=a[1]+d[1]*c+py*r;k[2]=a[2]+d[2]*c+pz*r};
const to=(i,v,w)=>{T[i]+=(v-T[i])*w};
// hip, bend, lean to the nose, open shoulders, front hand, back hand, board lift, nose up, board yaw, board roll
const pose=(w,...a)=>{for(let i=0;i<a.length;i++)to(i,a[i],w)};
const P0=[-.05,.75,.03,.36,.05,.45,.42,.98,-.52,-.34,1.02,.46,0,0,0,0],
 TUCK=[-.10,.60,.02,.80,.12,.50,.50,.66,-.40,-.24,.80,.44,0,0,0,0],
 CH=[-.17,.47,.05,.88,.02,.30,.42,.42,-.36,-.22,.62,.62,0,0,0,0],
 AIR=[-.05,.76,.02,.42,.02,.35,.50,1.28,-.58,-.46,1.36,.52,.16,.06,0,0],
 SPL=[-.02,.74,0,.30,.02,.75,-.30,1.05,-.36,.42,1.02,.24,.20,.04,-.12,0],
 SPR=[-.02,.74,0,.30,.02,-.45,.46,1.04,-.22,-.24,1.06,.44,.20,.04,.12,0],
 FLIP=[-.14,.70,0,1.12,0,.12,.36,.52,-.30,.36,.52,.30,.34,0,0,0],
 PRESS=[-.06,.70,0,.30,0,.45,.54,1.16,-.56,-.50,1.22,.52,0,0,0,0],
 GRIND=[-.09,.64,0,.42,0,.40,.56,1.06,-.56,-.52,1.18,.52,0,0,0,0],
 WIN=[-.02,.82,.02,.10,.02,.55,-.02,2.02,-.26,.10,.95,.50,0,0,0,0],
 IDLE=[-.02,.83,.03,.12,.02,.5,.20,.86,-.40,.14,.88,.40,0,0,0,0],
// Indy, melon, nose, tail, method: pose, then where the hand goes on the board (x across, z along), f: front hand does it, the free hand is flung out
 GR=[{p:[-.10,.72,.02,1.02,.10,.10,-.42,1.42,-.62,0,0,0,.40,.10,.10,-.25],x:.15,z:.10,f:0},
  {p:[-.02,.70,0,.92,.06,-.20,0,0,0,.10,1.52,.66,.42,.16,-.18,.42],x:-.15,z:-.08,f:1},
  {p:[-.06,.74,-.12,.95,.40,.10,0,0,0,-.25,1.50,.78,.40,-.42,.10,0],x:.03,z:-.76,f:1},
  {p:[-.06,.74,.12,.95,-.40,.10,-.25,1.50,-.78,0,0,0,.40,.42,-.10,0],x:.03,z:.76,f:0},
  {p:[.14,.82,0,-.12,.05,-.35,0,0,0,.30,1.62,.62,.40,.10,.35,.95],x:-.15,z:-.12,f:1}];
on('land',e=>{sv-=clamp(Math.abs(e&&e.vn||4)*.42,1.2,6)});on('jump',()=>{sv+=2.4});
on('bank',e=>{if(e.pts>=4000)fist=Math.min(1.7,.9+e.pts/30000)});on('fall',()=>{fist=0});on('start',()=>{first=1});
const calm={air:0,spin:0,flip:0,ch:0,fall:0,lean:0,grab:-1,grind:null,press:0,bal:0,v:[0,0,3],sw:0};
const draw=(BM,bx,p,t)=>{if(!run){calm.sw=p.sw;p=calm}box=bx;let dt=t-lt;lt=t;if(dt<=0||dt>.2)dt=1/60;const air=p.air>.12,gr=p.grind,pr=p.press||0,l=Math.hypot(p.v[0],p.v[1],p.v[2]),bal=p.bal||0;
  const sp=clamp((p.spin-(RD.ls||0))/dt/5,-1,1);RD.ls=p.spin;RD.sp=(RD.sp||0)+(sp-(RD.sp||0))*(1-Math.exp(-14*dt));const fs=clamp((p.flip-(RD.lf||0))/dt/5,-1,1);RD.lf=p.flip;RD.fp=(RD.fp||0)+(fs-(RD.fp||0))*(1-Math.exp(-14*dt));
  // rail stances: 0 50-50, 1 board, 2 nose, 3 tail, 4 blunt
  const st=gr?gr.style|0:0,yaw=-p.spin+(p.sw?Math.PI:0),cy=Math.cos(yaw),face=cy>=0?1:-1;
  for(let i=0;i<n;i++)T[i]=0;const fall=run?p.fall:0;pose(1,...P0);
  if(!air&&!gr){const q=ss(24,40,l);pose(q*.75,...TUCK);const c=p.lean*face;T[HX]-=c*.10;T[TB]-=c*.22;T[HY]-=Math.abs(c)*.12;T[TY]+=c*.25;T[AY]+=Math.abs(c)*.16;T[BY]+=Math.abs(c)*.24;T[BXX]-=c*.2;T[LEAN]=p.lean*.5;T[HY]+=.012*Math.sin(t*9)*Math.min(1,l/20);if(p.ch)pose(ss(0,.5,p.ch)*.98,...CH)}
  if(air){pose(1,...AIR);T[AY]+=.10*Math.sin(t*7);T[BY]+=.10*Math.sin(t*7+2);T[LEAN]=p.lean*.12;const a=RD.sp;if(a>.08)pose(ss(.08,.6,a),...SPL);if(a<-.08)pose(ss(.08,.6,-a),...SPR);const b=Math.abs(RD.fp);if(b>.08)pose(ss(.08,.6,b),...FLIP)}
  const gi=air&&!p.fall&&p.grab>=0?p.grab|0:-1;if(gi>=0&&GR[gi]){grab=gi;pose(1,...GR[gi].p);T[GW]=1;const w=.5+.5*Math.sin(t*5);T[BR]*=1+.12*w}
  if(gr){pose(1,...GRIND);const dir=gr.dir<0?-1:1;if(st===1||st===4){T[RW]=dir*face*-1.35;T[TY]=.1+.55*dir*face;T[AX]=.06;T[BXX]=0;T[AZ]=-.8;T[BZ]=.8;if(st===4){T[BP]=.26*dir*face;T[HY]-=.06}}else if(st===2)T[BP]=-.30*face;else if(st===3)T[BP]=.30*face;T[HZ]+=T[BP]*.5}
  if(pr&&!air&&!gr){pose(1,...PRESS);const e=pr*face;T[BP]=.42*e;T[HZ]=.24*e;T[TR]=-.16*e;T[LIFT]=.0}
  if(gr||pr){const b=bal;T[LEAN]=gr?-b*.55:-b*.12;if(!gr)T[BP]*=1+b*.5*pr;T[AY]+=b*.42*(gr?face:1)+.10*Math.sin(t*13)*Math.abs(b);T[BY]-=b*.42*(gr?face:1)-.10*Math.cos(t*13)*Math.abs(b);T[HX]+=b*.1}
  if(fist>0&&!p.fall){fist-=dt;if(!(air&&gi>=0)&&!gr){const w=ss(0,.25,fist);pose(w,...WIN);T[AY]+=.12*w*Math.sin(t*17)}}
  if(!run)pose(1,...IDLE),T[HY]+=.01*Math.sin(performance.now()/420);
  // a fall: over and over with loose arms, back on the board as it ends
  let tum=0;if(fall>0){if(fseed===0){fm=Math.max(fall,.5);fseed=1+Math.random()*50}const f=clamp(1-fall/fm,0,1),w=1-ss(.72,1,f),q=t*14+fseed;pose(w,-.1,.52,0,1.0,.3*Math.sin(q*.5),.5*Math.sin(q*.7),.3+.4*Math.sin(q),.8+.5*Math.sin(q*1.3),-.5,.2+.4*Math.sin(q*1.1+2),.8+.5*Math.cos(q*.9),.5,.10,.4*Math.sin(q*.8),.3*Math.sin(q*.6),.3);tum=TAU*(l>16?2:1)*(1-(1-Math.min(1,f/.86))**2)}else fseed=0;
  const qk=1-Math.exp(-(gr||gi>=0||fall?17:12)*dt);if(first){S.set(T);first=0;sq=sv=0}else for(let i=0;i<n;i++)S[i]+=(T[i]-S[i])*qk;
  for(let i=0;i<2;i++){const h=dt/2;sv+=(-150*sq-15*sv)*h;sq+=sv*h}sq=clamp(sq,-.30,.14);
  // root: tumble and flips about the middle of the body, carving about the board's edge
  R.set(BM);const c0=.62;shift(R,0,c0,0);if(tum){turn(R,1,.5);turn(R,0,-tum);turn(R,1,-.5)}turn(R,0,-p.flip);shift(R,0,-c0,0);turn(R,2,-S[LEAN]);turn(R,1,yaw+S[RW]);
  const pb=S[BP];id(Bm,0,S[LIFT]+Math.abs(Math.sin(pb))*.62*(air?0:1)+.045,0);turn(Bm,1,S[BW]);turn(Bm,0,pb);turn(Bm,2,S[BR]);
  M.set(Bm);bx(M,BD,3);
  const sqz=air?sq*.4:sq;hip[0]=S[HX];hip[1]=Math.max(.34,S[HY]+S[LIFT]*.45+sqz);hip[2]=S[HZ];const tb=clamp(S[TB]-sqz*1.6,-.3,1.35),ct=Math.cos(tb),tr=S[TR];up[0]=Math.sin(tb);up[1]=ct*Math.cos(tr);up[2]=-ct*Math.sin(tr);
  for(let i=0;i<3;i++)nk[i]=hip[i]+up[i]*.50;const ty=S[TY];sh[0]=-Math.sin(ty);sh[1]=0;sh[2]=-Math.cos(ty);const q=sh[0]*up[0]+sh[2]*up[2];for(let i=0;i<3;i++)sh[i]-=q*up[i];const r=1/Math.hypot(sh[0],sh[1],sh[2]);for(let i=0;i<3;i++)sh[i]*=r;
  // legs
  for(const e of LEG){ap(Bm,0,.115,e*.29,f1);o1[0]=hip[0];o1[1]=hip[1]-.03;o1[2]=hip[2]+e*.10;joint(o1,f1,.40,.40,1,.12,e*.42);bone(o1,k,.225,.225,.05,DN,2,1,0,0);bone(k,f1,.185,.185,.02,DN,2,1,0,0);M.set(Bm);shift(M,.03,.085,e*.29);turn(M,1,-e*.22);for(let i=0;i<3;i++){M[i]*=.33;M[4+i]*=.17;M[8+i]*=.17}bx(M,e<0?WH:WH,1)}
  // body
  for(let i=0;i<3;i++){o1[i]=hip[i]+up[i]*.10;o2[i]=hip[i]-up[i]*.09}bone(o1,o2,.27,.31,.04,BK,1,sh[2]<0?1:-1,0,0);
  const fx=-(sh[1]*up[2]-sh[2]*up[1]),fy=-(sh[2]*up[0]-sh[0]*up[2]),fz=-(sh[0]*up[1]-sh[1]*up[0]);for(let i=0;i<3;i++)o2[i]=hip[i]+up[i]*.02;bone(nk,o2,.31,.44,.07,OR,1,fx,fy,fz);
  for(let i=0;i<3;i++){o1[i]=hip[i]+up[i]*.215;o2[i]=hip[i]+up[i]*.115}bone(o1,o2,.325,.455,.0,CK,1,fx,fy,fz);
  // arms
  const G=GR[grab<0?0:grab],gw=S[GW];for(const e of LEG){const fr=e<0,o=fr?AX:BXX;for(let i=0;i<3;i++)s1[i]=nk[i]-up[i]*.07+sh[i]*(fr?.215:-.215);h1[0]=S[o];h1[1]=S[o+1]+S[LIFT]*.4+sqz*.7;h1[2]=S[o+2];if(gw>.01&&(G.f===1)===fr){ap(Bm,G.x,.02,G.z,g);for(let i=0;i<3;i++)h1[i]+=(g[i]-h1[i])*gw}
    joint(s1,h1,.285,.285,-.55,-.35,e*.75);bone(s1,k,.165,.165,.06,OR,2,1,.1,0);bone(k,h1,.150,.150,.03,CS,2,1,.1,0);for(let i=0;i<3;i++){o1[i]=h1[i]+(h1[i]-k[i])*.28;o2[i]=h1[i]-(h1[i]-k[i])*.12}bone(o1,o2,.145,.125,.02,YE,1,1,.1,0)}
  // head: looks where the ride goes
  const Y=yaw+S[RW];let want=Math.atan2(Math.cos(Y),Math.sin(Y));if(air&&Math.abs(RD.sp)>.2)want=RD.sp>0?1.3:.2;if(!run)want=.5;want=clamp(want,-1.35,1.45);look+=(want-look)*(1-Math.exp(-11*dt));fw[0]=Math.cos(look);fw[1]=.03-tb*.10;fw[2]=-Math.sin(look);
  o2[0]=up[0]*.45;o2[1]=.55+up[1]*.45;o2[2]=up[2]*.45;const w=1/Math.hypot(o2[0],o2[1],o2[2]);for(let i=0;i<3;i++){hd[i]=o2[i]*w;o1[i]=nk[i]+hd[i]*.08;o2[i]=nk[i]-up[i]*.05}
  bone(o1,o2,.29,.31,.03,CS,1,fw[0],fw[1],fw[2]);
  for(let i=0;i<3;i++){o1[i]=nk[i]+hd[i]*.345;o2[i]=nk[i]+hd[i]*.055}bone(o1,o2,.26,.235,.02,SK,1,fw[0],fw[1],fw[2]);
  for(let i=0;i<3;i++){o1[i]=nk[i]+hd[i]*.262+fw[i]*.075;o2[i]=nk[i]+hd[i]*.178+fw[i]*.075}bone(o1,o2,.155,.262,.0,BK,1,fw[0],fw[1],fw[2]);
  // pork-pie hat, tipped back a little
  for(let i=0;i<3;i++)hd[i]-=fw[i]*.13;for(let i=0;i<3;i++){o1[i]=nk[i]+hd[i]*.325;o2[i]=nk[i]+hd[i]*.295}bone(o1,o2,.43,.40,.0,BK,4,fw[0],fw[1],fw[2]);for(let i=0;i<3;i++){o1[i]=nk[i]+hd[i]*.375;o2[i]=nk[i]+hd[i]*.32}bone(o1,o2,.292,.272,.0,WH,4,fw[0],fw[1],fw[2]);for(let i=0;i<3;i++){o1[i]=nk[i]+hd[i]*.465;o2[i]=nk[i]+hd[i]*.37}bone(o1,o2,.285,.265,.0,BK,4,fw[0],fw[1],fw[2]);
  // scarf end in the wind
  const wv=t*11,b=Math.min(1,l/22),dx=-Math.sin(Y),dz=Math.cos(Y);for(let i=0;i<3;i++)o1[i]=nk[i]-fw[i]*.13;o2[0]=o1[0]+dx*.62*b+.09*Math.sin(wv);o2[1]=o1[1]-.42+.42*b+.09*Math.sin(wv*.8+1);o2[2]=o1[2]+dz*.62*b;bone(o1,o2,.05,.20,.0,CS,1,dz,.2,-dx)};
const LEG=[-1,1];return{draw,R,LK,wear}})();
const riderDraw=(BM,box,p,t)=>RD.draw(BM,box,p,t);
