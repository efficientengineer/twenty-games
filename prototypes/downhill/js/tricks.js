// ---- events, score, combo, tricks. ride.js moves the rider, this file says what it was worth
const EV={},on=(n,f)=>{(EV[n]??=[]).push(f)},emit=(n,d={})=>{const a=EV[n];if(a)for(const f of a)f(d)};
const RUN=200,HOLD=.45,STALE=[1,.75,.5,.25,.1],CB={live:0,base:0,mult:0,names:[],hold:0,pT:0,gT:0,gD:0},SC={score:0,best:0,left:RUN,special:0,on:0,letters:0,goals:[],top:0,count:0,lines:[]};
const SPIN=[0,100,250,450,750,1100,1500,2000],FLIP=[0,350,900,1800,3000],GRAB=['Indy','Melon','Nose grab','Tail grab','Method'],GSPC=['Skank air','Rude boy','Brass knuckle','Dub drop','Two tone'],RAIL=[['50-50',100],['Boardslide',150],['Nose slide',150],['Tail slide',150],['Blunt',220]];
const sto=(k,v)=>{try{if(v===undefined)return JSON.parse(localStorage.getItem(k));localStorage.setItem(k,JSON.stringify(v))}catch{}return null};
{const q=sto('dh-line');if(Array.isArray(q))LB.set(q.slice(0,1e3).map(v=>v??NaN))}
let ST={},GS=[],GT=sto('dh-goals')||{},comboT=0,sec=0;SC.best=Math.max(0,+sto('dh-score')||0);
// three goals at a time out of a list that gets harder, each worded as the thing to do. What a letter counts is in VAL, its words are in TXT; t: a trick by name
const NEW=!GT.n&&!SC.best,fmt=n=>n.toLocaleString('en'),GOALS=[['t','Spin in the air, then land',/\d{3}|flip/],['m',8],['s',5e3],['o',1],['t','Hold Trick in the air, let go, land',/Indy|Melon|grab|Method/],['c',3e3],['l',1],['s',1e4],['t','Hold Trick on the snow for a second',/press/],['k',3],['o',3],['t','Backflip: stick down in the air',/Backflip|Rodeo/],['g',1],['f',1e3],['t','Spin a 540: one and a half turns',/540/],['s',2e4],['l',3],['m',60],['c',8e3],['g',3],['d',50],['s',4e4],['t','Bar full: hold Trick in the air',/Skank|Rude b|Brass k|Dub|Two t/],['n',8],['h',3],['c',2e4],['s',8e4],['o',8],['g',6],['t','Flip twice in one jump',/Double|Triple/],['c',5e4],['m',120],['s',15e4],['n',15],['g',10],['s',25e4],['c',1e5],['d',80],['s',4e5]],
 TXT={s:n=>'Score '+fmt(n),c:n=>'Link tricks into a'+(/^8|^1[18],/.test(fmt(n))?'n ':' ')+fmt(n)+' combo',m:n=>n<20?'Steer onto a rail':'Slide '+n+' m on rails in one combo',o:n=>n>1?'Slide on '+n+' blue rails':'Slide on a blue rail',d:n=>'Slide '+n+' m of blue rail in a combo',l:n=>n>1?'Fly through S, K and A':'Fly through a letter',g:n=>'Find '+(n>1?n+' gaps':'a gap')+': fly from ramp to rail',k:n=>'Land '+n+' tricks clean: let go early',f:n=>'Ride '+fmt(n)+' m without a fall',h:n=>'Jump over purple ice '+n+' times',n:n=>'Link '+n+' tricks in one combo'},
 VAL={s:()=>SC.score,c:()=>SC.top,m:()=>SC.gd,o:()=>SC.own,d:()=>SC.od,l:()=>SC.letters,g:()=>GT.gaps.length,k:()=>SC.cl,f:()=>SC.far,h:()=>SC.hop,n:()=>SC.tc,t:()=>0};
