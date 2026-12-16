// Generates the favicon, app icons and site logo (the Balance Bot robot, drawn below), and the site
// banner, from lab.config.mts. Runs before every build and dev server (npm's predev/prebuild).
// It only writes files that are missing: delete them to have them redrawn after
// changing the logo or the colour.
import { existsSync, mkdirSync, readFileSync, writeFileSync } from 'node:fs'
import { dirname, join } from 'node:path'
import { fileURLToPath } from 'node:url'
import lab from '../lab.config.mts'
import { render } from '../.vitepress/og.mts'

const pub = fileURLToPath(new URL('../public/', import.meta.url))
const code = lab.code.toUpperCase()
const wrote: string[] = []

function write(rel: string, data: string | Buffer) {
  const file = join(pub, rel)
  if (existsSync(file)) return
  mkdirSync(dirname(file), { recursive: true })
  writeFileSync(file, data)
  wrote.push(rel)
}

// The Balance Bot: a two-wheeled robot leaning as it catches its balance, the same robot as the home
// page's animated hero (theme/components/HeroBot.vue) and the landing page's tile. Drawn here, in the
// bootcamp colours, as the nav-bar logo (public/logo.svg for the dark theme, logo-light.svg for the
// light one), the favicon and app icon (icon.svg, on a dark rounded square) and their PNGs.
type Ink = { line: string; body: string; eye: string; wheel: string; sw: number }
const robot = (k: Ink) => `<g transform="rotate(-10 60 88)">`
  + `<line x1="60" y1="27" x2="60" y2="20" stroke="${k.line}" stroke-width="${k.sw}" stroke-linecap="round"/>`
  + `<circle cx="60" cy="18" r="5" fill="${k.line}"/>`
  + `<rect x="45" y="27" width="30" height="54" rx="8" fill="${k.body}" stroke="${k.line}" stroke-width="${k.sw}"/>`
  + `<path d="M45 46H75M45 63H75" stroke="${k.line}" stroke-width="${k.sw * 0.85}"/>`
  + `<circle cx="54" cy="36.5" r="3" fill="${k.eye}"/><circle cx="66" cy="36.5" r="3" fill="${k.eye}"/>`
  + `<rect x="53" y="53" width="14" height="3.5" rx="1.75" fill="${k.line}"/></g>`
  + `<circle cx="60" cy="88" r="14" fill="${k.wheel}" stroke="${k.line}" stroke-width="${k.sw}"/>`
  + `<circle cx="60" cy="88" r="3.5" fill="${k.line}"/>`
const DARK = '#1b1b1f' // VitePress's dark background
const onDark: Ink = { line: lab.accent.dark, body: `${lab.accent.dark}33`, eye: '#dfdfd6', wheel: DARK, sw: 3.5 }
const onLight: Ink = { line: lab.accent.light, body: `${lab.accent.light}1f`, eye: '#3c3c43', wheel: '#ffffff', sw: 3.5 }
const svg = (body: string, viewBox = '0 0 120 120') => `<svg xmlns="http://www.w3.org/2000/svg" viewBox="${viewBox}">${body}</svg>`
// The robot alone, cropped close (nav bar, footer)
const logo = (k: Ink) => svg(robot(k), '12 10 96 96')
// The robot on a square: `r` rounds its corners, `s` scales the robot (1 = it fills the square)
const tile = (r: number, s: number) => svg(`<rect width="120" height="120" rx="${r}" fill="${DARK}"/>`
  + `<g transform="translate(60 60) scale(${s}) translate(-60 -58)">${robot({ ...onDark, sw: 4.5 })}</g>`)

const { Resvg } = await import('@resvg/resvg-js')
const png = (svg: string, size: number) => new Resvg(svg, { fitTo: { mode: 'width', value: size } }).render().asPng()
write('logo.svg', logo(onDark))
write('logo-light.svg', logo(onLight))
write('icon.svg', tile(28, 1.1))
write('icons/favicon-32x32.png', png(tile(28, 1.2), 32))
write('icons/favicon-96x96.png', png(tile(28, 1.1), 96))
write('icons/pwa-192x192.png', png(tile(28, 1.05), 192))
write('icons/pwa-512x512.png', png(tile(28, 1.05), 512))
write('icons/maskable-512x512.png', png(tile(0, 0.75), 512))   // edge to edge, robot in the safe zone
write('apple-touch-icon.png', png(tile(0, 0.9), 180))           // iOS rounds the corners itself

// The site's own link preview: the course number big, in the same style as the experiments' previews
if (!existsSync(join(pub, 'og.png'))) {
  const digits = 'ESP32'
  write('og.png', await render({ code, name: lab.name, host: lab.host, accent: lab.accent.dark, platform: lab.platform },
    { title: lab.name, number: digits, path: '', url: `${lab.host}` }))
}

write('robots.txt', `User-agent: *\nAllow: /\n\nSitemap: https://${lab.host}/sitemap.xml\n`)

if (wrote.length) console.log(`brand: generated ${wrote.join(', ')}`)
