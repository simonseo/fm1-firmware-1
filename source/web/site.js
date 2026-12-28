/* every page: the theme chosen (kept for the next visit), the firmware's screens in that theme, things arriving */
window.KW = (() => {
  "use strict";
  const NAMES = ["daylight", "midnight", "braun-amber", "matcha-paper", "acid-lab", "crimson-tape"];
  const LABEL = ["Daylight", "Midnight", "Braun Amber", "Matcha Paper", "Acid Lab", "Crimson Tape"];
  const root = document.documentElement, base = root.dataset.base || "", still = matchMedia("(prefers-reduced-motion: reduce)");
  const all = (s, r = document) => [...r.querySelectorAll(s)], heard = [];
  let now = Math.max(0, NAMES.indexOf(root.dataset.theme));
  const src = (name, t = now) => `${base}docs/screens/${NAMES[t]}/${name}.png`;
  const shown = img => (img.dataset.play && !still.matches ? img.dataset.play : img.dataset.screen);
  function paint() {
    root.dataset.theme = NAMES[now];
    all("img[data-screen]").forEach(i => { const u = src(shown(i)); if (i.getAttribute("src") !== u) i.src = u; });
    all("[data-theme-name]").forEach(e => { e.textContent = LABEL[now]; });
    all("[data-theme-set]").forEach(e => e.setAttribute("aria-pressed", String(+e.dataset.themeSet === now)));
    const s = document.getElementById("theme"); if (s) s.value = now;
    heard.forEach(f => f(now));
  }
  function theme(t, keep = true) {
    t = ((t % 6) + 6) % 6;
    if (t === now) return;
    now = t;
    if (keep) try { localStorage.setItem("kw-theme", NAMES[t]); } catch (e) {}
    if (document.startViewTransition && !still.matches && !document.hidden) document.startViewTransition(paint); else paint();
  }
  const sel = document.getElementById("theme");
  if (sel) sel.addEventListener("change", () => theme(+sel.value));
  document.addEventListener("click", e => {
    const b = e.target.closest("[data-theme-set], [data-theme-next]");
    if (b) theme(b.dataset.themeSet === undefined ? now + 1 : +b.dataset.themeSet);
  });
  window.addEventListener("storage", e => { if (e.key === "kw-theme" && NAMES.includes(e.newValue)) theme(NAMES.indexOf(e.newValue), false); });
  still.addEventListener("change", paint);
  paint();
  const cur = document.querySelector(".tabs [aria-current]");
  if (cur && cur.parentElement.scrollWidth > cur.parentElement.clientWidth) cur.parentElement.scrollLeft = cur.offsetLeft - 40;
  const items = all("[data-in]");
  if (!("IntersectionObserver" in window)) items.forEach(e => e.classList.add("in"));
  else {
    const io = new IntersectionObserver(es => es.forEach(e => { if (e.isIntersecting) { e.target.classList.add("in"); io.unobserve(e.target); } }), { rootMargin: "0px 0px -8% 0px" });
    items.forEach(e => io.observe(e));
  }
  return { theme, src, still, get now() { return now; }, on: f => { heard.push(f); } };
})();
