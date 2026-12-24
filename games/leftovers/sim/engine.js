// Rules only. index.html carries the same code inline.
const W=5,H=6;
const rng=s=>()=>{s|=0;s=s+0x6D2B79F5|0;let t=Math.imul(s^s>>>15,1|s);t=t+Math.imul(t^t>>>7,61|t)^t;return((t^t>>>14)>>>0)/4294967296};
const pop=m=>{let n=0;while(m){m&=m-1;n++}return n};
const cells=m=>{const a=[];for(let i=0;i<30;i++)if(m>>i&1)a.push([i%W,i/W|0]);return a};
const norm=c=>{const x=Math.min(...c.map(p=>p[0])),y=Math.min(...c.map(p=>p[1]));return c.map(p=>[p[0]-x,p[1]-y]).sort((a,b)=>a[1]-b[1]||a[0]-b[0])};
const rot=c=>norm(c.map(([x,y])=>[-y,x]));
const key=c=>c.map(p=>p[0]+''+p[1]).join();
const cache=new Map();
function shape(c){c=norm(c);const k=key(c);let s=cache.get(k);if(s)return s;
  s={c,k,n:c.length,rots:[],all:[]};cache.set(k,s);
  let r=c;const seen={};
  for(let i=0;i<4;i++,r=rot(r)){const kk=key(r);if(seen[kk])continue;seen[kk]=1;
    const w=Math.max(...r.map(p=>p[0]))+1,h=Math.max(...r.map(p=>p[1]))+1;
    for(let y=0;y+h<=H;y++)for(let x=0;x+w<=W;x++){let m=0;for(const p of r)m|=1<<(p[1]+y)*W+p[0]+x;s.all.push(m)}}
  return s}
const L=[0,1,2,3,4,5].reduce((a,y)=>a|1<<y*5,0),R=L<<4,FULL=(1<<30)-1;
const EDGE=L|R|31|31<<25;
const grow=m=>m|(m&~R)<<1|(m&~L)>>1|m<<5&FULL|m>>5;
function regions(free){const a=[];while(free){let r=free&-free,p;do{p=r;r=grow(r)&free}while(r!=p);a.push(r);free&=~r}return a}
const fits=(s,free)=>{for(const m of s.all)if((m&~free)==0)return true;return false};
const P={2:['0010'],3:['001020','000110'],4:['00102030','00100111','00010210','00102001','00101121','10200111','00102021'],5:['0010200111','1001112112','0010200102','0010010212','0010203001']};
const parse=s=>shape(s.match(/../g).map(q=>[+q[0],+q[1]]));
const LIB={};for(const n in P)LIB[n]=P[n].map(parse);
function deal(r,mix){let q=r()*mix.reduce((a,b)=>a+b),n=0;while((q-=mix[n])>0)n++;const l=LIB[n+2];return l[r()*l.length|0]}
function tray(r,lo=17,hi=23){for(;;){let m=FULL;const want=lo+(r()*(hi-lo+1)|0);
    for(let g=0;g<40&&pop(m)>want;g++){const y=r()*H|0,x=r()*3|0;m&=~(1<<y*W+x|1<<y*W+4-x)}
    if(regions(m).length>1||pop(m)<lo||pop(m)>hi)continue;
    // chunky outline: every cell sits in a full 2x2, and nothing missing is enclosed
    let q=0;for(let y=0;y<H-1;y++)for(let x=0;x<W-1;x++){const b=99<<y*W+x;if((m&b)==b)q|=b}if(q!=m)continue;
    const out=FULL&~m;let e=out&EDGE,p;do{p=e;e=grow(e)&out}while(e!=p);if(e==out)return m}}
