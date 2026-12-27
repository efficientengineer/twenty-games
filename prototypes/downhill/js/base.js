const $=i=>document.getElementById(i),clamp=(x,a,b)=>x<a?a:x>b?b:x,lerp=(a,b,t)=>a+(b-a)*t;let TOUCH=matchMedia('(pointer:coarse)').matches||/touch/.test(location.search);
const EV={},on=(n,f)=>{(EV[n]??=[]).push(f)},emit=(n,d={})=>{const a=EV[n];if(a)for(const f of a)f(d)};
const sto=(k,v)=>{try{if(v===undefined)return JSON.parse(localStorage.getItem(k));localStorage.setItem(k,JSON.stringify(v))}catch{}return null};
