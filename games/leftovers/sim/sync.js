// copies engine.js into index.html between the markers
const fs=require('fs'),d=__dirname;let h=fs.readFileSync(d+'/../index.html','utf8');const e=fs.readFileSync(d+'/engine.js','utf8').split('\n').filter(l=>!l.startsWith("if(typeof module")).join('\n');
const a=h.indexOf('/*ENGINE*/')+10,b=h.indexOf('/*END*/');fs.writeFileSync(d+'/../index.html',h.slice(0,a)+'\n'+e+h.slice(b));
