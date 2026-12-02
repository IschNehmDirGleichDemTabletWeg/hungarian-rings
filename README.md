# Hungarian Rings

A browser version of the classic two-ring bead puzzle "Hungarian Rings" (E. Pap / Politoys, 1982). Play it virtually, rebuild your physical puzzle bead by bead, and get the next move suggested by a solver that runs in your browser.

**Play it online: https://ischnehmdirgleichdemtabletweg.github.io/hungarian-rings/**

Single self-contained file: `index.html` (HTML + SVG + JavaScript, solver embedded as WebAssembly). No server, no dependencies.

<img width="357" height="482" alt="grafik" src="https://github.com/user-attachments/assets/2e4fcb8a-c4f4-4bab-b2dd-ba7087d2c9d7" />

## Features

- Touch control: drag a finger around a ring to rotate it (one step per bead), or tap the curved banana-shaped arrow buttons next to each ring. Mouse dragging works too.
- Two interlocking rings with 38 beads, turn each ring clockwise or counter-clockwise with the four curved arrow buttons (keyboard: `a` / `s` = top ring, `k` / `l` = bottom ring).
- **Goal dropdown**: choose one of the 16 possible solved arrangements (every colour forms one contiguous row on a ring). Choosing a goal shows that solved board right away.
- **Mischen / Shuffle** (button in the upper ring): shuffles the board from the chosen goal, so the puzzle is always solvable.
- **Lösung (hint) toggle**: shows the next move only, never moves for you. The matching arrow button turns blue. The text shows ring and direction, e.g. "Unten ↺ 3" (bottom ring, counter-clockwise, 3 steps).
- **Bauen (build mode)**: pick a colour and tap beads to recreate the state of your real puzzle, then press Fertig. A solution is computed for that state.
- **Colors** menu (theme and bead colors) and 3D-style beads.
- Step counter and a **Help** lightbox (top right) with a link to this README.
- Works on phones (touch) and in light/dark mode.
- **Multilingual**: language menu (flag + code) top right, German and English included, more languages can be added by dropping files into `lang/` (see "Translating").

## Puzzle model

