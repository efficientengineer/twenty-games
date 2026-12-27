// ---- events, score, combo, tricks. ride.js moves the rider, this file says what it was worth
const EV={},on=(n,f)=>{(EV[n]??=[]).push(f)},emit=(n,d={})=>{const a=EV[n];if(a)for(const f of a)f(d)};
const RUN=120,HOLD=.45,STALE=[1,.75,.5,.25,.1],CB={live:0,base:0,mult:0,names:[],hold:0,pT:0,gT:0,gD:0},SC={score:0,best:0,left:RUN,special:0,on:0,letters:0,goals:[],top:0,count:0,lines:[]};
const SPIN=[0,100,250,450,750,1100,1500,2000],FLIP=[0,350,900,1800,3000],GRAB=['Indy','Melon','Nose grab','Tail grab','Method'],GSPC=['Skank air','Rude boy','Brass knuckle','Dub drop','Two tone'],RAIL=[['50-50',100],['Boardslide',150],['Nose slide',150],['Tail slide',150],['Blunt',220]];
const sto=(k,v)=>{try{if(v===undefined)return JSON.parse(localStorage.getItem(k));localStorage.setItem(k,JSON.stringify(v))}catch{}return null};
let ST={},GS=[],GT=sto('dh-goals')||{tier:0,done:[]},comboT=0,sec=0;SC.best=sto('dh-score')||0;
// six goals; with all six done the list starts again, harder
const goalList=()=>{const k=GT.tier,m=2**k,g=GAPS.length?GAPS[k%GAPS.length].name:'';SC.goals=[['Score '+(30000*m).toLocaleString('en'),30000*m],['Sick score: '+(120000*m).toLocaleString('en'),120000*m],['Collect S, K and A',3],['Gap: '+g,g],['Grind '+(100+50*k)+' m in one combo',100+50*k],['Land a combo of '+(15000*m).toLocaleString('en'),15000*m]].map(([text,n],i)=>({text,n,done:!!GT.done[i]}))};
const goal=i=>{const g=SC.goals[i];if(!g||g.done)return;g.done=true;GT.done[i]=1;SC.lines.push(g.text);sto('dh-goals',GT);emit('goal',{i,text:g.text})};
const comboOut=()=>{comboT=.1;emit('combo',{base:Math.round(CB.base),mult:CB.mult,names:CB.names,live:CB.live,pts:Math.round(CB.base)*CB.mult})};
const comboClear=()=>{CB.live=CB.base=CB.mult=CB.hold=CB.pT=CB.gT=CB.gD=0;CB.names=[]};
const fuel=x=>{SC.special=clamp(SC.special+x*(SC.on?.35:1),0,1);if(SC.special>=1&&!SC.on){SC.on=1;const v=P.v,l=Math.hypot(...v)||1;for(let i=0;i<3;i++)v[i]*=1+6/l;emit('special',{on:1})}};
// repeats of a trick in one run are worth less; the multiplier always grows. Gives back the factor, for points that go on growing
function addTrick(name,pts,mult=1,sp=0){if(P.fall)return 0;const k=ST[name]|0,f=STALE[Math.min(k,4)];ST[name]=k+1;pts=Math.round(pts*f);CB.live=1;CB.base+=pts;CB.mult+=CB.mult&&CB.names.filter(q=>q===name).length>2?0:mult;CB.names.push(name);CB.hold=Math.max(CB.hold,HOLD);SC.count++;fuel(.035+pts/7000);emit('trick',{name,pts,mult:CB.mult,special:sp});comboOut();return f}
const grow=x=>{CB.base+=x;fuel(x/9000)};
function bankCombo(){if(!CB.live)return;const base=Math.round(CB.base),pts=base*CB.mult,d={pts,base,mult:CB.mult,names:CB.names};SC.score+=pts;SC.top=Math.max(SC.top,pts);comboClear();emit('bank',d);if(SC.score>=SC.goals[0].n)goal(0);if(SC.score>=SC.goals[1].n)goal(1);if(pts>=SC.goals[5].n)goal(5)}
function bustCombo(){SC.special=0;if(SC.on){SC.on=0;emit('special',{on:0})}if(!CB.live)return;const pts=Math.round(CB.base)*CB.mult;comboClear();emit('bust',{pts})}
function trickReset(){if(GT.done.filter(q=>q).length>5)GT={tier:GT.tier+1,done:[]};comboClear();ST={};GS=GAPS.map(()=>0);Object.assign(SC,{score:0,left:RUN,special:0,on:0,letters:0,top:0,count:0,lines:[]});sec=0;for(const l of LETTERS)l.got=0;goalList();
  Object.assign(P,{grab:-1,grabT:0,grabF:0,grind:null,press:0,pT:0,pF:0,bal:0,balV:0,spc:'',sv:0,fv:0,tp:0,tb:0,rail0:null,railT:0,airB:0})}
