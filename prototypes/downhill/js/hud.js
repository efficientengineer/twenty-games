// ---- score, combo and menus. The page is only written to when a number changes, and everything that moves is a transform
const UI={mode:'menu',top:0},[hud,list]=(()=>{
const [sn,sp,ck,cb,cn,cs,cm,ho,fly,ca,pp,bm,bn,red,jc,mn]=['sn','sp','ck','cb','cn','cs','cm','ho','fly','ca','pp','bm','bn','red','jump','menu'].map($),spi=sp.querySelector('i'),hoi=ho.firstChild,ckb=ck.firstChild,ji=jc.firstChild,L=[...$('sk').children],BD=document.body,num=n=>Math.round(n).toLocaleString('en');
const an=(e,k,o)=>e.animate(k,o),OUT='cubic-bezier(.2,.9,.25,1)',BOUNCE='cubic-bezier(.3,1.9,.5,1)';
let shown=0,wait=0,fresh=1,lc=-1,lsp=-1,lho=-1,lb=0,lx=0,ly=0,lj=0,lr=0,lbase=-1,lm=-1,tk=0,bo=0,hon=0,w=0,h=0,flat=0,big=0,low=0,live=0,flA=null,caA=null,ppA=null,ghA=null,bestN=[],busy=0,cnt=0,pt=0;const Q=[];
const place=()=>{w=innerWidth;h=innerHeight;big=w>=900&&h>620;flat=w>h&&h<=620;low=h-(big?238:flat?150:h<=740?308:368)};place();addEventListener('resize',place);
const call=(t,c='')=>{ca.firstChild.textContent=t;ca.className=c;caA?.cancel();caA=an(ca,[{opacity:1},{opacity:1,offset:.8},{opacity:0}],{duration:1300})};
// stickers wait their turn
const next=()=>{const q=Q.shift();if(!q){UI.pp=busy=0;return}busy=1;const [c,s,t,ms]=q,e=pp.querySelectorAll('small,b');pp.className=c;e[0].textContent=s;e[1].textContent=t;e[1].className=t.length>26?'lo':'';ppA=an(pp,[{opacity:0},{opacity:1,offset:.08},{opacity:1,offset:.9},{opacity:0}],{duration:Q.length?ms*.6:ms});ppA.onfinish=next},pop=(c,s,t,ms=1700)=>{Q.push([c,s,t,ms]);if(!busy)next()};
// only the newest trick is named
const chain=a=>{cn.textContent=a[a.length-1]};
// upright the list of goals stands where the combo goes, so it leaves with the first trick
on('trick',d=>{if(!live){live=1;flA?.cancel();cb.style.opacity=1;if(w<h)ghA?.updatePlaybackRate(6);}chain(CB.names);an(cm,[{transform:'scale(1.25)'},{transform:'none'}],{duration:200,easing:BOUNCE});});
const flash=(s,c)=>{fly.textContent=s;fly.className='ol '+c;flA?.cancel();flA=an(fly,[{opacity:1},{opacity:1,offset:.55},{opacity:0}],{duration:800})};
const off=()=>{live=0;cb.style.opacity=0;ho.style.opacity=hon=0;lbase=lm=-1};
on('bank',d=>{off();if(d.pts>UI.top){UI.top=d.pts;bestN=d.names.slice()}wait=.1;flash('+'+num(d.pts),'');if(d.first)BD.classList.remove('first')});
on('bust',d=>{off();if(d.pts)flash(num(d.pts),'no')});
// why it went wrong, for a beginner
on('fall',d=>{if(GT.n<12&&d.why)call(d.why)});
on('goal',d=>pop('goal','Goal done',d.text,1500));on('goalnew',d=>pop('gap','Next goal',d.text,1900));
on('letter',d=>{const i='SKA'.indexOf(d.c);if(i<0)return;L[i].className='on';an(L[i],[{transform:'scale(1.5)'},{transform:'rotate(-4deg)'}],{duration:450,easing:BOUNCE})});
on('special',d=>{BD.classList.toggle('hot',!!d.on)});
on('clock',()=>{ck.className='end';an(ck,[{transform:'scale(2) rotate(-5deg)'},{transform:'scale(1.3)'}],{duration:420,easing:OUT,fill:'forwards'})});
on('start',()=>{UI.mode='run';UI.top=0;bestN=[];BD.classList.add('run');BD.classList.remove('hot');mn.className='';shown=wait=0;fresh=1;lc=-1;Q.length=0;ppA?.cancel();UI.pp=busy=0;for(const e of ck.getAnimations())e.cancel();ck.className='';for(const l of L)l.className='';off();document.activeElement?.blur();const e=$('gh');e.textContent='';ghA?.cancel();if(GT.n){list(e,SC.goals);ghA=an(e,[{opacity:0,transform:'translateX(-40px)'},{opacity:1,transform:'none',offset:.05},{opacity:1,transform:'none',offset:.93},{opacity:0,transform:'translateX(-40px)'}],{duration:4300});
  // lying down there is one place for the list and the stickers: they wait
  if(w>h){busy=1;ghA.onfinish=next}}});
on('count',d=>{fly.className='ol';fly.textContent=d.n||'Go';flA?.cancel();flA=an(fly,[{opacity:1,transform:'translateY(24vh) scale(3.4)'},{opacity:1,transform:'translateY(24vh) scale(2.6)',offset:.4,easing:OUT},{opacity:0,transform:'translateY(24vh) scale(2.5)'}],{duration:390})});
// ---- menus
const list=(e,a,done)=>{e.textContent='';for(const g of a||[]){const l=document.createElement('li');l.textContent=g.text;l.className=g.done?'d':'';if(done){const p=g.p>.02?g.p:0;l.style.setProperty('--p',p);const q=document.createElement('i');q.textContent=p?Math.floor(p*100)+'%':g.fresh?'New':'';l.append(q)}e.append(l)}if(done&&done.length){const l=document.createElement('li');l.className='d n';l.textContent=done.length+(done.length>1?' goals':' goal')+' done';const q=document.createElement('span');q.textContent=': '+done.slice(-3).join(' · ')+(done.length>3?' …':'');l.append(q);e.prepend(l)}};
// riders: how many are won by goals and videos, and the one on the slope. The row shows the next one
const LV=[0,3,9,16,24,33,43,54],lvl=()=>LV.filter(q=>q<=GT.n).length-1,won=()=>Math.min(LV.length-1,lvl()+(GT.x|0)),css=c=>'rgb('+c.map(q=>q*255|0)+')',
 dress=i=>{GT.look=i;RD.wear(i);$('lk').textContent='Rider: '+RD.LK[i][0]+(won()?' · change':'')},
 riders=()=>{const u=won(),fresh=u>(GT.u|0);GT.u=u;dress(fresh?u:GT.look|0);const i=fresh?u:Math.min(u+1,LV.length-1),L=RD.LK[i],n=LV[Math.min(lvl()+1,LV.length-1)],a=n-GT.n,e=$('nb'),[s,b]=e.querySelectorAll('small,b');e.className=fresh?'nw':'';e.hidden=!fresh&&u===LV.length-1;s.textContent=fresh?'New rider':a+(a>1?' goals':' goal')+' to the next rider';b.textContent=L[0];L.slice(1).forEach((c,k)=>e.style.setProperty('--c'+k,css(c)));e.style.setProperty('--p',fresh?0:clamp((GT.n-LV[lvl()])/(n-LV[lvl()]),0,1));if(fresh)an(e,[{transform:'scale(1.25) rotate(-3deg)'},{transform:'none'}],{duration:420,delay:300,easing:BOUNCE});sto('dh-goals',GT)};
$('lk').onclick=()=>{dress((GT.look+1)%(won()+1));sto('dh-goals',GT);$('lk').blur()};
// one true next thing: the dropped combo that would have made a new best, or else the open goal that came closest
const lost=d=>!d.nb&&d.drop>0&&d.score+d.drop>d.old,nextUp=d=>{let a='Next',b='';if(lost(d)){a='You dropped '+num(d.drop);b='Enough for a new best'}else{let g=d.next[0];for(const q of d.next)if(q.p>g.p||q.p===g.p&&q.i<g.i)g=q;if(g.p>=.5)a='So close: '+Math.floor(g.p*100)+'%';b=g.text}const [s,q]=$('nx').children;s.textContent=a;q.textContent=b};
// what a video would give; each offer counts once for an end screen
let told='';const offer=(e,n,v)=>{e.hidden=!v;if(v&&!told.includes(n)){told+=n;SITE.track('rewarded',n,'visible')}};
const show=d=>{nextUp(d);list($('gm'),d.next,d.done);riders();const r=SITE.ads&&runs>1,a=$('v1'),b=$('v2');offer(a,'combo',r&&(lost(d)||d.drop>=Math.max(1e3,d.score*.15)));offer(b,'rider',r&&!END.v2&&won()<LV.length-1);a.lastChild.textContent='Bank '+num(d.drop);b.lastChild.textContent='Get '+RD.LK[Math.min(won()+1,LV.length-1)][0]};
const none=()=>{if(!SITE.ads)$('v1').hidden=$('v2').hidden=true};
// late: the next run is on, so the old one's sum goes straight to the best score, and the new rider comes with the next end screen
$('v1').onclick=()=>{const e=END;SITE.reward('combo',(ok,late)=>{if(!ok)return none();if(late){const n=e.score+e.drop;if(n>SC.best)sto('dh-score',SC.best=n);return}const s=SC.score,v=END.v2,d=bankDrop();d.v2=v;emit('saved',{pts:d.score-s});show(d);tell(d,s)})};
$('v2').onclick=()=>SITE.reward('rider',(ok,late)=>{if(!ok)return none();GT.x=(GT.x|0)+1;if(late)return sto('dh-goals',GT);END.v2=1;emit('saved',{pts:2e4});show(END)});
// the score counts up from s
const tell=(d,s)=>{const f=$('fb'),D=Math.min(1600,300+(d.score-s)/40),my=++cnt;let t0=0;f.textContent='';f.className='';const tick=n=>{t0||=n;if(my!==cnt||UI.mode!=='end')return;const k=Math.min(1,(n-t0)/D);$('fs').textContent=num(s+(d.score-s)*(1-(1-k)**3));if(k<1)return requestAnimationFrame(tick);const q=document.createElement('span');q.textContent=d.nb?'New best':'Best '+num(d.best||0);f.className=d.nb?'nb':'';f.append(q);an($('fs'),[{transform:'scale(1.14)'},{transform:'none'}],{duration:380,easing:BOUNCE});an(q,[{transform:'scale(2) rotate(6deg)',opacity:0},{transform:d.nb?'rotate(-2deg)':'none',opacity:1}],{duration:260,easing:OUT})};requestAnimationFrame(tick)};
const HELP=TOUCH?[['Left thumb','','Steer. In the air: spin and flip'],['Jump','o','Hold, let go to fly'],['Trick','y','Air: grab. Snow: press. Rail: grind'],['Land it','','Banks the combo. Fall and it is gone']]:[['A D','','Steer. In the air: spin'],['W S','','In the air: flip. S brakes'],['Space','o','Hold, let go to fly'],['J','y','Air: grab. Snow: press. Rail: grind'],['Land it','','Banks the combo. Fall and it is gone']];
for(const [k,c,t] of HELP){const a=document.createElement('dt'),b=document.createElement('dd');for(const q of /^. .$/.test(k)?k.split(' '):[k]){const e=document.createElement('kbd');e.textContent=q;e.className=c;a.append(e)}b.textContent=t;$('ky').append(a,b)}
addEventListener('load',()=>{dress(clamp(GT.look|0,0,won()));$('msg').lastChild.textContent=num(SC.best||0);list($('gm'),SC.goals)});
on('end',d=>{told='';BD.classList.remove('hot');setTimeout(()=>{UI.mode='end';UI.at=performance.now();UI.rest=UI.at+300;UI.no=0;red.style.opacity=lr=0;BD.classList.remove('run');for(const i of ['jump','trick','st'])$(i).style.display='none';$('fc').querySelector('b').textContent=num(UI.top);$('fc').lastChild.textContent=bestN.length?bestN.join(' + '):'Nothing landed. Land a trick to bank it.';show(d);$('go').textContent='Again';mn.className='fin';mn.style.display='grid';mn.scrollTop=0;$('go').focus({preventScroll:true});tell(d,0)},600)});
// Again answers once the thumbs have been off the glass for .3 s, after a second at the latest: a press meant for the run starts nothing
for(const k of ['pointerdown','keydown'])addEventListener(k,()=>{const n=performance.now();UI.no=UI.mode==='end'&&n<UI.rest;if(UI.no)UI.rest=Math.min(n+300,UI.at+1000)},true);
try{$('mus').classList.toggle('off',localStorage.getItem('dh-music')==='0')}catch{}
$('mus').onclick=()=>{const o=MUS.toggle();if(o!==undefined)$('mus').classList.toggle('off',!o);$('mus').blur()};
// ---- every frame of a run. low: the balance meter never sinks into the combo
return[()=>{if(UI.mode!=='run')return;const now=performance.now(),dt=Math.min(.1,(now-pt)/1000),p=P;pt=now;tk++;
  if(wait>0)wait-=dt;else if(shown<SC.score){if(tk%2===0){shown=Math.min(SC.score,shown+Math.max(7,(SC.score-shown)*.22));if(SC.score-shown<8)shown=SC.score;sn.textContent=num(shown)}}else if(fresh){fresh=0;sn.textContent=0}
  const c=Math.max(0,Math.ceil(SC.left));if(c!==lc){lc=c;ckb.textContent=(c/60|0)+':'+String(c%60).padStart(2,'0')}
  const s=Math.round(SC.special*60)/60;if(s!==lsp){lsp=s;spi.style.transform='scaleX('+s+')'}
  if(live){const b=Math.round(CB.base);if(b!==lbase&&(tk%3===0||lbase<0)){lbase=b;cs.textContent=num(b)}if(CB.mult!==lm)cm.textContent=lm=CB.mult;
    const q=!p.air&&!p.grind&&!p.press?Math.round(clamp(CB.hold/.45,0,1)*20)/20:0;if(+(q>0)!==hon)ho.style.opacity=hon=+(q>0);if(hon&&q!==lho){lho=q;hoi.style.transform='scaleX('+q+')'}}
  const o=p.grind||p.press?1:0;if(o!==bo)bm.style.opacity=bo=o;if(o){const x=Math.round(DR.x*w),y=Math.round(Math.min(DR.y*h,low)),b=Math.round((p.bal||0)*-57);if(x!==lx||y!==ly){lx=x;ly=y;bm.style.transform='translate('+x+'px,'+y+'px)'}if(b!==lb){lb=b;bn.style.transform='rotate('+b+'deg)'}}
  if(TOUCH){const j=Math.round((p.ch||0)*20)/20;if(j!==lj){lj=j;ji.style.transform='scale('+j+')'}}
  const r=run?Math.round((p.red||0)*20)/20:0;if(r!==lr)red.style.opacity=lr=r},list]})();