// goals from 1200 up are a little more than the player's own last three runs: the first place from run 5 on, every place past the end of the list. On keys the words change
const EK='scmnfd',say=q=>TOUCH?q:q.replace('Trick','J').replace('stick down','hold S'),
 goalAt=i=>{const L=GOALS.length;let g=i>=1200?[EK[i%6],GT.e[i]]:GOALS[i];if(!g){const k=i-L,n=(k%2?1e5:4e5)*1.4**((k>>1)+1),r=10**(Math.floor(Math.log10(n))-1);g=[k%2?'c':'s',Math.round(n/r)*r]}const [k,n,re]=g;return{k,n:re?1:n,re,get text(){return say(re?n:TXT[k](n))}}},
 // is one of this kind up in another place than i? Tricks by name are all different
 goalUp=(k,i)=>k!=='t'&&GT.q.some((q,j)=>j!==i&&goalAt(q).k===k),
 goalOwn=j=>{const h=GT.h??={};let i=GT.o=(GT.o|0)+1;while(goalUp(EK[i%6],j))i=++GT.o;const l=h[EK[i%6]]||[0],n=Math.max({s:1e3,c:500,f:200}[EK[i%6]]||8,SC.in?1.3*VAL[EK[i%6]]():0,1.05*l.reduce((x,y)=>x+y,0)/l.length),r=10**Math.max(0,Math.floor(Math.log10(n))-1);(GT.e??={})[1200+i]=Math.ceil(n/r)*r;return 1200+i},
 // the next one that is not beaten yet and not like the other two; the ones put off come back after two others
 goalOld=g=>g.k==='s'&&g.n<=SC.best||g.k==='c'&&g.n<=GT.top||g.k==='g'&&g.n<=GT.gaps.length||SC.in&&!g.re&&VAL[g.k]()>=g.n,
 goalNew=j=>{const b=GT.b=GT.b.filter(q=>!goalOld(goalAt(q))),L=GOALS.length,i=b.length>2||GT.k>=L&&GT.runs%2?b.findIndex(q=>!goalUp(goalAt(q).k,j)):-1;if(i>=0)return b.splice(i,1)[0];while(GT.k<L){const q=GT.k++,g=goalAt(q);if(goalOld(g))continue;if(!goalUp(g.k,j))return q;b.push(q)}return goalOwn(j)},
 goalList=()=>{SC.goals=GT.q.map(goalAt)},
 goal=i=>{const g=SC.goals[i];if(!g||g.done)return;g.done=true;g.at=t+3;GT.n++;SC.lines.push(g.text);sto('dh-goals',GT);emit('goal',{i,text:g.text})},
 // a goal that is done in the middle of a run makes room for the next one at once
 goalNext=()=>{SC.goals.forEach((g,i)=>{if(g.done&&t>g.at&&SC.left>20){GT.q[i]=!i&&GT.runs>4?goalOwn(i):goalNew(i);GT.a[i]=0;const n=SC.goals[i]=goalAt(GT.q[i]);sto('dh-goals',GT);emit('goalnew',{text:n.text})}})},
 goalLook=()=>{for(let i=0;i<3;i++){const g=SC.goals[i];if(!g.done&&!g.re&&VAL[g.k]()>=g.n)goal(i)}};
// no save yet, or one that makes no sense: the goals start afresh, what was won stays
{let ok;try{ok=GT.q.length===3&&GT.a.length===3&&[...GT.q,...GT.b].every(q=>goalAt(q).n>0)&&[GT.n,GT.k,GT.top,GT.r,...GT.a].every(q=>q>=0)&&[GT.gaps,...Object.values(GT.h||{})].every(Array.isArray)}catch{}
if(!ok){const o={q:[],a:[0,0,0],k:0,b:[],gaps:[]};for(const k of ['n','top','look','r','runs','x','u','b1'])o[k]=GT[k]>0?+GT[k]:0;GT=o;for(let i=0;i<3;i++)GT.q.push(goalNew(i))}GT.q.forEach((q,i)=>{if(goalUp(goalAt(q).k,i))GT.q[i]=goalNew(i)})}
const comboOut=()=>{comboT=.1;emit('combo',{base:Math.round(CB.base),mult:CB.mult,names:CB.names,live:CB.live,pts:Math.round(CB.base)*CB.mult})};
const comboClear=()=>{CB.live=CB.base=CB.mult=CB.hold=CB.pT=CB.gT=CB.gD=CB.oD=0;CB.names=[]};
const fuel=x=>{SC.special=clamp(SC.special+x*(SC.on?.35:1),0,1);if(SC.special>=1&&!SC.on){SC.on=1;const v=P.v,l=Math.hypot(...v)||1;for(let i=0;i<3;i++)v[i]*=1+6/l;emit('special',{on:1})}};
// repeats of a trick in one run are worth less; the multiplier always grows. Gives back the factor, for points that go on growing
function addTrick(name,pts,mult=1,sp=0){if(P.fall)return 0;const k=ST[name]|0,f=STALE[Math.min(k,4)];ST[name]=k+1;pts=Math.round(pts*f);if(!CB.live)CB.d0=P.d;CB.live=1;CB.base+=pts;CB.mult+=CB.mult&&CB.names.filter(q=>q===name).length>2?0:mult;CB.names.push(name);CB.hold=Math.max(CB.hold,HOLD);SC.count++;fuel(.035+pts/7000);emit('trick',{name,pts,mult:CB.mult,special:sp});comboOut();return f}
const grow=x=>{CB.base+=x;fuel(x/9000)};
function bankCombo(){if(!CB.live)return;const base=Math.round(CB.base),pts=base*CB.mult,d={pts,base,mult:CB.mult,names:CB.names};SC.score+=pts;if(pts>SC.top){SC.top=pts;lineKeep(CB.d0,P.d)}SC.tc=Math.max(SC.tc,d.names.length);d.first=!GT.b1;GT.b1=1;comboClear();emit('bank',d);SC.goals.forEach((g,i)=>g.re&&d.names.some(q=>g.re.test(q))&&goal(i));goalLook()}
function bustCombo(){SC.special=0;if(SC.on){SC.on=0;emit('special',{on:0})}if(!CB.live)return;const pts=Math.round(CB.base)*CB.mult;SC.drop=Math.max(SC.drop,pts);comboClear();emit('bust',{pts})}
function trickReset(){comboClear();ST={};GS=GAPS.map(()=>0);Object.assign(SC,{score:0,left:RUN,special:0,on:0,letters:0,top:0,count:0,lines:[],gd:0,own:0,od:0,cl:0,far:0,f0:0,hop:0,tc:0,drop:0,in:1});sec=0;for(const l of LETTERS)l.got=0;goalList();
  Object.assign(P,{grab:-1,grabT:0,grabF:0,grind:null,press:0,pT:0,pF:0,bal:0,balV:0,spc:'',sv:0,fv:0,tp:0,tb:0,rail0:null,railT:0,airB:0})}
