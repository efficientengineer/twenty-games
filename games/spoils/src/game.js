const C = { ink: '#221C4A', sky: '#74D3EE', cream: '#FFF2D8', amber: '#FFB627', violet: '#8A63E8', red: '#FF2D55', wood: '#D98A3D', cliff: '#40367C', far: '#9FE3F5', sea: '#3E8FC4' };
const $ = id => document.getElementById(id), cv = $('c'), c = cv.getContext('2d');
const lerp = (a, b, t) => a + (b - a) * t, clamp = (v, a, b) => v < a ? a : v > b ? b : v, TAU = Math.PI * 2;
let save = { best: 0, kings: 0, days: 0, last: 0, daily: {}, mute: 0, shake: matchMedia('(prefers-reduced-motion:reduce)').matches ? 0 : 1 };
try { Object.assign(save, JSON.parse(localStorage.spoils || '{}')); } catch (e) {}
const store = () => { try { localStorage.spoils = JSON.stringify(save); } catch (e) {} };
const day = () => Math.floor((Date.now() - new Date().getTimezoneOffset() * 6e4) / 864e5) - 20810;
const NEED = [2, 6, 11, 17, 24, 32], TIP = { iron: 'Iron punches through', keg: 'Kegs go boom', hook: 'Hook pulls back', ice: 'Ice slips out', spring: 'Springs bounce back', balloon: 'Balloon flies straight' };
const unlocked = () => PARTS.filter((_, i) => save.kings >= NEED[i]);
const EMO = { stone: '⬜', wood: '🟫', brick: '🟪', crown: '👑', iron: '⚫', keg: '💥', hook: '🪝', ice: '🧊', spring: '🌀', balloon: '🎈' };

// ---------- sound
let ac, out, music, mlp, noise, lastThud = 0;
function audio() {
  if (ac) { if (ac.state === 'suspended') ac.resume(); return; }
  try { ac = new (window.AudioContext || window.webkitAudioContext)(); } catch (e) { return; }
  out = ac.createGain(); out.gain.value = save.mute ? 0 : .8; const cp = ac.createDynamicsCompressor(); out.connect(cp); cp.connect(ac.destination);
  mlp = ac.createBiquadFilter(); mlp.frequency.value = 2600; music = ac.createGain(); music.gain.value = .16; music.connect(mlp); mlp.connect(out);
  noise = ac.createBuffer(1, ac.sampleRate, ac.sampleRate); const d = noise.getChannelData(0); for (let i = 0; i < d.length; i++) d[i] = Math.random() * 2 - 1;
  nt = ac.currentTime + .1; setInterval(tune, 60);
}
function tone(type, f0, f1, t, vol, at = 0, to = out) {
  if (!ac) return; const o = ac.createOscillator(), g = ac.createGain(), s = ac.currentTime + at;
  o.type = type; o.frequency.setValueAtTime(f0, s); o.frequency.exponentialRampToValueAtTime(Math.max(20, f1), s + t);
  g.gain.setValueAtTime(vol, s); g.gain.exponentialRampToValueAtTime(.001, s + t); o.connect(g); g.connect(to); o.start(s); o.stop(s + t);
}
function hiss(f, q, t, vol, at = 0, type = 'bandpass', f1) {
  if (!ac) return; const b = ac.createBufferSource(), l = ac.createBiquadFilter(), g = ac.createGain(), s = ac.currentTime + at;
  b.buffer = noise; b.loop = true; l.type = type; l.frequency.setValueAtTime(f, s); if (f1) l.frequency.exponentialRampToValueAtTime(f1, s + t); l.Q.value = q;
  g.gain.setValueAtTime(vol, s); g.gain.exponentialRampToValueAtTime(.001, s + t); b.connect(l); l.connect(g); g.connect(out); b.start(s, Math.random()); b.stop(s + t);
}
const HIT = { wood: [420, 6], brick: [900, 1.5], stone: [260, 2], iron: [1500, 14], ice: [2600, 8], crown: [330, 3], keg: [240, 5], hook: [1300, 10], spring: [700, 9], balloon: [500, 2] };
const S = {
  thud(m, n) { if (!ac || ac.currentTime - lastThud < .035) return; lastThud = ac.currentTime; const [f, q] = HIT[m] || HIT.stone, v = clamp(n / 40, .04, .7); hiss(f * (.9 + Math.random() * .2), q, .08 + v * .15, v); tone('sine', 130 - v * 40, 45, .1 + v * .15, v * .9); },
  twang(p) { tone('triangle', 170 + p * 120, 70, .22, .45); tone('sawtooth', 340 + p * 240, 120, .1, .1); hiss(900, 1, .16, .25, 0, 'bandpass', 2600); },
  creak(p) { tone('square', 90 + p * 170, 80 + p * 175, .035, .035); },
  got(i) { const f = 440 * 2 ** ([0, 2, 4, 7, 9, 12, 14, 16][Math.min(i, 7)] / 12); tone('triangle', f, f, .28, .35); tone('sine', f * 2, f * 2, .18, .16, .03); },
  splash() { hiss(700, .8, .32, .3, 0, 'bandpass', 250); },
  boom() { hiss(900, .5, .7, .9, 0, 'lowpass', 60); tone('sine', 110, 28, .6, 1); },
  scream() { tone('sawtooth', 620, 210, .75, .16); tone('square', 640, 200, .75, .05); },
  fell() { [0, 4, 7, 12].forEach((n, i) => { const f = 330 * 2 ** (n / 12); tone('square', f, f, .22, .13, .12 + i * .085); tone('triangle', f / 2, f / 2, .3, .3, .12 + i * .085); }); },
  dry() { [0, -1, -2, -5].forEach((n, i) => { const f = 220 * 2 ** (n / 12); tone('sawtooth', f, f * (i > 2 ? .8 : .98), i > 2 ? .7 : .2, .16, i * .2); }); },
  ha() { for (let i = 0; i < 5; i++) tone('square', 420 - i * 25, 300 - i * 20, .09, .07, .9 + i * .14); },
  pick() { tone('triangle', 500, 700, .07, .25); }, poof() { hiss(500, .7, .12, .1); },
};
let nt = 0, beat = 0;
const LUTE = [0, 7, 12, 7, 3, 10, 12, 15, -2, 5, 10, 5, 0, 7, 10, 7], BASS = [0, 0, -2, 0];
function tune() {
  if (!ac || ac.state !== 'running') return;
  if (nt < ac.currentTime) nt = ac.currentTime + .05;
  while (nt < ac.currentTime + .2) {
    const at = nt - ac.currentTime, i = beat % 16, bar = (beat / 16 | 0) % 4, tr = [0, 0, 5, -2][bar];
    if (state !== 'pause') {
      if (i % 2 === 0 || bar === 3) { const f = 293.7 * 2 ** ((LUTE[i] + tr) / 12); tone('triangle', f, f, .3, .5, at, music); tone('sawtooth', f, f, .07, .12, at, music); }
      if (i % 8 === 0) tone('triangle', 73.4 * 2 ** ((tr + BASS[bar]) / 12), 73, .45, .9, at, music);
      if (last1() && i % 4 === 0) tone('sine', 95, 40, .16, 2.4, at, music);
    }
    beat++; nt += .145;
  }
}

