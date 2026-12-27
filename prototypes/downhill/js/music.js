// ---- the band: stems that play in step, sections chosen by how the ride goes, all timed on the audio clock
const MUS=(()=>{
  const DIR='music/',ST=['rhythm','skank','horns','drive','dub'],enc={},q={style:'ska',heat:0,air:0,fall:0,low:0};
  let M=null,L=11.163,ml=null,want=0,gen=0,C=null,N=null,lead=0,live=[],gs=null,alt=null,busy=0,tm=0,turn=0,rep=0,stay=0,bust=0,spec=0,combo=0,pop=0,pf=0,up=0,lay={},on=true,seen=-1;
  try{on=localStorage.getItem('dh-music')!=='0'}catch{}
  const now=()=>C.currentTime,to=(p,v,k=.05,at=0)=>{p.cancelScheduledValues(at||now());p.setTargetAtTime(v,at||now(),k)},snap=x=>Math.round(x*C.sampleRate)/C.sampleRate;
  const get=f=>enc[f]||(enc[f]=fetch(DIR+f).then(r=>r.ok?r.arrayBuffer():null).catch(()=>null).then(b=>{if(!b)delete enc[f];return b}));
  const man=()=>ml||(ml=fetch(DIR+'manifest.json').then(r=>r.ok?r.json():null).then(m=>{if(!m||!m.styles)throw 0;L=m.len/m.rate;M=m;return m}).catch(()=>{ml=null;return null}));
  const secs=s=>M.styles[s]?Object.keys(M.styles[s]).sort():[],style=()=>secs(q.style).length?q.style:Object.keys(M.styles)[0];
  const fam=n=>n.replace(/[-_ ]?[A-Z0-9]$/,'').toLowerCase();
  // a click in the same mp3 format shows how much silence this browser leaves at the front of a file
  const PROBE='SUQzBAAAAAAAI1RTU0UAAAAPAAADTGF2ZjYwLjE2LjEwMAAAAAAAAAAAAAAA//tAwAAAAAAAAAAAAAAAAAAAAAAASW5mbwAAAA8AAAADAAAB7wCTk5OTk5OTk5OTk5OTk5OTk5OTk5OTk5OTk5OTk5OTk5PKysrKysrKysrKysrKysrKysrKysrKysrKysrKysrKysr///////////////////////////////////////////8AAAAATGF2YzYwLjMxAAAAAAAAAAAAAAAAJAYVAAAAAAAAAe/ZxzTPAAAAAAD/+xDEAABEQANgoIAAAIiFsrxjGAf+CAMQF3hgo4PoU5KnBhc4UGnxAtzVe7sTehbyarS9yb2LmZmZiIdrQADBRYBGigEkCgJYKRgkk5FJyKMJs2Lx82LhuKoGqqqrppppqq////qppv/7EsQHA8SsAPIAhGAIAAA0gAAABJpoqqqqppppoqqqqppp/////6qq6aaYdUxBTUUzLjEwMFVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVf/7EMQeA8AAAaQAAAAgAAA0gAAABFVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVV';
  const probe=async()=>{try{const s=atob(PROBE),u=new Uint8Array(s.length);for(let i=0;i<s.length;i++)u[i]=s.charCodeAt(i);const b=await C.decodeAudioData(u.buffer),d=b.getChannelData(0);let m=0;for(let i=1;i<d.length;i++)if(Math.abs(d[i])>Math.abs(d[m]))m=i;lead=Math.max(0,m/C.sampleRate-100/44100);if(lead<.002)lead=0}catch{lead=0}};
  const nodes=()=>{const g=v=>{const n=C.createGain();n.gain.value=v;return n},f=(t,h)=>{const n=C.createBiquadFilter();n.type=t;n.frequency.value=h;n.Q.value=.5;return n};
    N={bus:{},sum:g(1),hp:f('highpass',10),lp:f('lowpass',20000),dry:g(1),send:g(0),d:C.createDelay(1),dl:f('lowpass',2200),dh:f('highpass',220),fb:g(.52),out:g(0)};
    for(const s of ST){N.bus[s]=g(s==='rhythm'?1:0);N.bus[s].connect(s==='rhythm'?N.hp:N.sum);lay[s]=s==='rhythm'?1:0}
    N.hp.connect(N.sum);N.sum.connect(N.lp).connect(N.dry).connect(N.out);N.lp.connect(N.send).connect(N.d).connect(N.dl).connect(N.dh).connect(N.out);N.dh.connect(N.fb).connect(N.d);N.out.connect(SND.mus)};
  // one section, decoded; {st,name,b:{stem:buffer},ok}
  const load=(st,name,all)=>{const o={st,name,b:{},ok:0},F=M.styles[st][name],one=async k=>{const a=await get(F[k].f);if(!a||o.drop)return;try{o.b[k]=await C.decodeAudioData(a.slice(0))}catch{}},K=ST.filter(k=>F[k]);
    o.p=(async()=>{if(all)await Promise.all(K.map(one));else for(const k of K)await one(k);o.ok=Object.keys(o.b).length?1:-1})();return o};
  const hot=()=>combo>=3||q.heat>.45;
  // a style stays for two sections at least; what comes next; changes nothing, so it can be asked again until the last moment
  const pick=()=>{const c=live.length&&live[live.length-1],s=c&&stay<2?c.st:style(),A=secs(s),p=c&&c.st===s?c.name:'',f=c?fam(c.name):'',i=A.indexOf(p),nx=p&&A[i+1]&&fam(A[i+1])===f?A[i+1]:'',
      AL={breakdown:['breakdown','bridge','version'],bridge:['bridge','version','solo'],solo:['solo','bridge','version','chorus'],chorus:['chorus'],verse:['verse'],intro:['intro','verse']};
    if(!c)return[s,find(A,AL[turn?'verse':'intro'],'')];
    const w=bust&&f!=='breakdown'?'breakdown':spec?(f==='solo'?'chorus':'solo'):hot()?(f==='chorus'&&!nx?'solo':'chorus'):nx?f:f==='verse'?(turn%3===0?'bridge':'chorus'):f==='bridge'||f==='version'||f==='solo'?'chorus':'verse';
    if(w===f&&nx)return[s,nx];let n=find(A,AL[w]||[w],'');if(n===p&&rep>1)n=find(A,[f==='verse'?'chorus':'verse'],p);return[s,n]};
  const find=(A,W,not)=>{for(const w of W)for(const n of A)if(n!==not&&n.toLowerCase().startsWith(w))return n;return A.find(n=>n!==not)||A[0]};
  // start a section's stems at T on the clock, from `off` seconds in
  const play=(o,T,off=0)=>{const v={...o,T,src:[]},at=snap(T+off);for(const k in o.b){const s=C.createBufferSource(),e=C.createGain();s.buffer=o.b[k];if(off){e.gain.setValueAtTime(0,at);e.gain.linearRampToValueAtTime(1,at+.004)}s.connect(e).connect(N.bus[k]);s.start(at,lead+off);s.onended=()=>e.disconnect();v.src.push({s,e})}return v};
  const cut=(v,at)=>{for(const {s,e} of v.src)try{e.gain.cancelScheduledValues(at);e.gain.setTargetAtTime(0,at,.012);s.stop(at+.1)}catch{}};
  const cur=(x=now())=>{for(let i=live.length-1;i>=0;i--)if(live[i].T<=x)return live[i];return live[0]};
  const layers=x=>{const c=cur(x+.14);if(!c)return;const h=spec?1:Math.max(q.heat,Math.min(1,combo/8)),f=fam(c.name),big=/chorus|solo|intro/.test(f),B=/B$/.test(c.name),
      g={rhythm:1,skank:1+.1*h,horns:big||!/verse/.test(f)?1+.1*h:Math.max(B?1:.75,Math.min(1.1,.5+h*1.4)),drive:Math.max(big?.55:0,Math.min(1,Math.max(0,(h-.25)*2))),dub:.65+.35*h};
    const k=seen===c.T?.35:.03;seen=c.T;for(const s of ST)if(Math.abs(g[s]-lay[s])>.015){lay[s]=g[s];to(N.bus[s].gain,g[s],k)}};
  const tick=()=>{if(!live.length||C.state!=='running')return;const x=now(),c=live[live.length-1],end=c.T+L,rem=end-x;layers(x);
    while(live.length>1&&x>live[0].T+L+1.7)live.shift();
    if(rem>6)return;
    const w=pick(),same=o=>o&&o.st===w[0]&&o.name===w[1];
    if(!gs)gs=load(...w);else if(rem<3.2&&!same(gs)&&!alt)alt=load(...w);
    if(rem>.9)return;let o=same(gs)&&gs.ok>0?gs:alt&&alt.ok>0?alt:null;if(!o&&rem<.45)o=gs.ok>0?gs:{st:c.st,name:c.name,b:c.b};if(!o)return;
    const late=x+.03-end;rep=o.name===c.name&&o.st===c.st?rep+1:1;stay=o.st===c.st?stay+1:1;if(fam(o.name)==='verse'&&fam(c.name)!=='verse')turn++;if(/breakdown|bridge|version/.test(o.name))bust=0;
    if(gs!==o)gs.drop=1;if(alt&&alt!==o)alt.drop=1;gs=alt=null;
    // a tab that slept past the line: join the grid where it is now
    if(late>0){let T=end;while(x>T+L-1)T+=L;live.push(play(o,T,x+.03-T))}else live.push(play(o,snap(end)))};
  const begin=async()=>{if(busy||!on)return;busy=1;const g=++gen;try{audio();if(!SND||!await man())return;if(g!==gen)return;if(!C){C=SND.c;await probe();nodes()}
      turn=rep=bust=0;const o=load(...(live=[],pick()),1);await o.p;if(g!==gen||!want||o.ok<0)return;const T=snap(now()+.08);seen=-1;live=[play(o,T)];rep=stay=1;turn=1;pf=up=0;for(const [p,v] of [[N.hp.frequency,10],[N.lp.frequency,20000],[N.dry.gain,1],[N.send.gain,0]])to(p,v,.01);
      to(N.out.gain,1,.01);layers(T);clearInterval(tm);tm=setInterval(tick,120)}catch{}finally{busy=0;if(want&&on&&g!==gen)begin()}};
  const halt=k=>{gen++;clearInterval(tm);if(C&&live.length){const v=live,x=now();to(N.out.gain,0,k);live=[];for(const o of v)for(const {s} of o.src)try{s.stop(x+k*6)}catch{}}gs=alt=null};
  const beat=()=>L/(live.length&&cur().st==='ska'?32:16);
  // a fall: ska slows like a stopped tape, reggae and dub fly off in the echo; the band is back on the beat within a second
  const crash=()=>{if(!live.length)return;const x=now();if(x<pf)return;pf=x+1.6;const v=cur(x),b=beat(),r=v.T+Math.ceil((x+.8-v.T)/b)*b,end=v.T+L,nxt=live.some(o=>o.T>x);
    if(v.st==='ska'){for(const o of live)if(o.T<=x){for(const {s,e} of o.src)try{s.playbackRate.setValueAtTime(1,x);s.playbackRate.linearRampToValueAtTime(.18,x+.62);e.gain.cancelScheduledValues(x);e.gain.setValueAtTime(1,x);e.gain.setValueAtTime(1,x+.35);e.gain.linearRampToValueAtTime(0,x+.62);s.stop(x+.64)}catch{}}
      if(r<end-.05){const n=play(v,v.T,r-v.T);live[live.indexOf(v)]=n}}
    else{const S=N.send.gain,D=N.dry.gain,R=Math.min(r,nxt?end:r);S.cancelScheduledValues(x);S.setTargetAtTime(.9,x,.01);S.setTargetAtTime(0,x+b*.55,.03);D.cancelScheduledValues(x);D.setTargetAtTime(.1,x+b*.5,.03);D.setTargetAtTime(1,R-.004,.002);to(N.lp.frequency,900,.12);N.lp.frequency.setTargetAtTime(20000,R-.01,.004)}};
  // off the ground: bass and top thin out, and slam back when the board lands
  const fly=u=>{if(u===up||!N)return;up=u;const x=now();if(u){to(N.lp.frequency,1500,.22);to(N.hp.frequency,190,.18)}else{to(N.lp.frequency,20000,.008);to(N.hp.frequency,10,.012);if(N.dry.gain.value>.9){N.dry.gain.cancelScheduledValues(x);N.dry.gain.setTargetAtTime(1.22,x,.004);N.dry.gain.setTargetAtTime(1,x+.09,.12)}}};
  // low:1 = the band behind a door, for the results screen
  const set=o=>{const w=q.fall,l=q.low;for(const k in o)if(o[k]!==undefined)q[k]=o[k];if(!live.length)return;if(q.fall>0&&!(w>0))crash();if(q.low){if(!l){fly(0);to(N.lp.frequency,650,.15);to(N.out.gain,.55,.2)}}else{if(l){to(N.lp.frequency,20000,.05);to(N.out.gain,1,.05)}if(now()>pf-.6)fly(q.air>.4)}};
  const api={get on(){return on},get playing(){return live.length>0},
    start(){want=1;if(on)live.length?set({low:0}):begin()},stop(){want=0;halt(.18)},set,
    toggle(){on=!on;try{localStorage.setItem('dh-music',on?'1':'0')}catch{}if(on){if(want)begin()}else halt(.05);return on},
    // time of the next 1/n of a section, so effects can fall on the beat
    grid(n=128){const x=SND?SND.c.currentTime:0;if(!live.length||C.state!=='running')return x;const c=cur(),b=L/n;return c.T+Math.ceil((x+.004-c.T)/b)*b},
    get now(){const c=live.length&&cur();return c?{style:c.st,section:c.name,t:now()-c.T,layers:lay,decoded:live.length+(gs?1:0)+(alt?1:0),lead,L,next:live.length>1?live[live.length-1].name:gs?gs.name:''}:null}};
  const hear=h=>{h('combo',e=>{combo=e&&e.live?e.mult||0:0});h('bank',()=>combo=0);h('bust',()=>{combo=0;bust=1});h('fall',()=>{bust=1;crash()});h('special',e=>{spec=e&&e.on?1:0});h('start',()=>{combo=spec=bust=0});h('end',()=>{combo=spec=0;set({heat:0,air:0,fall:0,low:1})})};
  api.hear=hear;
  // the first section comes down while the menu is up
  addEventListener('load',()=>{if(on)man().then(m=>{if(m){const F=M.styles[style()][pick()[1]];for(const k in F)get(F[k].f)}})});
  return api})();
if(typeof on==='function')MUS.hear(on);
