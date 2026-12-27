// ---- sound effects, all in A major; music and effects meet in one limiter. SND.c is the audio context, SND.mus and SND.fx the two volumes
let SND=null;
const [audio,thud,SFX]=(()=>{
  const B={},A=440,TAU2=Math.PI*2,sin=Math.sin,exp=Math.exp,PEN=[0,2,4,7,9],nt=i=>2**((PEN[(i%5+5)%5]+12*Math.floor(i/5))/12);let c,X,n=0,lastT=0,gr=null,wet=null;
  const G=(v,d)=>{const g=c.createGain();g.gain.value=v;if(d)g.connect(d);return g};
  // short recordings made once, while the page waits for the first tap: 1.5 ms of work at a time, so that no picture comes late; 4 ms when the tap was quicker
  const mk=(k,len,fn,loop)=>{const r=24000,m=len*r|0;let b,d,i=0,pk=.001;return()=>{if(!b){b=new AudioBuffer({length:m,sampleRate:r});d=b.getChannelData(0)}for(const e=Math.min(m,i+64);i<e;i++){d[i]=fn(i/r);pk=Math.max(pk,Math.abs(d[i]))}if(i<m)return;for(i=0;i<m;i++)d[i]*=.9/pk*(loop?1:Math.min(1,(m-i)/200));B[k]=b;return 1}};
  const lpn=k=>{let y=0;return()=>y+=(Math.random()*2-1-y)*k};
  const jobs=()=>{const a=lpn(.12),b=lpn(.35),e=lpn(.7),h=lpn(.5);let pa=0;const R=1/24000,hz=(f,o)=>sin(TAU2*f*o);
    const rail=[[880,1],[1109,.6],[1760,.7],[2637,.55],[3520,.4],[4978,.3],[6271,.2]],ice=[[1760,.6],[2637,.8],[3951,.6],[5274,.5],[7040,.3]];
    return[mk('thump',.32,t=>{pa+=TAU2*(48+95*exp(-t*28))*R;return sin(pa)*exp(-t*13)+a()*1.6*exp(-t*24)}),
      mk('snow',.3,t=>b()*exp(-t*15)*(1-exp(-t*300))),
      mk('pan',.7,t=>(hz(A,t)*exp(-t*6)+.55*hz(A*2.003,t)*exp(-t*9)+.3*hz(A*3.01,t)*exp(-t*15)+.12*hz(A*5.4,t)*exp(-t*40))*(1-exp(-t*600))),
      mk('bell',.9,t=>(hz(A*2,t)*exp(-t*5)+.4*hz(A*4,t)*exp(-t*8)+.22*hz(A*5.98,t)*exp(-t*13))*(1-exp(-t*900))),
      mk('clank',.4,t=>(hz(880,t)*.6+hz(1391,t)+hz(2217,t)*.8+hz(3407,t)*.6+hz(5113,t)*.4)*exp(-t*17)+e()*.8*exp(-t*70)),
      mk('rail',1,t=>{let y=0;for(const [f,g] of rail)y+=hz(f,t)*g*(.6+.4*hz(f%23+5|0,t));return y*.55+e()*1.1*(.7+.3*hz(31,t))},1),
      mk('crash',.6,t=>b()*(exp(-t*7)+.5*exp(-(((t-.19)/.03)**2)))+a()*exp(-t*9)),
      // horns: A C# E A, bright at the front
      mk('stab',.75,t=>{let y=0;const v=Math.min(1,t*70)*exp(-t*3.6),br=.35+3*exp(-t*7);for(const f of [220,277.2,329.6,440])for(let k=1;k<9;k++)y+=hz(f*k*(1+.0008*k*(f>300?1:-1)),t)/k*exp(-k/(br*4));return y*v}),
      mk('rise',.55,t=>{const u=t/.55;return(h()*.7+.4*hz(440+440*u,t))*u*u}),
      mk('wood',.09,t=>(hz(880,t)+.5*hz(2210,t))*exp(-t*75)),
      mk('ice',1,t=>{let y=0;for(const [f,g] of ice)y+=hz(f,t)*g*Math.max(0,hz(f%17+6|0,t))**3;return y+b()*1.2*(.6+.4*hz(43,t))},1),
      mk('log',1,t=>a()*2.2*(.65+.35*hz(17,t))+.3*(hz(110,t)+.6*hz(165,t))*Math.max(0,hz(11,t))**2,1)]};
  const key=()=>typeof MUS==='object'?MUS.tune:1;
  // one voice; the quiet ones are left out when many sound at once
  const hit=(k,v=.3,r=1,at=0,pan=0)=>{if(!SND||!B[k]||n>14||n>9&&v<.12||c.state!=='running')return;const s=c.createBufferSource(),g=G(v,SND.fx);s.buffer=B[k];s.playbackRate.value=/pan|bell|stab|rise/.test(k)?r*key():r;s.connect(g);n++;s.onended=()=>{n--;g.disconnect()};s.start(Math.max(at,c.currentTime));return s};
  const beat=()=>typeof MUS==='object'?MUS.grid():c.currentTime,six=()=>typeof MUS==='object'?MUS.step:.087;
  const boom=v=>{if(!SND||c.currentTime-lastT<.09)return;lastT=c.currentTime;hit('thump',Math.min(.75,.15+v*1.3),.92+Math.random()*.16);hit('snow',Math.min(.5,.1+v),.8+Math.random()*.4)};
  const grind=(on,rail)=>{if(gr){const {s,g,f}=gr;g.gain.cancelScheduledValues(c.currentTime);g.gain.setTargetAtTime(0,c.currentTime,.025);s.stop(c.currentTime+.2);s.onended=()=>{f.disconnect();g.disconnect()};gr=null;if(!on)hit('clank',.1,1.5)}
    if(!on||!SND)return;const R=typeof rail==='object'&&rail?rail:typeof RAILS==='object'&&RAILS[rail]||{},k=R.kind==='log'||R.kind==='ice'?R.kind:'rail';if(!B[k])return;
    hit(k==='log'?'wood':'clank',k==='log'?.4:.26,k==='ice'?2:k==='log'?.5:1);if(k==='log')hit('thump',.3,1.3);
    const s=c.createBufferSource(),f=c.createBiquadFilter(),g=G(0,SND.fx);s.buffer=B[k];s.loop=true;f.type='lowpass';f.frequency.value=k==='log'?1800:6500;s.connect(f).connect(g);s.start(0,Math.random());g.gain.setTargetAtTime(k==='log'?.3:.17,c.currentTime,.02);gr={s,g,f,k}};
  // wind and edge follow the ride twenty times a second
  const step=()=>{if(c.state!=='running')return;const T=c.currentTime,on=typeof run!=='undefined'&&run&&typeof P==='object'&&P,set=(p,v,k=.06)=>p.setTargetAtTime(v,T,k);
    if(!on){if(wet!==0){wet=0;if(X.eg)set(X.eg.gain,0,.08);set(X.wg.gain,0,.15);set(X.cg.gain,0,.05);if(gr)grind(0)}return}wet=1;
    const v=P.v,l=Math.hypot(v[0],v[1],v[2]),sk_=C.sport(CO_)===1,q=Math.min(1,l/(sk_?16:45)),air=P.air>.12,rail=P.grind!=null&&P.grind!==false;
    set(X.wf.frequency,280+l*17+(air?250:0),.12);set(X.wg.gain,(.02+q*q*(sk_?.05:.2))*(air?1.35:1),.12);
    let d=Math.atan2(v[0],v[2])-P.a;d=Math.abs(sin(d));const e=Math.min(1,Math.abs(P.lean||0)*.55+d*1.8+(P.press?.25:0));
    const sp=C.sport(CO_),[f0,f1,g0]=[[650,26,.05],[700,60,.10],[330,14,.12],[240,10,.06],[2300,40,.05]][sp];set(X.cf.frequency,f0+l*f1+e*1500);set(X.cg.gain,air||rail||P.fall>0?0:q*(g0+e*.2),air?.012:.05);
    // the engine: two tones at the revs the ride gives, up through the gears and free in the air; the gas opens it
    if(sp===3){if(!X.eg){X.eg=G(0,SND.fx);X.ef=c.createBiquadFilter();X.ef.type='lowpass';X.ef.connect(X.eg);X.eo=[['sawtooth',1],['square',.5]].map(([t,k])=>{const o=c.createOscillator();o.type=t;o.start();o.connect(G(.5,X.ef));o.k=k;return o})}const r=SN[9],y=SN[10];for(const o of X.eo)set(o.frequency,(24+72*r)*o.k*2,.035);set(X.ef.frequency,300+500*r+900*y*r,.04);set(X.eg.gain,P.fall>0?.03:.05+.045*y,.05)}else if(X.eg)set(X.eg.gain,0,.05);
    if(gr){if(P.grind===null||P.grind===0)grind(0);else{set(gr.s.playbackRate,(.82+q*.4)*key());set(gr.g.gain,(gr.k==='log'?.32:.18)*(.55+q*.6))}}};
  const audio=()=>{if(SND){if(c.state!=='running'&&!SITE.busy)c.resume();return}try{c=new(window.AudioContext||webkitAudioContext)({latencyHint:'interactive'});
      const lim=c.createDynamicsCompressor(),post=G(.84,c.destination);lim.threshold.value=-4;lim.knee.value=2;lim.ratio.value=20;lim.attack.value=.002;lim.release.value=.14;lim.connect(post);
      const m=c.sampleRate*2,b=c.createBuffer(1,m,c.sampleRate),d=b.getChannelData(0);for(let i=0;i<m;i++)d[i]=Math.random()*2-1;
      const f=(q)=>{const o=c.createBiquadFilter();o.type='bandpass';o.Q.value=q;return o},s=c.createBufferSource(),fx=G(MUS.on?.64:0,lim),mus=G(.74,lim);s.buffer=b;s.loop=true;X={wf:f(.6),wg:G(0,fx),cf:f(.8),cg:G(0,fx)};s.connect(X.wf).connect(X.wg);s.connect(X.cf).connect(X.cg);s.start();
      SND={c,b,out:lim,fx,mus,f:{frequency:{value:0}},g:{gain:{value:0}}};c.resume();try{go()}catch{}
      setTimeout(seats,3000);setInterval(step,50);
      document.addEventListener('visibilitychange',()=>document.hidden?c.suspend():SITE.busy||window.HOLD||c.resume());for(const k of ['pointerdown','pointerup','keydown'])addEventListener(k,()=>{if(c.state!=='running'&&!document.hidden&&!SITE.busy&&!window.HOLD)c.resume()},{passive:true})}catch{SND=null}};
  let J=[],gt=0;const go=()=>{clearTimeout(gt);const e=performance.now()+(SND?4:1.5);while(J.length&&performance.now()<e)if(J[0]())J.shift();if(J.length)gt=setTimeout(go,8)};try{J=jobs();gt=setTimeout(go,60)}catch{}
  // the crowd: real recordings, one reaction at a time, never the same one twice running
  const CR={aww:[1,2,3],boo:[1,2,3]},raw={},said={};let hush=0;
  const seats=()=>{for(const k in CR)for(const i of CR[k]){const f='crowd-'+k+'-'+i;raw[f]=fetch('music/'+f+'.mp3').then(r=>r.ok?r.arrayBuffer():null).catch(()=>null)}for(const f in raw)raw[f].then(a=>a&&c.decodeAudioData(a)).then(b=>{if(b)B[f]=b}).catch(()=>{})};
  const crowd=k=>{if(!SND||c.currentTime<hush)return;const L=CR[k].filter(i=>B['crowd-'+k+'-'+i]&&i!==said[k]);if(!L.length)return;const i=said[k]=L[Math.random()*L.length|0],r=.96+Math.random()*.08,f='crowd-'+k+'-'+i;n=Math.min(n,8);if(hit(f,.8+Math.random()*.25,r,c.currentTime+.12))hush=c.currentTime+.12+B[f].duration/r};
  const F={thud:boom,grind,
    jump:p=>{if(C.sport(CO_)===1)hit('wood',.55,.62);else hit('snow',.16+.2*p,1.5);hit('thump',.12+.25*p,1.9)},
    land:e=>{const v=Math.min(1,Math.abs(e.vn||4)/16+Math.min(.3,(e.air||0)*.12));boom(v*.45);if(e.clean){hit('bell',.2);hit('bell',.17,1.5,c.currentTime+.05)}},
    trick:m=>hit('pan',.13,nt(Math.min(12,m||1))),
    first:()=>{hit('rise',.3,1.5);for(const [q,r] of [[0,1],[3,1.26],[6,1.5]])hit('stab',.36,r,c.currentTime+.35+q*six());hit('bell',.25,2,c.currentTime+.35+6*six())},
    bank:p=>{const k=Math.min(12,3+Math.floor(Math.log2(1+(p||0)/400)*1.3)),t=beat(),d=six();for(let i=0;i<k;i++)hit('pan',.2+.012*i,nt(i+(k>8?0:2)),t+i*d);hit('bell',.24,1,t+k*d);hit('bell',.18,k>7?1.5:1.26,t+k*d);if(k>8)hit('stab',.3,1,t+k*d)},
    // a big combo lost is booed, any other fall gets an aww
    bust:p=>{if(p>5000)crowd('boo')},fall:()=>{lastT=0;boom(.5);hit('crash',.4);crowd('aww')},
    special:o=>{if(!o)return;hit('rise',.22);hit('stab',.45,1,c.currentTime+.5);hit('bell',.2,2,c.currentTime+.5)},
    letter:(k,all)=>{const r=[1,1.26,1.5][Math.max(0,'SKA'.indexOf(k))],t=c.currentTime;hit('bell',.3,r);hit('bell',.24,r*2,t+.087);if(all)for(let i=0;i<4;i++)hit('bell',.25,[1,1.26,1.5,2][i],t+.26+i*.087)},
    gap:()=>{const t=c.currentTime;hit('bell',.2,1.26);hit('bell',.2,1.5,t+.087)},goal:()=>{const t=beat(),d=six();[1,1.26,1.5].forEach((r,i)=>hit('pan',.28,r*2,t+i*d));hit('stab',.32,1,t+3*d)},
    clock:l=>{hit('wood',l<4?.5:.32,l<4?1.5:1);if(l===0)hit('stab',.35,.5)},count:l=>hit('wood',.45,l?1:2),round:()=>{hit('rise',.3,1.5);hit('stab',.34,1,c.currentTime+.5);hit('bell',.2,2,c.currentTime+.5)},kick:v=>{hit('snow',.16+.09*v,.75+.08*v);hit('thump',.1+.06*v,1.5)}};
  // names of the brief; `got` may be a list, a word or true for this one letter
  const G3=e=>{const g=e.got;return Array.isArray(g)?g.length>2:typeof g==='string'?g.length>2:typeof g==='number'?g>2:typeof LETTERS==='object'&&LETTERS.length>2&&LETTERS.every(q=>q.got)};
  F.hear=on=>{const h=(k,f)=>on(k,e=>{if(SND)try{f(e||{})}catch{}});
    h('jump',e=>F.jump(e.pow||0));h('land',F.land);h('trick',e=>F.trick(typeof CB==='object'?CB.mult:e.mult));h('bank',e=>{F.bank(e.pts);if(e.first)F.first()});h('bust',e=>F.bust(e.pts||0));h('fall',F.fall);h('special',e=>F.special(e.on));h('grind',e=>grind(e.on,e.rail));h('letter',e=>F.letter(e.c,G3(e)));h('gap',F.gap);h('hoop',e=>{hit('bell',.26,nt(4+Math.min(e.n,12)));if(e.last&&e.n>2)hit('stab',.22,1.5)});h('thread',e=>{hit('stab',.3,e.b?2:1);if(e.b)hit('rise',.3,1.6)});h('tear',()=>{hit('crash',.3,1.7);hit('snow',.4,1.5)});h('shot',e=>{hit('thump',e.me?.34:.16,2.6);hit('wood',e.me?.22:.1,.6)});h('splat',e=>{const g=e.who===2?.45:1;hit('snow',.42*g,e.out?.7:1.1);hit('thump',.34*g,1.1);if(e.out)hit('stab',.24,1.5)});h('aim',()=>{hit('wood',.4,2);hit('wood',.4,2.5,c.currentTime+.14)});h('bump',()=>{hit('crash',.3,.8);hit('thump',.4)});h('goal',F.goal);h('saved',e=>{const w=performance.now();c.resume().then(()=>performance.now()-w<1e3&&F.bank(e.pts))});h('clock',e=>F.clock(e.left));h('round',F.round);h('kick',e=>F.kick(e.v));h('press',e=>e.on&&hit('snow',.12,.8))};
  return[audio,boom,F]})();
if(typeof on==='function')SFX.hear(on);
