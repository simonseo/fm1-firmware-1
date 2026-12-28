#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""The web pages' common part: the head, the top bar, the close, web/site.css and web/site.js put into the page (each
page stays one file; only the typeface and the screens are beside it, in docs/). A page's source is a <title>, an optional
<meta>, a <style> with what is its own, then its content. Run from anywhere:
   python3 source/tools/sitepage.py     -> index.html, cheatsheet.html, data.html"""
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
WEB = ROOT / "source/web"
REPO = "https://github.com/simonseo/fm1-firmware-1"
KOFI = "https://ko-fi.com/omnipotard"
TABS = [("index.html", "Home"), ("emulator/index.html", "Emulator"), ("installer.html", "Install"), ("manual.html", "Manual"),
        ("cheatsheet.html", "Cheat sheet"), ("data.html", "Data")]
THEMES = ["Daylight", "Midnight", "Braun Amber", "Matcha Paper", "Acid Lab", "Crimson Tape"]
DIAL = '<svg class="dial" viewBox="0 0 32 32" aria-hidden="true"><circle cx="16" cy="16" r="16"/><circle cx="16" cy="16" r="8" transform="rotate(-90 16 16)"/></svg>'


def version():
    """the newest package's: 1.2.22b"""
    names = [p.name for p in (ROOT / "install").glob("k-wasub-*.fwsc")]
    return re.search(r"k-wasub-([\d.]+[a-z]?)", sorted(names, key=lambda n: [int(x) for x in re.findall(r"\d+", n)])[-1]).group(1)


def screen(name, alt, cls="scr", play="", base="", eager=False):
    """a screen of the firmware, in the theme chosen (docs/screens, made by tests/manual_shots.py)"""
    return (f'<img class="{cls}" data-screen="{name}"' + (f' data-play="{play}"' if play else "") + f' src="{base}docs/screens/daylight/{name}.png" '
            f'width="240" height="240" alt="{alt}"' + ("" if eager else ' loading="lazy"') + ">")


def wrap(source, name):
    """the whole page, for the file `name` (from the repository's root)"""
    base = "../" * name.count("/")
    head, body = source.split("</style>", 1)
    head += "</style>"
    body = re.sub(r"\[\[(\S+?)(?:/(\S+?))? \| (.+?)\]\]", lambda m: screen(m[1], m[3], play=m[2] or "", base=base), body)
    tabs = "".join(f'<a href="{base}{f}"' + (' aria-current="page"' if f == name else "") + f">{t}</a>" for f, t in TABS)
    opts = "".join(f'<option value="{i}">{t}</option>' for i, t in enumerate(THEMES))
    css = (WEB / "site.css").read_text().replace("__BASE__", base)
    out = f'''<!doctype html>
<!-- SPDX-License-Identifier: GPL-3.0-only -- generated (source/tools/sitepage.py): change the files in source/web, not this one -->
<html lang="en" data-base="{base}">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
<script>(function(r){{r.classList.add("js");try{{var t=localStorage.getItem("kw-theme");if(t)r.dataset.theme=t}}catch(e){{}}}})(document.documentElement)</script>
<style>
{css}</style>
{head.strip()}
</head>
<body>
<a class="skip" href="#main">Skip to the content</a>
<header class="bar"><div class="wrap"><a class="brand" href="{base}index.html">K-WASUB</a>
<nav class="tabs" aria-label="Pages">{tabs}</nav>
<div class="theme">{DIAL}<select id="theme" aria-label="Theme">{opts}</select></div></div></header>
{body.strip()}
</body>
</html>
'''
    foot = f'''<footer class="end"><div class="wrap">
<p>A fork of <a href="https://github.com/Guizmoh/K-WASUB_Firmware_for_FM1">Guizmoh’s K-WASUB</a>, born from <a href="https://github.com/Guizmoh/Kawa-Tracker-Fm1">KAWA</a> (Omnipotard / Leo Kuroshita, Hügelton Instruments), whose FM-1 platform it reuses. Not affiliated with M-VAVE.</p>
<p>Free software, <a href="{base}LICENSE">GPL-3.0</a>. Version {version()}, a beta. The <a href="{REPO}">source code</a> and the <a href="{base}docs/SPECIFICATIONS.md">specifications</a> are open.</p>
<ul>{"".join(f'<li><a href="{base}{f}">{t}</a></li>' for f, t in TABS)}<li><a href="{base}index.html#news">What’s new</a></li><li><a href="{base}index.html#don">Support</a></li></ul>
<p class="name" aria-hidden="true">K-WASUB</p></div></footer>
<script>
{(WEB / "site.js").read_text()}</script>'''
    assert out.count("__END__") == 1, name
    return out.replace("__END__", foot).replace("__KSUB_VER__", version())


def build():
    home = (WEB / "home.html").read_text().replace("__NEWS__", (WEB / "news.html").read_text()).replace("__HUES__", "".join(
        f'<button type="button" data-theme-set="{i}" aria-pressed="{str(not i).lower()}" data-in style="--i:{i}"><img class="scr" src="docs/screens/{t.lower().replace(" ", "-")}/osc.png" '
        f'width="240" height="240" alt="" loading="lazy"><span>{t}</span></button>' for i, t in enumerate(THEMES))).replace("__WAVE__", (WEB / "wave.b64").read_text().strip())
    pages = {"index.html": home, "cheatsheet.html": (WEB / "cheatsheet.html").read_text(),
             "data.html": (WEB / "data.html").read_text().replace("__KWLINK_JS__", (WEB / "kwlink.js").read_text())}
    for name, source in pages.items():
        page = wrap(source, name)
        (ROOT / name).write_text(page)
        print(name, len(page), "B")


if __name__ == "__main__":
    build()
