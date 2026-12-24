const L = 10, G = 20, CLIMB = 0.5, SHIPX = 7, EDGE = 22, FLICK = 0.5, MAXA = 1.3
const RAD = Math.PI / 180
const VEH = {
  car: { v: 14, w: 1.8 }, bus: { v: 11, w: 3.4 }, truck: { v: 9.4, w: 2.8 }, bike: { v: 18, w: 1.2 }, amb: { v: 12.5, w: 2.4 },
}
const SHIP = { dinghy: 2.2, tug: 3.6, sloop: 5.2, clipper: 9, tanker: 4.6, blimp: 0 }
const CEIL = 0.72, BRIDGES = {
  plain: { up: 46, dn: 40, kup: 9, kdn: 5, flick: 0.5 },
  spring: { up: 52, dn: 42, kup: 11, kdn: 6, flick: 0.9 },
  feather: { up: 46, dn: 25, kup: 9, kdn: 8, flick: 0.5 },
}
const win = s => s.k === 'tanker' ? 0.75 : 0.28

function rng(s) { return () => { s |= 0; s = s + 0x6D2B79F5 | 0; let t = Math.imul(s ^ s >>> 15, 1 | s); t = t + Math.imul(t ^ t >>> 7, 61 | t) ^ t; return ((t ^ t >>> 14) >>> 0) / 4294967296 } }
const need = h => Math.min(Math.atan(h / SHIPX), Math.acos(SHIPX / L))
// predicted flight for a static bridge at angle a: landing x, apex, ok
const F = { v: FLICK }
const P = { x: 0, vx: 0, vy: 0, h: 0, land: 0, apex: 0, stall: false, ok: false }
function predict(v, a, w = 0, s = 0) {
  const e = v * v - 2 * G * CLIMB * (L - s) * Math.sin(a)
  P.stall = e < 0.5
  const u = Math.sqrt(Math.max(e, 0)), n = Math.max(0, w) * L * F.v
  P.x = L * Math.cos(a); P.h = L * Math.sin(a)
  P.vx = u * Math.cos(a) - n * Math.sin(a); P.vy = u * Math.sin(a) + n * Math.cos(a)
  const t = (P.vy + Math.sqrt(P.vy * P.vy + 2 * G * P.h)) / G
  P.land = P.x + P.vx * t; P.apex = P.h + (P.vy > 0 ? P.vy * P.vy / (2 * G) : 0)
  P.ok = !P.stall && P.land > L - 0.35 && P.land < EDGE
  return P
}
function topAngle(v) { let b = 0; for (let a = 0; a <= MAXA; a += 0.01) if (predict(v, a).ok) b = a; return b }