// ---------- run
let sim, state = 'play', mode = 'free', log, lost, runNo = 0, freeze = 0, slow = 1, shake = 0, acc = 0, combo = 0, sinks = [], rise = 1, felt = 0, deadT = 0, slotPop = [0, 0, 0, 0, 0, 0], pend = [], newBest = 0, toast = null, said = {}, endT = 0;
const last1 = () => sim && state === 'play' && !sim.won && sim.cart.length <= 1;
function start(m) {
  mode = m || mode; runNo++;
  const first = !save.kings && runNo === 1;
  sim = new Sim(mode === 'day' ? 5000 + day() : first ? 7 : Math.random() * 1e6 | 0, { parts: mode === 'day' ? PARTS : unlocked() });
  state = 'play'; log = [[]]; lost = []; freeze = 0; slow = 1; combo = 0; sinks = []; pend = []; rise = 0; toast = null; newBest = 0; aim.on = 0; view(1);
  $('end').className = $('pp').className = 'card'; hud(); if (mlp) mlp.frequency.value = 2600;
}
function hud() { $('k').textContent = sim.felled; const b = mode === 'day' ? save.daily.d === day() ? save.daily.b : 0 : save.best; $('b').textContent = (mode === 'day' ? 'Daily ' : '') + (b ? 'Best ' + b : ''); }
function die() {
  state = 'dead'; deadT = 0; freeze = .4; S.dry(); S.ha(); if (mlp) mlp.frequency.value = 500;
  if (mode === 'day') { const d = day(); if (save.daily.d !== d) save.daily = { d, b: 0 }; if (sim.felled > save.daily.b) { newBest = 1; save.daily.b = sim.felled; } if (save.last !== d) { save.last = d; save.days++; } }
  else if (sim.felled > save.best) { save.best = sim.felled; newBest = 1; }
  store(); clearTimeout(endT); const no = runNo;
  endT = setTimeout(() => {
    if (no !== runNo) return;
    const k = sim.felled, wet = lost.filter(o => o.moat).length; $('e1').textContent = k + (k === 1 ? ' king' : ' kings') + (newBest && k ? ' · best!' : '');
    $('e2').textContent = sim.shots + ' fired, ' + (sim.gained || 0) + ' came back' + (wet ? ', ' + wet + ' sank' : '');
    const i = NEED.findIndex(n => save.kings < n); $('e3').innerHTML = mode === 'day' ? 'Days played: ' + save.days : i < 0 ? '' : 'New piece in ' + (NEED[i] - save.kings) + (NEED[i] - save.kings === 1 ? ' king' : ' kings') + '<div class="bar"><i style="width:' + 100 * (save.kings - (NEED[i - 1] || 0)) / (NEED[i] - (NEED[i - 1] || 0)) + '%"></i></div>';
    $('mode').textContent = mode === 'day' ? 'Endless' : 'Daily'; $('txt').style.display = 'none'; $('share').textContent = 'Share'; $('end').className = 'card on'; hud();
  }, 900);
}
function shareText() { return 'Spoils' + (mode === 'day' ? ' daily ' + day() : '') + ': ' + sim.felled + ' 👑\n' + log.map((r, i) => r.map(m => EMO[m]).join('') + (i < sim.felled ? '➡️👑' : '💧')).slice(-12).join('\n'); }
async function share() {
  const t = shareText();
  try { if (navigator.share && matchMedia('(pointer:coarse)').matches) { await navigator.share({ text: t }); return; } } catch (e) { if (e.name === 'AbortError') return; }
  try { await navigator.clipboard.writeText(t); $('share').textContent = 'Copied'; } catch (e) { const x = $('txt'); x.value = t; x.style.display = 'block'; x.select(); }
}

