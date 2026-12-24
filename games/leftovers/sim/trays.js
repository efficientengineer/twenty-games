const {tray,rng}=require('./engine.js');for(const[a,b]of[[11,13],[17,23]]){const r=rng(5);const t=[...Array(12)].map(()=>tray(r,a,b));for(let y=0;y<6;y++)console.log(t.map(m=>[0,1,2,3,4].map(x=>m>>y*5+x&1?'#':'.').join('')).join('  '));console.log();
const S=new Set();for(let i=0;i<5000;i++)S.add(tray(r,a,b));console.log('distinct',S.size)}
