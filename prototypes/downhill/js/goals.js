// ---- the goals and what is kept between runs. Only looked at now and then, and when something happened
let GT=sto('dh-goals')||{};SC.best=Math.max(0,+sto('dh-score')||0);
// three goals at a time out of a list that gets harder, each worded as the thing to do. What a letter counts is in VAL, its words are in TXT; t: a trick by name
const GRB=()=>['Indy','Melon','Nose grab','Tail grab','Method','Kickflip','Heelflip','Impossible','Shove-it','360 flip','Mute','Stalefish','Can-can','Nac-nac','Superman','Cliffhanger','Heel clicker','Safety','Japan','Stale','Liu kang'],PRS=()=>['Tail press','Nose press','Manual','Nose manual','Tail stall','Hang ten','Wheelie','Stoppie','Heel roll','Toe roll','Shoot the duck','Spread eagle'];
const NEW=!GT.n&&!SC.best,fmt=n=>n.toLocaleString('en'),GOALS=[['t','Spin in the air, then land',/\d{3}|flip/],['m',8],['s',5e3],['t','Hold Trick in the air, let go, land',{test:n=>GRB().includes(n)}],['h',2],['l',1],['s',1e4],['t','Hold Trick on the ground for a second',{test:n=>PRS().includes(n)}],['k',3],['t','Backflip: stick down in the air',/Backflip|Rodeo/],['g',1],['f',1e3],['t','Spin a 540: one and a half turns',/540/],['s',2e4],['l',3],['m',60],['c',8e3],['w',1],['s',4e4],['t','Bar full: hold Trick in the air',/Skank|Rude b|Brass k|Dub|Two t/],['n',8],['h',10],['c',2e4],['s',8e4],['w',4],['t','Flip twice in one jump',/Double|Triple/],['c',5e4],['m',120],['s',15e4],['n',15],['g',8],['s',25e4],['c',1e5],['s',4e5]],
 TXT={s:n=>'Score '+fmt(n),c:n=>'Link tricks into a'+(/^8|^1[18],/.test(fmt(n))?'n ':' ')+fmt(n)+' combo',m:n=>n<20?'Steer onto a rail':'Slide '+n+' m on rails in one combo',l:n=>n>1?'Fly through S, K and A':'Fly through a letter',g:n=>'Find '+(n>1?n+' gaps':'a gap')+': fly from ramp to rail',k:n=>'Land '+n+' tricks clean: let go early',f:n=>'Ride '+fmt(n)+' m without a fall',h:n=>'Go through '+n+' hoops',w:n=>n>1?'Jump '+n+' chasms':'Jump the chasm',n:n=>'Link '+n+' tricks in one combo'},
 VAL={s:()=>SC.score,c:()=>SC.top,m:()=>SC.gd,l:()=>SC.letters,g:()=>GT.gaps.length,k:()=>SC.cl,f:()=>SC.far,h:()=>SC.hoops,w:()=>SC.thread,n:()=>SC.tc,t:()=>0};
// goals from 1200 up are a little more than the player's own last three runs: the first place from run 5 on, every place past the end of the list. On keys the words change
const EK='scmnf',say=q=>TOUCH?q:q.replace('Trick','J').replace('stick down','hold S'),
 goalAt=i=>{const L=GOALS.length;let g=i>=1200?[EK[i%5],GT.e[i]]:GOALS[i];if(!g){const k=i-L,n=(k%2?1e5:4e5)*1.4**((k>>1)+1),r=10**(Math.floor(Math.log10(n))-1);g=[k%2?'c':'s',Math.round(n/r)*r]}const [k,n,re]=g;return{k,n:re?1:n,re,get text(){return say(re?n:TXT[k](n))}}},
 // is one of this kind up in another place than i? Tricks by name are all different
 goalUp=(k,i)=>k!=='t'&&GT.q.some((q,j)=>j!==i&&goalAt(q).k===k),
 goalOwn=j=>{const h=GT.h??={};let i=GT.o=(GT.o|0)+1;while(goalUp(EK[i%5],j))i=++GT.o;const l=h[EK[i%5]]||[0],n=Math.max({s:1e3,c:500,f:200}[EK[i%5]]||8,SC.in?1.3*VAL[EK[i%5]]():0,1.05*l.reduce((x,y)=>x+y,0)/l.length),r=10**Math.max(0,Math.floor(Math.log10(n))-1);(GT.e??={})[1200+i]=Math.ceil(n/r)*r;return 1200+i},
 // the next one that is not beaten yet and not like the other two; the ones put off come back after two others
 goalOld=g=>g.k==='s'&&g.n<=SC.best||g.k==='c'&&g.n<=GT.top||g.k==='g'&&g.n<=GT.gaps.length||SC.in&&!g.re&&VAL[g.k]()>=g.n,
 goalNew=j=>{const b=GT.b=GT.b.filter(q=>!goalOld(goalAt(q))),L=GOALS.length,i=b.length>2||GT.k>=L&&GT.runs%2?b.findIndex(q=>!goalUp(goalAt(q).k,j)):-1;if(i>=0)return b.splice(i,1)[0];while(GT.k<L){const q=GT.k++,g=goalAt(q);if(goalOld(g))continue;if(!goalUp(g.k,j))return q;b.push(q)}return goalOwn(j)},
 goalList=()=>{SC.goals=GT.q.map(goalAt)},
 goal=i=>{const g=SC.goals[i];if(!g||g.done)return;g.done=true;g.at=SC.t+3;GT.n++;SC.lines.push(g.text);sto('dh-goals',GT);emit('goal',{i,text:g.text})},
 // a goal that is done in the middle of a run makes room for the next one at once
 goalNext=()=>{SC.goals.forEach((g,i)=>{if(g.done&&SC.t>g.at&&SC.left>20){GT.q[i]=!i&&GT.runs>4?goalOwn(i):goalNew(i);GT.a[i]=0;const n=SC.goals[i]=goalAt(GT.q[i]);sto('dh-goals',GT);emit('goalnew',{text:n.text})}})},
 goalLook=()=>{for(let i=0;i<3;i++){const g=SC.goals[i];if(!g.done&&!g.re&&VAL[g.k]()>=g.n)goal(i)}};
