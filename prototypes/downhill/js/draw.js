// ---- one picture. A run goes through the day: noon, dusk, night, and the sun comes up as it ends. The menu flies slowly down the mountain, the end screen swings round the rider, a run looks over the rider's shoulder
const DR={x:0,y:0,on:0,fire:0,n:0,s:0,w:0,T:0,l:0},eye=[0,0,0],VM=new Float32Array(16),BM=new Float32Array(16),BT=new Float32Array(16),SM=new Float32Array(16);BM[15]=SM[15]=1;
const mx=(a,b,k)=>a.map((q,i)=>lerp(q,b[i],k)),box=(m,c,q=0)=>{gl.uniformMatrix4fv(PB.u('M'),false,mulTo(BT,RD.R,m));gl.uniform4fv(PB.u('c'),c);gl.drawArrays(gl.TRIANGLES,PM.at[q],PM.at[q+1]-PM.at[q])};
// every program is used once behind the menu, so none is built in the middle of a run
let warmed=0;const warm=()=>{warmed=1;gl.enable(gl.BLEND);for(const [g,v,m] of [[PB,PM.v,gl.TRIANGLES],[PFL,TV,gl.TRIANGLE_STRIP],[PW,NONE,gl.TRIANGLES],[RLG,thV,gl.TRIANGLE_STRIP]]){gl.useProgram(g.p);gl.bindVertexArray(v);gl.drawArrays(m,0,3)}gl.disable(gl.BLEND);gl.useProgram(PB.p);gl.bindVertexArray(PM.v);gl.drawArrays(gl.TRIANGLES,0,3)};
function draw(){if(!warmed)warm();gl.viewport(0,0,cv.width,cv.height);upload();const p=P,as=cv.width/cv.height,l=Math.hypot(p.v[0],p.v[1],p.v[2]),now=performance.now()/1000,dT=Math.min(.05,now-DR.T);DR.T=now;DR.w+=((run?ss(26,44,l):0)-DR.w)*(1-Math.exp(-3*dT));
  const menu=typeof UI==='object'?UI.mode:run?'run':'menu';let fv=(as<1?1.32:.98)+(p.spc?.05:0),at;
  if(menu==='menu'){fv=as<1?1.15:.9;const s=(now*7+40)%LOOP,x=mid(s)+5*Math.sin(now*.11);DR.fy??=0;const g=bil(H,x,s)+4.6;DR.fy=DR.fs>s||!DR.fy?g:lerp(DR.fy,g,1-Math.exp(-1.2*dT));DR.fs=s;eye[0]=x;eye[1]=Math.max(DR.fy,bil(H,x,s)+2)-SL*s;eye[2]=-s;at=[mid(s+45)+4*Math.sin(now*.17),eye[1]-SL*45-1,-(s+45)]}
  else if(menu==='end'){DR.e=(DR.e||0)+dT;const a=camA+.55*Math.sin(DR.e*.35),D=5.4;eye[0]=p.x-Math.sin(a)*D;eye[2]=-(p.s-Math.cos(a)*D);eye[1]=Math.max(p.y+2.2,bil(H,eye[0],-eye[2])+SL*eye[2]+1);const q=as>1?2.7:0;p.y=lerp(p.y,bil(H,p.x,p.s)-SL*p.s,1-Math.exp(-6*dT));at=[p.x+Math.cos(a)*q,p.y+(as<1?-2.6:.8),-p.s+Math.sin(a)*q]}
  else{DR.e=0;const k=p.shk||0;eye[0]=cam[0]+k*.4*Math.sin(now*71);eye[1]=cam[1]+k*.6*Math.sin(now*59+1);eye[2]=-cam[2];fv+=p.fov||0;at=[p.x+Math.sin(camA)*9,p.y+1.5-SL*7-(as<1?2.3+1.7*clamp((780-innerHeight)/140,0,1):1.5)+(p.look||0),-(p.s+Math.cos(camA)*9)]}
  const f=1/Math.tan(fv/2),near=.3,far=900,z=nrm([eye[0]-at[0],eye[1]-at[1],eye[2]-at[2]]);let x=nrm(crs([0,1,0],z)),y=crs(z,x);const ro=(menu==='run'?p.roll||0:0);if(ro){const c=Math.cos(ro),s=Math.sin(ro),X=x.map((q,i)=>q*c+y[i]*s);y=y.map((q,i)=>q*c-x[i]*s);x=X}
  VM.set([f/as*x[0],f*y[0],0,-z[0],f/as*x[1],f*y[1],0,-z[1],f/as*x[2],f*y[2],0,-z[2],0,0,2*far*near/(near-far),0]);const zz=(far+near)/(near-far);VM[2]=zz*z[0];VM[6]=zz*z[1];VM[10]=zz*z[2];
  const S0=-eye[2],day=1-SC.left/RUN,e=menu==='menu'?Math.cos(TAU*(S0*.5+60)/LOOP):1-.85*ss(.24,.36,day)-1.15*ss(.52,.66,day)+1.1*ss(.85,.98,day),dk=ss(-.35,.35,e),du=Math.exp(-e*e/.09),nt=1-ss(-.5,.1,e),sun=nrm([-.62,.24+.42*dk,-.5]),sunC=mx(mx([.12,.16,.32],[.66,.60,.50],dk),[1.05,.52,.26],du*.62),sky=mx(mx([.15,.20,.40],[.34,.43,.56],dk),[.42,.34,.46],du*.4),hzC=mx(mx([.07,.10,.24],[.76,.88,.96],dk),[1,.56,.34],du*.62),zen=mx(mx([.015,.03,.11],[.13,.42,.80],dk),[.20,.16,.42],du*.45),lamp=1-dk,
   sd=nrm(e>-.45?[-.27,.01+.24*ss(-.45,.9,e),-1]:[.25,.27,-1]),dc=e>-.45?mx([1,.36,.12],[1,.95,.74],ss(-.1,.6,e)).map(q=>q*ss(-.45,-.38,e)):mx([0,0,0],[.80,.86,1],ss(-.47,-.62,e));
  const use=g=>{gl.useProgram(g.p);gl.uniformMatrix4fv(g.u('VP'),false,VM);gl.uniform3fv(g.u('eye'),eye);gl.uniform3fv(g.u('sun'),sun);gl.uniform3fv(g.u('sunC'),sunC);gl.uniform3fv(g.u('skyC'),sky);gl.uniform3fv(g.u('hzC'),hzC);gl.uniform1f(g.u('lamp'),lamp)};
  gl.clear(gl.DEPTH_BUFFER_BIT);gl.enable(gl.DEPTH_TEST);gl.enable(gl.CULL_FACE);gl.depthFunc(gl.LEQUAL);
  use(PT);gl.uniform1i(PT.u('HT'),0);gl.uniform1i(PT.u('NT'),1);gl.uniform1i(PT.u('TT'),2);const r0=Math.floor(S0/C/2)*2;gl.uniform1i(PT.u('row0'),r0);ground(G1,r0,VM,eye);ground(G2,r0,VM,eye);
  const px=p.x-eye[0],pz=-p.s-eye[2],gy=bil(H,p.x,p.s)-SL*p.s,al=clamp(p.y-gy,0,30);
  use(PO);gl.uniform1f(PO.u('D'),menu==='menu'?0:-(z[0]*px+z[1]*(p.y-eye[1])+z[2]*pz));for(const q of [TR,FL,LF])nearby(q,S0);
  railDraw(use);hoopDraw(use);
  if(menu!=='menu'){use(PB);
    // the board lies on the snow, or level in the air: eased from one to the other
    const a=p.air>.12?1:0;DR.on+=(a-DR.on)*(1-Math.exp(-9*dT));const o=DR.on,V=p.v,vv=V[0]*V[0]+V[2]*V[2]+.01,m=p.grind?nrm([-V[0]*V[1],vv,V[2]*V[1]]):[p.n[0],p.n[1],-p.n[2]],n=nrm([m[0]*(1-o),lerp(m[1],1,o),lerp(m[2],-.1,o)]),fw=[Math.sin(p.a),0,-Math.cos(p.a)],k=dot(fw,n),F=nrm([fw[0]-k*n[0],fw[1]-k*n[1],fw[2]-k*n[2]]),Rr=crs(F,n);
    for(let i=0;i<3;i++){BM[i]=Rr[i];BM[4+i]=n[i];BM[8+i]=-F[i]}BM[12]=px;BM[13]=p.y-eye[1]+.02;BM[14]=pz;
    gl.bindVertexArray(PM.v);if(!(p.bl&&p.inv>0&&p.inv<1.4&&!p.fall&&run&&t*12%2<.6))riderDraw(BM,box,p,t);
    // where the head and the board are on the glass, for the balance meter and the pop-ups
    const w=-(z[0]*px+z[1]*(p.y-eye[1])+z[2]*pz);if(w>.5){DR.x=(x[0]*px+x[1]*(p.y-eye[1])+x[2]*pz)*f/as/w*.5+.5;DR.y=.5-(y[0]*px+y[1]*(p.y-eye[1])+y[2]*pz)*f/w*.5}
    gl.enable(gl.BLEND);gl.blendFunc(gl.SRC_ALPHA,gl.ONE_MINUS_SRC_ALPHA);gl.depthMask(false);gl.disable(gl.CULL_FACE);
    const gx=(bil(H,p.x-.8,p.s)-bil(H,p.x+.8,p.s))/1.6,gs=(bil(H,p.x,p.s-.8)-bil(H,p.x,p.s+.8))/1.6+SL,sn=nrm([gx,1,-gs]),h=p.a+p.spin,s0=[Math.sin(h),0,-Math.cos(h)],q=dot(s0,sn),sf=nrm([s0[0]-q*sn[0],s0[1]-q*sn[1],s0[2]-q*sn[2]]),sr=crs(sf,sn),g=1+al*.05;for(let i=0;i<3;i++){SM[i]=sr[i]*g*.62;SM[4+i]=sn[i];SM[8+i]=-sf[i]*g*1.05}SM[12]=px;SM[13]=gy-eye[1]+.14;SM[14]=pz;gl.uniformMatrix4fv(PB.u('M'),false,SM);gl.uniform4f(PB.u('c'),.03,.06,.20,.72-al*.018);gl.bindVertexArray(DISC);gl.drawArrays(gl.TRIANGLES,0,60);
    // the burning track: a ribbon of the last places the board has been
    const sp=typeof SC==='object'&&SC.on&&run?1:0;DR.fire+=(sp-DR.fire)*(1-Math.exp(-(sp?6:2.5)*dT));
    if(DR.fire>.02&&run){if(!DR.n||Math.abs(p.s-DR.s)>60&&Math.abs(p.s-DR.s)<LOOP/2){for(let i=0;i<TN*2;i++)tp.set([p.x,p.y+.06,-p.s,0],i*4);DR.n=1;DR.s=p.s}if(p.s<DR.s-LOOP/2){for(let i=0;i<TN*2;i++){tp[i*4+2]+=LOOP;tp[i*4+1]+=SL*LOOP}DR.s-=LOOP}
      if(Math.hypot(p.s-DR.s,p.x-tp[8]*.5-tp[12]*.5)>.4){tp.copyWithin(8,0,TN*8-8);DR.s=p.s}const rx=Math.cos(p.a)*Math.max(.3,Math.abs(Math.cos(h-p.a))),rz=Math.sin(p.a)*.5;tp[0]=p.x-rx*.26;tp[1]=p.y+.07;tp[2]=-p.s-rz*.3;tp[4]=p.x+rx*.26;tp[5]=p.y+.07;tp[6]=-p.s+rz*.3;for(let i=0;i<TN;i++)tp[i*8+3]=tp[i*8+7]=clamp(1-(p.s+tp[i*8+2])/8.5,0,1);
      use(PFL);gl.uniform1f(PFL.u('tm'),now%100);gl.uniform1f(PFL.u('u'),DR.fire);gl.bindVertexArray(TV);gl.bindBuffer(gl.ARRAY_BUFFER,TBUF);gl.bufferSubData(gl.ARRAY_BUFFER,0,tp);gl.drawArrays(gl.TRIANGLE_STRIP,0,TN*2)}else DR.n=0;
    gl.depthMask(true);gl.disable(gl.BLEND)}
  gl.disable(gl.CULL_FACE);use(PK);const h=1/f;gl.uniform3f(PK.u('fx'),x[0]*h*as,x[1]*h*as,x[2]*h*as);gl.uniform3f(PK.u('fy'),y[0]*h,y[1]*h,y[2]*h);gl.uniform3f(PK.u('fz'),-z[0],-z[1],-z[2]);gl.uniform3fv(PK.u('zen'),zen);gl.uniform3fv(PK.u('sd'),sd);gl.uniform3fv(PK.u('dc'),dc);gl.bindVertexArray(QUAD);gl.drawArrays(gl.TRIANGLES,0,3);
  gl.enable(gl.BLEND);gl.blendFunc(gl.SRC_ALPHA,gl.ONE_MINUS_SRC_ALPHA);gl.depthMask(false);railGlow(use);const pw=cv.height*f*.5;use(PP);gl.uniform1f(PP.u('px'),pw);gl.bindVertexArray(PV);gl.bindBuffer(gl.ARRAY_BUFFER,PBUF);gl.bufferSubData(gl.ARRAY_BUFFER,0,pp);gl.drawArrays(gl.POINTS,0,PN);
  use(PS);gl.uniform1f(PS.u('px'),pw);gl.uniform1f(PS.u('tm'),now%1000);gl.bindVertexArray(NONE);gl.drawArrays(gl.POINTS,0,TOUCH?260:420);
  if(DR.w>.04){gl.disable(gl.DEPTH_TEST);gl.useProgram(PW.p);gl.uniform1f(PW.u('tm'),now%60);gl.uniform1f(PW.u('u'),DR.w);gl.uniform1f(PW.u('as'),as);gl.drawArrays(gl.TRIANGLES,0,102)}
  gl.depthMask(true);gl.disable(gl.BLEND)}