// ---------- view
let W, H, R, Z = 30, tz = 30, ox = 0, oy = 0, slotS, slotY, slotX;
function size() { R = Math.min(devicePixelRatio || 1, 2); W = innerWidth; H = innerHeight; cv.width = W * R; cv.height = H * R; if (sim) view(1); }
const BOT = () => H > W ? clamp(H * .24, 120, 230) : clamp(H * .22, 84, 210);
function view(snap) {
  const p = sim.plan, right = BX + p.bw + .1, top = Math.max(...p.items.map(i => i[2] + i[4] / 2)) + 1.6, bot = BOT();
  tz = Math.min(W / (right + 1.95), (H - bot - (H > W ? 90 : 14)) / Math.max(top, 9.5)); if (snap) Z = tz;
  slotS = H > W ? clamp((W - 20) / 6.45, 44, 84) : clamp(bot * .52, 40, 74);
}
function cam(dt) {
  Z = lerp(Z, tz, 1 - Math.exp(-dt * 6)); const bot = BOT(), ww = (BX + sim.plan.bw + 2.05) * Z;
  ox = Math.max(1.95 * Z, (W - ww) / 2 + 1.95 * Z); oy = H - bot; slotX = H > W ? (W - slotS * 6.4) / 2 : Math.max(10, ox - 1.7 * Z); slotY = oy + Z * 1.5 + (bot - Z * 1.5 - slotS) * .3;
}
const X = x => ox + x * Z, Y = y => oy - y * Z;

// ---------- input
const aim = { on: 0, x0: 0, y0: 0, dx: 0, dy: 0, p: 0, a: 0, key: 0, slot: -1, path: [], hit: null, tick: 0 };
const FULL = () => clamp(Math.min(W, H) * .3, 95, 150);
function setAim(dx, dy) {
  aim.dx = dx; aim.dy = dy; const l = Math.hypot(dx, dy); aim.p = clamp(l / FULL(), 0, 1);
  if (l > 12) aim.a = clamp(Math.atan2(dy, -dx), -.45, 1.5);
  const t = aim.p * 12 | 0; if (t !== aim.tick) { aim.tick = t; S.creak(aim.p); }
}
const vel = () => { const v = VMAX * (.35 + .65 * aim.p); return [v * Math.cos(aim.a), v * Math.sin(aim.a)]; };
function slotAt(x, y) { if (y < slotY - 8 || y > slotY + slotS + 10) return -1; const i = Math.floor((x - slotX) / (slotS * 1.08)); return i >= 0 && i < sim.cart.length ? i : -1; }
function choose(i) { if (i > 0 && i < sim.cart.length) { sim.cart.unshift(sim.cart.splice(i, 1)[0]); slotPop[0] = 1; S.pick(); } }
function shoot() {
  const [vx, vy] = vel(), m = sim.cart[0] && sim.cart[0].mat, o = sim.fire(vx, vy); if (!o) return;
  log[log.length - 1].push(m); combo = 0; S.twang(aim.p); if (m === 'crown') S.scream(); kick = 1; o.trail = [];
}
let kick = 0;
cv.addEventListener('pointerdown', e => {
  audio(); if (state === 'dead') { if (deadT > .9) start(); return; } if (state !== 'play' || aim.on) return;
  try { cv.setPointerCapture(e.pointerId); } catch (_) {}
  aim.on = 1; aim.id = e.pointerId; aim.key = 0; aim.x0 = e.clientX; aim.y0 = e.clientY; aim.slot = slotAt(e.clientX, e.clientY); setAim(0, 0);
});
cv.addEventListener('pointermove', e => { if (aim.on && e.pointerId === aim.id) setAim(e.clientX - aim.x0, e.clientY - aim.y0); });
cv.addEventListener('pointerup', e => {
  if (!aim.on || e.pointerId !== aim.id) return; aim.on = 0;
  if (Math.hypot(aim.dx, aim.dy) < 16) { if (aim.slot > 0) choose(aim.slot); return; }
  shoot();
});
cv.addEventListener('pointercancel', () => aim.on = 0);
addEventListener('contextmenu', e => e.preventDefault());
const keys = {};
addEventListener('keydown', e => {
  const k = e.key; if (k === 'Tab') return; audio();
  if (e.target.tagName === 'BUTTON' && (k === 'Enter' || k === ' ')) return;
  if (k === 'm' || k === 'M') $('mute').click(); else if (k === 'p' || k === 'P' || k === 'Escape') $('pause').click(); else if (k === 'r' || k === 'R') start();
  else if (k === ' ' || k === 'Enter') { e.preventDefault(); if (e.repeat) return; if (state === 'dead') { if (deadT > .9) start(); } else if (state === 'pause') $('go').click(); else { if (aim.key) shoot(); else { aim.key = 1; aim.p = .9; aim.a = .3; } } }
  else if (k >= '1' && k <= '6') choose(k - 1);
  else if (k.startsWith('Arrow')) { e.preventDefault(); keys[k] = 1; if (!aim.key) { aim.key = 1; aim.p = .9; aim.a = .3; } }
});
addEventListener('keyup', e => keys[e.key] = 0);
const ICO = { snd: '<path d="M4 10h5l6-5v18l-6-5H4z" fill="#221C4A"/>', on: '<path d="M19 9q4 5 0 10M22 6q7 8 0 16" fill="none" stroke="#221C4A" stroke-width="2.6" stroke-linecap="round"/>', off: '<path d="M19 10l7 8M26 10l-7 8" stroke="#221C4A" stroke-width="3" stroke-linecap="round"/>' };
const icons = () => { $('mute').innerHTML = '<svg viewBox="0 0 28 28">' + ICO.snd + (save.mute ? ICO.off : ICO.on) + '</svg>'; $('pause').innerHTML = '<svg viewBox="0 0 28 28"><path d="M8 5v18M20 5v18" stroke="#221C4A" stroke-width="6"/></svg>'; $('shake').textContent = save.shake ? 'Shake on' : 'Shake off'; };
$('mute').onclick = () => { save.mute ^= 1; store(); icons(); audio(); if (out) out.gain.value = save.mute ? 0 : .8; $('mute').blur(); };
function pause(on) { if (on && state === 'play') { state = 'pause'; aim.on = 0; $('p2').textContent = 'Best ' + save.best + ' · ' + save.kings + ' kings felled'; $('mode2').textContent = mode === 'day' ? 'Endless' : 'Daily'; $('pp').className = 'card on'; } else if (!on && state === 'pause') { state = 'play'; $('pp').className = 'card'; } }
$('pause').onclick = () => { pause(state !== 'pause'); $('pause').blur(); };
$('go').onclick = () => pause(0); $('re').onclick = $('again').onclick = () => start();
$('mode').onclick = $('mode2').onclick = () => start(mode === 'day' ? 'free' : 'day');
$('shake').onclick = () => { save.shake ^= 1; store(); icons(); }; $('share').onclick = share;
document.addEventListener('visibilitychange', () => { if (document.hidden) { pause(1); if (ac) ac.suspend(); } else if (ac) ac.resume(); });
addEventListener('resize', size);

