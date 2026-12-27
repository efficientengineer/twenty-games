// ---- the band: one song per run, in the order the composer gave it, timed on the audio clock; the ride only adds layers
const MUS=(()=>{
  const DIR='music/',ST=['rhythm','skank','horns','drive','dub','lead'],enc={},q={heat:0,air:0};
  // want: '' silent, 'run' a ska song, 'menu' reggae and dub. seq: the sections of this song, pos: the last one started
  let M=null,ml=null,want='',gen=0,C=null,N=null,lead=0,live=[],nxt=null,ready=null,busy=0,tm=0,song='',seq=[],pos=0,runs=-1,menus=-1,t0=0,spec=0,combo=0,up=0,wait=0,lay={},on=true,seen=-1;
  try{on=localStorage.getItem('dh-music')!=='0'}catch{}
  const now=()=>C.currentTime,to=(p,v,k=.05,at=0)=>{p.cancelScheduledValues(at||now());p.setTargetAtTime(v,at||now(),k)},snap=x=>Math.round(x*C.sampleRate)/C.sampleRate;
  const get=f=>enc[f]||(enc[f]=fetch(DIR+f).then(r=>r.ok?r.arrayBuffer():null).catch(()=>null).then(b=>{if(!b)delete enc[f];return b}));
  const FAM=[['pre','pre'],['last','last'],['chorusc','last'],['chorus','chorus'],['breakdown','breakdown'],['bass','break'],['break','break'],['bridge','bridge'],['version','bridge'],['solo','solo'],['intro','intro'],['count','intro'],['fill','fill']];
  const fam=n=>{n=n.toLowerCase();for(const [k,f] of FAM)if(n.includes(k))return f;return'verse'},isRun=k=>/^ska/.test(k),songs=r=>Object.keys(M).filter(k=>isRun(k)===r);
  const rank=n=>{const i=['verse','chorus'].indexOf(fam(n));return i<0?2:i};
  // an order for a song that came without one
  const order=(k,A)=>{if(!isRun(k))return A.filter(n=>fam(n)!=='fill').sort((a,b)=>rank(a)-rank(b));const u={},o=[];for(const f of ['intro','verse','pre','chorus','break','verse','pre','chorus',A.some(n=>fam(n)==='breakdown')?'breakdown':'bridge','solo','chorus','last']){const L=A.filter(n=>fam(n)===f);if(L.length)o.push(L[(u[f]=(u[f]??-1)+1)%L.length])}return o};
  // {rate,styles:{ska:{bpm,order:[names],verseA:{len,key,rhythm:{f,n}..}..}}}; the first version had one `len` for all, no bpm and no order
  const man=()=>ml||(ml=(window.MAN_?Promise.resolve(MAN_):fetch(DIR+'manifest.json').then(r=>r.ok?r.json():null)).then(m=>{if(!m||!m.styles)throw 0;const S={};for(const k in m.styles){const s=m.styles[k],A=s.sections||s,o=S[k]={beat:60/(s.bpm||(isRun(k)?172:86)),sec:{}};for(const n in A){const e=A[n]&&{...A[n],...A[n].stems};if(e&&ST.some(t=>e[t]))o.sec[n]={...e,len:(e.len||s.len||m.len)/(m.rate||44100)}}
    o.order=(s.order||[]).filter(n=>o.sec[n]);if(!o.order.length)o.order=order(k,Object.keys(o.sec).sort());if(!o.order.length)delete S[k]}M=S;return m}).catch(()=>{ml=null;return null}));
  // a click in the same mp3 format shows how much silence this browser leaves at the front of a file
  const PROBE='SUQzBAAAAAAAI1RTU0UAAAAPAAADTGF2ZjYwLjE2LjEwMAAAAAAAAAAAAAAA//tAwAAAAAAAAAAAAAAAAAAAAAAASW5mbwAAAA8AAAADAAAB7wCTk5OTk5OTk5OTk5OTk5OTk5OTk5OTk5OTk5OTk5OTk5PKysrKysrKysrKysrKysrKysrKysrKysrKysrKysrKysr///////////////////////////////////////////8AAAAATGF2YzYwLjMxAAAAAAAAAAAAAAAAJAYVAAAAAAAAAe/ZxzTPAAAAAAD/+xDEAABEQANgoIAAAIiFsrxjGAf+CAMQF3hgo4PoU5KnBhc4UGnxAtzVe7sTehbyarS9yb2LmZmZiIdrQADBRYBGigEkCgJYKRgkk5FJyKMJs2Lx82LhuKoGqqqrppppqq////qppv/7EsQHA8SsAPIAhGAIAAA0gAAABJpoqqqqppppoqqqqppp/////6qq6aaYdUxBTUUzLjEwMFVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVf/7EMQeA8AAAaQAAAAgAAA0gAAABFVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVV';
  const probe=async()=>{try{const s=atob(PROBE),u=new Uint8Array(s.length);for(let i=0;i<s.length;i++)u[i]=s.charCodeAt(i);const b=await C.decodeAudioData(u.buffer),d=b.getChannelData(0);let m=0;for(let i=1;i<d.length;i++)if(Math.abs(d[i])>Math.abs(d[m]))m=i;lead=Math.max(0,m/C.sampleRate-100/44100);if(lead<.002)lead=0}catch{lead=0}};
  // horns and lead go straight out, the rest through a filter for big airs
  const nodes=()=>{const g=v=>{const n=C.createGain();n.gain.value=v;return n};N={bus:{},lp:C.createBiquadFilter(),out:g(0)};N.lp.frequency.value=20000;N.lp.Q.value=.5;for(const s of ST){N.bus[s]=g(1);N.bus[s].connect(/horns|lead/.test(s)?N.out:N.lp);lay[s]=1}N.lp.connect(N.out);N.out.connect(SND.mus)};
  // one section, decoded; {st,name,b:{stem:buffer},ok}
  const load=(st,name,all)=>{const F=M[st].sec[name],o={st,name,len:F.len,b:{},ok:0},one=async k=>{const a=await get(F[k].f);if(!a||o.drop)return;try{o.b[k]=await C.decodeAudioData(a.slice(0))}catch{}},K=ST.filter(k=>F[k]);
    o.p=(async()=>{if(all)await Promise.all(K.map(one));else for(const k of K)await one(k);o.ok=Object.keys(o.b).length?1:-1})();return o};
  // start a section's stems at T on the clock, from `off` seconds in
  const play=(o,T,off=0)=>{const v={...o,T,src:[]},at=snap(T+off);for(const k in o.b){const s=C.createBufferSource(),e=C.createGain();s.buffer=o.b[k];if(off){e.gain.setValueAtTime(0,at);e.gain.linearRampToValueAtTime(1,at+.004)}s.connect(e).connect(N.bus[k]);s.start(at,lead+off);s.onended=()=>e.disconnect();v.src.push({s,e})}return v};
  const cut=(v,at,k)=>{for(const {s,e} of v.src)try{if(v.T>at){s.stop();continue}e.gain.cancelScheduledValues(at);e.gain.setTargetAtTime(0,at,k);s.stop(at+k*7)}catch{}};
  const cur=(x=now())=>{for(let i=live.length-1;i>=0;i--)if(live[i].T<=x)return live[i];return live[0]};
  // choruses are always full; the verses hold back a little and come up as the combo grows
  const layers=x=>{const c=cur(x+.14);if(!c)return;const h=spec?1:Math.max(q.heat,Math.min(1,combo/8)),v=want==='run'&&/verse|pre|break/.test(fam(c.name)),
      g={rhythm:v?.9+.1*h:1,skank:v?1+.12*h:1,horns:v?.92+.2*h:1,lead:v?.9+.1*h:1,drive:v?.8+.3*h:1,dub:1};
    const k=seen===c.T?.35:.03;seen=c.T;for(const s of ST)if(Math.abs(g[s]-lay[s])>.015){lay[s]=g[s];to(N.bus[s].gain,g[s],k)}};
  // place in the song after section i: a run that outlasts the song plays the last chorus and the ending again, the menu goes round
  const after=i=>i+1<seq.length?i+1:want!=='run'?0:i&&fam(seq[i])==='last'&&/chorus|last/.test(fam(seq[i-1]))?i-1:i;
  const tick=()=>{if(!live.length||C.state!=='running')return;const x=now(),c=live[live.length-1],end=c.T+c.len,rem=end-x;layers(x);
    while(live.length>1&&x>live[0].T+live[0].len+1.7)live.shift();
    if(rem>7)return;const i=after(pos);if(!nxt)nxt=seq[i]===c.name?{...c,ok:1}:load(song,seq[i]);
    // the song is over and so is the run: let the last chord ring, unless a combo is still going
    if(c.fin){if(combo&&rem<-.2&&nxt.ok>0){pos=i;live.push(play(nxt,snap(x+.05)));nxt=null}return}if(rem<=.9&&want==='run'&&i<=pos&&!combo&&SC.left<6){c.fin=1;return}
    if(rem>.9||nxt.ok<1&&rem>.4)return;const o=nxt.ok>0?nxt:c;if(o!==nxt)nxt.drop=1;pos=i;nxt=null;
    // a tab that slept past the line: join the grid where it is now
    if(x+.03>end){let T=end;while(x>T+o.len-1)T+=o.len;live.push(play(o,T,x+.03-T))}else live.push(play(o,snap(end)))};
  // the files needed next come down one at a time while the first section plays: this song, then the next one of the other kind; not all songs, to spare a phone's data
  const ahead=async g=>{const R=songs(want!=='run'),K=[song,...(R.length?[R[((want==='run'?menus:runs)+1)%R.length]]:[])];for(const s of K)for(const [i,n] of M[s].order.entries())for(const k of ST){while(g===gen&&(s===song?i:want==='run'?99:0)>pos+3&&pos<seq.length-3)await new Promise(r=>setTimeout(r,1000));const F=M[s].sec[n][k];if(F&&!enc[F.f]){if(g!==gen)return;await get(F.f)}}};
  // start the song for the run or the menu; what plays now goes on until the new one is ready and then fades under it
  const begin=async()=>{const g=++gen;if(busy||!on)return;busy=1;const mode=want;try{audio();if(!SND||!await man()||g!==gen)return;if(!C){C=SND.c;await probe();nodes()}
      const L=songs(mode==='run'),K=L.length?L:Object.keys(M),s=K[Math.max(0,mode==='run'?runs:menus)%K.length],O=M[s].order;let i=0;
      // music switched on again in mid run: go on at that place in the song
      if(mode==='run')for(let e=now()-t0-1;i<O.length-1&&(e-=M[s].sec[O[i]].len)>0;)i++;
      // a one-bar count-in leaves no time to decode what follows, so the two are loaded together
      clearInterval(tm);const o=ready&&ready.ok>=0&&ready.st===s&&ready.name===O[i]?ready:load(s,O[i],1);ready=null;const two=o.len<4&&O[i+1]?o.two||load(s,O[i+1],1):null;await o.p;if(two)await two.p;if(g!==gen||o.ok<1)return;const T=snap(now()+.06);for(const v of live)cut(v,T,mode==='run'?.12:.4);
      if(nxt)nxt.drop=1;nxt=two;seen=-1;song=s;seq=O;pos=i;live=[play(o,T)];up=0;to(N.lp.frequency,20000,.01);
      to(N.out.gain,1,.01);layers(T);tm=setInterval(tick,120);ahead(g);
      // the next run's first section waits decoded, so Play answers at once
      if(mode==='menu'){const R=songs(true);if(R.length){const r=R[(runs+1)%R.length];const Q=M[r].order;ready=load(r,Q[0]);if(ready.len<4&&Q[1])ready.two=load(r,Q[1])}}}catch{}finally{busy=0;if(want&&on&&g!==gen)begin()}};
  const halt=k=>{gen++;clearInterval(tm);if(C&&live.length){to(N.out.gain,0,k);for(const v of live)for(const {s} of v.src)try{s.stop(now()+k*6)}catch{}}live=[];nxt=null};
  // only a really big air: the top of guitars and drums softens, bass, kick and tune stay
  const fly=u=>{if(u===up)return;up=u;to(N.lp.frequency,u?3200:20000,u?.2:.01)};
  const set=o=>{for(const k in q)if(o[k]!==undefined)q[k]=o[k];if(live.length)fly(want==='run'&&q.air>1.2)};
  const calm=()=>{combo=spec=0;q.heat=q.air=0};
  const step=()=>{if(!live.length)return .0872;const b=M[cur().st].beat;return b>.5?b/8:b/4};
  const api={get on(){return on},get playing(){return live.length>0},set,
    start(){clearTimeout(wait);want='run';runs++;calm();audio();t0=SND?SND.c.currentTime:0;begin()},menu(){if(want==='menu')return;want='menu';menus++;calm();begin()},stop(){want='';halt(.18)},
    toggle(){on=!on;try{localStorage.setItem('dh-music',on?'1':'0')}catch{}if(SND)SND.fx.gain.value=on?.64:0;if(on){if(want)begin()}else halt(.05);return on},
    // length of a sixteenth, the time of the next one, and the key as a pitch ratio from A, so effects fit the band
    get step(){return step()},grid(){const x=SND?SND.c.currentTime:0;if(!live.length||C.state!=='running')return x;const c=cur(),b=step();return c.T+Math.ceil((x+.004-c.T)/b)*b},
    get tune(){if(!live.length)return 1;const c=cur();return 2**((M[c.st].sec[c.name].key||0)/12)},
    get now(){const c=live.length&&cur();return c?{style:c.st,section:c.name,t:now()-c.T,pos,layers:lay,decoded:new Set([...live,nxt,ready].filter(Boolean).map(o=>o.b)).size,len:c.len,lead}:null}};
  api.hear=h=>{h('combo',e=>{combo=e&&e.live?e.mult||0:0});h('bank',()=>combo=0);h('bust',()=>combo=0);h('special',e=>{spec=e&&e.on?1:0});h('end',()=>{const c=live[live.length-1],left=c&&fam(c.name)==='last'?c.T+c.len-now():9;clearTimeout(wait);wait=setTimeout(()=>api.menu(),left<4?Math.max(0,left)*1000+900:0)})};
  // the first section comes down while the menu is up; a tap beside Play already starts the menu's band
  if(on)man().then(m=>{if(!m)return;const r=songs(true)[0];if(r){for(const n of M[r].order.slice(0,2)){const F=M[r].sec[n];for(const k of ST)if(F[k])get(F[k].f)}}})
  addEventListener('click',e=>{if(!want&&!(e.target&&e.target.id==='go')&&!(typeof run!=='undefined'&&run))api.menu()});
  return api})();
if(typeof on==='function')MUS.hear(on);