// ---- balance: a pole that wants to tip over, faster with a bigger k
const tip=(dt,x,k)=>{const p=P,w=.5*Math.sin(t*1.9+p.ph)+.4*Math.sin(t*3.7+p.ph*2);k*=1-.5*Math.max(0,1-GT.r/16);p.balV+=(p.bal*k+x*(3.4+k*.7)+w*(.5+k*.12))*dt;p.balV*=1-1.6*dt;p.bal+=p.balV*dt;return Math.abs(p.bal)>=1};
const nudge=v=>{GT.r=(GT.r|0)+1;P.ph=Math.random()*6;P.bal=clamp(v,-.3,.3)+(Math.random()<.5?-1:1)*(.06+Math.random()*.08);P.balV=0};
const sw=()=>P.sw?'Switch ':'';
const pressOn=y=>{P.press=y>.4?-1:1;P.pT=0;P.pF=0;nudge(P.lean*.15);CB.hold-=.1;CB.pT+=.6;emit('press',{on:1})};
const pressOff=()=>{if(!P.press)return;if(P.pF){if(!P.kept)CB.hold=HOLD;P.kept=1}P.press=0;P.bal=0;emit('press',{on:0})};
// what the air was worth so far: called on landing and when a rail catches the rider
function airTricks(){const p=P,S=Math.floor((Math.abs(p.spin)+.6)/Math.PI),F=Math.floor((Math.abs(p.flip)+.75)/TAU),on=SC.on,a=p.air,z=p.fl?.5:1;
  if(p.grab>=0||p.spc)grabOff();
  if(F)addTrick((F>1?(F>2?'Triple ':'Double '):'')+(on?(p.flip>0?'Misty flip':'Rodeo flip'):p.flip>0?'Front flip':'Backflip'),FLIP[Math.min(F,4)]*(on?2:1)*z,F,on);
  if(S)addTrick(sw()+(p.spin>0?'Frontside ':'Backside ')+S*180,SPIN[Math.min(S,7)]*(on&&S>2?1.5:1)*z,1,on&&S>2?1:0);
  if(a>1.7&&(S||F||CB.live))addTrick('Big air',Math.round(a*100));if(!GT.b1&&!CB.live&&a>.4&&p.d>90)addTrick('First air',500);p.spin%=Math.PI;if(S%2){p.sw^=1}}
// 0 crash, 1 sketchy, 2 fine, 3 clean
function trickLand(vn){const p=P,S=p.spin/Math.PI,F=p.flip/TAU,a=Math.abs(S-Math.round(S))*Math.PI,b=Math.abs(F-Math.round(F))*TAU,g=p.grab>=0?p.grabT:0;
  if((a>1.12||b>1)&&p.air>.7||b>1.6||g>.4)return 0;const s0=p.sw,b0=p.airB,n0=CB.count;airTricks();
  if(a>.6||b>.55||g>.12){if(CB.live){CB.base*=.5;comboOut()}return 1}
  if(vn<clamp(6+5*p.air,10,16)&&a<.25&&b<.3){if(CB.base>b0+90){SC.cl++;grow((CB.base-b0)*.25);if(p.sw&&!s0)addTrick('Switch landing',60);return 3}
    // a plain jump, with no combo on: a few points for its time in the air
    if(!CB.live&&p.air>(p.fl?.7:.5))addTrick('Air '+p.air.toFixed(1)+' s',p.air*(p.fl?15:30))}return 2}