// ---------- effects, pooled
const FX = Array.from({ length: 180 }, () => ({ t: 0 })); let fi = 0;
function puff(x, y, col, n, sp, sz, up = 0) { for (let i = 0; i < n; i++) { const p = FX[fi = (fi + 1) % FX.length], a = Math.random() * TAU, v = sp * (.3 + Math.random() * .7); p.x = x; p.y = y; p.vx = Math.cos(a) * v; p.vy = Math.sin(a) * v + up; p.t = p.l = .3 + Math.random() * .4; p.s = sz * (.5 + Math.random()); p.c = col; } }
const COL = { wood: C.wood, brick: C.violet, stone: C.cream, crown: C.amber, iron: '#6A6796', keg: C.wood, hook: C.cream, ice: '#E4FAFF', spring: C.amber, balloon: C.violet };
const bump = s => { if (save.shake) shake = Math.max(shake, s); };
function events() {
  for (const e of sim.ev) {
    if (e.k === 'thud') { S.thud(e.mat, e.n); if (e.shot) { puff(e.x, e.y, COL[e.mat], clamp(e.n / 3 | 0, 2, 12), 4, .16, 2); if (e.n > 12 && freeze <= 0) { freeze = clamp(e.n / 500, .03, .08); bump(e.n / 90); } } }
    else if (e.k === 'got') { if (e.full) { puff(e.x, .3, COL[e.o.mat], 5, 3, .15, 3); S.poof(); } else { const i = sim.cart.length - 1; S.got(combo++); puff(e.x, .4, C.cream, 6 + combo * 2, 4 + combo * .5, .16, 4); pend.push({ o: e.o, x: e.x, y: e.y, a: e.o.b.getAngle(), t: 0, c: sim.cart[i] }); } }
    else if (e.k === 'splash') { S.splash(); puff(e.x, -.4, C.far, 8, 4, .18, 6); }
    else if (e.k === 'lost') { if (lost.length < 40) lost.push({ mat: e.o.mat, w: e.o.w, h: e.o.h, moat: e.x < MR + .6 }); }
    else if (e.k === 'crumble') { puff(e.x, e.y, COL[e.o.mat], 7, 2.5, .2); S.poof(); }
    else if (e.k === 'split') { puff(e.x, e.y, C.violet, 10, 5, .16, 2); }
    else if (e.k === 'yank') { S.twang(.3); puff(e.x, e.y, C.cream, 6, 4, .12); }
    else if (e.k === 'boom') { S.boom(); bump(.45); freeze = .07; puff(e.x, e.y, C.amber, 26, 11, .34); puff(e.x, e.y, C.cream, 14, 7, .3); }
    else if (e.k === 'felled') { S.scream(); S.fell(); freeze = .13; slow = .3; felt = 1; bump(.3); save.kings++; store(); hud(); const n = NEED.indexOf(save.kings); if (n >= 0 && mode === 'free') { sim.parts = unlocked(); said.next = PARTS[n]; } const k = sim.crown.dead ? null : sim.crown.b.getPosition(); if (k) puff(k.x, k.y, C.amber, 20, 8, .22, 3); }
    else if (e.k === 'dry') die();
  }
  sim.ev.length = 0;
}
// castle swap: old one sinks, new one rises
function hookNext() {
  const old = sim.next;
  return function () {
    for (const o of this.objs) { const p = o.b.getPosition(); sinks.push({ mat: o.mat, w: o.w, h: o.h, x: p.x, y: p.y, a: o.b.getAngle(), t: 0 }); if (o === this.crown) pend.push({ o, x: p.x, y: p.y, a: o.b.getAngle(), t: 0 }); }
    old.call(this); if (pend.length) pend[pend.length - 1].c = this.cart[0];
    rise = 0; log.push([]); lost = []; view(); if (said.next) { toast = { m: said.next, t: 0 }; said.next = 0; }
  };
}
Sim.prototype.next = (n => function () { sim.next = n; const f = hookNext(); delete sim.next; f.call(this); })(Sim.prototype.next);

