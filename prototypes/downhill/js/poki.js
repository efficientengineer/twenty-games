// ---- the site around the game: on Poki its events and ads, anywhere else the same calls do nothing. play(): back into the game, maybe after an ad; stop(): the player is not playing
const SITE=(()=>{const S=window.PokiSDK;let playing=0,busy=0,muted=0;
  const quiet=()=>{muted=1;try{SND.c.suspend()}catch{}},loud=()=>{busy=0;if(muted)try{SND.c.resume()}catch{}muted=0},start=()=>{if(S&&!playing){playing=1;S.gameplayStart()}};
  if(S)S.init().catch(()=>{}).then(()=>S.gameLoadingFinished());
  addEventListener('wheel',e=>{if(!e.target.closest?.('#menu'))e.preventDefault()},{passive:false});
  return{on:!!S,get busy(){return busy},start,stop(){if(S&&playing){playing=0;S.gameplayStop()}},
    play(cb,ad=1){if(busy)return;if(!S||!ad){start();cb();return}busy=1;S.commercialBreak(quiet).catch(()=>{}).then(()=>{loud();start();cb()})},
    reward(name,cb){if(busy||!S)return;busy=1;S.measure?.('rewarded',name,'interact');S.rewardedBreak(quiet).catch(()=>false).then(ok=>{loud();cb(!!ok)})},
    track(a,b,c){S?.measure?.(a,b,c)}}})();
