#!/bin/sh
# joins src/ into ../index.html
cd "$(dirname "$0")" && node -e "
const f=require('fs'),r=n=>f.readFileSync(n,'utf8');let h=r('shell.html');
for(const [k,n] of [['/*PLANCK*/','planck.min.js'],['/*SIM*/','sim.js'],['/*GAME*/','game.js']])h=h.split(k).join(r(n));
f.writeFileSync('../index.html',h);console.log(h.length)"
