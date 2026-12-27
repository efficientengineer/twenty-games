// ---- the coach: a hand shows what to do at the moment it is due, no words. One thing at a time; each picture goes for good once it has worked twice, or after ten showings in a run
// 0 steer, 1 hold Jump on the way to a ramp, 2 let go at its edge, 3 push the stick in the air, 4 let go of it, then land, 5 bring the needle back, 6 hold Trick in the air, 7 hold Trick as you land (only for good players), 8 steer clear of the ice under the sign
const coach=(()=>{const N=(q=>[0,0,0,0,0,0,0,0].map((v,i)=>q?.[i]>0?+q[i]:0))(sto('dh-coach')),S=[0,0,0,0,0,0,0,0,0],W=[0,1,1,2,3,4,5,6,7],wn=$('wn'),e=$('co'),rg=$('rg'),kb=$('kb'),sl=e?.querySelectorAll('.mv')||[],q=Math.abs,KEY=[['A','D'],['Space'],['J']];
 let cur=-1,tk=0,st=0,TR=[],pow=0,gt=0,up=0,cls='',rd=0,ih=null,it=0,ix=0,iy=0;
 const won=(i,n=1)=>{const v=clamp(N[i]+n,0,2);if(v!==N[i]){if(v===2&&!TR[i]&&(TR[i]=1))SITE.track('learn',['steer','jump','spin','let go','balance','grab','link','ice'][i],'done');N[i]=v;sto('dh-coach',N)}},open=i=>N[W[i]]<2&&S[i]<10;
 on('jump',d=>pow=d.pow);on('land',d=>{if(pow>.3&&d.air>.75)won(1);pow=0});on('trick',d=>{const n=d.name;if(/\d{3}|flip/.test(n)){won(2);won(3)}else if(/press/.test(n))won(6);else if(/Indy|Melon|grab|Method/.test(n)||GSPC.includes(n))won(5)});
 on('grind',d=>{if(d.on)gt=t;else if(t-gt>.9)won(4)});on('fall',d=>{if(/Slip|Tip/.test(d.why))won(4,-1);if(d.why==='Ice')won(7,-1)});on('past',d=>{if(d.h.t)won(7)});on('start',()=>{it=24;up=-9});on('end',()=>{cur=-1;e.style.opacity=wn.style.opacity=0});
 // the nearest ice in the way, up to 2.6 s off. Under .9 s it is too late to begin
 const ahead=()=>{const p=P,l=spd(),n=cur===8?.2:.9;let b=null,m=2.6;for(const h of hz){const d=wr(h.s-p.s)/l;if(h.g>.1&&d>n&&d<m&&q(h.x-p.x-Math.tan(p.a)*d*l)<KIND[h.k][0]+3){m=d;b=h}}return b};
 // its place in the picture, from the middle
 const at=h=>{const s=P.s+wr(h.s-P.s),a=h.x-eye[0],b=bil(H,h.x,h.s)-SL*s-eye[1]+1,c=-s-eye[2],k=.5/(VM[3]*a+VM[7]*b+VM[11]*c);ix=(VM[0]*a+VM[4]*b+VM[8]*c)*k;iy=(VM[1]*a+VM[5]*b+VM[9]*c)*k;return q(ix)<.45};
 // seconds to the edge of the ramp ahead, 9 when there is none
 const ramp=()=>{const p=P,l=spd();for(const r of ramps){const d=wr(r.s-p.s);if(d>-1&&d<l*2.3&&q(p.x+Math.tan(p.a)*d-r.x)<r.w+3)return d/l}return 9};
 const need=()=>{const p=P,a=q(p.spin)+q(p.flip);if(!run)return 0;if(p.fall||SC.left<4)return -1;if(p.grind||p.press)return 5;
  if(p.air>.05){if(a>1&&p.ttg<.6&&(q(p.sx)>.2||q(p.sy)>.3))return 4;if(N[2]<2)return p.air>.3&&p.ttg>.3&&a<.7?3:-1;if(N[5]<2)return p.ttg>.6&&p.grab<0||p.grab>=0?6:-1;return CB.live&&SC.best>15e4&&p.ttg<.7?7:-1}
  if(N[7]<2){const h=ahead();if(h&&at(h)){ih=h;return 8}}if(CB.live&&SC.best>15e4)return 7;rd=ramp();return rd<.35?p.ch?2:-1:rd<2.3?1:t<9?0:-1};
 // what the hand does: sl from side to side, dn pressed, up lifted, lt and rt pushed that way
 const act=i=>i===0?'sl':i===1||i===7?'dn':i===3?'rt':i===5?P.bal>0?'lt':'rt':i===8?ih.x-P.x-Math.tan(P.a)*wr(ih.s-P.s)>0?'lt':'rt':i===6?P.ttg>.45?'dn':'up':'up';
 const put=(i,c)=>{const g=i===0||i===8||i>2&&i<6?0:i<3?1:2;let x=innerWidth/2,y=innerHeight-(i===5&&innerHeight<560?38:96);if(TOUCH){spots();const s=$('st'),b=g===1?bj:bt;if(g){if(b)[x,y]=b}else if(s.style.display==='block'){x=parseFloat(s.style.left);y=parseFloat(s.style.top)-(i===5?0:118)}else{x=innerWidth*(innerWidth>innerHeight?.15:.25);y=innerHeight-(innerWidth>innerHeight?118:170)}}
   else if(kb.g!==g){kb.g=g;kb.textContent='';for(const k of KEY[g]){const b=document.createElement('kbd');b.textContent=k;b.className=['','o','y'][g];kb.append(b)}}e.className=(TOUCH?'':'keys ')+'g'+g+' '+c;e.style.transform='translate('+(x|0)+'px,'+(y|0)+'px)'};
 // the buttons come one by one in the very first run: Jump once you have steered, Trick after the first spin
 const show=(k,on)=>{const b=$(k);if(on&&b.style.display!=='flex'){b.style.display='flex';b.animate([{transform:'scale(0)'},{transform:'scale(1.15)',offset:.7},{transform:'none'}],{duration:320});spots();cls=''}};
 addEventListener('resize',()=>setTimeout(()=>cls='',120));
 // every frame: the slow part six times less often. While you wait at the top the rider leans with the hand
 return{f:()=>{if(!run&&cur<0||(tk=(tk+1)%6)===0){if(run){if(q(P.sx)>.25&&(st+=.1)>.6)won(0,2);if(TOUCH&&runs<2){show('jump',N[0]>1||t>2||cur===1);show('trick',N[2]>0&&t>9||t>25)}}let i=need();if(i>=0&&!open(i))i=-1;
   // on an empty stretch a piece comes up beside your way to learn it by, until the hand has been seen twice
   if(run&&i<0&&N[7]<2&&S[8]<2&&t>it&&rd>3&&SC.left>12&&!P.air&&!P.fall&&!P.grind&&!CB.live){const l=spd()*2.3;if(hzAdd(P.x+Math.tan(P.a)*l+(P.x<mid(P.s)?-4.4:4.4),P.s+l,0))it=t+6}
   if(i<0&&!P.fall&&(cur===8?N[7]<2&&!P.grind&&!P.press&&P.air<.25&&t-up<1.6&&wr(ih.s-P.s)>1&&q(ix)<.5:t-up<.7))i=cur;if(UI.pp&&i!==5)i=-1;const c=i<0?'':act(i);
   if(i!==cur){cur=i;up=t;if(i>=0)S[i]++;e.style.opacity=+(i>=0);wn.style.opacity=+(i===8)}if(i>=0&&c+i+TOUCH!==cls){cls=c+i+TOUCH;put(i,c)}}
   if(cur===0){const x=Math.sin(performance.now()*.0036);for(const m of sl)m.style.transform='translateX('+x*36+'px)';kb.className=x<0?'l':'r';if(!run)P.lean=x*.8}else if(sl.on)for(const m of sl)m.style.transform='';sl.on=cur===0;
   // the sign stands over the ice
   if(cur===8){at(ih);if(t-up>.5)ih.t=1;wn.style.transform='translate('+(ix+.5)*innerWidth+'px,'+(.5-iy)*innerHeight+'px)'}
   if(cur===1||cur===2){rd=ramp();rg.style.transform='scale('+(1+Math.min(1.5,rd<9?rd*1.1:0)).toFixed(3)+')'}},cur:()=>cur,N,S}})();
on('start',()=>coach.S.fill(0));
