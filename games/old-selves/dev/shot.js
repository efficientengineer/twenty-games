// plays the real page with real input. usage: node shot.js outdir
const {chromium}=require('playwright'),out=process.argv[2];(async()=>{const b=await chromium.launch();
for(const [nm,w,h,touch] of [['p',390,844,true],['w',1440,900,false],['s',360,640,true]]){const cx=await b.newContext({viewport:{width:w,height:h},hasTouch:touch}),p=await cx.newPage();p.on('console',m=>console.log(nm,m.type(),m.text()));p.on('pageerror',e=>console.log(nm,'ERR',e.message));
 await p.goto('file://'+require('path').resolve(__dirname,'../index.html'));await p.waitForTimeout(3500);await p.screenshot({path:`${out}/${nm}0demo.png`});
 const cdp=await cx.newCDPSession(p);const X=w/2,Y=h*.8;
 if(touch)await cdp.send('Input.dispatchTouchEvent',{type:'touchStart',touchPoints:[{x:X,y:Y}]});else{await p.mouse.move(X,Y);await p.mouse.down();await p.mouse.up()}
 for(let k=0;k<60;k++){const st=await p.evaluate(()=>[mode,g.i,g.round,g.score,g.x,g.y,g.dead]);if(st[0]=='end')break;
  const a=k*.32;const tx=X+Math.cos(a)*60*(touch?1:3),ty=(touch?Y:h/2)+Math.sin(a)*60*(touch?1:3);if(touch)await cdp.send('Input.dispatchTouchEvent',{type:'touchMove',touchPoints:[{x:tx,y:ty}]});else await p.mouse.move(tx,ty);await p.waitForTimeout(100);if(k==30)await p.screenshot({path:`${out}/${nm}1play.png`})}
 console.log(nm,await p.evaluate(()=>[mode,g.i,g.round,g.score,g.dead]));await cx.close()}
await b.close()})()