// ---------- drawing
function piece(m, w, h, o) {   // unit = world metre, y down, centred
  const a = w / 2, b = h / 2, L = 2.2 / Z; c.lineWidth = L; c.lineJoin = 'round'; c.strokeStyle = C.ink;
  const box = f => { c.fillStyle = f; c.fillRect(-a, -b, w, h); };
  const line = (...p) => { c.beginPath(); for (let i = 0; i < p.length; i += 4) { c.moveTo(p[i], p[i + 1]); c.lineTo(p[i + 2], p[i + 3]); } c.stroke(); };
  if (m === 'balloon') { const r = Math.max(a, b); c.fillStyle = C.violet; c.beginPath(); c.ellipse(0, -r * .1, r * .95, r * 1.08, 0, 0, TAU); c.fill(); c.stroke(); c.fillStyle = C.cream; c.beginPath(); c.ellipse(-r * .35, -r * .5, r * .16, r * .28, .5, 0, TAU); c.fill(); line(0, r, 0, r * 1.35); return; }
  if (m === 'wood') { box(C.wood); c.lineWidth = L * .55; if (w > h) line(-a * .85, -b * .25, a * .5, -b * .25, -a * .4, b * .35, a * .85, b * .35); else line(-a * .25, -b * .85, -a * .25, b * .5, a * .35, -b * .4, a * .35, b * .85); }
  else if (m === 'brick') { box(C.violet); c.lineWidth = L * .7; c.strokeStyle = C.cream; c.beginPath(); const n = Math.max(1, Math.round(h / .27)), k = Math.max(1, Math.round(w / .5)); for (let i = 0; i < n; i++) { const y = -b + h * i / n; if (i) { c.moveTo(-a, y); c.lineTo(a, y); } for (let j = 0; j <= k; j++) { const x = -a + w * (j + (i % 2 ? .5 : 0)) / k; if (x > -a + .04 && x < a - .04) { c.moveTo(x, y); c.lineTo(x, y + h / n); } } } c.stroke(); }
  else if (m === 'iron') { box('#6A6796'); c.fillStyle = C.ink; const d = Math.min(w, h) * .1; for (const i of [-1, 1]) for (const j of [-1, 1]) c.fillRect(i * (a - d * 2) - d / 2, j * (b - d * 2) - d / 2, d, d); c.fillStyle = '#A9A6CC'; c.fillRect(-a * .5, -b * .5, w * .5, h * .14); }
  else if (m === 'ice') { box('#D9F7FF'); c.strokeStyle = C.sky; c.lineWidth = L * 1.6; const q = Math.min(a, b) * .6; line(-a * .5 - q * .4, q, -a * .5 + q * .6, -q, a * .3 - q * .4, q, a * .3 + q * .6, -q); }
  else if (m === 'keg') { box(C.wood); c.fillStyle = C.ink; c.fillRect(-a, -b * .72, w, h * .13); c.fillRect(-a, b * .5, w, h * .13); const r = Math.min(a, b) * .42; c.beginPath(); for (let i = 0; i < 16; i++) { const t = i * TAU / 16, q = i % 2 ? r * .5 : r * 1.15; c.lineTo(Math.cos(t) * q, Math.sin(t) * q); } c.fillStyle = C.amber; c.fill(); }
  else if (m === 'hook') { box(C.cream); const r = Math.min(a, b) * .42; c.lineWidth = L * 1.8; c.beginPath(); c.moveTo(r * .9, -r * 1.4); c.lineTo(r * .9, r * .3); c.arc(0, r * .3, r * .9, 0, Math.PI); c.lineTo(-r * 1.4, r * .1); c.stroke(); }
  else if (m === 'spring') { box(C.amber); c.lineWidth = L * 1.5; c.beginPath(); for (let i = 0; i <= 5; i++) c.lineTo((i % 2 ? .6 : -.6) * a, -b * .75 + h * .75 * i / 5); c.stroke(); }
  else { box(C.cream); c.fillStyle = '#D9C9C4'; c.fillRect(-a, b - Math.min(h * .22, .14), w, Math.min(h * .22, .14)); if (w < .95 && h < .95 && w > .5) { c.fillStyle = C.ink; c.beginPath(); c.moveTo(-a * .4, b * .5); c.lineTo(-a * .4, -b * .1); c.arc(0, -b * .1, a * .4, Math.PI, 0); c.lineTo(a * .4, b * .5); c.fill(); c.strokeStyle = C.cream; c.lineWidth = L * .8; line(0, -b * .6, 0, b * .5); } else { c.lineWidth = L * .5; if (h > w) line(-a, -b * .3, a, -b * .3, -a, b * .3, a, b * .3); else line(-a * .35, -b, -a * .35, b, a * .35, -b, a * .35, b); } }
  c.strokeStyle = C.ink; c.lineWidth = L; c.strokeRect(-a, -b, w, h);
}
function king(w, mood, lx, ly, t) {   // calm, fear, scream, laugh
  const a = w / 2, L = 2.4 / Z; c.lineJoin = 'round'; c.lineWidth = L; c.strokeStyle = C.ink;
  c.fillStyle = C.amber; c.beginPath(); c.moveTo(-a * .9, -a * .95); c.lineTo(-a, -a * 1.75); c.lineTo(-a * .45, -a * 1.3); c.lineTo(0, -a * 1.95); c.lineTo(a * .45, -a * 1.3); c.lineTo(a, -a * 1.75); c.lineTo(a * .9, -a * .95); c.closePath(); c.fill(); c.stroke();
  c.fillStyle = '#FFD9B0'; c.fillRect(-a, -a, w, w); c.fillStyle = C.violet; c.fillRect(-a, a * .55, w, a * .45); c.strokeRect(-a, -a, w, w);
  const big = mood === 'scream' ? .34 : mood === 'fear' ? .3 : .24, e = a * big;
  for (const s of [-1, 1]) {
    const x = s * a * .42, y = -a * .4;
    if (mood === 'laugh') { c.beginPath(); c.arc(x, y + e * .4, e, Math.PI, 0); c.stroke(); continue; }
    c.fillStyle = '#fff'; c.beginPath(); c.arc(x, y, e, 0, TAU); c.fill(); c.lineWidth = L * .7; c.stroke(); c.fillStyle = C.ink; c.beginPath(); c.arc(x + lx * e * .5, y + ly * e * .5, e * .48, 0, TAU); c.fill(); c.lineWidth = L;
  }
  c.fillStyle = C.ink; c.beginPath();
  if (mood === 'scream') c.ellipse(0, a * .3, a * .26, a * .34, 0, 0, TAU); else if (mood === 'laugh') { c.arc(0, a * .05, a * .42 + Math.sin(t * 22) * a * .05, 0, Math.PI); } else if (mood === 'fear') c.rect(-a * .3, a * .2 + Math.sin(t * 40) * a * .03, a * .6, a * .14); else { c.moveTo(-a * .7, a * .22); c.quadraticCurveTo(-a * .3, -a * .12, 0, a * .1); c.quadraticCurveTo(a * .3, -a * .12, a * .7, a * .22); c.quadraticCurveTo(a * .3, a * .34, 0, a * .2); c.quadraticCurveTo(-a * .3, a * .34, -a * .7, a * .22); }
  c.fill();
}
let clock = 0;
function put(m, x, y, a, w, h, sc = 1, mood, halo) {
  c.save(); c.translate(X(x), Y(y)); c.rotate(-a); c.scale(Z * sc, Z * sc);
  if (halo) { c.lineWidth = halo / Z; c.strokeStyle = C.cream; c.lineJoin = 'round'; c.strokeRect(-w / 2, -h / 2, w, h); }
  if (m === 'crown') king(w, mood || 'calm', -.6, .4, clock); else piece(m, w, h); c.restore();
}
function ground() {
  const p = sim.plan, d = H;
  // hills
  c.fillStyle = C.far; c.beginPath(); c.moveTo(0, H); const hy = Y(3.2);
  for (let i = 0; i <= 24; i++) c.lineTo(W * i / 24, hy - Math.sin(i * .55 + 1) * Z * 1.1 - Math.sin(i * 1.3) * Z * .4); c.lineTo(W, H); c.fill();
  c.fillStyle = C.cream; c.beginPath(); c.arc(W * .3, clamp(Y(9), H * .16, H * .3), Z * 1.1, 0, TAU); c.fill();
  c.fillStyle = '#C9F1FB'; for (let i = 0; i < 4; i++) { const w = Z * (2.2 + i % 2), x = ((i * .37 + clock * .004 * (1 + i % 2)) % 1.3 - .15) * W, y = H > W ? 110 + i * (oy - 420 > 0 ? (oy - 420) / 4 + 20 : 20) : H * (.12 + .13 * i); c.beginPath(); c.roundRect(x, y, w, Z * .55, Z * .28); c.roundRect(x + w * .22, y - Z * .35, w * .5, Z * .7, Z * .35); c.fill(); }
  // cliff behind the keep
  const L = BX + p.bw; c.fillStyle = C.cliff; c.beginPath(); c.moveTo(X(BX + p.gx), H); c.lineTo(X(BX + p.gx), Y(BY + p.ph)); c.lineTo(X(L), Y(BY + p.ph)); c.lineTo(X(L + .25), Y(p.top)); c.lineTo(X(L + 1.4), Y(p.top + .2)); c.lineTo(X(L + 2), Y(p.top + 1.1)); c.lineTo(X(L + 5), Y(p.top + 1.6)); c.lineTo(W + X(L + 30), Y(p.top + 3)); c.lineTo(W + X(L + 30), H); c.fill();
  c.strokeStyle = C.ink; c.lineWidth = 2; c.globalAlpha = .35; c.beginPath(); for (let y = BY + p.ph + 1; y < p.top; y += 1.1) { c.moveTo(X(L + .3), Y(y)); c.lineTo(X(L + .9), Y(y + .3)); } c.stroke(); c.globalAlpha = 1;
  // moat
  c.fillStyle = C.sea; c.fillRect(X(ML) - 1, Y(-.4), (MR - ML) * Z + 2, Z * 1.1); c.strokeStyle = C.cream; c.lineWidth = 3; c.beginPath();
  for (let i = 0; i <= 10; i++) c.lineTo(X(lerp(ML, MR, i / 10)), Y(-.4 + Math.sin(i * 1.2 + clock * 3) * .06)); c.stroke();
}
function front() {
  const p = sim.plan; c.fillStyle = C.ink; c.fillRect(0, Y(0), X(ML), H); c.fillRect(0, Y(-1.35), W, H);
  c.beginPath(); c.moveTo(X(MR), H); c.lineTo(X(MR), Y(.35)); c.lineTo(X(MR + .9), Y(.6)); c.lineTo(X(BX), Y(BY)); c.lineTo(X(BX + p.gx), Y(BY)); c.lineTo(X(BX + p.gx), Y(BY + p.ph)); c.lineTo(X(BX + p.gx) + 5, Y(BY + p.ph)); c.lineTo(X(BX + p.gx) + 5, Y(BY) + 6); c.lineTo(W, Y(BY) + 6); c.lineTo(W, H); c.fill();
}
function sling(px, py, pulling) {
  const bx = X(SX), by = Y(SY); c.lineCap = 'round'; c.strokeStyle = C.ink; c.lineWidth = Z * .24;
  c.beginPath(); c.moveTo(bx, Y(0)); c.lineTo(bx, Y(.75)); c.lineTo(bx + Z * .42, Y(1.75)); c.stroke();
  c.strokeStyle = last1() ? C.red : C.violet; c.lineWidth = Z * .13; c.beginPath(); c.moveTo(bx + Z * .42, Y(1.7)); c.lineTo(px, py); c.stroke();
  const m = sim.cart[0]; if (m && !sim.won) { c.save(); c.translate(px, py); const k = 1 + slotPop[0] * .25; c.scale(Z * k, Z * k); c.rotate(pulling ? -aim.a : 0); c.strokeStyle = C.cream; c.lineWidth = .2; c.lineJoin = 'round'; c.strokeRect(-m.w / 2, -m.h / 2, m.w, m.h); if (m.mat === 'crown') king(m.w, pulling ? 'scream' : 'fear', .7, -.3, clock); else piece(m.mat, m.w, m.h); c.restore(); }
  c.strokeStyle = C.ink; c.lineWidth = Z * .24; c.beginPath(); c.moveTo(bx, Y(.75)); c.lineTo(bx - Z * .42, Y(1.75)); c.stroke();
  c.strokeStyle = last1() ? C.red : C.violet; c.lineWidth = Z * .13; c.beginPath(); c.moveTo(bx - Z * .42, Y(1.7)); c.lineTo(px, py); c.stroke(); c.lineCap = 'butt';
}
function icon(m, x, y, s, mood) { const w = m.w, h = m.h, k = Math.min(s * 1.12, s / Math.max(w, h * (m.mat === 'crown' ? 1.4 : 1))), z = Z; c.save(); c.translate(x, y + (m.mat === 'crown' ? s * .14 : 0)); Z = k; c.scale(k, k); if (h > w * 1.5 || w > h * 1.5) c.rotate(h > w ? .6 : -.6); if (m.mat === 'crown') king(w, mood || 'fear', .6, -.5, clock); else piece(m.mat, w, h); c.restore(); Z = z; }
function cart() {
  for (let i = 0; i < CAP; i++) {
    const x = slotX + i * slotS * 1.08, y = slotY, m = sim.cart[i], danger = i === 0 && (last1() || state === 'dead');
    c.globalAlpha = m || danger ? 1 : .35; c.lineWidth = i ? 2 : 4; c.strokeStyle = danger ? C.red : i ? C.cliff : C.amber; if (danger) c.lineWidth = 4 + Math.sin(clock * 9) * 2;
    c.strokeRect(x + 3, y + 3, slotS - 6, slotS - 6); c.globalAlpha = 1;
    if (m && !pend.some(p => p.c === m)) icon(m, x + slotS / 2, y + slotS / 2, slotS * .66 * (1 + slotPop[i] * .3));
    slotPop[i] = Math.max(0, slotPop[i] - .07);
  }
}
function draw(dt) {
  c.setTransform(R, 0, 0, R, 0, 0); c.fillStyle = C.sky; c.fillRect(0, 0, W, H);
  if (shake > .002) { c.translate((Math.random() - .5) * shake * Z, (Math.random() - .5) * shake * Z); shake *= Math.exp(-dt * 9); }
  ground();
  for (const s of sinks) { s.t += dt * 2.4; put(s.mat, s.x, s.y - s.t * s.t * 7, s.a, s.w, s.h, 1, 'scream'); } while (sinks.length && sinks[0].t > 1.3) sinks.shift();
  const up = rise < 1 ? (1 - (1 - (1 - rise) ** 3)) * -9 : 0, demo = !save.kings && !sim.shots && !aim.on && !aim.key && state === 'play' && rise >= 1, dt0 = clock % 2.4 / 1.2, demoE = dt0 < 1 ? dt0 * dt0 * (3 - 2 * dt0) : dt0 < 1.7 ? 1 : 0, pull = (aim.on && aim.p > .08) || aim.key || demo;
  if (demo) { aim.p = demoE; aim.a = .33; }
  let kx = 0, scared = 0;
  if (!sim.crown.dead) { const v = sim.crown.b.getLinearVelocity(); scared = Math.abs(sim.crown.b.getAngle()) > .25 || v.x * v.x + v.y * v.y > 3; }
  for (const o of sim.objs) {
    const p = o.b.getPosition(); if (o.shot && o.trail) { o.trail.push(p.x, p.y); if (o.trail.length > 24) o.trail.splice(0, 2); if (!o.hit) for (let i = 0; i < o.trail.length; i += 4) { c.globalAlpha = i / 40; c.fillStyle = C.cream; const s = Z * .3 * i / 24; c.beginPath(); c.arc(X(o.trail[i]), Y(o.trail[i + 1]), s, 0, TAU); c.fill(); } c.globalAlpha = 1; }
    const hl = aim.hit === o && pull; const fade = o.shot && o.hit > 1 ? clamp((1.35 - o.hit) / .35, .3, 1) : 1;
    put(o.mat, p.x, p.y + (o.shot ? 0 : up), o.b.getAngle(), o.w, o.h, fade, o === sim.crown ? state === 'dead' ? 'laugh' : sim.won || scared ? 'scream' : pull ? 'fear' : 'calm' : 'scream', o.shot ? 6 : hl ? 9 : 0);
  }
  front();
  if (state === 'dead') {   // what the moat took, in red
    let n = 0; c.lineWidth = 3; c.strokeStyle = C.red; for (const l of lost) if (l.moat && n < 6) { const s = Z * .3, x = X(ML + .32 + (n % 3) * .43), y = Y(-.68 - (n / 3 | 0) * .43 + Math.sin(clock * 3 + n) * .05); c.strokeRect(x - s / 2, y - s / 2, s, s); c.beginPath(); c.moveTo(x - s / 4, y - s / 4); c.lineTo(x + s / 4, y + s / 4); c.moveTo(x + s / 4, y - s / 4); c.lineTo(x - s / 4, y + s / 4); c.stroke(); n++; }
    if (!sim.crown.dead && deadT > .4) { const p = sim.crown.b.getPosition(); c.fillStyle = C.ink; c.font = '900 ' + Z * .7 + 'px ui-rounded,"Trebuchet MS",sans-serif'; c.textAlign = 'center'; c.save(); c.translate(X(p.x) - Z * 1.5, Y(p.y + 1.5 + Math.abs(Math.sin(clock * 8)) * .15)); c.rotate(-.15); c.fillText('HA HA', 0, 0); c.restore(); }
  }
  // sling and aim
  const reach = 1.25 * Z * aim.p, px = X(SX) - (pull ? Math.cos(aim.a) * reach : 0) + kick * Z * .5 * Math.sin(kick * 14), py = Y(SY) + (pull ? Math.sin(aim.a) * reach : 0); kick = Math.max(0, kick - dt * 3.5);
  aim.hit = null;
  if (pull && sim.cart.length && !sim.won && state !== 'dead' && (aim.key || demo && demoE > .3 || Math.hypot(aim.dx, aim.dy) >= 16)) {
    const [vx, vy] = vel(); aim.path.length = 0; const t = sim.trace(vx, vy, Math.min(sim.cart[0].w, sim.cart[0].h) / 2, aim.path); aim.hit = t.o;
    c.fillStyle = C.cream; c.strokeStyle = C.ink; c.lineWidth = 1.5; for (let i = 8, n = 0; i < aim.path.length; i += 6, n++) { const r = Math.max(2.2, 4.6 - n * .06); c.beginPath(); c.arc(X(aim.path[i]), Y(aim.path[i + 1]), r, 0, TAU); c.fill(); c.stroke(); }
    c.lineWidth = 7; c.strokeStyle = C.ink; c.beginPath(); c.arc(X(t.x), Y(t.y), Z * .36, 0, TAU); c.stroke(); c.lineWidth = 3.5; c.strokeStyle = C.cream; c.stroke();
  }
  sling(px, py, pull);
  if (demo) { const x = X(3.4) - demoE * FULL(), y = Y(5.2) + demoE * FULL() * .34; c.fillStyle = C.cream; c.strokeStyle = C.ink; c.lineWidth = 3; c.globalAlpha = .5; c.beginPath(); c.moveTo(X(3.4), Y(5.2)); c.lineTo(x, y); c.stroke(); c.globalAlpha = 1; c.beginPath(); c.arc(x, y, 20 - demoE * 4, 0, TAU); c.fill(); c.stroke(); }
  cart();
  for (const p of FX) if (p.t > 0) { p.t -= dt; p.vy -= 14 * dt; p.x += p.vx * dt; p.y += p.vy * dt; const s = p.s * Z * Math.min(1, p.t / p.l * 1.6); c.fillStyle = p.c; c.fillRect(X(p.x) - s / 2, Y(p.y) - s / 2, s, s); }
  for (const p of pend) {   // spoils hop into the cart
    p.t += dt * 2.6; const i = sim.cart.indexOf(p.c), t = Math.min(1, p.t), e = t * t * (3 - 2 * t), tx = slotX + Math.max(i, 0) * slotS * 1.08 + slotS / 2, ty = slotY + slotS / 2;
    c.save(); c.translate(lerp(X(p.x), tx, e), lerp(Y(p.y), ty, e) - Math.sin(t * Math.PI) * Z * 2.2); c.rotate(-p.a + t * 6); const k = Z * (1 + Math.sin(t * Math.PI) * .4); c.scale(k, k); c.lineWidth = .2; c.strokeStyle = C.cream; c.strokeRect(-p.o.w / 2, -p.o.h / 2, p.o.w, p.o.h); if (p.o.mat === 'crown') king(p.o.w, 'scream', 0, 0, clock); else piece(p.o.mat, p.o.w, p.o.h); c.restore(); if (p.t >= 1 && i >= 0) slotPop[i] = 1;
  }
  pend = pend.length && pend.some(p => p.t >= 1) ? pend.filter(p => p.t < 1) : pend;
  if (toast) { toast.t += dt; const a = clamp(Math.min(toast.t * 5, 3.4 - toast.t), 0, 1), y = Math.min(H * .2, Y(9)); c.globalAlpha = a; c.font = '900 ' + clamp(W * .055, 18, 28) + 'px ui-rounded,"Trebuchet MS",sans-serif'; c.textAlign = 'center'; const tw = c.measureText(TIP[toast.m]).width + 74, x = W / 2; c.fillStyle = C.cream; c.strokeStyle = C.ink; c.lineWidth = 3; c.beginPath(); c.roundRect(x - tw / 2, y - 28, tw, 56, 12); c.fill(); c.stroke(); icon({ mat: toast.m, w: .7, h: .7 }, x - tw / 2 + 32, y, 32); c.fillStyle = C.ink; c.fillText(TIP[toast.m], x + 20, y + 8); c.globalAlpha = 1; if (toast.t > 3.4) toast = null; }
}
let pt = 0;
function frame(ts) {
  requestAnimationFrame(frame); const dt = Math.min(.05, (ts - pt) / 1000 || 0); pt = ts;
  if (state !== 'pause') {
    clock += dt; rise = Math.min(1, rise + dt * 2.2);
    if (state === 'dead') deadT += dt;
    if (aim.key) { aim.a = clamp(aim.a + ((keys.ArrowUp || 0) - (keys.ArrowDown || 0)) * dt * .9, -.45, 1.5); aim.p = clamp(aim.p + ((keys.ArrowRight || 0) - (keys.ArrowLeft || 0)) * dt * .7, .05, 1); }
    if (state === 'play') sim.prep();
    if (freeze > 0) freeze -= dt; else {
      slow = Math.min(1, slow + dt * (sim.won ? .7 : 3)); if (state !== 'dead') acc += dt * slow;
      while (acc >= DT) { acc -= DT; sim.step(); if (sim.ev.length) { events(); if (freeze > 0 || state === 'dead') { acc = 0; break; } } }
    }
  }
  cam(dt); draw(state === 'pause' ? 0 : dt);
}
icons(); size(); start('free'); size(); requestAnimationFrame(frame);
