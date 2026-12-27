// ---- the rider
const G=18,K={},ip={x:0,y:0,j:0};let P,run=0,t=0,cam=[0,0,0],camA=0,best=0,fps=[],SND=null;try{best=+localStorage.getItem('dh-best')||0}catch{}
const gh=(x,s)=>bil(P.inv>0?B:H,x,s)-SL*s;
function reset(){hz.length=0;H.set(B);HM.fill(0);T2.fill(0);normals(0,W-1,0,R-1);dirty.push([0,W-1,0,R-1]);gl.activeTexture(gl.TEXTURE2);gl.texSubImage2D(gl.TEXTURE_2D,0,0,0,W*2,R*2,gl.RED,gl.UNSIGNED_BYTE,T2);
  P={x:mid(20),s:20,y:0,v:[0,0,12],a:0,air:0,spin:0,flip:0,ch:0,hp:100,inv:2,fall:0,d:0,lap:0,e:0,red:0,sw:0,lean:0,q:[],n:[0,1,0]};P.y=gh(P.x,P.s);t=0;cam=[P.x,P.y+5,P.s-7];camA=0;fps=[];for(let i=0;i<26;i++)hzAdd(mid(i*57+130)+(rnd()-.5)*70,i*57+130,i%4)}
const say=x=>{$('tr').textContent=x;$('tr').style.opacity=1;clearTimeout(say.t);say.t=setTimeout(()=>$('tr').style.opacity=0,1100)};
function hurt(n,why){if(P.inv>0||!run)return;P.hp-=n;P.inv=1.8;P.fall=1;P.red=.5;P.spin=P.flip=0;const l=Math.hypot(...P.v),k=Math.max(9,l*.45)/(l||1);P.v=P.v.map(q=>q*k);P.v[1]=Math.max(P.v[1],3);for(let i=0;i<40;i++)puff(P.x,P.y+.5,P.s,(Math.random()-.5)*9,Math.random()*7,P.v[2]*.6+(Math.random()-.5)*9);say(why);thud(.5);if(P.hp<=0)over()}
function step(dt){t+=dt;const p=P,v=p.v;p.inv-=dt;if(p.inv<=0&&p.inv>-dt*2&&bil(HM,p.x,p.s)>.15)p.inv=dt*3;p.fall=Math.max(0,p.fall-dt);
  let sx=ip.x+(K.KeyD||K.ArrowRight?1:0)-(K.KeyA||K.ArrowLeft?1:0),sy=ip.y+(K.KeyW||K.ArrowUp?1:0)-(K.KeyS||K.ArrowDown?1:0);sx=clamp(sx,-1,1);sy=clamp(sy,-1,1);const jp=ip.j||K.Space;
  v[1]-=G*dt;p.x+=v[0]*dt;p.y+=v[1]*dt;p.s+=v[2]*dt;if(Math.abs(p.x)>HW-3){p.x=clamp(p.x,3-HW,HW-3);v[0]*=-.3}
  const y=gh(p.x,p.s),gap=p.y-y,e=.6,n=nrm([gh(p.x-e,p.s)-gh(p.x+e,p.s),2*e,gh(p.x,p.s-e)-gh(p.x,p.s+e)]);p.n=n;
  if(gap<=0){const vn=dot(v,n);p.y=y;if(vn<0)for(let i=0;i<3;i++)v[i]-=vn*n[i];
    if(p.air>.12){const S1=p.spin/Math.PI,F=p.flip/TAU,bad=Math.abs(S1-Math.round(S1))*Math.PI>1.05||Math.abs(F-Math.round(F))*TAU>1;if(bad)hurt(20,'Bad landing');else{const a=Math.abs(Math.round(S1))*180,f=Math.abs(Math.round(F));if(a||f){const w=[a>=180?a+'':'',f?(f>1?f+'x ':'')+(p.flip>0?'Front flip':'Backflip'):''].filter(Boolean).join(' + ');say(w);p.hp=Math.min(100,p.hp+a/60+f*8);const l=Math.hypot(...v),b=Math.min(9,a/90+f*4);for(let i=0;i<3;i++)v[i]*=1+b/(l||1)}if(Math.round(S1)%2)p.sw^=1}
      for(let i=0;i<12;i++)puff(p.x,p.y+.1,p.s,(Math.random()-.5)*6,Math.random()*3,v[2]*.7);thud(Math.min(.35,-vn*.02));p.spin=p.flip=0;p.a=Math.atan2(v[0],v[2])}
    p.air=0}else if(gap>.3||p.air)p.air+=dt;
  if(p.inv<=0&&gap<.35&&bil(HM,p.x,p.s)>.5)hurt(25,'Ice!');
  if(p.inv<=0)for(const q of trees)if(Math.abs(q[0]-p.x)<.75*q[2]&&Math.abs(wr(q[1]-p.s))<.8*q[2]&&p.y-(q[3]-SL*(p.s+wr(q[1]-p.s)))<5*q[2]){hurt(25,'Tree!');break}
  if(gap<.3&&!p.fall){const l=Math.hypot(...v);p.a=clamp(p.a+sx*2.5/(1+l*.022)*dt,-1.35,1.35);if(!sx)p.a*=Math.exp(-.35*dt);
    let f=[Math.sin(p.a),0,Math.cos(p.a)];const k=dot(f,n);f=nrm(f.map((q,i)=>q-k*n[i]));const g=dot(v,f),r=v.map((q,i)=>q-g*f[i]),rl=Math.hypot(...r),c=1-Math.exp(-5.5*dt),keep=g+rl*c*.55*Math.sign(g||1);for(let i=0;i<3;i++)v[i]=f[i]*keep+r[i]*(1-c);
    const w=Math.hypot(...v)||1,dr=.25+w*w*(sy>.3?.0052:.0068)+(sy<-.3?9:0);for(let i=0;i<3;i++)v[i]*=Math.max(0,1-dr*dt/w);if(w<7)v[2]+=9*dt;
    if(rl>2.2||sy<-.3)for(let i=0;i<2;i++)puff(p.x,p.y+.05,p.s,-r[0]*.2+(Math.random()-.5)*2+Math.sign(sx)*-2,1+Math.random()*2.2,v[2]*.75);
    if(jp)p.ch=Math.min(1,p.ch+dt*2.2);else if(p.ch){const u=4.6+p.ch*4.6;for(let i=0;i<3;i++)v[i]+=n[i]*u;p.ch=0;p.y+=.05;p.air=.01;thud(.12)}
  }else if(!p.fall){if(!jp)p.ch=0;if(p.air>.16){p.spin+=sx*5.2*dt;p.flip+=sy*5.4*dt;if(Math.abs(sx)<.2)p.spin+=(Math.round(p.spin/Math.PI)*Math.PI-p.spin)*(1-Math.exp(-5*dt));if(Math.abs(sy)<.2)p.flip+=(Math.round(p.flip/TAU)*TAU-p.flip)*(1-Math.exp(-5*dt))}v[0]+=sx*3*dt}
  p.lean+=(sx-p.lean)*(1-Math.exp(-7*dt));p.d+=v[2]*dt;p.hp=Math.min(100,p.hp+.5*dt);p.e+=Math.max(0,v[2])*dt;
  if(p.e>17){p.e=0;p.q.push([p.x,p.s,p.d])}while(p.q.length&&p.d-p.q[0][2]>120){const [x,s]=p.q.shift();hzAdd(x,s,Math.random()*4|0)}
  if(gap<.25){const X=(p.x+HW)/C*2+.5,Y=p.s/C*2+.5,i=clamp(Math.floor(X)-1,0,W*2-4),j=Math.floor(Y)-1,F=T2;for(let b=0;b<4;b++)for(let a=0;a<4;a++){const k=md(j+b,R*2)*W*2+i+a;F[k]=Math.max(F[k],255*clamp(1.35-Math.hypot(i+a-X,(j+b-Y)*.8),0,1))}if((p.tk=(p.tk||0)+1)%2)sub(2,W*2,Uint8Array,gl.RED,gl.UNSIGNED_BYTE,1,F,i,i+3,j-1,j+3,R*2)}
  // the ice comes up while you ride at it, five seconds away
  for(const h of hz)if(h.g<1){const d=wr(h.s-p.s);if(h.up||d>0&&d<165){h.up=1;h.u=Math.min(1,(h.u||0)+dt*1.1);h.g=h.u>=1?1:1-(1-h.u)**3*Math.cos(h.u*5);stamp(h)}}
  for(let i=0;i<PN;i++)if(pp[i*4+3]>0){pp[i*4+3]-=dt*1.5;pv[i*3+1]-=9*dt;for(let a=0;a<3;a++)pp[i*4+a]+=pv[i*3+a]*dt}
  const l=Math.hypot(v[0],v[2]),A=l>3?Math.atan2(v[0],v[2]):0;camA+=(A*.75-camA)*(1-Math.exp(-3.2*dt));const D=6.2+l*.05,T=[p.x-Math.sin(camA)*D,0,p.s-Math.cos(camA)*D];T[1]=p.y+2.7+SL*(p.s-T[2]);cam[0]=lerp(cam[0],T[0],1-Math.exp(-14*dt));cam[2]=T[2];cam[1]=lerp(cam[1]+v[1]*dt,T[1],1-Math.exp(-7*dt));cam[1]=Math.max(cam[1],bil(H,cam[0],cam[2])-SL*cam[2]+1.3);
  // once round: everything moves back up by one mountain
  if(p.s>LOOP){p.s-=LOOP;p.y+=SL*LOOP;cam[2]-=LOOP;cam[1]+=SL*LOOP;p.lap++;for(const q of p.q)q[1]=md(q[1],LOOP);for(let i=0;i<PN;i++){pp[i*4+2]+=LOOP;pp[i*4+1]+=SL*LOOP}}
  p.red=Math.max(0,p.red-dt)}