// no save yet, or one that makes no sense: the goals start afresh, what was won stays
{let ok;try{ok=GT.v===2&&GT.q.length===3&&GT.a.length===3&&[...GT.q,...GT.b].every(q=>goalAt(q).n>0)&&[GT.n,GT.k,GT.top,GT.r,...GT.a].every(q=>q>=0)&&[GT.gaps,...Object.values(GT.h||{})].every(Array.isArray)}catch{}
if(!ok){const o={v:2,q:[],a:[0,0,0],k:0,b:[],gaps:[]};for(const k of ['n','top','look','r','runs','x','u','b1'])o[k]=GT[k]>0?+GT[k]:0;GT=o;for(let i=0;i<3;i++)GT.q.push(goalNew(i))}GT.q.forEach((q,i)=>{if(goalUp(goalAt(q).k,i))GT.q[i]=goalNew(i)})}
on('bank',d=>{if(d.first)GT.b1=1;if(RC>=0)return;const n=NAMES(1);SC.goals.forEach((g,i)=>g.re&&n.some(q=>g.re.test(q))&&goal(i));goalLook()});on('gap',d=>{if(!GT.gaps.includes(d.name))GT.gaps.push(d.name)});
// the list as a run starts
const goalsUp=()=>{SC.lines=[];goalList();SC.goals.forEach((g,i)=>{say_(g.text);C.goalLine(i,+!!g.done)});if(GT.n&&RC<0)C.goalShow()};on('goal',d=>{say_(d.text);C.slip(0,1500);C.rook(+(GT.n<12))});on('goalnew',d=>{say_(d.text);C.slip(1,1900)});
let END=null;
// the dropped combo of the end screen goes to the bank after all: for a video
const bankDrop=()=>{SC.score+=SC.drop;SC.top=Math.max(SC.top,SC.drop);SC.drop=0;return endSum(END.old)};
// a run broken off before half time (Start over) says nothing about the player: averages and the age of the goals stay
function endSum(old=SC.best){SC.in=0;const more=END&&END.old===old&&!run,brk=more||SC.left>RUN/2,nb=SC.score>old;if(SC.score>SC.best){SC.best=SC.score;sto('dh-score',SC.score)}GT.top=Math.max(GT.top,SC.top);if(!brk){GT.runs=(GT.runs|0)+1;const h=GT.h??={};for(const k of EK)h[k]=[...(h[k]||[]),VAL[k]()].slice(-3)}goalLook();
  const swap=(i,j)=>{GT.q[i]=!i&&GT.runs>4?goalOwn(j):goalNew(j);GT.a[i]=0};SC.goals.forEach((g,i)=>{const q=GT.q[i];if(g.done){if(!g.out){g.out=1;swap(i,i)}}else if(!brk&&++GT.a[i]>(q>=1200?0:2)){swap(i);if(q<1200)GT.b.push(q)}});GT.q.forEach((q,i)=>{if(q<1200&&goalOld(goalAt(q)))swap(i,i)});for(const k in GT.e)if(!GT.q.includes(+k))delete GT.e[k];const next=GT.q.map((q,i)=>{const g=goalAt(q);const v=g.re?0:VAL[g.k]()/g.n;g.p=v<1?v:0;g.fresh=!GT.a[i];g.i=q;return g});
  sto('dh-goals',GT);return END={score:SC.score,best:SC.best,old,nb,next,drop:SC.drop,top:SC.top,count:SC.count,letters:SC.letters,goals:SC.goals,done:SC.lines,lap:SC.lap+1,km:SC.d/1000}}
function endRun(){END=null;let d;if(RC>=0){SC.in=0;d=raceEnd()}else{d=endSum();pay(trickPay(SC.score));save()}run=0;C.stop();emit('end',d)}