const growD=m=>{const h=m|(m&~R)<<1|(m&~L)>>1;return h|h<<5&FULL|h>>5};
const small=t=>[4,4,t<3?1:3,t<8?0:1];
const CFG={slots:5,k:t=>t<3?1:t<12?2:t<22?3:4,mix:small,start:3,lo0:11,hi0:13,lo:17,hi:23,clean:50};
class Game{constructor(seed,cfg){this.cfg={...CFG,...cfg};const c=this.cfg,r=this.r=rng(seed);this.t=0;this.score=0;this.used=0;this.corked=0;this.snips=c.snip?1:0;
    this.tray=tray(r,c.lo0,c.hi0);this.next=tray(r,c.lo,c.hi);this.free=this.tray;
    this.rack=[];if(c.cork)this.rack.push(this.cork());for(let i=0;i<c.start;i++)this.rack.push({s:deal(r,c.mix(0)),rot:0,from:0});this.inc=this.mk();this.over=false}
  cork(){return{s:shape([[0,0]]),rot:0,cork:1,from:0}}
  mk(){const a=[];for(let i=0;i<this.cfg.k(this.t);i++)a.push({s:deal(this.r,this.cfg.mix(this.t)),rot:0,from:0});return a}
  pts(p){return p.cork?0:p.mine?p.s.n*p.s.n:p.s.n}
  regs(free){if(!this.cfg.glue)return regions(free);const a=[];while(free){let r=free&-free,p;do{p=r;r=growD(r)&free}while(r!=p);a.push(r);free&=~r}return a}
  holes(free){const a=this.regs(free);return this.cfg.crumbs?a.filter(m=>m&(m-1)):a}
  leftover(m){let c=cells(m);if(this.cfg.mirror)c=c.map(([x,y])=>[-x,y]);return shape(c)}
  place(i,m){const p=this.rack.splice(i,1)[0];this.free&=~m;this.used++;if(p.cork)this.corked=1;const v=this.pts(p);this.score+=v;return v}
  fit(p,free=this.free){return fits(p.s,free)}
  halves(p){let b=null,bd=99;for(const ax of[0,1])for(let v=1;v<6;v++){const a=p.s.c.filter(q=>q[ax]<v),c=p.s.c.filter(q=>q[ax]>=v);if(!a.length||!c.length)continue;
      const one=q=>{let m=0;for(const[x,y]of norm(q)){if(x>=W)return 0;m|=1<<y*W+x}return regions(m).length==1};
      const d=Math.abs(a.length-c.length);if(d<bd&&one(a)&&one(c)){bd=d;b=[a,c]}}return b}
  canSnip(){return this.snips>0&&this.rack.length<this.cfg.slots&&this.rack.some(p=>p.s.n>1&&this.halves(p))}
  snip(i){const p=this.rack[i],h=this.halves(p);if(!h||!this.canSnip())return false;this.snips--;this.rack.splice(i,1,...h.map(c=>({...p,s:shape(c),rot:0})));return true}
  stuck(){return!this.rack.some(p=>this.fit(p))&&!(this.used==0&&this.canSnip())}
  load(free=this.free,rack=this.rack,corked=this.corked){return rack.length+corked+this.holes(free).length+this.inc.length}
  drop(){const h=this.holes(this.free);this.t++;const add=h.map(m=>({s:this.leftover(m),rot:0,mine:1,from:this.t,m}));
    this.cleared=h.length==0;if(this.cleared)this.score+=this.cfg.clean;if(this.cfg.snip&&h.length<2)this.snips=1;
    if(this.corked){this.rack.unshift(this.cork());this.corked=0}
    this.rack.push(...add,...this.inc);this.last={holes:h,add,inc:this.inc};
    if(this.rack.length>this.cfg.slots){this.over=true;return}
    this.used=0;this.free=this.tray=this.next;this.next=tray(this.r,this.cfg.lo,this.cfg.hi);this.inc=this.mk()}}
const MODS={mirror:{mirror:1},glue:{glue:1},cork:{cork:1,slots:6},crumbs:{crumbs:1},snip:{snip:1},six:{slots:6,lo:14,hi:16,k:t=>t<3?1:t<8?2:t<16?3:4}};
if(typeof module!='undefined')module.exports={rng,pop,cells,shape,regions,fits,grow,Game,CFG,MODS,tray,deal,W,H,FULL};
