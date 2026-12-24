const P=require('./proto.js');const B=P.B
// schedule: lineup sizes; each plays down to `min` faces
const fs=require('fs');let src=fs.readFileSync(__dirname+'/proto.js','utf8')
src=src.replace("while(s.f.length<o.n)s.f.push(face(o))","{const n=o.sched[Math.min(++s.L,o.sched.length-1)];while(s.f.length<n)s.f.push(face(o))}").replace("round:0}","round:0,L:0}")
const mod={exports:{}};new Function('module','require','__dirname',src.replace('require.main===module','0')+';module.exports.table=table')(mod,require,__dirname)
const T=mod.exports.table
const base={n:5,v:3,min:3,refill:1,max:60,pool:3,cap:5,econ:1,pay:m=>m,sc:m=>1+m}
const V={'5,4,3 min2':{sched:[5,4,3],min:2},'5,4,3,2 min2':{sched:[5,4,3,2],min:2},'5,4,3,2 min2 cap4 v4':{sched:[5,4,3,2],min:2,cap:4,v:4},
'5,4,3 min2 pay m-1':{sched:[5,4,3],min:2,pay:m=>Math.max(0,m-1)},
'5,4,3 min2 pool2 cap3':{sched:[5,4,3],min:2,pool:2,cap:3}}
for(const k in V)T(k,{...base,...V[k]},+process.argv[2]||400)