const grabOff=()=>{P.grab=-1;P.grabT=0;P.grabF=0;P.spc=''};
function grindOn(q,x,y){const p=P,rel=Math.abs(md(p.a+p.spin-Math.atan2(q.dx,q.ds)+Math.PI/2,Math.PI)-Math.PI/2),first=!CB.live;
  if(p.air>.12){if(Math.abs(p.flip/TAU-Math.round(p.flip/TAU))*TAU>1.3){hurt('Hit the rail');return}airTricks()}pressOff();
  const st=y<-.4?(rel>.4||Math.abs(x)>.5?4:3):y>.4?2:rel>.4||Math.abs(x)>.6?1:0,g=p.grind={r:q.r,u:(q.i+q.f)/(q.r.pts.length-1)*q.r.len,dir:1,style:st,t:0,f:0,n:0};
  if(p.rail0&&p.rail0!==q.r)addTrick('Transfer',200);p.spin=p.flip=p.sv=p.fv=0;nudge((p.v[0]*q.ds-p.v[2]*q.dx)*.03);p.balV=0;g.f=addTrick(sw()+RAIL[st][0],RAIL[st][1]);if(q.r.kind==='ice'){SC.own=(SC.own|0)+1;addTrick('Own line',250)}emit('grind',{on:1,rail:q.r});return g}
const grindOff=()=>{const g=P.grind;if(!g)return;P.rail0=g.r;P.railT=.5;P.grind=null;P.bal=0;emit('grind',{on:0,rail:g.r})};
function trickStep(dt,inp){const p=P,{x,y,t:tk}=inp,hit=tk&&!p.tp;p.tp=tk;p.tb=hit?.35:p.tb-dt;p.railT-=dt;
  if(SC.left>0){SC.left-=dt;const c=Math.ceil(SC.left);if(c!==sec){sec=c;if(c<=10&&c>=0)emit('clock',{left:c});if(c===30)emit('dawn')}}
  if(SC.on){SC.special-=dt/15;if(SC.special<=0){SC.special=0;SC.on=0;emit('special',{on:0})}}else if(!CB.live)SC.special=Math.max(0,SC.special-dt*.012);
  if(p.fall){SC.f0=p.d;return}SC.far=Math.max(SC.far,p.d-SC.f0);if((SC.tk=(SC.tk|0)+1)%12===0){goalLook();if(!CB.live)goalNext()}
  if(p.grind){const g=p.grind;g.t+=dt;CB.gT+=dt;grow(dt*(130+60*g.t)*g.f);const m=(g.v||0)*dt;CB.gD+=m;SC.gd=Math.max(SC.gd,CB.gD);if(g.r.kind==='ice'){CB.oD+=m;SC.od=Math.max(SC.od,CB.oD)}
    // a tap on the rail changes the slide; every change shakes the balance
    if(hit&&g.t>.25&&g.n<4){let s=y<-.4?(Math.abs(x)>.5?4:3):y>.4?2:Math.abs(x)>.5?1:0;if(s===g.style)s=s?0:1;g.style=s;g.n++;p.balV+=(p.bal>0?1:-1)*(.7+.3*g.n);g.f=addTrick(sw()+RAIL[s][0],RAIL[s][1])}
    if(tip(dt,x*Math.min(1,.3+g.t*1.4),(g.t<.3?.6:1.6)+1.3*g.t+.12*CB.gT)){hurt('Slipped off');return}}
  else if(p.air>.06){
    if(p.grab>=0){if(!tk)grabOff();else{p.grabT+=dt;if(!p.grabF&&p.grabT<.14)p.grab=pick(x,y);
      if(!p.grabF&&p.grabT>.16){const s=SC.on;p.spc=s?GSPC[p.grab]:'';p.grabF=addTrick(s?p.spc:GRAB[p.grab],s?600:120,1,s)}else if(p.grabF)grow(dt*(p.grabT<1?300:100)*p.grabF*(SC.on?2:1))}}
    // pressed just above the snow it is meant for the landing, not for a grab
    else if(hit&&p.air>.1&&p.ttg>.3||tk&&p.held&&p.ttg>.7){p.grab=pick(x,y);p.grabT=0;p.tb=p.held=0}}
  else if(p.gap<.3&&!p.air){p.rail0=null;
    if(p.press){p.pT+=dt;CB.pT+=dt;if(!p.pF){if(p.pT>.22)p.pF=addTrick(sw()+(p.press>0?'Tail press':'Nose press'),50,p.kept?0:1)||.1}else grow(dt*(60+35*p.pT)*p.pF);
      if(!tk)pressOff();else if(tip(dt,x,2.2+1.2*p.pT+.3*CB.pT)){hurt('Tipped over');return}}
    else if(tk&&(hit||p.tb>0||p.held)){pressOn(y);p.held=0}
    if(!p.press&&CB.live&&(CB.hold-=dt)<=0)bankCombo()}
  if(!tk)p.held=0;if(CB.live&&(comboT-=dt)<=0)comboOut();
  // named gaps: from one circle to the other without touching snow between
  const snow=!p.grind&&p.gap<.1;for(let i=0;i<GAPS.length;i++){const g=GAPS[i];if((p.x-g.x0)**2+wr(p.s-g.s0)**2<g.r0*g.r0)GS[i]=1;else if(GS[i]){if((p.x-g.x1)**2+wr(p.s-g.s1)**2<g.r1*g.r1){GS[i]=0;addTrick(g.name,g.pts);emit('gap',g);if(!GT.gaps.includes(g.name))GT.gaps.push(g.name)}else if(snow)GS[i]=0}}
  for(const l of LETTERS)if(!l.got&&Math.abs(l.x-p.x)<3.6&&Math.abs(wr(l.s-p.s))<3.6&&Math.abs(bil(B,l.x,l.s)+l.h-p.y-SL*p.s)<3.4){l.got=1;const n=++SC.letters;emit('letter',{c:l.c,got:n});fuel(.25)}}