// ---- balance: a pole that wants to tip over, faster with a bigger k
const tip=(dt,x,k)=>{const p=P,w=.5*Math.sin(t*1.9+p.ph)+.4*Math.sin(t*3.7+p.ph*2);p.balV+=(p.bal*k+x*(3.4+k*.7)+w*(.5+k*.12))*dt;p.balV*=1-1.6*dt;p.bal+=p.balV*dt;return Math.abs(p.bal)>=1};
const nudge=v=>{P.ph=Math.random()*6;P.bal=clamp(v,-.3,.3)+(Math.random()<.5?-1:1)*(.06+Math.random()*.08);P.balV=0};
const sw=()=>P.sw?'Switch ':'';
const pressOn=y=>{P.press=y>.4?-1:1;P.pT=0;P.pF=0;nudge(P.lean*.15);CB.hold-=.1;CB.pT+=.6;emit('press',{on:1})};
const pressOff=()=>{if(!P.press)return;if(P.pF){if(!P.kept)CB.hold=HOLD;P.kept=1}P.press=0;P.bal=0;emit('press',{on:0})};
// what the air was worth so far: called on landing and when a rail catches the rider
function airTricks(){const p=P,S=Math.floor((Math.abs(p.spin)+.6)/Math.PI),F=Math.floor((Math.abs(p.flip)+.75)/TAU),on=SC.on,a=p.air;
  if(p.grab>=0||p.spc)grabOff();
  if(F)addTrick((F>1?(F>2?'Triple ':'Double '):'')+(on?(p.flip>0?'Misty flip':'Rodeo flip'):p.flip>0?'Front flip':'Backflip'),FLIP[Math.min(F,4)]*(on?2:1),F,on);
  if(S)addTrick(sw()+(p.spin>0?'Frontside ':'Backside ')+S*180,SPIN[Math.min(S,7)]*(on&&S>2?1.5:1),1,on&&S>2?1:0);
  if(a>1.7&&(S||F||CB.live))addTrick('Big air',Math.round(a*100));p.spin%=Math.PI;if(S%2){p.sw^=1}}
// 0 crash, 1 sketchy, 2 fine, 3 clean
function trickLand(vn){const p=P,S=p.spin/Math.PI,F=p.flip/TAU,a=Math.abs(S-Math.round(S))*Math.PI,b=Math.abs(F-Math.round(F))*TAU,g=p.grab>=0?p.grabT:0;
  if((a>1.12||b>1)&&p.air>.7||b>1.6||g>.4)return 0;const s0=p.sw,b0=p.airB,n0=CB.count;airTricks();
  if(a>.6||b>.55||g>.12){if(CB.live){CB.base*=.5;comboOut()}return 1}
  if(vn<clamp(6+5*p.air,10,16)&&a<.25&&b<.3&&CB.base>b0+90){grow((CB.base-b0)*.25);if(p.sw&&!s0)addTrick('Switch landing',60);return 3}return 2}
