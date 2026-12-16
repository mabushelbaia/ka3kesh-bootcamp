# Ka3kesh Bootcamps

Hands-on bootcamps by Ka3kesh Community (Birzeit University), live at
[ka3kesh.birzeit.me](https://ka3kesh.birzeit.me). Not an official lab course.

| Path | Served at | What it is |
| --- | --- | --- |
| `landing/` | `/` | The landing page: one tile per bootcamp. Plain HTML, VitePress's dark colours. |
| `balance-bot/` | `/balance-bot/` | The ESP32 Balance Bot Bootcamp, a VitePress site |
| `scripts/build.mjs` | | Builds every bootcamp under its own path and the landing page into `dist/`, plus redirect pages at the Balance Bot's old addresses (it was served at `/` until December 2026) |

`landing/sw.js` retires the service worker the Balance Bot installed at `/` before it moved, so
students who installed it get the new addresses. Keep it.

**A new bootcamp**: a folder like `balance-bot/` (its own `.vitepress/`, `lab.config.mts` and pages;
copy `balance-bot/` and replace the pages), its name in `BOOTCAMPS` in `scripts/build.mjs`, and a tile
for it in `landing/index.html`. It's served at `/<folder>/`; don't rename the folder once it's live.

## ESP32 Balance Bot Bootcamp

A two-day bootcamp: build a self-balancing robot on an ESP32. Day 1 covers the ESP32, the motors and
driver, the encoders and the gyro; Day 2 covers PID. Its files are in `balance-bot/`, and the paths
below are inside it.

Built from the ECE lab template: sessions are `experiments/expN-name.md`, grouped by day
with `part: "Day 1"` front matter; the site's wording ("Sessions", "Overview") is set in
`.vitepress/lab.mts`, `.vitepress/config.mts` and `.vitepress/theme/index.ts`.

The content comes from Ka3kesh's ESP32 Student Handbook: its test sketches and robot code are in
`snippets/handbook/` (unchanged), its wiring diagrams, dashboard screenshot and 3D-part renders in
`public/images/handbook/`. The kit's board is the Espressif ESP32-S3-DevKitC-1; the ESP32 DevKit V1,
Waveshare ESP32-C6-DEV-KIT-N8 / N16 and Espressif ESP32-C6-DevKitC-1 are kept as other boards. `python3 scripts/draw-pinout.py` draws each one's pinout
(`public/images/pinout/<board>-top.svg` and `-bottom.svg`); its docstring lists the sources.

## Write locally

```bash
npm install
npm run dev        # the Balance Bot at http://localhost:5173/balance-bot/, reloads as you edit
npm run build      # the whole site as it will be published, in dist/
npm run preview    # serve dist/ at http://127.0.0.1:4173/, landing page and redirects included
```

## Conventions

These keep every lab site the same, so students know their way around any of them.

| Path | What goes there |
| --- | --- |
| `experiments/expN-short-name.md` | One page per experiment. `N` orders it; the name becomes its address, `/balance-bot/experiments/expN-short-name`. Don't rename a published page: students bookmark and share these links. |
| `experiments/index.md` | The Lab Overview. Its cards are built automatically; write only the intro. |
| `setup/index.md` | The Setup Guide: which tool each experiment needs. |
| `setup/<tool>.md` | One page per tool or project type. `order:` in its front matter sets its place in the sidebar. |
| `snippets/` | Code included into pages with `<<< @/snippets/...`, so each listing is one file to fix. |
| `public/` | Images (`/screenshots/...`), and your own `og.png` if you don't want the generated one. |

Front matter on an experiment page:

```yaml
---
title: GPIO and Interrupts          # the page title
short: GPIO and Interrupts          # optional, a shorter name for the sidebar
description: One line for the navigator and link previews
part: "Part 2: The board"           # optional, groups experiments in the sidebar
manual: "/ENCS0000-Manual.pdf#page=12"  # optional, the chapter the Lab manual button opens
---
```

Each experiment has the same sections, in this order: **Objectives**, **Background**, **Activity**
and **Task**. `experiments/exp1-example.md` shows each part:

- **Activity**: one working program, built in `### Step N` sections with all the code given, one
  snippet region per step. It ends with an Activity checklist, then collapsed boxes for *More to try*
  (one table), *The complete program* and *Common problems*.
- **Task**: builds on the Activity. A starter program with its TODO lines marked
  `// [!code highlight]`, a collapsed box with one hint box per TODO, and a Task checklist. It's
  graded by the TA: keep model solutions out of the repository.
- **Code**: name every pin, bit and value with a `#define` (`EQU` in assembly), so the code reads as
  what it does.
- **Keep it short**: anything that isn't needed to finish the Activity or the Task goes in a table
  or a collapsed box.

## How it works

| File | Role |
| --- | --- |
| `lab.config.mts` | Everything specific to this lab |
| `.vitepress/config.mts` | The site config, built from `lab.config.mts`; no need to edit |
| `.vitepress/lab.mts` | Builds the sidebar from the pages; can also keep old addresses working after a page moves |
| `.vitepress/og.mts` | Draws the link-preview banners at build time |
| `scripts/brand.mts` | Draws the favicon and app icons from `brand/ka3kesh-logo.svg` (plus `public/logo.svg`), and `og.png`, before each build, only when they're missing |
| `.vitepress/theme/` | Theme tweaks, offline support, "continue where you left off", the navigator table |

`lab.mts`, `og.mts` and the theme are shared with the other lab sites; improve them here and copy
them across.

## License

The written content is [CC BY 4.0](LICENSE); the code is [MIT](LICENSE-CODE).
