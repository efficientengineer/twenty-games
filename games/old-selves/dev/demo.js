const {C}=require('./bots.js');const g=C.newGame(7,0);for(const i of [84,150,250,350,450,520])console.log(i,g.selves.map(s=>[s.hx[i]|0,s.hy[i]|0]));