const grabOff=()=>{P.grab=-1;P.grabT=0;P.grabF=0;P.spc=''};
function grindOn(q,x,y){const p=P,rel=Math.abs(md(p.a+p.spin-Math.atan2(q.dx,q.ds)+Math.PI/2,Math.PI)-Math.PI/2),first=!CB.live;
  if(p.air>.12){if(Math.abs(p.flip/TAU-Math.round(p.flip/TAU))*TAU>1.3){hurt('Hit the rail');return}airTricks()}pressOff();
  const st=y<-.4?(rel>.4||Math.abs(x)>.5?4:3):y>.4?2:rel>.4||Math.abs(x)>.6?1:0,g=p.grind={r:q.r,u:(q.i+q.f)/(q.r.pts.length-1)*q.r.len,dir:1,style:st,t:0,f:0,n:0};
  if(p.rail0&&p.rail0!==q.r)addTrick('Transfer',200);p.spin=p.flip=p.sv=p.fv=0;nudge((p.v[0]*q.ds-p.v[2]*q.dx)*.03);p.balV=0;g.f=addTrick(sw()+RAIL[st][0],RAIL[st][1]);emit('grind',{on:1,rail:q.r});return g}
const grindOff=()=>{const g=P.grind;if(!g)return;P.rail0=g.r;P.railT=.5;P.grind=null;P.bal=0;emit('grind',{on:0,rail:g.r})};
function trickStep(dt,inp){const p=P,{x,y,t:tk}=inp,hit=tk&&!p.tp;p.tp=tk;p.tb=hit?.35:p.tb-dt;p.railT-=dt;
  if(SC.left>0){SC.left-=dt;const c=Math.ceil(SC.left);if(c!==sec){sec=c;if(c<=10&&c>=0)emit('clock',{left:c})}}
  if(SC.on){SC.special-=dt/15;if(SC.special<=0){SC.special=0;SC.on=0;emit('special',{on:0})}}else if(!CB.live)SC.special=Math.max(0,SC.special-dt*.012);
  if(p.fall)return;
  if(p.grind){const g=p.grind;g.t+=dt;CB.gT+=dt;grow(dt*(130+60*g.t)*g.f);CB.gD+=(g.v||0)*dt;if(CB.gD>=SC.goals[4].n)goal(4);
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
  const snow=!p.grind&&p.gap<.1;for(let i=0;i<GAPS.length;i++){const g=GAPS[i];if((p.x-g.x0)**2+wr(p.s-g.s0)**2<g.r0*g.r0)GS[i]=1;else if(GS[i]){if((p.x-g.x1)**2+wr(p.s-g.s1)**2<g.r1*g.r1){GS[i]=0;addTrick(g.name,g.pts);emit('gap',g);if(g.name===SC.goals[3].n)goal(3)}else if(snow)GS[i]=0}}
  for(const l of LETTERS)if(!l.got&&Math.abs(l.x-p.x)<2.6&&Math.abs(wr(l.s-p.s))<2.6&&Math.abs(bil(B,l.x,l.s)+l.h-p.y-SL*p.s)<2.6){l.got=1;const n=++SC.letters;emit('letter',{c:l.c,got:n});fuel(.25);if(n===3)goal(2)}}
const pick=(x,y)=>Math.abs(x)<.35&&Math.abs(y)<.35?4:Math.abs(x)>Math.abs(y)?(x>0?0:1):y>0?2:3;
// ice passed on the snow with little room, or jumped over
function icePast(h,dx){const p=P,w=[2.9,6.6,5,4.4][h.k],d=Math.abs(dx);if(p.fall||p.grind||h.g<.6)return;if(p.gap<.35){if(d>w-1&&d<w+1.7)addTrick('Near miss',100)}else if(d<w&&p.air>.15)addTrick('Ice hop',150)}
function endRun(){const nb=SC.score>SC.best;if(nb){SC.best=SC.score;sto('dh-score',SC.score)}run=0;emit('end',{score:SC.score,best:SC.best,nb,top:SC.top,count:SC.count,letters:SC.letters,goals:SC.goals,done:SC.lines,lap:P.lap+1,km:P.d/1000})}
