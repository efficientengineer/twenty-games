process.argv[2]='none';const {mk,f}=await import('./drives.mjs');const {g}=await import('./load.mjs');let r=12345;const R=()=>(r=(r*16807)%2147483647)/2147483647;
for(const ty of ['bike','car','truck','heli']){let flips=0,off=0,below=0,nan=0,maxv=0,sp=0,n=0,why={},boom=0,crash=[];
 for(let run=0;run<12;run++){const o=[[-100,-166],[60,158],[-60,20],[165,20],[-240,0],[70,-20],[0,0],[230,10],[100,60],[-80,90],[60,-100],[-200,60]][run];const{S,v}=mk(ty,o[0],o[1],R()*6);
  let I={};for(let i=0;i<60*40;i++){if(i%30==0){I={f:R()<.85?1:0,b:R()<.12?1:0,l:R()<.3?1:0,r:R()<.3?1:0,jump:!v.d.heli&&R()<.1?1:0,shift:R()<.3?1:0,up:v.d.heli&&R()<.6?1:0,down:v.d.heli&&R()<.2?1:0,q:0,e:0};if(v.d.heli){I.q=R()<.4?1:0;I.e=R()<.15?1:0;I.up=I.down=0}}Object.assign(S.input,I);S.step();
   if(!S.vehicles.includes(v)){boom++;break}if(!v.driver){off++;why[S.player.why]=(why[S.player.why]||0)+1;S.player.pos={...v.pos};S.enter(v)}
   if(!isFinite(v.pos.x)){nan++;break}const h=S.map.height(v.pos.x,v.pos.z);if(v.pos.y<h-.2)below++;maxv=Math.max(maxv,v.speed);sp+=v.speed;n++;if(v.flipT>1){flips++;const c=S.events.filter(e=>e.k=='crash').at(-1);crash.push(f(v.pos.x,0)+','+f(v.pos.z,0)+':'+S.map.surface(v.pos.x,v.pos.z)+' dv'+f(c?.dv||0));S.recover(v)}if(v.wet)S.recover(v)}
  v.falls&&(why.falls=(why.falls||0)+v.falls)}
 console.log(ty,'flips',flips,'in 8 min; thrown',off,'booms',boom,'below frames',below,'nan',nan,'maxv',f(maxv),'avg',f(sp/n),JSON.stringify(why),crash.join(' | '))}
