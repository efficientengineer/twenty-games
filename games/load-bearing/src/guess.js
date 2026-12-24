// does the on-screen warning tell the truth? node src/guess.js
const { BOT } = require('./bots.js'), { makeSim, rng } = require('./core.js'); const opt = eval('(' + (process.argv[2] || '{}') + ')'); let c = [[0, 0], [0, 0]];
for (let i = 1; i < 80; i++) { const s = makeSim(i, opt), r = rng(i); while (!s.over && s.drops < 200) { const x = BOT[i % 2 ? 'top' : 'random'](s, r), g = s.guess(x); s.drop(x); let n = 0, f = null; while (!s.over && n++ < 240) { s.step(); s.ev.length = 0; if (g.p.gone) f = 1; if (n > 25 && !s.busy()) break; } c[+(g.load > g.p.S)][+!!f]++; } }
console.log('said hold: held', c[0][0], 'broke', c[0][1], '| said break: held', c[1][0], 'broke', c[1][1]);
