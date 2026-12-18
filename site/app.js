// LB1 progress site. Draws everything from data.json (tools/progress.py
// --write). D3 lays out and zooms the two maps and the chart; Motion moves the
// rest. The map idea is saga's (https://opensaga.dev/progress/).
(async function () {
  "use strict";
  const $ = (s, el = document) => el.querySelector(s);
  const $$ = (s, el = document) => [...el.querySelectorAll(s)];
  const M = window.Motion || {};
  const calm = matchMedia("(prefers-reduced-motion: reduce)").matches;
  const num = d3.format(",");
  const hex = a => "0x" + a.toString(16).padStart(8, "0");
  const esc = s => String(s).replace(/[&<>"]/g, c => ({ "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;" }[c]));
  const css = v => getComputedStyle(document.documentElement).getPropertyValue(v).trim();
  const kb = b => b >= 1048576 ? (b / 1048576).toFixed(2) + " MB" : b >= 10240 ? Math.round(b / 1024) + " KB" : num(b) + " B";
  // null when nothing moved (reduced motion, or no Motion): the caller then sets the end state itself
  const move = (el, keys, opt) => { if (calm) return null; try { return M.animate(el, keys, opt); } catch (e) { return null; } };

  let D;
  try {
    D = await (await fetch("data.json", { cache: "no-cache" })).json();
  } catch (e) {
    $("main").innerHTML = '<p class="err">Could not load data.json. Build the site with <code>make progress</code> and serve <code>build/site</code>.</p>';
    return;
  }

  // --- the data ----------------------------------------------------------------
  const GH = "https://github.com/" + (D.repo || "wasdhjklxyz/lb1");
  const REF = D.sha || "main";
  const U = D.units || [];
  const unitName = v => v == null ? null : typeof v === "string" ? v : U[v];
  const F = D.functions.map(r => ({
    a: r[0], s: r[1], st: r[2], name: r[3] || null, file: unitName(r[4]), saga: r[5] || null, how: r[6] || null,
    fz: r[7] != null ? r[7] : null, claim: r[8] || null, blk: r[9] || null, home: unitName(r[10]), stale: !!r[11],
  }));
  const byAddr = new Map(F.map(f => [f.a, f]));
  const short = f => f.name ? f.name.split("(")[0].trim().split(/\s+/).pop().replace(/^[*&]+/, "") : "FUN_" + f.a.toString(16).padStart(8, "0");
  const STATE = { m: "matched", s: "stub", n: "to do, named", u: "to do", l: "library code" };
  const BLK = new Map((D.blockers || []).map(b => [b[0], { label: b[1], card: b[2] }]));
  const pctOf = f => f.st === "m" ? 100 : f.st === "s" ? f.fz : f.st === "l" ? null : 0;

  // every game function belongs to a unit: its file, the file or directory its
  // neighbours are in, or nowhere yet. Library code (the CRT) is in none.
  const units = [], unitBy = new Map(), libs = [], libBy = new Map();
  for (const f of F) {
    if (f.st === "l") continue;
    let key = (f.file || f.home || "unplaced/").replace(/^src\//, "");
    if (key.endsWith("/")) key += "(not placed yet)";
    let u = unitBy.get(key);
    if (!u) {
      const lib = key.split("/")[0];
      let l = libBy.get(lib);
      if (!l) libBy.set(lib, l = { name: lib, units: [], bytes: 0, mb: 0, sb: 0, nf: 0, nm: 0 }), libs.push(l);
      u = { key, lib: l, label: key.slice(lib.length + 1), fns: [], bytes: 0, mb: 0, sb: 0, on: true, guess: !f.file };
      unitBy.set(key, u); units.push(u); l.units.push(u);
    }
    f.u = u; u.fns.push(f); u.bytes += f.s; u.lib.bytes += f.s; u.lib.nf++;
    if (f.file) u.guess = false;
    if (f.st === "m") u.mb += f.s, u.lib.mb += f.s, u.lib.nm++;
    if (f.st === "s") u.sb += f.s, u.lib.sb += f.s;
  }
  const last = l => l.name === "unplaced" ? 1 : 0;
  libs.sort((a, b) => last(a) - last(b) || b.bytes - a.bytes);
  for (const l of libs) l.units.sort((a, b) => a.label.localeCompare(b.label));
  const tint = d3.scaleOrdinal(["#4cb2ff", "#ffd500", "#ff7ab6", "#7be0a0", "#c77dff", "#ff9f43", "#8fa3c7"]).domain(libs.map(l => l.name));

  // --- hero ----------------------------------------------------------------------
  const C = D.counts, B = D.bytes;
  const game = C.matched + C.stub + C.named + C.unknown;
  (function hero() {
    const pct = $("#pct");
    pct.textContent = $("#pctw").textContent = D.pct.toFixed(2);
    try { if (!calm) M.animate(0, D.pct, { duration: 1.8, ease: [.16, 1, .3, 1], onUpdate: v => pct.textContent = v.toFixed(2) }); } catch (e) {}
    $("#bytes").textContent = num(B.matched) + " of " + num(D.total);
    $("#lit").textContent = "So are " + Math.round(D.pct) + "% of the windows down there.";
    $("#gen").innerHTML = "updated " + esc(D.generated) + (D.sha ? ' · <a href="' + GH + "/commit/" + D.sha + '">' + D.sha.slice(0, 7) + "</a>" : "");
    $("#foot").textContent = "LB1 · " + num(game) + " functions, " + num(D.total) + " bytes of game code";

    $("#bar").innerHTML = `<u data-w="${D.pct.toFixed(2)}"></u><u data-w="${(100 * B.stub / D.total).toFixed(2)}"></u>`;

    const stats = [
      ["m", C.matched, "functions matched", "of " + num(game) + ", byte for byte"],
      ["s", C.stub, "stubs", "written, not exact yet: " + kb(B.stub)],
      ["u", C.named + C.unknown, "to do", num(C.named) + " of them have a name"],
      ["", D.total - B.matched, "bytes to go", "of " + kb(D.total) + " of game code"],
    ];
    $("#stats").innerHTML = stats.map(s => `<div class="${s[0]}"><dt data-n="${s[1]}">${num(s[1])}</dt><dd><b>${s[2]}</b>${s[3]}</dd></div>`).join("");
    if (!calm) $$("#stats dt").forEach((el, i) => {
      try { M.animate(0, +el.dataset.n, { duration: 1.4, delay: .12 * i, ease: "easeOut", onUpdate: v => el.textContent = num(Math.round(v)) }); } catch (e) {}
    });

    let seed = 2008;
    const rnd = () => ((seed = Math.imul(seed ^ (seed >>> 15), seed | 1), seed ^= seed + Math.imul(seed ^ (seed >>> 7), seed | 61), ((seed ^ (seed >>> 14)) >>> 0) / 4294967296));
    const ri = (lo, hi) => Math.round(lo + rnd() * (hi - lo));

    // the night: more stars the higher you look, a few of them twinkling
    let sky = "";
    for (let i = 0; i < 420; i++) {
      const y = Math.pow(rnd(), 1.5) * 580, big = rnd() < .07;
      sky += `<circle${rnd() < .2 ? ' class="tw"' : ""} cx="${(rnd() * 1600).toFixed(1)}" cy="${y.toFixed(1)}" r="${(big ? 1.2 + rnd() * .6 : .35 + rnd() * .65).toFixed(2)}" fill-opacity="${((.35 + rnd() * .65) * (1 - y / 660)).toFixed(2)}" style="animation-delay:${(rnd() * -7).toFixed(1)}s"/>`;
    }
    $("#sky").innerHTML = `<g class="stars">${sky}</g>`;

    // the city, three rows deep, standing on y = 360. The share of lit
    // windows is the share of matched bytes.
    const rect = (x, y, w, h) => `<rect x="${x}" y="${y}" width="${w}" height="${h}"/>`;
    const path = d => `<path d="${d}"/>`;
    function tower(x, w, h, kind) {
      const y = 360 - h, cx = x + w / 2;
      let s = rect(x, y, w, h);
      if (kind === "step") { // setbacks, then a mast
        let iw = w, iy = y;
        for (let i = 0; i < 3; i++) { iw = Math.round(iw * .68); const ih = ri(10, 26); iy -= ih; s += rect(cx - iw / 2, iy, iw, ih); }
        s += rect(cx - 1, iy - 30, 2, 30);
      } else if (kind === "spire") { // a steep roof between two pinnacles
        const bw = Math.min(w, 26 + ri(0, 14)), rh = Math.round(bw * (1.3 + rnd() * .8)), l = Math.round(cx - bw / 2);
        s += path(`M${l} ${y}L${cx} ${y - rh}L${l + bw} ${y}Z`) + path(`M${x} ${y}v-14l3 -8l3 8v14Z`) + path(`M${x + w} ${y}v-14l-3 -8l-3 8v14Z`) + rect(cx - 1, y - rh - 14, 2, 16);
      } else if (kind === "crown") { // arches narrowing to a needle
        let rr = w / 2, cy = y;
        for (let i = 0; i < 3; i++) { s += path(`M${cx - rr} ${cy}A${rr} ${(rr * 1.3).toFixed(1)} 0 0 1 ${cx + rr} ${cy}Z`); cy = Math.round(cy - rr * .85); rr = Math.round(rr * .62); }
        s += path(`M${cx - 2} ${cy}L${cx} ${cy - 48}L${cx + 2} ${cy}Z`);
      } else if (kind === "tank") { // a water tower on the roof
        const tx = x + ri(5, Math.max(5, w - 24));
        s += rect(x - 2, y - 3, w + 4, 3) + rect(tx, y - 22, 16, 12) + path(`M${tx - 1} ${y - 22}l9 -7l9 7Z`) + rect(tx + 1, y - 10, 2, 8) + rect(tx + 13, y - 10, 2, 8);
      } else { // a parapet, sometimes an aerial
        s += rect(x - 2, y - 3, w + 4, 3);
        if (rnd() < .45) s += rect(x + ri(5, w - 6), y - ri(14, 30), 1.5, 30);
      }
      return s;
    }
    const wins = [], roofs = [];
    function row(kinds, w0, w1, h0, h1, gap, win, tops) {
      let s = "";
      for (let x = -30; x < 1630;) {
        const w = ri(w0, w1), h = ri(h0, h1), kind = kinds[Math.floor(rnd() * kinds.length)], y = 360 - h;
        if (kind !== "lot") { // an empty lot: the row behind shows through
          s += tower(x, w, h, kind);
          if (tops) tops.push([x, x + w, y]);
          if (win) for (let wy = y + 10; wy + win[1] < 354; wy += win[1] + 6)
            for (let wx = x + 7; wx + win[0] <= x + w - 6; wx += win[0] + 5) wins.push([wx, wy, win[0], win[1], win[2]]);
        }
        x += w + (rnd() < gap ? ri(6, 26) : 0);
      }
      return s;
    }
    const far = row(["step", "spire", "crown", "flat", "step"], 34, 74, 150, 300, .5, null);
    const mid = row(["flat", "step", "spire", "tank", "crown", "flat"], 44, 96, 100, 215, .35, [3, 5, " b"]);
    const near = row(["flat", "tank", "flat", "step", "lot", "tank", "spire"], 64, 132, 46, 150, .3, [5, 7, ""], roofs);
    const order = d3.shuffler(rnd)(d3.range(wins.length)), lit = new Set(order.slice(0, Math.round(wins.length * D.pct / 100)));
    const pane = k => wins.map((p, i) => p[4] !== k ? "" :
      `<rect class="win${k}${lit.has(i) ? " lit" + (rnd() < .1 ? " tw" : "") : ""}" x="${p[0]}" y="${p[1]}" width="${p[2]}" height="${p[3]}"${lit.has(i) ? ` style="animation-delay:${(rnd() * -5).toFixed(1)}s"` : ""}/>`).join("");
    const FIG = '<g class="fig" style="display:none"><line class="rope"/><g><path/><path class="leg"/><path class="arm"/><path class="torso"/><circle/></g></g>';
    $("#skyline").innerHTML = '<defs><linearGradient id="mist" x1="0" x2="0" y1="0" y2="1"><stop offset="0" stop-opacity="0"/><stop offset="1" stop-opacity=".6"/></linearGradient></defs>' +
      `<g class="far">${far}</g><rect x="-30" y="150" width="1660" height="210" fill="url(#mist)"/><g class="mid">${mid}</g><g>${pane(" b")}</g>` +
      `<rect x="-30" y="230" width="1660" height="130" fill="url(#mist)" opacity=".55"/><g class="near">${near}</g><g>${pane("")}</g>${FIG}${FIG}`;

    // Two caped figures cross the front row's roofs, one way and then back. Each plans its own way over, afresh
    // every time: run, jump (the smaller one likes a somersault), climb a wall, glide, or fire a line and reel in.
    // A plan is a list of legs in time; a pose is a list of joint angles, so one move eases into the next.
    if (!calm && roofs.length > 1) {
      const rad = Math.PI / 180, n = v => v.toFixed(1), sm = v => (v = Math.max(0, Math.min(1, v)), v * v * (3 - 2 * v)), bump = u => sm(Math.min(u, 1 - u) / .2);
      const mix = (a, b, w) => a.map((v, i) => v + (b[i] - v) * w);
      const pick = o => { let r = Math.random() * o.reduce((s, [w]) => s + w, 0); return (o.find(([w]) => (r -= w) < 0) || o[0])[1]; };
      const plan = (dir, f) => {
        const R = dir > 0 ? roofs : roofs.map(([a, b, y]) => [b, a, y]).reverse(), legs = [], hang = 25 * f.s;
        let t = 0, px = R[0][0] - dir * (f.who ? 70 : 110), py = R[0][2] - (f.who ? 22 : 60), rest = 1;
        const leg = (k, d, x, y, o) => { legs.push({ k, t, d, x0: px, y0: py, x, y, ...o }); t += d; px = x; py = y; };
        const jump = (x, y, sure) => { // the smaller one turns most jumps into a somersault, forwards or back, and jumps higher for it
          const g = Math.abs(x - px), flip = f.who && (sure || Math.random() < .6) ? Math.random() < .3 ? -1 : 1 : 0, d = Math.max(flip ? .56 : 0, .34 + g / 230 + Math.abs(y - py) / 300);
          leg("jump", d, x, y, { h: 7 + g * .1 + Math.max(0, py - y) * .3 + (flip ? 9 : 0), flip });
        };
        const line = (ax, ay, x, y, sag) => { leg("aim", .28, px, py, { ax, ay }); leg("reel", .2 + Math.hypot(x - px, y - py) / 260, x, y, { ax, ay, sag }); };
        R.forEach(([a, b, y], i) => {
          const dy = y - py, ex = a + dir * (5 + Math.max(0, Math.min(18, dy * .3))), gap = Math.abs(ex - px), o = []; // a drop carries further out
          if (!i) f.who ? jump(ex, y) : leg("glide", 1.1, ex, y);
          else {
            if (gap <= 90 && dy >= -24 && dy <= (f.who ? 110 : 75)) o.push([f.who ? 5 : 3, "jump"]);
            if (gap <= 55 && dy < -24 && dy >= -95) o.push([3, "climb"]);
            if (!f.who && (dy >= 26 || gap > 80 && dy >= -5)) o.push([4, "glide"]);
            if (!o.length || gap > 40 || dy < -24) o.push([2, "line"]);
            const m = pick(o);
            if (m === "jump") jump(ex, y);
            else if (m === "glide") leg("glide", .35 + gap / 170 + Math.abs(dy) / 240, ex, y);
            else if (m === "climb") { // leap at the wall, scramble up it, pull up over the edge
              const wx = a - dir * 3, top = y + hang, grab = Math.max(top, py - 12);
              leg("leap", .3 + Math.abs(wx - px) / 230, wx, grab, { h: 5 + gap * .08 });
              if (grab > top + 1) leg("scale", (grab - top) / 55, wx, top);
              leg("mantle", .5, ex, y);
            } else line(a, y, ex, y, dy > -12 ? Math.min(16, gap * .14) : 0);
          }
          const end = b - dir * 4, far = Math.abs(end - px);
          if (f.who && far > 90 && Math.random() < .35) { // and sometimes one in the middle of a roof, for the fun of it
            const go = px + dir * far * (.2 + Math.random() * .4);
            leg("run", Math.abs(go - px) / f.v, go, y); jump(go + dir * 30, y, 1);
          }
          if (rest && Math.random() < .14 && Math.abs(end - px) > 40 && a > 150 && a < 1450) { // once a crossing, a stop to look around
            const stop = px + (end - px) * (.3 + Math.random() * .4);
            rest = 0; leg("run", Math.abs(stop - px) / f.v, stop, y); leg("perch", .7 + Math.random() * .7, stop, y);
          }
          leg("run", Math.abs(end - px) / f.v, end, y);
        });
        line(px + dir * 150, py - 90, px + dir * 150, py - 90, 0); // and away, off the edge of the picture
        return { legs, T: t };
      };
      const at = (L, u) => {
        const k = L.k, e = sm(u), dx = L.x - L.x0, dy = L.y - L.y0;
        return k === "jump" || k === "leap" ? [L.x0 + dx * u, L.y0 + dy * u - L.h * 4 * u * (1 - u)]
          : k === "reel" ? [L.x0 + dx * e, L.y0 + dy * e + L.sag * Math.sin(Math.PI * e)]
          : k === "mantle" ? [L.x0 + dx * sm((u - .35) / .65), L.y0 + dy * sm(u / .75)]
          : [L.x0 + dx * u, L.y0 + dy * (k === "glide" ? e : u)];
      };
      // A pose, in degrees: lean; thigh and knee of each leg; shoulder and elbow of each arm; a turn of the whole
      // body; how far it is off the ground (0 to 1); how far the cape is spread (0 to 1).
      const STAND = [2, 14, 10, -14, 4, 10, 20, -15, 25, 0, 0, 0], CROUCH = [30, 75, 130, 55, 135, 25, 40, 10, 50, 0, 0, 0], TUCK = [35, 100, 125, 92, 125, 55, 110, 45, 110, 0, 1, 0];
      const pose = (L, u, f, x, y, dir, t) => {
        const k = L.k, w = bump(u);
        if (k === "run") {
          const p = dir * x * 6.283 / (34 * f.s), s = Math.sin(p), c = Math.cos(p - .5);
          return [13, 8 + 40 * s, 14 + 85 * Math.max(0, c), 8 - 40 * s, 14 + 85 * Math.max(0, -c), -5 - 40 * s, 80, 40 * s - 5, 80, 0, 0, 0];
        }
        if (k === "jump") {
          const j = [18 - 10 * u, 58 - 25 * u, 55 - 10 * u, 40 * u - 38, 25 + 50 * Math.sin(Math.PI * u), 70 - 90 * u, 30, 60 * u - 70, 40, 0, w, 0];
          if (!L.flip) return j;
          const q = mix(j, TUCK, sm(Math.min(u, 1 - u) / .18));
          q[9] = L.flip * 360 * sm((u - .1) / .8) % 360; q[10] = w;
          return q;
        }
        if (k === "glide") return [0, -6, 8, 6, 18, 160, 0, 140, 10, 68 * w, w, w];
        if (k === "leap") return [18 - 12 * u, 55 - 10 * u, 60 + 30 * u, 60 * u - 30, 30 + 60 * u, 70 + 95 * u, 30 - 25 * u, 190 * u - 40, 30, 0, sm(u / .2), 0];
        if (k === "scale") { const s = Math.sin(y * .55); return [6, 55 + 25 * s, 100 + 25 * s, 55 - 25 * s, 100 - 25 * s, 165 + 12 * s, 12 - 10 * s, 165 - 12 * s, 12 + 10 * s, 0, 1, 0]; }
        if (k === "mantle") { const m = Math.sin(Math.PI * u); return [6 + 30 * m, 55 - 45 * u + 45 * m, 100 - 90 * u + 30 * m, 55 - 63 * u, 100 - 92 * u, 165 - 150 * u, 12 + 60 * m, 165 - 165 * u, 12 + 60 * m, 0, 1 - sm(u), 0]; }
        if (k === "perch") return mix(STAND, CROUCH, w);
        // aim and reel: one arm along the line, the body turned towards it
        const reel = k === "reel", up = Math.max(-30, Math.min(120, Math.atan2(dir * (L.ax - x), y - 17 * f.s - L.ay) / rad));
        const turn = reel ? Math.max(-10, Math.min(55, up * .5)) * w : 0, sw = reel ? 8 * Math.sin(t * 6) : 0;
        return [reel ? 0 : 2, 14 + sw, reel ? 30 : 10, -14 - sw, reel ? 22 : 4, 180 - up + turn, 0, -15, 25, turn, reel ? w : 0, 0];
      };
      // two bones of length m from (ox, oy): the first at angle a from straight down, the second bent by c; the foot adds a toe
      const limb = (ox, oy, a, c, m, toe) => {
        const jx = ox + m * Math.sin(a * rad), jy = oy + m * Math.cos(a * rad), q = (a + c) * rad, ex = jx + m * Math.sin(q), ey = jy + m * Math.cos(q);
        return [jx, jy, ex, ey, ex + toe * Math.cos(q), ey - toe * Math.sin(q)];
      };
      const draw = (f, t, dir, dt) => {
        const P = f.plan, on = t >= 0 && t < P.T;
        f.g.style.display = on ? "" : "none";
        if (!on) { f.px = null; return; }
        while (f.i < P.legs.length - 1 && P.legs[f.i + 1].t <= t) f.i++;
        const L = P.legs[f.i], u = Math.min(1, (t - L.t) / L.d), [x, y] = at(L, u), s = f.s, K = P.legs[f.i - 1];
        let p = pose(L, u, f, x, y, dir, t);
        if (K && t - L.t < .14) p = mix(pose(K, 1, f, K.x, K.y, dir, t), p, sm((t - L.t) / .14));
        const [lean, t1, k1, t2, k2, s1, e1, s2, e2, rot, air, wide] = p;
        // the hip is the origin; the lower foot stands on the roof unless the figure is in the air
        const l1 = limb(0, 0, t1, -k1, 5.5, 2), l2 = limb(0, 0, t2, -k2, 5.5, 2), low = Math.max(l1[3], l1[5], l2[3], l2[5]), hip = -(low + (10.5 - low) * air);
        const nx = 8.5 * Math.sin(lean * rad), ny = -8.5 * Math.cos(lean * rad), a1 = limb(nx * .9, ny * .9, s1, e1, 4.1, 0), a2 = limb(nx * .9, ny * .9, s2, e2, 4.1, 0);
        f.leg.setAttribute("d", "M0 0L" + l1.map(n).join(" ") + "M0 0L" + l2.map(n).join(" "));
        f.arm.setAttribute("d", `M${n(nx * .9)} ${n(ny * .9)}L${a1.slice(0, 4).map(n).join(" ")}M${n(nx * .9)} ${n(ny * .9)}L${a2.slice(0, 4).map(n).join(" ")}`);
        f.torso.setAttribute("d", `M0 0L${n(nx)} ${n(ny)}`);
        f.head.setAttribute("cx", n(nx + 2.9 * Math.sin(lean * .5 * rad))); f.head.setAttribute("cy", n(ny - 2.9 * Math.cos(lean * .5 * rad)));
        f.body.setAttribute("transform", `translate(${n(x)} ${n(y)}) scale(${dir * s} ${s}) translate(0 ${n(hip)}) rotate(${n(rot)} 0 -4)`);
        // the cape trails behind the way the figure is moving, a little late, and flutters with speed
        const vx = f.px == null || !dt ? 0 : (x - f.px) / dt, vy = f.px == null || !dt ? 0 : (y - f.py) / dt, late = 1 - Math.exp(-dt * 8);
        f.px = x; f.py = y; f.cx += (-vx / 110 - f.cx) * late; f.cy += (.55 - vy / 110 - f.cy) * late;
        const fl = (Math.sin(t * 11 + f.who * 2) * (3 + Math.min(6, Math.hypot(vx, vy) / 16)) - rot) * rad, cl = Math.hypot(f.cx, f.cy) || 1;
        const wx = dir * f.cx / cl, wy = f.cy / cl, cx = wx * Math.cos(fl) - wy * Math.sin(fl), cy = wx * Math.sin(fl) + wy * Math.cos(fl);
        const len = f.who ? 9.5 : 14 - 2 * wide, wid = f.who ? 2.8 : 3.4 + 8 * wide, pt = (a, b) => `${n(nx + cx * a - cy * b)} ${n(ny + cy * a + cx * b)}`;
        f.cape.setAttribute("d", f.who
          ? `M${pt(0, 1.3)}Q${pt(len * .5, wid)} ${pt(len, wid)}Q${pt(len + 1.6, 0)} ${pt(len, -wid)}Q${pt(len * .5, -wid)} ${pt(0, -1.3)}Z`
          : `M${pt(0, 1.4)}Q${pt(len * .5, wid * .95)} ${pt(len, wid)}L${pt(len * .78, wid * .45)} ${pt(len * 1.06, 0)} ${pt(len * .78, -wid * .45)} ${pt(len, -wid)}Q${pt(len * .5, -wid * .95)} ${pt(0, -1.4)}Z`);
        const line = L.k === "aim" || L.k === "reel" && u < .92;
        f.rope.style.display = line ? "" : "none";
        if (line) { // from the hand, which the body's turn has moved, to the anchor
          const r = rot * rad, qy = a1[3] + 4, hx = x + dir * s * (a1[2] * Math.cos(r) - qy * Math.sin(r)), hy = y + s * (a1[2] * Math.sin(r) + qy * Math.cos(r) - 4 + hip), far = L.k === "aim" ? u : 1;
          [["x1", hx], ["y1", hy], ["x2", hx + (L.ax - hx) * far], ["y2", hy + (L.ay - hy) * far]].forEach(([k, v]) => f.rope.setAttribute(k, n(v)));
        }
      };
      const cast = $$("#skyline .fig").map((g, who) => {
        const [rope, body] = g.children, [cape, leg, arm, torso, head] = body.children;
        head.setAttribute("r", who ? 2.6 : 2.4);
        return { g, rope, body, cape, leg, arm, torso, head, who, s: who ? .8 : 1, v: who ? 96 : 100, lag: who * .9 };
      });
      let pass = 0, t0 = 0, last = 0, total = 0, seen = true;
      const start = at0 => { // both plan the crossing; the smaller one keeps pace with the bigger
        const dir = pass & 1 ? -1 : 1, [big, small] = cast;
        cast.forEach(f => { f.plan = plan(dir, f); f.i = 0; f.px = null; f.cx = 0; f.cy = .55; f.rate = 1; });
        small.rate = Math.max(.88, Math.min(1.14, small.plan.T / big.plan.T));
        total = Math.max(big.plan.T, small.plan.T / small.rate + small.lag); t0 = at0;
      };
      start(performance.now() + 1500);
      try { new IntersectionObserver(es => { seen = es[0].isIntersecting; }).observe($("#skyline")); } catch (e) {}
      const tick = now => {
        requestAnimationFrame(tick);
        const t = (now - t0) / 1000, dt = Math.min(.05, (now - last) / 1000);
        last = now;
        if (!seen) return;
        cast.forEach(f => draw(f, (t - f.lag) * f.rate, pass & 1 ? -1 : 1, dt));
        if (t > total + 1) { pass++; start(now + (pass & 1 ? 6000 : 14000)); }
      };
      requestAnimationFrame(tick);
    }
    try {
      if (!calm && M.scroll) M.scroll(p => {
        $("#skyline .far").style.transform = `translateY(${p * 70}px)`;
        $("#skyline .mid").style.transform = `translateY(${p * 30}px)`;
        $("#sky").style.transform = `translateY(${p * 120}px)`;
      }, { target: $(".hero"), offset: ["start start", "end start"] });
    } catch (e) {}
  })();

  // --- the map ---------------------------------------------------------------------
  const cv = $("#cv"), ctx = cv.getContext("2d"), stage = $("#stage"), tip = $("#tip");
  const LO = D.text[0], SPAN = D.text[1] - LO, KMAX = 220;
  const RAMP = d3.range(101).map(i => d3.interpolateRdYlGn(i / 100));
  const S = { view: "addr", mode: "match", labels: true, blk: null, hits: null, hover: null, pin: null };
  const T = { addr: d3.zoomIdentity, tree: d3.zoomIdentity };
  let W = 0, H = 0, GUT = 78, rows = 0, BPR = 0, RH = 0, bands = [], leaves = [], groups = [], hatch = null, pal = {};
  const ink = new Map();
  const inkOn = c => { let v = ink.get(c); if (!v) ink.set(c, v = d3.lab(c).l > 62 ? "#101010" : "#ffffff"); return v; };
  const lit = f => f.st !== "l" && f.u.on && (!S.blk || f.blk === S.blk) && (!S.hits || S.hits.has(f));

  function palette() {
    pal = { m: css("--good"), s: css("--stub"), n: css("--named"), u: css("--todo"), l: css("--lib"), accent: css("--accent"), bg: css("--map-bg"), dim: css("--dim") };
    const p = document.createElement("canvas"); p.width = p.height = 8;
    const g = p.getContext("2d");
    g.fillStyle = "#b8860b"; g.fillRect(0, 0, 8, 8); g.strokeStyle = "#5c4300"; g.lineWidth = 2;
    g.beginPath(); g.moveTo(-2, 6); g.lineTo(6, -2); g.moveTo(2, 10); g.lineTo(10, 2); g.stroke();
    hatch = ctx.createPattern(p, "repeat");
  }
  function fill(f) {
    if (S.mode === "status") return pal[f.st];
    if (f.st === "l") return pal.l;
    if (f.st === "m") return RAMP[100];
    if (f.st === "s") return f.fz == null ? hatch : RAMP[Math.round(f.fz)];
    return RAMP[0];
  }
  const textOn = f => { const c = fill(f); return typeof c === "string" ? inkOn(c) : "#101010"; };

  function layout() {
    const r = stage.getBoundingClientRect(), dpr = window.devicePixelRatio || 1;
    W = Math.round(r.width); H = Math.round(r.height);
    GUT = W < 560 ? 60 : 78; // the address map's gutter of library names
    cv.width = W * dpr; cv.height = H * dpr;
    ctx.setTransform(dpr, 0, 0, dpr, 0, 0);
    // address map: rows of BPR bytes, the whole of .text on screen at 1x
    rows = Math.max(40, Math.floor(H / 5.2));
    BPR = Math.ceil(SPAN / rows / 256) * 256;
    rows = Math.ceil(SPAN / BPR); RH = H / rows;
    const tally = d3.range(rows).map(() => new Map());
    for (const f of F) if (f.u) { const m = tally[Math.floor((f.a - LO) / BPR)]; m.set(f.u.lib, (m.get(f.u.lib) || 0) + f.s); }
    bands = [];
    tally.forEach((m, i) => {
      const top = d3.greatest(m, d => d[1]), lib = top ? top[0] : null, b = bands[bands.length - 1];
      if (b && (b.lib === lib || !lib)) b.r1 = i; else if (lib) bands.push({ lib, r0: i, r1: i });
    });
    // function sizes: library > file > function, area = bytes
    const root = d3.hierarchy({ kids: libs.map(l => ({ lib: l, kids: l.units.map(u => ({ unit: u, kids: u.fns })) })) }, d => d.kids)
      .sum(d => d.kids ? 0 : d.s).sort((a, b) => b.value - a.value);
    d3.treemap().size([W, H]).tile(d3.treemapSquarify.ratio(1.25)).round(false)
      .paddingOuter(d => d.depth === 0 ? 3 : d.depth === 1 ? 2.5 : 0)
      .paddingTop(d => d.depth === 1 ? 17 : 0).paddingInner(d => d.depth === 0 ? 5 : d.depth === 1 ? 1.6 : 0)(root);
    leaves = root.leaves().map(n => ({ f: n.data, x0: n.x0, y0: n.y0, x1: n.x1, y1: n.y1 }));
    for (const n of leaves) n.f.box = n;
    groups = root.descendants().filter(n => n.depth === 1 || n.depth === 2).map(n => ({ lib: n.data.lib, unit: n.data.unit, x0: n.x0, y0: n.y0, x1: n.x1, y1: n.y1 }));
    for (const g of groups) (g.unit || g.lib).box = g;
  }

  // one zoom for both views; each keeps its own transform
  const zoom = d3.zoom().scaleExtent([1, KMAX])
    .constrain(t => {
      const left = S.view === "addr" ? GUT : 0, k = t.k;
      return d3.zoomIdentity.translate(Math.min(left * (1 - k), Math.max(W * (1 - k), t.x)), Math.min(0, Math.max(H * (1 - k), t.y))).scale(k);
    })
    // touch: one finger scrolls the page past an unzoomed map; two fingers, or any once zoomed in, are the map's
    .filter(e => (!e.ctrlKey || e.type === "wheel") && !e.button &&
      (e.type !== "wheel" || ((e.deltaY < 0 || T[S.view].k > 1) && performance.now() - scrolled > 350)) &&
      (!e.touches || e.touches.length > 1 || T[S.view].k > 1))
    .on("start", () => stage.classList.add("grab")).on("end", () => stage.classList.remove("grab"))
    .on("zoom", e => { T[S.view] = e.transform; stage.classList.toggle("zoomed", e.transform.k > 1); draw(); });
  let scrolled = 0;
  addEventListener("scroll", () => { scrolled = performance.now(); tip.style.display = "none"; }, { passive: true });
  const sel = d3.select(cv).call(zoom);

  let queued = false;
  function draw() {
    if (queued) return;
    queued = true;
    requestAnimationFrame(() => { queued = false; paint(); });
  }
  function paint() {
    const t = T[S.view];
    ctx.globalAlpha = 1; ctx.fillStyle = pal.bg; ctx.fillRect(0, 0, W, H);
    if (S.view === "addr") paintAddr(t); else paintTree(t);
    hint(t);
  }
  const clip = (s, w, cw) => { const n = Math.floor(w / cw); return n >= s.length ? s : n < 4 ? "" : s.slice(0, n - 1) + "…"; };

  // the screen rectangles of one function on the address map (it may wrap rows)
  function spans(f, t, fn) {
    const k = t.k, rh = RH * k, ppb = (W - GUT) / BPR * k, x0 = GUT * k + t.x;
    let off = f.a - LO, left = f.s;
    while (left > 0) {
      const r = Math.floor(off / BPR), c = off - r * BPR, n = Math.min(left, BPR - c);
      fn(x0 + c * ppb, t.y + r * rh, n * ppb, rh);
      off += n; left -= n;
    }
  }
  function paintAddr(t) {
    const k = t.k, rh = RH * k, gap = rh > 4 ? Math.min(1.5, rh * .14) : 0;
    const r0 = Math.max(0, Math.floor(-t.y / rh)), r1 = Math.min(rows - 1, Math.floor((H - t.y) / rh));
    const a0 = LO + r0 * BPR, a1 = LO + (r1 + 1) * BPR;
    let i = d3.bisector(f => f.a).left(F, a0);
    if (i > 0 && F[i - 1].a + F[i - 1].s > a0) i--;
    const start = i, names = S.labels && rh >= 13;
    for (; i < F.length && F[i].a < a1; i++) {
      const f = F[i];
      ctx.globalAlpha = lit(f) ? 1 : f.st === "l" ? .5 : .12;
      ctx.fillStyle = fill(f);
      spans(f, t, (x, y, w, h) => { if (x < W && x + w > GUT && y < H && y + h > 0) ctx.fillRect(x, y, Math.max(.7, w - (w > 3 ? 1 : 0)), h - gap); });
    }
    ctx.globalAlpha = 1;
    if (rh >= 7) { // where one file ends and the next begins
      ctx.fillStyle = "#ffffff";
      for (let j = Math.max(1, start); j < i; j++) {
        const f = F[j], p = F[j - 1];
        if (f.u && p.u !== f.u) { let once = true; spans(f, t, (x, y, w, h) => { if (once) ctx.fillRect(x - 1.5, y - 1, 2, h - gap + 2); once = false; }); }
      }
    }
    if (names) {
      ctx.textBaseline = "middle"; ctx.textAlign = "left";
      const two = rh >= 30;
      for (let j = start; j < i; j++) {
        const f = F[j];
        if (!lit(f)) continue;
        let once = true;
        spans(f, t, (x, y, w, h) => {
          if (!once || w < 40 || x > W || x + w < GUT) return;
          once = false;
          const xx = Math.max(x, GUT) + 5, ww = x + w - xx - 6;
          ctx.fillStyle = textOn(f);
          ctx.font = "600 11px " + MONO;
          ctx.fillText(clip(short(f), ww, 6.7), xx, y + (h - gap) / 2 - (two ? 7 : 0));
          if (two) {
            ctx.globalAlpha = .72; ctx.font = "10px " + MONO;
            const p = pctOf(f), where = (j === 0 || F[j - 1].u !== f.u) && f.u ? "▸ " + f.u.key.split("/").pop() + " · " : "";
            ctx.fillText(clip(where + f.s + " B" + (f.st === "s" && p != null ? " · " + p.toFixed(0) + "%" : ""), ww, 6.1), xx, y + (h - gap) / 2 + 8);
            ctx.globalAlpha = 1;
          }
        });
      }
    }
    for (const [f, c, lw] of [[S.pin, pal.accent, 3], [S.hover, "#ffffff", 2]]) {
      if (!f) continue;
      ctx.strokeStyle = c; ctx.lineWidth = lw;
      spans(f, t, (x, y, w, h) => ctx.strokeRect(x - .5, y - .5, Math.max(2, w), Math.max(2, h - gap + 1)));
    }
    // gutter: which library each stretch of rows belongs to
    ctx.fillStyle = pal.bg; ctx.fillRect(0, 0, GUT - 2, H);
    ctx.textAlign = "right"; ctx.textBaseline = "middle"; ctx.font = "700 11px " + MONO;
    for (const b of bands) {
      const y0 = Math.max(0, t.y + b.r0 * rh), y1 = Math.min(H, t.y + (b.r1 + 1) * rh);
      if (y1 <= y0) continue;
      ctx.fillStyle = tint(b.lib.name); ctx.fillRect(GUT - 8, y0 + 1, 3, Math.max(1, y1 - y0 - 2));
      if (y1 - y0 >= 13) ctx.fillText(clip(b.lib.name, GUT - 16, 6.7), GUT - 13, (y0 + y1) / 2);
    }
  }

  const MONO = css("--mono") || "monospace";
  function paintTree(t) {
    const k = t.k, X = x => x * k + t.x, Y = y => y * k + t.y;
    for (const n of leaves) {
      const x = X(n.x0), y = Y(n.y0), w = (n.x1 - n.x0) * k, h = (n.y1 - n.y0) * k;
      if (x > W || y > H || x + w < 0 || y + h < 0) continue;
      ctx.globalAlpha = lit(n.f) ? 1 : .12;
      ctx.fillStyle = fill(n.f);
      const g = w > 4 && h > 4 ? .8 : 0;
      ctx.fillRect(x, y, Math.max(.6, w - g), Math.max(.6, h - g));
    }
    ctx.globalAlpha = 1;
    if (S.labels) {
      ctx.textBaseline = "middle"; ctx.textAlign = "left";
      for (const n of leaves) {
        const w = (n.x1 - n.x0) * k, h = (n.y1 - n.y0) * k;
        if (w < 52 || h < 13 || !lit(n.f)) continue;
        const x = X(n.x0), y = Y(n.y0);
        if (x > W || y > H || x + w < 0 || y + h < 0) continue;
        ctx.fillStyle = textOn(n.f); ctx.font = "600 11px " + MONO;
        ctx.fillText(clip(short(n.f), w - 9, 6.7), x + 4, y + h / 2 - (h >= 30 ? 6 : 0));
        if (h >= 30) {
          const p = pctOf(n.f);
          ctx.globalAlpha = .72; ctx.font = "10px " + MONO;
          ctx.fillText(clip(n.f.s + " B" + (n.f.st === "s" && p != null ? " · " + p.toFixed(0) + "%" : ""), w - 9, 6.1), x + 4, y + h / 2 + 8);
          ctx.globalAlpha = 1;
        }
      }
    }
    // file outlines and names, then the libraries' headers
    for (const g of groups) {
      const x = X(g.x0), y = Y(g.y0), w = (g.x1 - g.x0) * k, h = (g.y1 - g.y0) * k;
      if (x > W || y > H || x + w < 0 || y + h < 0) continue;
      if (g.unit) {
        if (w < 5 || h < 5) continue;
        ctx.strokeStyle = "rgba(0,0,0,.75)"; ctx.lineWidth = Math.min(2.5, 1 + k * .15);
        ctx.strokeRect(x, y, w, h);
        if (S.labels && w >= 74 && h >= 22 && w < W * 1.4) {
          const s = clip(g.unit.label.split("/").pop(), w - 14, 6.2), tw = s.length * 6.2 + 9;
          ctx.fillStyle = "rgba(4,6,12,.82)"; ctx.fillRect(x + 1, y + 1, tw, 15);
          ctx.fillStyle = g.unit.on ? "#fff" : "#fff8"; ctx.font = "10px " + MONO; ctx.textBaseline = "middle"; ctx.textAlign = "left";
          ctx.fillText(s, x + 5, y + 9);
        }
      } else {
        const l = g.lib, head = 17 * k;
        ctx.strokeStyle = tint(l.name); ctx.lineWidth = 1.5; ctx.strokeRect(x, y, w, h);
        ctx.fillStyle = tint(l.name); ctx.font = "700 12px " + MONO; ctx.textBaseline = "middle"; ctx.textAlign = "left";
        const s = l.name + "  " + (100 * l.mb / l.bytes).toFixed(1) + "%";
        ctx.fillText(clip(s, w - 10, 7.3), Math.max(x, 0) + 6, Math.max(y, 0) + Math.min(head, 17) / 2 + 1);
      }
    }
    for (const [f, c, lw] of [[S.pin, pal.accent, 3], [S.hover, "#ffffff", 2]]) {
      if (!f || !f.box) continue;
      ctx.strokeStyle = c; ctx.lineWidth = lw;
      ctx.strokeRect(X(f.box.x0), Y(f.box.y0), Math.max(2, (f.box.x1 - f.box.x0) * k), Math.max(2, (f.box.y1 - f.box.y0) * k));
    }
  }
  function hint(t) {
    const z = t.k < 10 ? t.k.toFixed(1) : Math.round(t.k);
    if (S.view === "addr") {
      const r = Math.max(0, Math.floor(-t.y / (RH * t.k)));
      $("#hint").textContent = hex(LO + r * BPR) + " at the top · " + (BPR / 1024) + " KiB a row · " + z + "×";
    } else $("#hint").textContent = "area = bytes · grouped by library and file · " + z + "×";
  }

  function at(ev) {
    const r = cv.getBoundingClientRect(), t = T[S.view];
    const px = ev.clientX - r.left, py = ev.clientY - r.top;
    if (S.view === "tree") {
      const x = (px - t.x) / t.k, y = (py - t.y) / t.k;
      for (const n of leaves) if (x >= n.x0 && x < n.x1 && y >= n.y0 && y < n.y1) return n.f;
      return null;
    }
    if (px < GUT) return null;
    const row = Math.floor((py - t.y) / (RH * t.k)), col = (px - t.x - GUT * t.k) / ((W - GUT) / BPR * t.k);
    if (row < 0 || row >= rows || col < 0 || col >= BPR) return null;
    const a = LO + row * BPR + col, i = d3.bisector(f => f.a).right(F, a) - 1;
    return i >= 0 && a < F[i].a + F[i].s ? F[i] : null;
  }
  function describe(f) {
    const p = pctOf(f);
    return STATE[f.st] + (f.st === "s" ? (p == null ? ", not scored yet" : ", " + p.toFixed(1) + "% alike" + (f.stale ? " (older score)" : "")) : "");
  }
  cv.addEventListener("pointermove", ev => {
    const f = ev.pointerType === "touch" ? null : at(ev);
    if (f !== S.hover) { S.hover = f; draw(); }
    if (!f) { tip.style.display = "none"; return; }
    const where = f.file ? f.file.replace(/^src\//, "") : f.u ? "probably " + f.u.key : "";
    tip.innerHTML = `<b>${esc(f.name || short(f))}</b><span><em>${hex(f.a)}</em> · ${num(f.s)} bytes · <em>${describe(f)}</em></span>` +
      (where ? `<span>${esc(where)}</span>` : "") + (f.blk && BLK.get(f.blk) ? `<span>in the way: <em>${esc(BLK.get(f.blk).label)}</em></span>` : "") +
      (f.claim ? `<span>claimed in #${f.claim}</span>` : "");
    tip.style.display = "block";
    tip.style.borderLeftColor = f.st === "m" ? pal.m : f.st === "s" ? pal.s : f.st === "l" ? pal.dim : RAMP[0];
    const tw = tip.offsetWidth, th = tip.offsetHeight;
    tip.style.left = Math.max(8, Math.min(innerWidth - tw - 8, ev.clientX + 16)) + "px";
    tip.style.top = (ev.clientY + 20 + th > innerHeight ? ev.clientY - th - 12 : ev.clientY + 20) + "px";
  });
  cv.addEventListener("pointerleave", () => { S.hover = null; tip.style.display = "none"; draw(); });
  cv.addEventListener("click", ev => { const f = at(ev); pin(f && f.st !== "l" ? f : null); });

  function pin(f) {
    S.pin = f;
    const el = $("#detail");
    el.classList.toggle("on", !!f);
    draw();
    if (!f) return;
    const p = pctOf(f), b = f.blk && BLK.get(f.blk), note = D.notes && D.notes[f.a], addr = hex(f.a);
    const link = (href, text) => `<a href="${esc(href)}">${text}</a>`;
    const bits = [
      `<span class="tag ${f.st}">${STATE[f.st]}</span>`,
      `<code>${addr}</code>`, num(f.s) + " bytes",
      f.st === "s" ? (p == null ? "not scored yet" : p.toFixed(1) + "% alike" + (f.stale ? " (scored before its file last changed)" : "")) : "",
      f.file ? link(`${GH}/blob/${REF}/${f.file}`, esc(f.file)) : f.u ? "no file yet; its neighbours are in <code>" + esc(f.u.key) + "</code>" : "",
      f.saga ? link("https://github.com/opensagadev/saga/blob/main/src/" + f.saga, "saga has a body") : "",
      f.claim ? link(`${GH}/issues/${f.claim}`, "claimed in #" + f.claim) + (D.claims && D.claims[f.claim] ? " by " + esc(D.claims[f.claim]) : "") : "",
      f.how && f.st !== "m" ? "name from: " + esc(f.how) : "",
    ].filter(Boolean);
    el.innerHTML = `<button class="x" type="button" aria-label="Close">×</button><h4>${esc(f.name || short(f))}</h4>` +
      `<div class="meta">${bits.join(" <span>·</span> ")}</div>` +
      (f.st === "s" ? `<div class="note">${b ? "<b>In the way: " + esc(b.label) + ".</b> " : ""}${note ? esc(note) : "Nobody has written down what is in the way yet."} ` +
        (b ? link(`${GH}/blob/${REF}/brain/vc8/${b.card}`, "the habit card") + " · " : "") + (note ? link(`${GH}/blob/${REF}/brain/fn/${addr.slice(2)}.md`, "its note") : "") + "</div>" : "") +
      `<div class="meta"><button class="copy" type="button" data-c="make brief FUNC=${addr}">make brief FUNC=${addr}</button>` +
      (f.st !== "m" ? `<button class="copy" type="button" data-c="make ${f.st === "s" ? "match" : "new"} FUNC=${addr}">make ${f.st === "s" ? "match" : "new"} FUNC=${addr}</button>` : "") + "</div>";
    $(".x", el).onclick = () => pin(null);
    move(el, { opacity: [0, 1], y: [10, 0] }, { duration: .3 });
  }
  document.addEventListener("click", ev => {
    const b = ev.target.closest(".copy");
    if (!b || !navigator.clipboard) return;
    navigator.clipboard.writeText(b.dataset.c).then(() => { b.classList.add("ok"); setTimeout(() => b.classList.remove("ok"), 900); });
  });

  // fly to a rectangle of the current view's unzoomed layout
  function fly(x0, y0, x1, y1, most) {
    const left = S.view === "addr" ? GUT : 0;
    const k = Math.max(1, Math.min(most || KMAX, .88 * Math.min((W - left) / Math.max(1e-6, x1 - x0), H / Math.max(1e-6, y1 - y0))));
    const t = d3.zoomIdentity.translate(left / 2 + W / 2 - k * (x0 + x1) / 2, H / 2 - k * (y0 + y1) / 2).scale(k);
    sel.transition().duration(calm ? 0 : 850).ease(d3.easeCubicInOut).call(zoom.transform, t);
  }
  function flyTo(thing) { // a function, a unit or a library
    if (S.view === "tree") { const b = thing.box; if (b) fly(b.x0, b.y0, b.x1, b.y1, thing.a ? 60 : KMAX); return; }
    const fns = thing.a ? [thing] : thing.fns || thing.units.flatMap(u => u.fns);
    if (!fns.length) return;
    const lo = d3.min(fns, f => f.a) - LO, hi = d3.max(fns, f => f.a + f.s) - LO;
    const r0 = Math.floor(lo / BPR), r1 = Math.floor((hi - 1) / BPR), px = (W - GUT) / BPR;
    if (thing.a && r0 === r1) { const w = Math.max(thing.s * px, 4); fly(GUT + (lo % BPR) * px - w, r0 * RH - RH * 2, GUT + (lo % BPR) * px + 2 * w, (r1 + 1) * RH + RH * 2, 90); } else fly(GUT, r0 * RH, W, (r1 + 1) * RH, 40);
  }

  // --- controls ----------------------------------------------------------------------
  function seg(id, set) {
    const el = $(id), pill = $(".pill", el);
    const place = (animate) => {
      const b = $("button.on", el);
      const to = { left: b.offsetLeft + "px", width: b.offsetWidth + "px" };
      if (!animate || !move(pill, to, { type: "spring", stiffness: 500, damping: 34 })) Object.assign(pill.style, to);
    };
    el.addEventListener("click", ev => {
      const b = ev.target.closest("button");
      if (!b || b.classList.contains("on")) return;
      $$("button", el).forEach(x => x.classList.toggle("on", x === b));
      place(true); set(b.dataset.v);
    });
    place(false);
    return place;
  }
  const places = [
    seg("#view", v => { S.view = v; S.hover = null; sel.call(zoom.transform, T[v]); legend(); draw(); move(cv, { opacity: [.2, 1] }, { duration: .35 }); }),
    seg("#mode", v => { S.mode = v; legend(); draw(); }),
  ];
  $("#labels").onchange = e => { S.labels = e.target.checked; draw(); };
  $("#zi").onclick = () => sel.transition().duration(250).call(zoom.scaleBy, 1.8);
  $("#zo").onclick = () => sel.transition().duration(250).call(zoom.scaleBy, 1 / 1.8);
  $("#zr").onclick = () => sel.transition().duration(500).call(zoom.transform, d3.zoomIdentity);

  function legend() {
    const k = (c, t) => `<span><i style="background:${c}"></i>${t}</span>`;
    $("#legend").innerHTML = S.mode === "match"
      ? `<span>0%<span class="ramp" style="background:linear-gradient(90deg,${d3.range(0, 101, 10).map(i => RAMP[i]).join(",")})"></span>100% identical</span>` +
        k("repeating-linear-gradient(135deg,#b8860b 0 3px,#5c4300 3px 5px)", "stub, not scored yet") + k(pal.l, "library code, not counted")
      : k(pal.m, "matched") + k(pal.s, "stub: written, not exact") + k(pal.n, "to do, has a name") + k(pal.u, "to do") + k(pal.l, "library code, not counted");
  }

  // search: a name, a file or an address
  const q = $("#q");
  function search() {
    const s = q.value.trim().toLowerCase();
    if (!s) { S.hits = null; $("#qn").textContent = ""; draw(); return []; }
    const h = /^(0x)?[0-9a-f]{4,8}$/.test(s) ? s.replace(/^0x/, "").replace(/^0+/, "") : null;
    const hits = F.filter(f => f.st !== "l" && ((f.name && f.name.toLowerCase().includes(s)) || (f.u && f.u.key.toLowerCase().includes(s)) ||
      (h && f.a.toString(16).startsWith(h))));
    S.hits = new Set(hits);
    $("#qn").textContent = num(hits.length) + " found";
    draw();
    return hits;
  }
  q.addEventListener("input", search);
  q.addEventListener("keydown", e => {
    if (e.key !== "Enter") return;
    const hits = search().filter(f => f.u.on);
    if (hits.length) { flyTo(hits[0]); pin(hits[0]); }
  });

  // the file tree
  const files = $("#files");
  const pc = (a, b) => b ? (100 * a / b).toFixed(0) + "%" : "";
  const bar = x => `<span class="bar"><u style="width:${(100 * x.mb / x.bytes).toFixed(1)}%"></u><u style="width:${(100 * x.sb / x.bytes).toFixed(1)}%"></u></span>`;
  files.innerHTML = libs.map((l, i) => `<details open><summary><input type="checkbox" checked data-l="${i}" aria-label="${esc(l.name)}"><span class="n" data-l="${i}" style="color:${tint(l.name)}">${esc(l.name)}</span><span class="p">${pc(l.mb, l.bytes)}</span>${bar(l)}</summary>` +
    l.units.map(u => `<label class="f" title="${esc(u.key)}${u.guess ? " (by its neighbours)" : ""}"><input type="checkbox" checked data-u="${units.indexOf(u)}"><span class="n" data-u="${units.indexOf(u)}">${esc(u.label)}</span><span class="p">${pc(u.mb, u.bytes)}</span>${bar(u)}</label>`).join("") + "</details>").join("");
  function sync() {
    $$("input[data-u]", files).forEach(c => c.checked = units[c.dataset.u].on);
    $$("input[data-l]", files).forEach(c => { const us = libs[c.dataset.l].units, n = us.filter(u => u.on).length; c.checked = n > 0; c.indeterminate = n > 0 && n < us.length; });
    draw();
  }
  files.addEventListener("change", e => {
    const c = e.target;
    if (c.dataset.u) units[c.dataset.u].on = c.checked;
    if (c.dataset.l) libs[c.dataset.l].units.forEach(u => u.on = c.checked);
    sync();
  });
  files.addEventListener("click", e => {
    const n = e.target.closest("span.n");
    if (!n) return;
    e.preventDefault();
    const thing = n.dataset.u ? units[n.dataset.u] : libs[n.dataset.l];
    (thing.units || [thing]).forEach(u => u.on = true);
    sync(); flyTo(thing);
  });
  $("#all").onclick = () => { units.forEach(u => u.on = true); sync(); };
  $("#none").onclick = () => { units.forEach(u => u.on = false); sync(); };
  $("#fq").addEventListener("input", e => {
    const s = e.target.value.trim().toLowerCase();
    $$(".f", files).forEach(el => el.classList.toggle("hide", !!s && !el.title.toLowerCase().includes(s)));
  });
  function only(l) { units.forEach(u => u.on = u.lib === l); sync(); }

  const chip = $("#chip");
  function blocker(code) {
    S.blk = S.blk === code ? null : code;
    chip.classList.toggle("on", !!S.blk);
    if (S.blk) $("span", chip).textContent = "stubs: " + BLK.get(S.blk).label;
    $$(".blk").forEach(el => el.classList.toggle("on", el.dataset.b === S.blk));
    draw();
  }
  $("button", chip).onclick = () => blocker(S.blk);

  // --- the climb: history and libraries -------------------------------------------------
  function chart() {
    const svg = d3.select("#chart"), w = $("#chart").clientWidth, h = 320, m = { t: 16, r: 18, b: 28, l: 40 };
    let hist = (D.history || []).map(r => ({ t: r[0], p: 100 * r[3] / D.total, n: r[2] }));
    svg.selectAll("*").remove();
    if (hist.length < 2) { svg.append("text").attr("x", 12).attr("y", 30).attr("fill", pal.dim).text("No history in this build (a shallow clone)."); return; }
    let hi = 0;
    hist.forEach(d => { d.t = hi = Math.max(hi, d.t); });
    hist.push({ t: Math.max(hi, Date.parse(D.generated) / 1000 || hi), p: D.pct, n: C.matched });
    // one step per sampled commit, not per day: the work came in bursts
    const x = d3.scaleLinear().domain([0, hist.length - 1]).range([m.l, w - m.r]);
    const days = [];
    hist.forEach((d, i) => {
      d.i = i; d.day = new Date(d.t * 1000).toLocaleDateString("en", { month: "short", day: "numeric" });
      if (!i || d.day !== hist[i - 1].day) days.push(d);
    });
    let edge = -1e9;
    const ticks = days.filter(d => x(d.i) - edge >= 58 && (edge = x(d.i), true));
    const y = d3.scaleLinear().domain([0, Math.ceil((D.pct + 4) / 10) * 10]).range([h - m.b, m.t]);
    svg.attr("viewBox", `0 0 ${w} ${h}`);
    svg.append("defs").html(`<linearGradient id="fade" x1="0" x2="0" y1="0" y2="1"><stop offset="0" stop-color="${pal.accent}" stop-opacity=".45"/><stop offset="1" stop-color="${pal.accent}" stop-opacity="0"/></linearGradient>`);
    svg.append("g").attr("class", "grid").selectAll("line").data(y.ticks(5)).join("line").attr("x1", m.l).attr("x2", w - m.r).attr("y1", y).attr("y2", y);
    svg.append("g").attr("class", "axis").attr("transform", `translate(0,${h - m.b})`).call(d3.axisBottom(x).tickValues(ticks.map(d => d.i)).tickFormat(i => hist[i].day).tickSizeOuter(0));
    svg.append("g").attr("class", "axis").attr("transform", `translate(${m.l},0)`).call(d3.axisLeft(y).ticks(5).tickFormat(d => d + "%").tickSize(0).tickPadding(8)).select(".domain").remove();
    const X = d => x(d.i);
    svg.append("path").attr("class", "area").attr("d", d3.area().x(X).y0(y(0)).y1(d => y(d.p)).curve(d3.curveStepAfter)(hist));
    const line = svg.append("path").attr("class", "line").attr("d", d3.line().x(X).y(d => y(d.p)).curve(d3.curveStepAfter)(hist));
    return line.node();
  }
  $("#libs").innerHTML = libs.map((l, i) => `<div class="lib" data-l="${i}"><b style="color:${tint(l.name)}">${esc(l.name)}<small>${num(l.nm)} of ${num(l.nf)}</small></b>` +
    `<div class="stack"><u data-w="${(100 * l.mb / l.bytes).toFixed(2)}"></u><u data-w="${(100 * l.sb / l.bytes).toFixed(2)}"></u></div><div class="pc">${(100 * l.mb / l.bytes).toFixed(1)}%</div></div>`).join("") +
    '<p class="sub" style="margin:12px 6px 0;font-size:13px">A function with no file yet is counted where its neighbours are.</p>';
  $("#libs").addEventListener("click", e => {
    const el = e.target.closest(".lib");
    if (!el) return;
    const l = libs[el.dataset.l];
    only(l); $("#map").scrollIntoView();
    setTimeout(() => flyTo(l), 500);
  });

  // --- areas, recently matched ---------------------------------------------------------------
  $("#areas").innerHTML = (D.areas || []).filter(r => r[2]).map(([name, what, nf, nm, bytes, mb, sb]) =>
    `<div class="area"><b>${esc(name)}<small>${esc(what)}</small></b>` +
    `<div class="stack"><u data-w="${(100 * mb / bytes).toFixed(2)}"></u><u data-w="${(100 * sb / bytes).toFixed(2)}"></u></div>` +
    `<div class="pc">${(100 * mb / bytes).toFixed(1)}%<small>${num(nm)} of ${num(nf)}</small></div></div>`).join("") +
    '<p class="sub" style="margin:12px 6px 0;font-size:13px">Sorted by source file name, so it is rough: most of the game\'s code has no real name yet and sits in the last row.</p>';
  const ago = t => {
    const d = Math.max(0, Math.round((Date.parse(D.generated) / 1000 - t) / 86400));
    return d < 1 ? "today" : d === 1 ? "yesterday" : d < 60 ? d + " days ago" : new Date(t * 1000).toLocaleDateString("en", { month: "short", year: "numeric" });
  };
  $("#recent").innerHTML = (D.recent || []).map(([t, sha, pr, who, models, n, b, addrs]) => {
    const fns = addrs.map(a => byAddr.get(a)).filter(Boolean).map(f => esc(short(f))).join(", ");
    const link = pr ? `<a href="${GH}/pull/${pr}">#${pr}</a>` : `<a href="${GH}/commit/${esc(sha)}">${esc(sha.slice(0, 7))}</a>`;
    return `<div class="rec"><b>${num(n)} function${n === 1 ? "" : "s"}<small>${kb(b)}</small></b>` +
      `<div><span>${esc(who)}${models.length ? ` <small>with ${models.map(esc).join(", ")}</small>` : ""}</span><small>${link} · ${ago(t)}${fns ? " · " + fns + (n > addrs.length ? ", …" : "") : ""}</small></div></div>`;
  }).join("") || '<p class="sub">No history in this build (a shallow clone).</p>';
  const month = (D.history || []).filter(r => r[0] <= Date.parse(D.generated) / 1000 - 30 * 86400).pop();
  if (month) {
    const up = D.pct - 100 * month[3] / D.total;
    $("#trend").textContent = up > 0 ? "Up " + up.toFixed(2) + " points in the last 30 days." : "";
  }

  // --- credits: who did it ---------------------------------------------------------------------
  const people = D.people || [], bots = D.machines || [];
  const pay = D.credits || [];
  $("#board").innerHTML = pay.length ? '<h3>Matched, by who opened the pull request</h3><table class="tbl"><thead><tr><th>Who</th><th>Functions</th><th>Bytes</th><th>Written with</th></tr></thead><tbody>' +
    pay.map(([who, login, n, b, models]) => `<tr><td>${login ? `<a href="https://github.com/${encodeURIComponent(login)}">${esc(who)}</a>` : esc(who)}</td><td>${num(n)}</td><td>${num(b)}</td><td>${models.map(esc).join(", ")}</td></tr>`).join("") +
    '</tbody></table><p class="sub" style="margin:12px 0 0;font-size:13px">Only merged work whose functions still match counts, credited to whoever opened the pull request; the model is the one named in its Co-Authored-By trailer. Attempts are not counted.</p>' : "";
  const src = D.sources || [];
  if (src.length) $("#board").insertAdjacentHTML("beforeend", '<h3>Whose code it was first</h3><table class="tbl"><thead><tr><th>Source</th><th>Functions</th><th>Bytes</th></tr></thead><tbody>' +
    src.map(([name, url, n, b]) => `<tr><td><a href="${esc(url)}">${esc(name)}</a></td><td>${num(n)}</td><td>${num(b)}</td></tr>`).join("") +
    '</tbody></table><p class="sub" style="margin:12px 0 0;font-size:13px">The first row counts functions whose pull request says they were ported from saga or saga-pc; the second is libogg and libvorbis, built from the upstream Xiph source. These are also credited to whoever opened the pull request above.</p>');
  $("#crew").innerHTML = (people.length ? '<h3>Contributors</h3><div class="wall">' + people.map(([login, id, n]) =>
    `<a class="who" href="https://github.com/${encodeURIComponent(login)}"><img src="https://avatars.githubusercontent.com/u/${+id}?s=128&amp;v=4" width="56" height="56" loading="lazy" alt="">` +
    `<b>${esc(login)}</b><small>${num(n)} commit${n === 1 ? "" : "s"}</small></a>`).join("") + "</div>" : "") +
    (bots.length ? '<p class="bots"><span>Commits co-written with</span>' + bots.map(([name, n]) => `<i>${esc(name)} <small>${num(n)}</small></i>`).join("") + "</p>" : "");

  // --- stubs: what is in the way ---------------------------------------------------------------
  const tally = d3.rollups(F.filter(f => f.st === "s"), v => ({ n: v.length, b: d3.sum(v, f => f.s) }), f => f.blk || "none").sort((a, b) => b[1].n - a[1].n);
  const most = d3.max(tally, d => d[1].n) || 1;
  $("#stubsub").innerHTML = `<b>${num(C.stub)}</b> functions are written but not byte-identical yet. Each one's note in <a href="${GH}/tree/${REF}/brain/fn">brain/fn</a> says what is in the way, and this counts them. Work a habit out once, write it up in <a href="${GH}/tree/${REF}/brain/vc8">brain/vc8</a>, and every stub in its row is one retry from matched. Click a row to see its stubs on the map.`;
  $("#blks").innerHTML = tally.map(([code, v]) => {
    const b = BLK.get(code) || { label: code, card: "README.md" };
    return `<div class="blk" data-b="${esc(code)}"><div><b>${esc(b.label)}</b><small><a href="${GH}/blob/${REF}/brain/vc8/${b.card}">brain/vc8/${esc(b.card)}</a></small></div>` +
      `<div class="barw"><u data-w="${(100 * v.n / most).toFixed(1)}"></u></div><div class="n">${num(v.n)} <small>${kb(v.b)}</small></div></div>`;
  }).join("");
  $("#blks").addEventListener("click", e => {
    const el = e.target.closest(".blk");
    if (!el || e.target.closest("a")) return;
    blocker(el.dataset.b);
    if (S.blk) $("#map").scrollIntoView();
  });

  // --- start here ---------------------------------------------------------------------------------
  $("#next").innerHTML = (D.next || []).map(([a, effort, why]) => {
    const f = byAddr.get(a);
    return f ? `<div class="next"><span class="tag ${esc(effort)}">${esc(effort)}</span><div><b title="${esc(f.name || "")}">${esc(short(f))}</b><small>${hex(a)} · ${num(f.s)} bytes · ${esc(why)}</small></div>` +
      `<button class="copy" type="button" data-c="make new FUNC=${hex(a)}">make new FUNC=${hex(a)}</button></div>` : "";
  }).join("") || '<p class="sub">Nothing is ready right now.</p>';

  // --- reveals, resize ----------------------------------------------------------------------------------
  const grow = el => $$("u[data-w]", el).forEach((u, i) => {
    if (!move(u, { width: ["0%", u.dataset.w + "%"] }, { duration: .9, delay: .04 * i, ease: [.16, 1, .3, 1] })) u.style.width = u.dataset.w + "%";
  });
  let drawn = false;
  const seen = el => {
    el.classList.add("in");
    grow(el);
    if (el.contains($("#chart")) && !drawn) {
      drawn = true;
      const p = chart();
      if (p && !calm) { const n = p.getTotalLength(); p.style.strokeDasharray = n; move(p, { strokeDashoffset: [n, 0] }, { duration: 1.8, ease: "easeInOut" }); }
    }
  };
  const io = new IntersectionObserver(es => es.forEach(e => { if (e.isIntersecting) { io.unobserve(e.target); seen(e.target); } }), { rootMargin: "0px 0px -8% 0px" });
  $$(".reveal").forEach(el => io.observe(el));
  const nav = $(".top nav"); // a strip that scrolls sideways on a phone: keep the current section's link in it
  const spy = new IntersectionObserver(es => es.forEach(e => {
    if (e.isIntersecting) $$("a", nav).forEach(a => {
      const on = a.getAttribute("href") === "#" + e.target.id;
      a.classList.toggle("on", on);
      if (on) nav.scrollTo({ left: a.offsetLeft - nav.offsetLeft - 24, behavior: calm ? "auto" : "smooth" });
    });
  }), { rootMargin: "-45% 0px -50% 0px" });
  $$("main section").forEach(s => spy.observe(s));

  function resize() {
    layout();
    T.addr = T.tree = d3.zoomIdentity;
    sel.call(zoom.transform, d3.zoomIdentity);
    if (drawn) chart();
    places.forEach(p => p(false));
    paint();
  }
  palette(); legend(); resize();
  if (document.fonts && document.fonts.ready) document.fonts.ready.then(() => places.forEach(p => p(false)));
  let timer;
  new ResizeObserver(() => { clearTimeout(timer); timer = setTimeout(() => { if (Math.round(stage.clientWidth) !== W || Math.round(stage.clientHeight) !== H) resize(); }, 120); }).observe(stage);
})();
