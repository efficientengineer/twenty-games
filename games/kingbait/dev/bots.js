// node dev/bots.js [court|all] [runs] [depth] : kill-test bots, run on the engine inside index.html
const fs=require('fs'),src=fs.readFileSync(__dirname+'/../index.html','utf8').split('/*ENGINE*/')[1].split('/*END*/')[0];
eval(src+';Object.assign(globalThis,{COURTS,newGame,step,peek,pts,fork,resolve,scan})');
const[,,which='classic',runs=1000,depth=2]=process.argv;
const cheb=(g,a,b)=>Math.max(Math.abs(a%g.N-b%g.N),Math.abs((a/g.N|0)-(b/g.N|0)));
const near=(s,q)=>{let d=99;for(let i=0;i<s.g.C;i++)if(s.b[i]&&s.b[i]!=9)d=Math.min(d,cheb(s.g,i,q));return d};
const pick=(L,f)=>{let bv=-1e9,o=[];for(const s of L){const v=f(s);if(v>bv+1e-9){bv=v;o=[s]}else if(v>bv-1e-9)o.push(s)}return o[Math.random()*o.length|0]};
const val=c=>{let p=pts(c.n);for(const q of c.a)if(c.b[q]&16&&p)p*=2;return p};
function look(c,d){if(!c.exits.length)return -80;if(!d){let n=0;for(const t of c.b)if(t&&t!=9)n++;return val(c)*.9+(c.exits.length<3?(c.exits.length-3)*3:0)-Math.max(0,n-c.g.N*2)*1.5}
 let b=-1e9;for(const q of c.exits){const e=peek(c,q),v=e.got+.97*look(e,d-1);if(v>b)b=v}return b}
const bots={random:s=>s.exits[Math.random()*s.exits.length|0],flee:s=>pick(s.exits,q=>-peek(s,q).n),nearest:s=>pick(s.exits,q=>near(s,q)),most:s=>pick(s.exits,q=>peek(s,q).n),
 greedy:s=>pick(s.exits,q=>{const c=peek(s,q);return c.exits.length?val(c)+c.exits.length*.01:-99}),think:s=>pick(s.exits,q=>look(peek(s,q),+depth))};
const mean=a=>a.reduce((p,c)=>p+c,0)/a.length;
for(const c of COURTS)if(which=='all'||c.id==which){console.log('\n'+c.name);const res={};let dec=0,ag={flee:0,most:0,greedy:0};
 for(const n in bots){const S=[],T=[],h=[];let top=0;for(let r=0;r<+runs;r++){const s=newGame(c,r*7919+13);while(!s.over&&s.turn<600){const q=bots[n](s);h[Math.min(s.n,6)]=(h[Math.min(s.n,6)]||0)+1;
   if(n=='think'&&s.exits.length>1){dec++;const o=s.exits.map(e=>[e,peek(s,e)]);const me=o.find(e=>e[0]==q)[1];if(o.every(e=>e[1].n>=me.n))ag.flee++;if(o.every(e=>e[1].n<=me.n))ag.most++;const G=e=>e.exits.length?val(e)+e.exits.length*.01:-99;if(o.every(e=>G(e[1])<=G(me)))ag.greedy++}
   step(s,q)}S.push(s.score);T.push(s.turn);top=Math.max(top,s.best)}res[n]=mean(S);T.sort((a,b)=>a-b);S.sort((a,b)=>a-b);const H=h.reduce((a,b)=>a+b);
  console.log(n.padEnd(8),'score',res[n].toFixed(0).padStart(5),'median',String(S[S.length>>1]).padStart(5),'| turns median',T[T.length>>1],'p10-p90',T[T.length*.1|0]+'-'+T[T.length*.9|0],'| lines seen 0..6+',Array.from(h,v=>((v||0)/H*100).toFixed(0)).join('/'),'| top',top)}
 console.log('share of thoughtful:',Object.keys(res).map(k=>k+' '+(res[k]/res.think*100).toFixed(0)+'%').join(', '),'| thoughtful move also picked by:',Object.keys(ag).map(k=>k+' '+(ag[k]/dec*100).toFixed(0)+'%').join(', '))}
