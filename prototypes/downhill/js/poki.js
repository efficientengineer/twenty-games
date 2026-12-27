// ---- the site around the game: on Poki its events and ads, anywhere else the same calls do nothing. play(): back into the game, maybe after an ad; stop(): the player is not playing
const SITE=(()=>{const S=window.PokiSDK;let playing=0,busy=0,muted=0,hung=0;
  const quiet=()=>{muted=1;try{SND.c.suspend()}catch{}},loud=()=>{busy=0;if(muted&&!paused)try{SND.c.resume()}catch{}muted=0},start=()=>{if(S&&!playing){playing=1;OK.then(()=>S.gameplayStart())}},back=f=>document.hidden?document.addEventListener('visibilitychange',()=>back(f),{once:true}):f();
  const pill=()=>{try{S.movePill?.(50,-31)}catch{}},OK=S&&S.init().catch(()=>{}).then(()=>{S.gameLoadingFinished();pill()});if(S)addEventListener('resize',()=>{pill();setTimeout(pill,500)});
  // a call that gives no sign for 8 s is left alone and the player goes on, but never while something covers the menu; no more ads are asked for until it answers. Should its ad begin after all, a run under it stops
  const ad=(call,end)=>{let on=0,out=0;const dim=v=>$('go').style.opacity=v,wait=()=>{if(on)return;if(document.hidden||!document.elementFromPoint(innerWidth/2,innerHeight/2)?.closest('#menu')){setTimeout(wait,1e3);return}out=1;hung++;busy=0;dim('');end()};busy=1;dim(.5);setTimeout(wait,8e3);
    new Promise(r=>r(call(()=>{on=busy=1;quiet();if(out)pause(1)}))).catch(()=>0).then(ok=>back(()=>{on=1;hung-=out;dim('');loud();window.focus();if(!out||ok===true)end(ok)}))};
  addEventListener('wheel',e=>{e.preventDefault();if(e.target.closest?.('#pn'))pn.scrollTop+=e.deltaY*(e.deltaMode?30:1);else if(e.target.closest?.('#menu'))$('menu').scrollTop+=e.deltaY*(e.deltaMode?30:1)},{passive:false});
  return{on:!!S,get ads(){return!!S&&!hung},get busy(){return busy},start,stop(){if(S&&playing){playing=0;OK.then(()=>S.gameplayStop())}},
    play(cb,may=1){if(busy)return;let n=0;const f=()=>{if(n++)return;start();cb()};if(may&&S&&!hung)ad(q=>S.commercialBreak(q),f);else f()},
    // a video that came late still pays; cb hears whether the next run has begun meanwhile
    reward(name,cb){if(busy||hung||!S)return;const n=runs;S.measure?.('rewarded',name,'interact');ad(q=>S.rewardedBreak(q),ok=>cb(!!ok,n!==runs))},
    track(a,b,c){if(S)OK.then(()=>S.measure?.(a,b,c))}}})();