class Sim {
  constructor(seed, o = {}) {
    this.r = rng(seed); this.o = o; this.t = 0; this.a = 0; this.w = 0; this.hold = false
    this.cars = []; this.ships = []; this.wrecks = 0; this.score = 0; this.chain = 0; this.over = false
    this.tc = 2; this.ts = 4.6; this.n = 0; this.ns = 0; this.lastC = null; this.lastS = null; this.ev = []
    this.st = { jumps: 0, flat: 0, over: 0, best: 0, passed: 0 }; this.log = []
    const b = { ...BRIDGES[o.bridge || 'plain'], ...o }; this.up = b.up * RAD; this.dn = b.dn * RAD; this.kup = b.kup; this.kdn = b.kdn; F.v = b.flick; this.has = o.has || []
  }
  on(k) { return this.has.includes(k) }
  pick(list) { let s = 0; for (const k in list) s += list[k]; let x = this.r() * s; for (const k in list) if ((x -= list[k]) <= 0) return k }
  spawn() {
    const d = this.t
    while (this.tc < this.t + 7) {
      const T = this.tc
      const k = this.n < 2 ? 'car' : this.pick({ car: Math.max(1.5, 5 - T * 0.07), bus: T > 9 ? 4 : 0, truck: T > 22 ? 4 : 0, bike: this.on('bike') && T > 16 ? 3 : 0, amb: this.on('amb') && T > 12 ? 2 : 0 })
      this.cars.push({ k, v: VEH[k].v, T, mode: 0, s: 0, x: 0, y: 0, vx: 0, vy: 0, rot: 0, apex: 0, over: null, id: this.n++, top: topAngle(VEH[k].v), t: 0 })
      const p = Math.max(1.35, 3.05 - T * 0.009)
      this.tc += p * (0.75 + this.r() * 0.5)
    }
    while (this.ts < this.t + 7) {
      let T = this.ts
      const k = this.ns < 1 ? 'tug' : this.pick({ dinghy: 2, tug: 3, sloop: T > 14 ? 4 : 0, clipper: T > 30 ? 4 : 0, tanker: this.on('tanker') && T > 18 ? 2.5 : 0, blimp: this.on('blimp') && T > 20 ? 2.5 : 0 })
      const nd = k === 'blimp' ? 0 : need(SHIP[k]), W = win({ k }), pv = this.ships[this.ships.length - 1]
      if (pv && (k === 'blimp' && pv.need > CEIL - 0.1 || pv.k === 'blimp' && nd > CEIL - 0.1)) T += 0.9
      // a mast and a vehicle that cannot share an angle never arrive together
      for (let i = 0; i < 4; i++) for (const c of this.cars) { const tip = c.T + 0.9; if (c.top < nd + 0.06 && Math.abs(tip - T) < W + 0.67) T = tip + W + 0.67 }
      this.ships.push({ k, h: SHIP[k], T, need: nd, done: 0, id: this.ns++ })
      const p = Math.max(2.5, 5.4 - T * 0.02)
      this.ts = T + p * (0.75 + this.r() * 0.5)
    }
  }
  wreck(type, o) { this.chain = 0; this.wrecks++; this.log.push('x'); this.ev.push({ e: 'wreck', type, o }); if (this.wrecks >= 3) { this.over = true; this.cause = { type, o, a: this.a } } }
  land(c, flat) {
    c.mode = 3; this.st.passed++
    if (flat) { this.st.flat++; this.chain = 0; this.score += 1; this.log.push('_'); this.ev.push({ e: 'flat', o: c, pts: 1 }); return }
    this.chain++; this.st.jumps++
    const mult = Math.min(5, this.chain), pts = Math.round(c.apex) * mult * (c.over ? 2 : 1) * (c.k === 'amb' ? 2 : 1)
    if (c.over) this.st.over++
    this.score += pts; this.st.best = Math.max(this.st.best, pts); this.log.push(c.over ? 'O' : '^')
    this.ev.push({ e: 'land', o: c, pts, mult })
    if (this.chain % 10 === 0 && this.wrecks) { this.wrecks--; this.ev.push({ e: 'fix' }) }
  }
  step(dt) {
    if (this.over) return
    this.t += dt; this.spawn()
    const tw = this.hold ? this.up : -this.dn
    this.w += (tw - this.w) * Math.min(1, dt * (this.hold ? this.kup : this.kdn))
    this.a += this.w * dt
    if (this.a < 0) { this.a = 0; if (this.w < 0) { if (this.w < -0.4) this.ev.push({ e: 'thud' }); this.w = 0 } }
    if (this.a > MAXA) { this.a = MAXA; if (this.w > 0) this.w = 0 }
    const a = this.a
    for (const s of this.ships) if (!s.done && Math.abs(this.t - s.T) < win(s)) {
      if (s.k === 'blimp' ? a > CEIL + 0.035 : a < s.need - 0.035) { s.done = 2; s.hit = this.t; this.wreck(s.k === 'blimp' ? 'blimp' : 'mast', s); if (this.over) return }
    } else if (!s.done && this.t > s.T + win(s)) { s.done = 1; this.ev.push({ e: 'ship', o: s }) }
    for (const c of this.cars) {
      c.t += dt
      if (c.mode === 0 && this.t >= c.T) { c.mode = 1; c.s = (this.t - c.T) * c.v; c.u = c.v }
      else if (c.mode === 1) {
        const e = c.u * c.u - 2 * G * CLIMB * Math.sin(a) * c.u * dt
        if (e < 0.5) { c.mode = 4; c.back = 1; c.x = c.s * Math.cos(a); c.y = c.s * Math.sin(a); c.vx = -3; c.vy = 1; this.wreck('stall', c); if (this.over) return; continue }
        c.u = Math.sqrt(e); c.s += c.u * dt
        if (c.s >= L) {
          if (a < 0.1) { c.mode = 3; c.x = L; c.y = 0; c.vx = c.u; this.land(c, true); c.vx = c.v; continue }
          const p = predict(c.u, a, this.w, L)
          c.mode = 2; c.x = p.x; c.y = p.h; c.vx = p.vx; c.vy = p.vy; c.apex = p.h; c.ang = a
          this.ev.push({ e: 'launch', o: c, flick: this.w > 0.5 })
        }
      } else if (c.mode === 2) {
        c.vy -= G * dt; c.x += c.vx * dt; c.y += c.vy * dt; c.apex = Math.max(c.apex, c.y)
        for (const s of this.ships) if (s.done !== 2 && s.k !== 'blimp' && Math.abs(this.t - s.T) < win(s) + 0.27) c.over = s
        if (c.y <= 0) {
          c.y = 0
          if (c.x < L - 0.35) { c.mode = 4; this.wreck('short', c); if (this.over) return }
          else if (c.x > EDGE) { c.mode = 4; c.vy = 4; this.wreck('long', c); if (this.over) return }
          else this.land(c, false)
        }
      } else if (c.mode === 3) c.x += c.v * dt
      else { c.vy -= G * dt; c.x += c.vx * dt; c.y += c.vy * dt }
    }
    while (this.cars.length && (this.cars[0].mode > 2 && (this.cars[0].x > 40 || this.cars[0].y < -30))) this.cars.shift()
    while (this.ships.length && this.t > this.ships[0].T + 4) this.ships.shift()
  }
}
if (typeof module !== 'undefined') module.exports = { Sim, predict, topAngle, need, L, VEH, SHIP, MAXA, EDGE, SHIPX, P, CEIL, BRIDGES, win, G }