const pick=(x,y)=>Math.abs(x)<.35&&Math.abs(y)<.35?4:Math.abs(x)>Math.abs(y)?(x>0?0:1):y>0?2:3;
// ice passed on the snow with little room, or jumped over
function icePast(h,dx){const p=P,w=[2.9,6.6,5,4.4][h.k],d=Math.abs(dx);if(p.fall||p.grind||h.g<.6)return;if(d<w+3)GT.i=Math.min(12,(GT.i|0)+1);emit('past',{h});if(p.gap<.35){if(d>w-1&&d<w+1.7)addTrick('Near miss',100)}else if(d<w&&p.air>.15){SC.hop++;addTrick('Ice hop',150)}}
on('fall',d=>{if(d.why==='Ice')GT.i=Math.max(0,(GT.i|0)-4)});
let END=null;
// the dropped combo of the end screen goes to the bank after all: for a video
const bankDrop=()=>{SC.score+=SC.drop;SC.top=Math.max(SC.top,SC.drop);SC.drop=0;return endSum(END.old)};
// a run broken off before half time (Start over) says nothing about the player: averages and the age of the goals stay
function endSum(old=SC.best){SC.in=0;const more=END&&END.old===old&&!run,brk=more||SC.left>RUN/2,nb=SC.score>old;if(SC.score>SC.best){SC.best=SC.score;sto('dh-score',SC.score)}GT.top=Math.max(GT.top,SC.top);if(!brk){GT.runs=(GT.runs|0)+1;const h=GT.h??={};for(const k of EK)h[k]=[...(h[k]||[]),VAL[k]()].slice(-3)}goalLook();
  const swap=(i,j)=>{GT.q[i]=!i&&GT.runs>4?goalOwn(j):goalNew(j);GT.a[i]=0};SC.goals.forEach((g,i)=>{const q=GT.q[i];if(g.done){if(!g.out){g.out=1;swap(i,i)}}else if(!brk&&++GT.a[i]>(q>=1200?0:2)){swap(i);if(q<1200)GT.b.push(q)}});GT.q.forEach((q,i)=>{if(q<1200&&goalOld(goalAt(q)))swap(i,i)});for(const k in GT.e)if(!GT.q.includes(+k))delete GT.e[k];const next=GT.q.map((q,i)=>{const g=goalAt(q);const v=g.re?0:VAL[g.k]()/g.n;g.p=v<1?v:0;g.fresh=!GT.a[i];g.i=q;return g});
  if(!more)lineSave();sto('dh-goals',GT);return END={score:SC.score,best:SC.best,old,nb,next,drop:SC.drop,top:SC.top,count:SC.count,letters:SC.letters,goals:SC.goals,done:SC.lines,lap:P.lap+1,km:P.d/1000}}
function endRun(){END=null;const d=endSum();run=0;emit('end',d)}