- 38 slots, two rings of 20 slots each, sharing 2 junction slots.
- Colours: red 11, black 10, yellow 9, blue 8 (as counted on the author's copy).
- Slot indices: JL=0, JR=1, O1..O14=2..15, U1..U4=16..19, L1..L4=20..23, P1..P14=24..37.
- Top ring cycle: `[0,2,3,4,5,6,7,8,9,10,11,12,13,14,15,1,23,22,21,20]`
- Bottom ring cycle: `[0,19,18,17,16,1,24,25,26,27,28,29,30,31,32,33,34,35,36,37]`
- One step moves every bead of a ring one position along its cycle (positive = clockwise).
- Goal: every colour is one contiguous arc of one ring. There are 16 exact goal states.

## Solver

- Beam search with a Hamming-distance heuristic, written in C and compiled to WebAssembly (clang, wasm32, freestanding), embedded as base64 in `index.html`.
- Runs in a Web Worker created from a Blob, so the UI stays responsive.
- Tries beam widths 30000, 60000, 100000 in turn. Typical solve time is seconds, worst cases up to about a minute.
- Known limitation: with a fixed single goal the beam search does not always find a path (in one test from one start state only 5 of 16 goals were solved). Then the game shows a message. Choose another goal.
- A small pearl "Reset" button at the bottom clears all saved settings (language, colors, theme, sound, goal) and reloads the page fresh.
- When the solver finds nothing, a dialog (translated in every language) explains briefly how the solver works and its limits, and asks the player to first sort the colors roughly by hand (bring beads of the same color together) and then start the solver again.
- Hint plan: a list of single steps `[ring, +1/-1]`. If the player plays the suggested step it is removed, otherwise the inverse step is prepended.

## Usage

1. Open `index.html` in a browser (or host it, e.g. GitHub Pages).
2. Choose a goal arrangement in the dropdown at the bottom.
3. Press **Mischen** (Shuffle) in the upper ring, then turn the rings with the arrows.
4. Turn on **Lösung** if you want the next move shown.
5. To copy a real puzzle: **Bauen**, colour the beads, **Fertig**.

## Notes

- Beads rendered as SVG, coordinates rotated 180 degrees (hole ring on top, matching the physical puzzle photo orientation used during development).
- The preferred goal is stored in `localStorage` (if the browser allows it).

## Background

Hungarian Rings was patented as a puzzle in the 1980s by Ernő Pap, sold by Politoys in 1982; a similar two-ring idea appears in an 1892 patent by Churchill. Standard sets usually have 9/9/10/10 beads per colour, the author's copy was counted differently.

## Repository layout

- `index.html` - the finished game (generated, open it directly)
- `src/template.html` - game source with placeholders for goals, solver and languages
- `sound/` - move sounds (`.mp3`, `.wav` or `.ogg`, short clips under 1 s). One is played at random per ring step. Add more files and run `build.py`.
- `lang/` - one `<id>.json` and one `<id>.png` flag per language, e.g. `de-de.json` / `de-de.png`
- `fonts/` - embedded title font (Lilita One) and its license
- `VERSION` - version number shown in the game (edit it, then run `build.py`)
- `icon/` - favicon (SVG, PNG 32x32, ICO) and apple-touch-icon (180x180 PNG), embedded into `index.html` by `build.py`
- `build.py` - builds `index.html` from the template, the solver and all languages in `lang/` (`python3 build.py`)
- `solver/wasm/beam.c` - beam search solver in C, `beam.wasm` is the compiled version embedded in the game
- `solver/wasm/test*.js` - Node tests for the wasm solver
- `solver/tools/` - earlier analysis tools (Python model, meet-in-the-middle and beam search in C++, goal list)

Compile example (tested for the C source, flags may need tuning):

```
clang --target=wasm32 -O3 -nostdlib -ffreestanding -fno-builtin -Wl,--no-entry -Wl,--export-all -Wl,--initial-memory=268435456 -o beam.wasm beam.c
```

## Translating

The game supports every language that has a file in `lang/`. To add one (e.g. Italian):

1. Copy `lang/en-us.json` to `lang/it-it.json` (lowercase `language-REGION`, same name as the flag file).
2. Set `"code"` (short code shown in the menu, e.g. `IT`), `"name"` (language name in that language) and translate every value in `"strings"`. Keep placeholders like `{n}`, `{s}`, `{p}`, `{list}` unchanged. Missing keys fall back to English.
3. Add the flag as `lang/it-it.png`: **PNG, 48 x 32 px (3:2)**. Without a flag file only the code is shown.
4. Optional: add the id to `lang/order.txt` to choose its position in the menu (otherwise it is appended alphabetically).
5. Run `python3 build.py`. The new language appears in the menu automatically.

The start language is the browser language if available (exact match, then same language), otherwise English. The choice is stored in `localStorage`.

## Languages

| Code | Language | File |
|------|----------|------|
| DE | Deutsch | `lang/de-de.json` |
| EN | English | `lang/en-us.json` |
| HU | Magyar | `lang/hu-hu.json` |
| FR | Francais | `lang/fr-fr.json` |
| ES | Espanol | `lang/es-es.json` |
| IT | Italiano | `lang/it-it.json` |
| PT | Portugues (Portugal) | `lang/pt-pt.json` |
| NL | Nederlands | `lang/nl-nl.json` |
| CS | Cestina (Czech) | `lang/cs-cz.json` |
| PL | Polski | `lang/pl-pl.json` |
| EO | Esperanto | `lang/eo.json` |

The menu order is defined in `lang/order.txt` (one id per line). Languages that are not listed there are appended alphabetically.

**Note: translations may contain errors.** German and English are the reference translations. The other languages were machine-translated by Claude and have not been reviewed by native speakers. Corrections via pull request are very welcome. Other scripts (Greek, Cyrillic, ...) work the same way: just add `lang/<id>.json` and `lang/<id>.png`.

## Changelog

### v1.5
- Four curved banana-shaped rotation buttons with curved arrows next to the rings (replace the round buttons).
- Touch control: drag a finger (or the mouse) around a ring to rotate it, one step per bead, with smooth bead motion.
- Dialog (all languages) when the solver finds nothing: explains briefly how the solver works, its limits, and asks to sort the colors roughly by hand first and then start the solver again.
- Pearl "Reset" button at the bottom: clears saved settings and reloads the page fresh.
- Selected color button in Build mode has a bright green border (#64FF35), also on the black button.
- Shuffle now solves the shuffled position directly.
- README: screenshot added.

### v1.4
- Title in comic style (font "Lilita One", SIL OFL, embedded) on two centered lines, with black outline and mother-of-pearl fill; header buttons centered below.
- "Done" and "Build" buttons with a mother-of-pearl gradient.

### v1.3
- New languages: Czech, Spanish, French, Hungarian, Italian, Polish, Portuguese, Dutch and Esperanto (machine-translated, review welcome). Menu order is set in `lang/order.txt`. Long toggle labels shrink to fit.
- Version number shown behind the title (taken from the file `VERSION` by `build.py`).
- Red is now a true red (was too close to pink).
- The target list is a custom dropdown with round dots in the classic colors (red, black, yellow, blue) instead of emoji.
- README: credits and translation disclaimer.

### v1.2
- Colors lightbox: Auto / Light / Dark theme, 12 bead colors (red, yellow, green, blue, white, black, orange, purple, pink, turquoise, brown, gray) chosen per group via dropdown (no duplicates), 12 preset color schemes (classic, high contrast, color-blind friendly, candy, nature, sunset, ocean, retro, spring, summer, autumn, winter), reset. Stored in the browser.
- Sound: short move sounds (recordings by the author), a random one per ring step, switchable in the Colors menu.
- 3D look: shaded, glossy beads with soft shadow and a shaded frame.
- Build button opens an explanation lightbox (pick a color first, then tap beads).

### v1.1
- Simplified UI: removed Undo, Restart and the extra Shuffle button; the in-board button is now called "Mischen" / "Shuffle".
- New Help button with lightbox (translated) and link to the README; help text under the board removed.
- Target dropdown and Build button share one row.

### v1.0
- Language menu (top right, flag + code) with German and English.
- Translations as separate files in `lang/` (`<id>.json` + `<id>.png` flag), embedded by `build.py`, community can add more languages.
- Footer text and "target arrangement" labels are translated too.

### v0.9
- Playable two-ring puzzle with solution hint (next move only), build mode, shuffle, undo.
- In-browser solver (C compiled to WebAssembly, Web Worker).
- Target arrangement dropdown (16 solved states), Start button, Apache-2.0 license.

## License

Apache License 2.0, see `LICENSE`. When you use, copy or modify this project, keep the `NOTICE` file and name this repository as the source:
https://github.com/IschNehmDirGleichDemTabletWeg/hungarian-rings

## Credits

This project was developed in close collaboration with **Claude** (Anthropic) via claude.ai: puzzle model, solver, game, translations and documentation were created together in conversation. Ideas, testing, recordings (move sounds) and the final decisions came from the repository owner.
