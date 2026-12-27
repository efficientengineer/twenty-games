// ---- the loop, and how smooth it ran: the numbers of each ride go to the page's store
let last=0,acc=0,mt=0;function frame(now){requestAnimationFrame(frame);if(window.HOLD)return;const dt=Math.min(.1,(now-last)/1000);if(run&&last)fps.push(now-last);last=now;
  if(run){acc+=dt;while(acc>1/120){step(1/120);acc-=1/120;if(!run)break}hud();if((mt-=dt)<0){mt=.1;band()}
    if(fps.length>90&&fps.length%60===0){const m=fps.slice(-60).sort((a,b)=>a-b)[30];if(m>21&&PR>.8){if(++slow>2){slow=0;PR=Math.max(.75,PR*.8);size()}}else slow=0}}
  draw()}
// ska by day, reggae when the sun is low, dub at night
const mo={};function band(){if(typeof MUS==='undefined')return;const e=Math.cos(TAU*(P.s/LOOP-t/180));mo.style=e>.3?'ska':e>-.4?'reggae':'dub';mo.heat=Math.min(1,CB.mult/12+(SC.on?.4:0));mo.air=P.air;mo.fall=P.fall;MUS.set(mo)}
on('end',()=>{for(const [k] of Q)Q.delete(k);thumbs();$('st').style.display='none';
  const f=[...fps].sort((a,b)=>a-b),n=f.length;if(n<120)return;const X=gl.getExtension('WEBGL_debug_renderer_info'),D={fps:Math.round(1000/(fps.reduce((a,b)=>a+b)/n)),mid:+f[n>>1].toFixed(1),over30:f.filter(q=>q>30).length,over60:f.filter(q=>q>60).length,over200:f.filter(q=>q>200).length,worst:Math.round(f[n-1]),n,px:cv.width+'x'+cv.height,gpu:gl.getParameter(X?X.UNMASKED_RENDERER_WEBGL:gl.RENDERER),ua:navigator.userAgent,km:+(P.d/1000).toFixed(2),hz:hz.length,score:SC.score,top:SC.top,rails:RAILS.length};window.RIDE=D;(async()=>{try{const db=await window.claude?.use('db');await db?.doc('rides/r'+Date.now()).set(D)}catch{}})()});
// ---- keys and thumbs: left thumb is the stick, right thumb Jump and Trick; between the two buttons it holds both
addEventListener('keydown',e=>{K[e.code]=1;if(/Arrow|Space/.test(e.code))e.preventDefault();if(!run&&/Enter|Space/.test(e.code)&&!e.repeat&&$('menu').style.display!=='none')go()});addEventListener('keyup',e=>K[e.code]=0);addEventListener('blur',()=>{for(const k in K)K[k]=0});
const Q=new Map();let bj=null,bt=null;const spots=()=>{const f=i=>{const e=$(i),r=e&&e.getBoundingClientRect();return r&&r.width?[r.left+r.width/2,r.top+r.height/2]:null};bj=f('jump');bt=f('trick')};addEventListener('resize',()=>setTimeout(spots,60));
const zone=(q,x,y)=>{if(!bj)spots();if(!bj||!bt){q.b=1;return}const a=Math.hypot(x-bj[0],y-bj[1]),b=Math.hypot(x-bt[0],y-bt[1]),k=a/(a+b||1);q.b=k<.42?1:k>.58?2:3},
  thumbs=()=>{let b=0,s=0;for(const q of Q.values())if(q.b)b|=q.b;else s=1;const j=b&1,k=b>>1;if(ip.j!==j){ip.j=j;$('jump').classList.toggle('on',!!j)}if(ip.t!==k){ip.t=k;$('trick')?.classList.toggle('on',!!k)}if(!s)ip.x=ip.y=0};
cv.addEventListener('pointerdown',e=>{if(!run)return;if(e.pointerType==='mouse'){Q.set(e.pointerId,{b:e.button===2?2:1});thumbs();return}
  if(e.clientX<innerWidth*.5&&![...Q.values()].some(q=>!q.b)){Q.set(e.pointerId,{x:e.clientX,y:e.clientY,b:0});$('st').style.cssText='display:block;left:'+e.clientX+'px;top:'+e.clientY+'px'}else{const q={b:1};zone(q,e.clientX,e.clientY);Q.set(e.pointerId,q);thumbs()}});
const STK=50;addEventListener('pointermove',e=>{const q=Q.get(e.pointerId);if(!q||e.pointerType==='mouse')return;if(q.b){zone(q,e.clientX,e.clientY);thumbs();return}
  // the stick follows a thumb that wanders off, so turning back always answers at once
  let x=e.clientX-q.x,y=e.clientY-q.y;const l=Math.hypot(x,y),m=STK*1.25;if(l>m){const k=(l-m)/l;q.x+=x*k;q.y+=y*k;x-=x*k;y-=y*k;$('st').style.left=q.x+'px';$('st').style.top=q.y+'px'}
  x=clamp(x/STK,-1,1);y=clamp(-y/STK,-1,1);const X=Math.abs(x);ip.x=X<.1?0:Math.sign(x)*(X-.1)/.9;ip.y=Math.abs(y)<.35?0:y;$('st').firstChild.style.transform='translate('+x*30+'px,'+-y*30+'px)'});
for(const k of ['pointerup','pointercancel'])addEventListener(k,e=>{const q=Q.get(e.pointerId);if(!q)return;Q.delete(e.pointerId);thumbs();if(!q.b){$('st').style.display='none';$('st').firstChild.style.transform=''}});cv.addEventListener('contextmenu',e=>e.preventDefault());
const D=document,fsEl=()=>D.fullscreenElement||D.webkitFullscreenElement,full=async on=>{try{const h=D.documentElement;if(on){if(!fsEl())await(h.requestFullscreen||h.webkitRequestFullscreen).call(h,{navigationUI:'hide'})}else await(D.exitFullscreen||D.webkitExitFullscreen).call(D)}catch{}};$('full').hidden=!TOUCH||!(D.fullscreenEnabled||D.webkitFullscreenEnabled);$('full').onclick=()=>full(!fsEl());for(const k of ['fullscreenchange','webkitfullscreenchange'])D.addEventListener(k,()=>{$('full').textContent=fsEl()?'Exit':'Full'});
function go(){reset();run=1;last=acc=0;$('menu').style.display='none';if(TOUCH){for(const i of ['jump','trick'])if($(i))$(i).style.display='flex';spots()}audio();if(typeof MUS!=='undefined')MUS.start();emit('start')}$('go').onclick=()=>{if(TOUCH)full(1);go()};
reset();requestAnimationFrame(frame);
Object.assign(window,{STEP:step,DRAW:()=>{hud();draw()},ME:()=>P,HZ:hz,GH:(x,s)=>bil(H,x,s),MID:mid,HALFW:half,KEY:K,RAMPS:ramps,TREES:trees,WRAP:wr,GO:go,HADD:hzAdd,PEND:()=>run,HURT:hurt,SCORE:SC,COMBO:CB,RAILS,IP:ip,ON:on});
