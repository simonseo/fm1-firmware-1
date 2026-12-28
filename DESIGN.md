# Design of the web pages

The pages wear the firmware's own look. `source/firmware/src/buoyage_gfx.c` is the authority: when a colour or a shape changes
there, it changes in `source/web/site.css` too.

## Colour

Six themes, the firmware's: Daylight (default), Midnight, Braun Amber, Matcha Paper, Acid Lab, Crimson Tape. Each sets the
same names: `--bg`, `--panel`, `--tile` (chosen), `--track`, `--line`, `--accent`, `--on` (ink on the accent), `--ink`,
`--soft` (secondary text; a little stronger than the firmware's grey, for 4.5:1), `--warm`, `--warn`, `--kw` and `--kb` (the keys).
The theme is chosen in the top bar and kept in `localStorage` (`buoyage-theme`); in the emulator it is the FM-1's own setting too.

## Type

DejaVu Sans, as on the screen, self-hosted in `docs/fonts`: Bold for headings, names and values, Book for running text at 16px
or more. Monospace only for file names and logs.

## Shapes

- Flat and square: no shadow, gradient, outline or rounded corner. Only dials and knobs are round.
- Surfaces are told apart by a step in tone, 6px apart, as the K1–K4 tiles.
- The chosen thing has the `--tile` tone and an accent bar at its left; the current tab, an accent line under it.
- A value is a pie dial. The primary action is one accent tile or button.

## Pictures

Real screens of the firmware, 240 x 240, `image-rendering: pixelated`, never redrawn. `data-screen="NAME"` shows
`docs/screens/THEME/NAME.png` in the theme chosen; `data-play` is a moving one, left out with reduced motion.

## Motion

The wave of the home page is the firmware's sound, frame by frame. Things arrive once, rising or wiped open.
`prefers-reduced-motion` stops all of it, and nothing is hidden without the script.
